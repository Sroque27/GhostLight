#include "Arduino.h"
#include "LoRaWan_APP.h"

// Ghost Light B1 Base Station
// Receives numbered packets and returns matching acknowledgments.

#define RF_FREQUENCY 915000000
#define TX_OUTPUT_POWER 5

#define LORA_BANDWIDTH 0
#define LORA_SPREADING_FACTOR 7
#define LORA_CODING_RATE 1
#define LORA_PREAMBLE_LENGTH 8
#define LORA_SYMBOL_TIMEOUT 0
#define LORA_FIXED_LENGTH_PAYLOAD false
#define LORA_IQ_INVERSION false

#define RECEIVE_BUFFER_SIZE 128
#define TRANSMIT_BUFFER_SIZE 64

static RadioEvents_t radioEvents;

char receiveBuffer[RECEIVE_BUFFER_SIZE];
char transmitBuffer[TRANSMIT_BUFFER_SIZE];

enum RadioState {
  STATE_START_RECEIVE,
  STATE_RECEIVING,
  STATE_SEND_ACK,
  STATE_TRANSMITTING
};

RadioState radioState = STATE_START_RECEIVE;

uint32_t receivedPackets = 0;
uint32_t acknowledgmentsSent = 0;
uint32_t invalidPackets = 0;

int16_t receivedRssi = 0;
int8_t receivedSnr = 0;

void startReceiver() {
  Serial.println("B1 waiting for Ghost Light data...");
  radioState = STATE_RECEIVING;
  Radio.Rx(0);
}

bool parseSequenceNumber(
  const char *message,
  uint32_t &sequenceNumber
) {
  const char expectedPrefix[] = "GHOST_LIGHT_TEST,";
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

  sequenceNumber = static_cast<uint32_t>(parsedValue);
  return true;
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

  receivedRssi = rssi;
  receivedSnr = snr;

  Serial.println();
  Serial.println("Packet received!");

  Serial.print("Message: ");
  Serial.println(receiveBuffer);

  Serial.print("Length: ");
  Serial.println(copySize);

  Serial.print("RSSI: ");
  Serial.println(receivedRssi);

  Serial.print("SNR: ");
  Serial.println(receivedSnr);

  uint32_t sequenceNumber = 0;

  if (!parseSequenceNumber(receiveBuffer, sequenceNumber)) {
    invalidPackets++;

    Serial.println("Result: INVALID PACKET");

    Serial.print("Invalid packet count: ");
    Serial.println(invalidPackets);

    Serial.println("-------------------------------");

    radioState = STATE_START_RECEIVE;
    return;
  }

  receivedPackets++;

  snprintf(
    transmitBuffer,
    TRANSMIT_BUFFER_SIZE,
    "ACK,%lu",
    static_cast<unsigned long>(sequenceNumber)
  );

  Serial.print("Validated sequence: ");
  Serial.println(sequenceNumber);

  Serial.print("Preparing acknowledgment: ");
  Serial.println(transmitBuffer);

  radioState = STATE_SEND_ACK;
}

void onReceiveTimeout() {
  Serial.println("Receive timeout.");
  radioState = STATE_START_RECEIVE;
}

void onReceiveError() {
  Serial.println("Receive error.");
  radioState = STATE_START_RECEIVE;
}

void onTransmitDone() {
  Radio.Sleep();

  acknowledgmentsSent++;

  Serial.println("Acknowledgment transmitted.");

  Serial.print("Packets received: ");
  Serial.println(receivedPackets);

  Serial.print("Acknowledgments sent: ");
  Serial.println(acknowledgmentsSent);

  Serial.print("Invalid packets: ");
  Serial.println(invalidPackets);

  Serial.println("-------------------------------");

  radioState = STATE_START_RECEIVE;
}

void onTransmitTimeout() {
  Radio.Sleep();

  Serial.println("Acknowledgment transmission timed out.");
  Serial.println("-------------------------------");

  radioState = STATE_START_RECEIVE;
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("================================");
  Serial.println("Ghost Light B1 Base Station");
  Serial.println("Receiver and acknowledgment mode");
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

  Serial.println("B1 configuration complete.");
}

void loop() {
  Radio.IrqProcess();

  switch (radioState) {
    case STATE_START_RECEIVE:
      startReceiver();
      break;

    case STATE_SEND_ACK:
      Serial.print("Sending: ");
      Serial.println(transmitBuffer);

      radioState = STATE_TRANSMITTING;

      Radio.Send(
        reinterpret_cast<uint8_t *>(transmitBuffer),
        strlen(transmitBuffer)
      );
      break;

    case STATE_RECEIVING:
    case STATE_TRANSMITTING:
      break;
  }
}