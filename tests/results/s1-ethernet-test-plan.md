# S1 WIZ5500 Ethernet Test Plan

## Objective

Verify that a Heltec WiFi LoRa 32 V3 can detect and communicate with the WIZ5500
Ethernet breakout through SPI and obtain a network address through DHCP.

## Hardware

- S1 Heltec WiFi LoRa 32 V3
- Adafruit WIZ5500 Ethernet breakout
- Solderless breadboard
- Ethernet cable
- USB-C power and data cable
- Male-to-male jumper wires

## Temporary pin assignment

- WIZ5500 VIN to Heltec 3V3
- WIZ5500 GND to Heltec GND
- WIZ5500 SCK to Heltec GPIO5
- WIZ5500 MISO to Heltec GPIO6
- WIZ5500 MOSI to Heltec GPIO7
- WIZ5500 CS to Heltec GPIO4
- WIZ5500 INT not connected

## Success criteria

- [ ] Ethernet library compiles successfully.
- [ ] WIZ5500 hardware is detected.
- [ ] Ethernet cable link is active.
- [ ] DHCP assigns a valid local IP address.
- [ ] Subnet mask, gateway, and DNS addresses are reported.
- [ ] Status continues printing without board resets.

## Safety and setup checks

- [ ] Header pins are soldered before power is applied.
- [ ] No solder bridges are visible.
- [ ] VIN is connected to 3.3V, not 5V.
- [ ] Ground is shared between S1 and the WIZ5500.
- [ ] MISO and MOSI are not reversed.
- [ ] The battery is disconnected.
- [ ] Wiring changes are made only while USB power is disconnected.

## Expected output

```text
DHCP succeeded.

Ghost Light S1 Ethernet status
IP address: 192.168.x.x
Subnet mask: 255.255.255.0
Gateway: 192.168.x.x
DNS server: 192.168.x.x
Hardware status: W5500 detected
Link status: Link active
```
