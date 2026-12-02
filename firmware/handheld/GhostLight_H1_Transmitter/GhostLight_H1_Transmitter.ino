#include "Arduino.h"
#include "LoRaWan_APP.h"

// Ghost Light H1 Handheld Transmitter
// Sends one numbered test packet every three seconds.

#define RF_FREQUENCY 915000000
#define TX_OUTPUT_POWER 5

#define LORA_BANDWIDTH 0
#define LORA_SPREADING_FACTOR 7
#define LORA_CODING_RATE 1
#define LORA_PREAMBLE_LENGTH 8
#define LORA_FIXED_LENGTH_PAYLOAD false
#define LORA_IQ_INVERSION false

#define TRANSMIT_BUFFER_SIZE 128

static RadioEvents_t radioEvents;

char transmitBuffer[TRANSMIT_BUFFER_SIZE];

bool radioIdle = true;
uint32_t sequenceNumber = 1;

void onTransmitDone() {
  Serial.println("Transmission complete.");
  Serial.println("-------------------------------");

  Radio.Sleep();
  radioIdle = true;
}

void onTransmitTimeout() {
  Serial.println("Transmission timed out.");
  Serial.println("-------------------------------");

  Radio.Sleep();
  radioIdle = true;
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("================================");
  Serial.println("Ghost Light H1 Handheld");
  Serial.println("LoRa transmitter starting...");
  Serial.println("Frequency: 915 MHz");
  Serial.println("================================");

  Mcu.begin(HELTEC_BOARD, SLOW_CLK_TPYE);

  radioEvents.TxDone = onTransmitDone;
  radioEvents.TxTimeout = onTransmitTimeout;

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

  Serial.println("H1 configuration complete.");
}

void loop() {
  if (radioIdle) {
    radioIdle = false;

    delay(3000);

    snprintf(
      transmitBuffer,
      TRANSMIT_BUFFER_SIZE,
      "GHOST_LIGHT_TEST,%lu",
      static_cast<unsigned long>(sequenceNumber)
    );

    Serial.println();
    Serial.print("Sending packet: ");
    Serial.println(transmitBuffer);

    Radio.Send(
      reinterpret_cast<uint8_t *>(transmitBuffer),
      strlen(transmitBuffer)
    );

    sequenceNumber++;
  }

  Radio.IrqProcess();
}

