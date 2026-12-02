# Custom H1-to-B1 LoRa Link Test

## Test objective

Verify that the custom Ghost Light H1 transmitter can send numbered application
messages over 915 MHz LoRa and that the custom B1 receiver can receive, decode,
and report those messages.

## Test configuration

- H1 hardware: Heltec WiFi LoRa 32 V3
- H1 firmware: `GhostLight_H1_Transmitter`
- B1 hardware: Heltec WiFi LoRa 32 V3
- B1 firmware: `GhostLight_B1_Receiver`
- Frequency: 915 MHz
- Message format: `GHOST_LIGHT_TEST,<sequence number>`
- Power source: USB
- Batteries: Not connected
- Antennas: Attached to both boards

## Observed result

B1 received the following packet:

```text
Packet received!
Message: GHOST_LIGHT_TEST,54
Length: 19
RSSI: -44
SNR: 12
-------------------------------
B1 waiting for Ghost Light data...
```
