# Button-Triggered LoRa Link Test

## Objective

Verify that pressing the onboard PRG/USER button on H1 initiates one numbered
Ghost Light transmission and that H1 receives a matching acknowledgment from B1.

## Configuration

- H1 hardware: Heltec WiFi LoRa 32 V3
- B1 hardware: Heltec WiFi LoRa 32 V3
- Frequency: 915 MHz
- Physical input: H1 onboard PRG/USER button
- H1 message format: `GHOST_LIGHT_TEST,<sequence number>`
- B1 acknowledgment format: `ACK,<sequence number>`
- Acknowledgment timeout: 2000 milliseconds
- Power source: USB
- Antennas: Attached to both boards
- Batteries: Not connected

## Observed results

- Button-triggered packets sent: 2
- Matching acknowledgments received: 2
- Acknowledgment timeouts: 0
- Invalid acknowledgments: 0
- Observed SNR for packet 2: 12 dB
- Observed crashes or resets: 0

## Example output

```text
SNR: 12
Result: DELIVERY CONFIRMED FOR PACKET 2

H1 delivery statistics
Packets sent: 2
Acknowledgments received: 2
Acknowledgment timeouts: 0
Invalid acknowledgments: 0
-------------------------------
Press PRG/USER to send another packet.
```

## Evaluation

- [x] A physical button press initiated a transmission.
- [x] One numbered message was sent for each observed button press.
- [x] B1 returned a matching acknowledgment.
- [x] H1 confirmed delivery.
- [x] H1 returned to a ready state after confirmation.
- [x] No timeout or invalid acknowledgment was observed.
- [x] Neither board crashed or reset during the observed test.

## Conclusion

The Ghost Light prototype now supports a physical, button-triggered,
bidirectional wireless workflow. This is a more realistic demonstration than
the earlier automatic-transmission test because a user action directly causes
one application message to be transmitted and confirmed.

## Limitations

The onboard PRG/USER button is a temporary demonstration input. The final
handheld is planned to use dedicated keypad buttons, physical faders, and a
touchscreen.

This test does not yet include Ethernet, OSC, or communication with the ETC Eos
lighting environment. It also does not evaluate longer communication distances,
interference within the theater, battery operation, security, or duplicate
command prevention.

## Next steps

1. Test acknowledgment timeout behavior while B1 is powered off.
2. Add duplicate-command detection to B1.
3. Test wireless performance at longer distances and through theater walls.
4. Complete WIZ5500 Ethernet testing after reliable headers are installed.
5. Test OSC connectivity to ETC Eos using `/eos/ping`.
6. Replace the temporary onboard button with the planned handheld controls.