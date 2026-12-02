# H1-to-B1 Acknowledgment Test

## Objective

Verify that H1 can transmit numbered Ghost Light messages, B1 can validate each
message and return a matching acknowledgment, and H1 can distinguish confirmed
delivery from a timeout or invalid acknowledgment.

## Configuration

- H1 hardware: Heltec WiFi LoRa 32 V3
- B1 hardware: Heltec WiFi LoRa 32 V3
- Frequency: 915 MHz
- H1 message format: `GHOST_LIGHT_TEST,<sequence number>`
- B1 acknowledgment format: `ACK,<sequence number>`
- Acknowledgment timeout: 2000 milliseconds
- Power source: USB
- Batteries: Not connected
- Antennas: Attached to both boards

## Observed results

- Packets sent: 100
- Matching acknowledgments received: 100
- Acknowledgment timeouts: 0
- Invalid acknowledgments: 0
- Observed acknowledgment RSSI near the end of the test: -60 to -61 dBm
- Observed acknowledgment SNR near the end of the test: 12 dB
- Observed board crashes or resets: 0

Example confirmed delivery:

```text
Sending packet: GHOST_LIGHT_TEST,100
Transmission complete.
Waiting for acknowledgment: ACK,100

Acknowledgment packet received!
Message: ACK,100
RSSI: -61
SNR: 12
Result: DELIVERY CONFIRMED FOR PACKET 100

H1 delivery statistics
Packets sent: 100
Acknowledgments received: 100
Acknowledgment timeouts: 0
Invalid acknowledgments: 0
```
