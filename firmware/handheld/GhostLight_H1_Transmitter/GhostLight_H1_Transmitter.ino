#include "Arduino.h"
#include "LoRaWan_APP.h"

// Ghost Light H1 Handheld
// Press the onboard PRG/USER button to send one numbered packet.
// H1 then waits for a matching acknowledgment from B1.

#define RF_FREQUENCY 915000000
#define TX_OUTPUT_POWER 5

#define LORA_BANDWIDTH 0
#define LORA_SPREADING_FACTOR 7
#define LORA_CODING_RATE 1
#define LORA_PREAMBLE_LENGTH 8
#define LORA_SYMBOL_TIMEOUT 0
#define LORA_FIXED_LENGTH_PAYLOAD false
#define LORA_IQ_INVERSION false

#define USER_BUTTON_PIN 0

#define RECEIVE_BUFFER_SIZE 64
#define TRANSMIT_BUFFER_SIZE 128

#define ACK_TIMEOUT_MS 2000
#define BUTTON_DEBOUNCE_MS 50

static RadioEvents_t radioEvents;

char receiveBuffer[RECEIVE_BUFFER_SIZE];
char transmitBuffer[TRANSMIT_BUFFER_SIZE];

enum RadioState {
  STATE_READY,
  STATE_SEND_PACKET,
  STATE_TRANSMITTING,
  STATE_START_ACK_RECEIVE,
  STATE_WAITING_FOR_ACK
};

RadioState radioState = STATE_READY;

uint32_t sequenceNumber = 1;
uint32_t expectedAckSequence = 0;

uint32_t packetsSent = 0;
uint32_t acknowledgmentsReceived = 0;
uint32_t acknowledgmentTimeouts = 0;
uint32_t invalidAcknowledgments = 0;

bool previousButtonReading = HIGH;
bool stableButtonState = HIGH;
unsigned long lastButtonChangeTime = 0;

int16_t acknowledgmentRssi = 0;
int8_t acknowledgmentSnr = 0;

bool parseAcknowledgment(
  const char *message,
  uint32_t &acknowledgedSequence
) {
  const char expectedPrefix[] = "ACK,";
  const size_t prefixLength = strlen(expectedPrefix);

  if (strncmp(message, expectedPrefix, prefixLength) != 0) {
    return false;
  }

  const char *numberText = message + prefixLength;

  if (*numberText == '\0') {
    return false;
  }

  char *endPointer = nullptr;

  unsigned long parsedValue = strtoul(
    numberText,
    &endPointer,
    10
  );

  if (*endPointer != '\0') {
    return false;
  }

  acknowledgedSequence = static_cast<uint32_t>(parsedValue);
  return true;
}

void printStatistics() {
  Serial.println();
  Serial.println("H1 delivery statistics");

  Serial.print("Packets sent: ");
  Serial.println(packetsSent);

  Serial.print("Acknowledgments received: ");
  Serial.println(acknowledgmentsReceived);

  Serial.print("Acknowledgment timeouts: ");
  Serial.println(acknowledgmentTimeouts);

  Serial.print("Invalid acknowledgments: ");
  Serial.println(invalidAcknowledgments);

  Serial.println("-------------------------------");
  Serial.println("Press PRG/USER to send another packet.");
}

void onTransmitDone() {
  Radio.Sleep();

  packetsSent++;

  Serial.println("Transmission complete.");
  Serial.print("Waiting for acknowledgment: ACK,");
  Serial.println(expectedAckSequence);

  radioState = STATE_START_ACK_RECEIVE;
}

void onTransmitTimeout() {
  Radio.Sleep();

  Serial.println("Transmission timed out.");
  acknowledgmentTimeouts++;

  printStatistics();
  radioState = STATE_READY;
}

void onReceiveDone(
  uint8_t *payload,
  uint16_t size,
  int16_t rssi,
  int8_t snr
) {
  Radio.Sleep();

  uint16_t copySize = size;

  if (copySize >= RECEIVE_BUFFER_SIZE) {
    copySize = RECEIVE_BUFFER_SIZE - 1;
  }

  memcpy(receiveBuffer, payload, copySize);
  receiveBuffer[copySize] = '\0';

  acknowledgmentRssi = rssi;
  acknowledgmentSnr = snr;

  Serial.println();
  Serial.println("Acknowledgment packet received!");

  Serial.print("Message: ");
  Serial.println(receiveBuffer);

  Serial.print("RSSI: ");
  Serial.println(acknowledgmentRssi);

  Serial.print("SNR: ");
  Serial.println(acknowledgmentSnr);

  uint32_t acknowledgedSequence = 0;

  bool validFormat = parseAcknowledgment(
    receiveBuffer,
    acknowledgedSequence
  );

  if (!validFormat) {
    invalidAcknowledgments++;
    Serial.println("Result: INVALID ACKNOWLEDGMENT FORMAT");
  } else if (acknowledgedSequence != expectedAckSequence) {
    invalidAcknowledgments++;

    Serial.print("Result: WRONG SEQUENCE. Expected ");
    Serial.print(expectedAckSequence);
    Serial.print(", received ");
    Serial.println(acknowledgedSequence);
  } else {
    acknowledgmentsReceived++;

    Serial.print("Result: DELIVERY CONFIRMED FOR PACKET ");
    Serial.println(acknowledgedSequence);
  }

  printStatistics();
  radioState = STATE_READY;
}

void onReceiveTimeout() {
  Radio.Sleep();

  acknowledgmentTimeouts++;

  Serial.println();
  Serial.print("ACK TIMEOUT FOR PACKET ");
  Serial.println(expectedAckSequence);

  printStatistics();
  radioState = STATE_READY;
}

void onReceiveError() {
  Radio.Sleep();

  invalidAcknowledgments++;

  Serial.println();
  Serial.println("Acknowledgment receive error.");

  printStatistics();
  radioState = STATE_READY;
}

bool buttonWasPressed() {
  bool currentReading = digitalRead(USER_BUTTON_PIN);

  if (currentReading != previousButtonReading) {
    lastButtonChangeTime = millis();
    previousButtonReading = currentReading;
  }

  if (
    millis() - lastButtonChangeTime >= BUTTON_DEBOUNCE_MS &&
    currentReading != stableButtonState
  ) {
    stableButtonState = currentReading;

    if (stableButtonState == LOW) {
      return true;
    }
  }

  return false;
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(USER_BUTTON_PIN, INPUT_PULLUP);

  Serial.println();
  Serial.println("================================");
  Serial.println("Ghost Light H1 Handheld");
  Serial.println("Button-triggered acknowledgment mode");
  Serial.println("Frequency: 915 MHz");
  Serial.println("================================");

  Mcu.begin(HELTEC_BOARD, SLOW_CLK_TPYE);

  radioEvents.TxDone = onTransmitDone;
  radioEvents.TxTimeout = onTransmitTimeout;
  radioEvents.RxDone = onReceiveDone;
  radioEvents.RxTimeout = onReceiveTimeout;
  radioEvents.RxError = onReceiveError;

  Radio.Init(&radioEvents);
  Radio.SetChannel(RF_FREQUENCY);

  Radio.SetTxConfig(
    MODEM_LORA,
    TX_OUTPUT_POWER,
    0,
    LORA_BANDWIDTH,
    LORA_SPREADING_FACTOR,
    LORA_CODING_RATE,
    LORA_PREAMBLE_LENGTH,
    LORA_FIXED_LENGTH_PAYLOAD,
    true,
    0,
    0,
    LORA_IQ_INVERSION,
    3000
  );

  Radio.SetRxConfig(
    MODEM_LORA,
    LORA_BANDWIDTH,
    LORA_SPREADING_FACTOR,
    LORA_CODING_RATE,
    0,
    LORA_PREAMBLE_LENGTH,
    LORA_SYMBOL_TIMEOUT,
    LORA_FIXED_LENGTH_PAYLOAD,
    0,
    true,
    0,
    0,
    LORA_IQ_INVERSION,
    true
  );

  Serial.println("H1 configuration complete.");
  Serial.println("Press PRG/USER to send one packet.");
}

void loop() {
  Radio.IrqProcess();

  if (
    radioState == STATE_READY &&
    buttonWasPressed()
  ) {
    radioState = STATE_SEND_PACKET;
  }

  switch (radioState) {
    case STATE_SEND_PACKET:
      expectedAckSequence = sequenceNumber;

      snprintf(
        transmitBuffer,
        TRANSMIT_BUFFER_SIZE,
        "GHOST_LIGHT_TEST,%lu",
        static_cast<unsigned long>(sequenceNumber)
      );

      Serial.println();
      Serial.print("Button pressed. Sending packet: ");
      Serial.println(transmitBuffer);

      radioState = STATE_TRANSMITTING;

      Radio.Send(
        reinterpret_cast<uint8_t *>(transmitBuffer),
        strlen(transmitBuffer)
      );

      sequenceNumber++;
      break;

    case STATE_START_ACK_RECEIVE:
      radioState = STATE_WAITING_FOR_ACK;
      Radio.Rx(ACK_TIMEOUT_MS);
      break;

    case STATE_READY:
    case STATE_TRANSMITTING:
    case STATE_WAITING_FOR_ACK:
      break;
  }
}