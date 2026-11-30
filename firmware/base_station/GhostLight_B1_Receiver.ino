#include "Arduino.h"
#include "LoRaWan_APP.h"

// Ghost Light B1 Base Station Receiver
// Receives test packets from the H1 handheld.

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

static RadioEvents_t radioEvents;

char receiveBuffer[RECEIVE_BUFFER_SIZE];

volatile bool packetReceived = false;
bool radioIdle = true;

int16_t receivedRssi = 0;
int8_t receivedSnr = 0;
uint16_t receivedSize = 0;

void onReceiveDone(
  uint8_t *payload,
  uint16_t size,
  int16_t rssi,
  int8_t snr
) {
  // Prevent an oversized radio packet from writing beyond our buffer.
  uint16_t copySize = size;

  if (copySize >= RECEIVE_BUFFER_SIZE) {
    copySize = RECEIVE_BUFFER_SIZE - 1;
  }

  memcpy(receiveBuffer, payload, copySize);
  receiveBuffer[copySize] = '\0';

  receivedSize = copySize;
  receivedRssi = rssi;
  receivedSnr = snr;

  Radio.Sleep();

  packetReceived = true;
  radioIdle = true;
}

void onReceiveTimeout() {
  Serial.println("Receive timeout. Restarting receiver.");
  radioIdle = true;
}

void onReceiveError() {
  Serial.println("Receive error. Restarting receiver.");
  radioIdle = true;
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("================================");
  Serial.println("Ghost Light B1 Base Station");
  Serial.println("LoRa receiver starting...");
  Serial.println("Frequency: 915 MHz");
  Serial.println("================================");

  Mcu.begin(HELTEC_BOARD, SLOW_CLK_TPYE);

  radioEvents.RxDone = onReceiveDone;
  radioEvents.RxTimeout = onReceiveTimeout;
  radioEvents.RxError = onReceiveError;

  Radio.Init(&radioEvents);
  Radio.SetChannel(RF_FREQUENCY);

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
}

void loop() {
  if (packetReceived) {
    packetReceived = false;

    Serial.println();
    Serial.println("Packet received!");
    Serial.print("Message: ");
    Serial.println(receiveBuffer);

    Serial.print("Length: ");
    Serial.println(receivedSize);

    Serial.print("RSSI: ");
    Serial.println(receivedRssi);

    Serial.print("SNR: ");
    Serial.println(receivedSnr);

    Serial.println("-------------------------------");
  }

  if (radioIdle) {
    radioIdle = false;

    Serial.println("B1 waiting for Ghost Light data...");

    // A zero timeout keeps the radio in continuous receive mode.
    Radio.Rx(0);
  }

  Radio.IrqProcess();
}