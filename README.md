# Ghost Light

Ghost Light is a senior comprehensive research project combining computer
science and theatre technology. The project investigates a portable theatrical
lighting-control interface that can provide selected controls away from a
traditional lighting console.

This repository contains the computational artifact developed during the Fall
2026 semester. The current prototype establishes a working bidirectional
wireless link between a handheld controller and a base station using LoRa. It
also contains preliminary Ethernet and Open Sound Control (OSC) integration
tools that will support continued development during the Spring 2027 semester.

## Project Goals

The planned Ghost Light system contains two primary devices:

1. A **handheld controller** that provides physical and touchscreen controls.
2. A **base station** that receives commands from the handheld and eventually
   communicates with the theatrical lighting environment through Ethernet and
   OSC.

The long-term handheld design is intended to include a touchscreen, four
physical faders, and a keypad. During Fall 2026, development focused primarily
on establishing and evaluating the communication architecture between the
handheld and base station.

The current prototype uses the onboard PRG/USER button on the handheld Heltec
board as a temporary physical input.

## Current Prototype

The Fall 2026 prototype currently supports the following workflow:

```text
PRG/USER button press
        |
        v
Ghost Light handheld
        |
        | 915 MHz LoRa
        v
Ghost Light base station
        |
        | matching acknowledgment
        v
Ghost Light handheld
        |
        v
Delivery confirmation
```

When the PRG/USER button is pressed:

1. The handheld creates a message with an increasing sequence number.
2. The message is transmitted over LoRa at 915 MHz.
3. The base station receives the message.
4. The base station validates the expected `GHOST_LIGHT_TEST` message format.
5. The base station extracts the sequence number.
6. The base station sends an acknowledgment containing the same number.
7. The handheld validates the acknowledgment.
8. The handheld reports confirmed delivery, a timeout, or an invalid
   acknowledgment.

An example message is:

```text
GHOST_LIGHT_TEST,5
```

The matching base-station acknowledgment is:

```text
ACK,5
```

The sequence number allows the handheld to confirm that the received
acknowledgment corresponds to the message that was just transmitted.

## Hardware

The current prototype uses:

- Heltec WiFi LoRa 32 V3 development boards
  - H1: handheld prototype
  - B1: base-station prototype
  - S1: spare and isolated hardware-test board
- Integrated SX1262 LoRa radios
- LoRa antennas
- Adafruit WIZ5500 Ethernet breakout for Ethernet development
- USB power and data connections during current bench testing

The final handheld design is planned to include additional components such as
physical faders, a keypad, a touchscreen, battery power, and an enclosure.
Those components are not yet part of the working Fall 2026 prototype.

## Radio Configuration

The current handheld and base-station firmware use matching LoRa
configurations:

- Frequency: `915000000` Hz
- Transmit power setting: `5`
- Bandwidth setting: `0`
- Spreading factor: `7`
- Coding-rate setting: `1`
- Preamble length: `8`
- Fixed-length payload: disabled
- IQ inversion: disabled

Both devices must use compatible radio settings for communication.

## Repository Structure

```text
GhostLight/
├── firmware/
│   ├── base_station/
│   │   └── GhostLight_B1_Receiver/
│   │       └── GhostLight_B1_Receiver.ino
│   ├── handheld/
│   │   └── GhostLight_H1_Transmitter/
│   │       └── GhostLight_H1_Transmitter.ino
│   ├── hardware_tests/
│   │   └── GhostLight_S1_Ethernet_Test/
│   │       └── GhostLight_S1_Ethernet_Test.ino
│   └── proof_of_concept/
│       └── GhostLight_Virtual_Demo/
│           └── GhostLight_Virtual_Demo.ino
├── tests/
│   └── results/
│       ├── acknowledgment-test.md
│       ├── button-triggered-link-test.md
│       ├── custom-lora-link-test.md
│       ├── initial-board-bring-up.md
│       ├── mac-osc-loopback-test.md
│       └── s1-ethernet-test-plan.md
├── tools/
│   └── osc/
│       └── eos_osc_ping.py
└── README.md
```

## Firmware

### Original Proof of Concept

The original proof of concept is located at:

```text
firmware/proof_of_concept/GhostLight_Virtual_Demo/
```

This program was developed before the current Heltec hardware implementation.
It accepts typed commands through the Serial Monitor and displays simulated
LoRa and OSC-style output.

This version does **not** perform real LoRa or OSC communication. It is retained
in the repository to document the progression from the original software
concept to the current hardware prototype.

### Handheld Firmware

The current handheld firmware is:

```text
firmware/handheld/GhostLight_H1_Transmitter/
GhostLight_H1_Transmitter.ino
```

The handheld firmware:

- Reads the onboard PRG/USER button.
- Debounces the button input.
- Creates numbered `GHOST_LIGHT_TEST` messages.
- Sends messages over LoRa.
- Switches into receive mode after transmission.
- Waits up to 2000 milliseconds for an acknowledgment.
- Validates the `ACK,<sequence number>` response.
- Confirms whether the acknowledgment matches the expected sequence.
- Tracks sent packets, acknowledgments, timeouts, and invalid acknowledgments.
- Reports RSSI and SNR for received acknowledgments.

The onboard PRG/USER button is a temporary prototype input and is not the
planned final handheld interface.

### Base-Station Firmware

The current base-station firmware is:

```text
firmware/base_station/GhostLight_B1_Receiver/
GhostLight_B1_Receiver.ino
```

The base station:

- Continuously listens for LoRa messages.
- Safely limits received data to the available receive-buffer size.
- Validates the `GHOST_LIGHT_TEST,<sequence number>` format.
- Extracts the transmitted sequence number.
- Creates `ACK,<sequence number>` responses.
- Transmits acknowledgments back to the handheld.
- Tracks received packets, acknowledgments sent, and invalid packets.
- Reports RSSI and SNR for received messages.

### Ethernet Hardware Test

The isolated Ethernet test is:

```text
firmware/hardware_tests/GhostLight_S1_Ethernet_Test/
GhostLight_S1_Ethernet_Test.ino
```

This program was written for the S1 spare/test Heltec board and the WIZ5500
Ethernet breakout.

The program is designed to:

- Initialize SPI communication with the Ethernet module.
- Detect supported Ethernet hardware.
- Request an IP address using DHCP.
- Report the local IP address.
- Report the subnet mask.
- Report the gateway.
- Report the DNS server.
- Report Ethernet hardware status.
- Report physical Ethernet-link status.

The firmware compiles successfully. The Fall 2026 repository does not claim a
completed Ethernet hardware test or completed base-station-to-console
connection.

## Arduino Development Environment

The Heltec firmware was developed and tested using the Arduino development
environment.

For the current Heltec firmware:

1. Install support for the Heltec WiFi LoRa 32 V3.
2. Select:

```text
Heltec WiFi LoRa 32 (V3)
```

3. Install the Heltec library that provides:

```cpp
#include "LoRaWan_APP.h"
```

4. Use a Serial Monitor baud rate of:

```text
115200
```

for the current handheld, base-station, and Ethernet-test firmware.

The Ethernet hardware-test sketch also uses:

```cpp
#include <SPI.h>
#include <Ethernet.h>
```

and therefore requires the Arduino Ethernet library.

## Reproducing the Current LoRa Demonstration

### Required hardware

- Two Heltec WiFi LoRa 32 V3 boards
- Two compatible LoRa antennas
- USB power for both boards
- A computer with Arduino IDE and the required Heltec support installed

### Setup

1. Attach a LoRa antenna to both boards before operating the radio.
2. Upload `GhostLight_B1_Receiver.ino` to the base-station board.
3. Upload `GhostLight_H1_Transmitter.ino` to the handheld board.
4. Power the base station.
5. Connect the handheld to a computer.
6. Open the handheld Serial Monitor at `115200` baud.
7. Reset the handheld if the startup text is not visible.
8. Press the handheld PRG/USER button once.

Expected output includes a message similar to:

```text
Button pressed. Sending packet: GHOST_LIGHT_TEST,1
Transmission complete.
Waiting for acknowledgment: ACK,1

Acknowledgment packet received!
Message: ACK,1
Result: DELIVERY CONFIRMED FOR PACKET 1
```

Each accepted button press should initiate one numbered transmission.

## Testing and Validation

Test records are stored in:

```text
tests/results/
```

### Initial Board Bring-Up

`initial-board-bring-up.md` records the initial verification of the three Heltec
boards and early radio communication testing.

### Custom LoRa Link

`custom-lora-link-test.md` records the first successful custom
application-level LoRa communication between the handheld and base station.

### Acknowledgment Test

`acknowledgment-test.md` records a controlled 100-packet bench test.

Observed results recorded in that test were:

- Packets sent: `100`
- Matching acknowledgments received: `100`
- Acknowledgment timeouts: `0`
- Invalid acknowledgments: `0`
- Observed board crashes or resets: `0`

These results describe the recorded short-range bench-test conditions. They do
not establish perfect reliability under all distances, interference levels, or
theater environments.

### Button-Triggered Link Test

`button-triggered-link-test.md` records testing of the physical PRG/USER button
as a temporary input for the handheld.

### Ethernet Test Plan

`s1-ethernet-test-plan.md` documents the planned isolated WIZ5500 Ethernet
hardware test and its success criteria.

## OSC Development

The repository includes:

```text
tools/osc/eos_osc_ping.py
```

This Python utility builds OSC messages and supports two modes.

### Local loopback test

Run:

```bash
python3 tools/osc/eos_osc_ping.py --loopback
```

The recorded local test successfully:

- Constructed an OSC `/eos/ping` message.
- Sent the message through UDP loopback.
- Received the same packet.
- Decoded the `/eos/ping` address.

The result is documented in:

```text
tests/results/mac-osc-loopback-test.md
```

### Eos network mode

The utility also supports an Eos IP address and configurable receive/reply
ports:

```bash
python3 tools/osc/eos_osc_ping.py \
  --eos-ip CONSOLE_IP \
  --eos-rx-port 8000 \
  --local-rx-port 8001
```

`CONSOLE_IP` must be replaced with the approved console IP address.

The presence of this mode does not indicate that communication with the
theatrical console has already been verified.

## Current Limitations

The Fall 2026 artifact is a partially completed prototype.

Known limitations include:

- Ethernet communication from the base station is not yet documented as
  successfully tested.
- Communication with the theatrical lighting console has not yet been
  documented as successfully tested.
- The onboard PRG/USER button is a temporary control.
- The final keypad is not yet integrated.
- The four planned physical faders are not yet integrated.
- The touchscreen is not yet integrated.
- Battery-powered operation has not yet been evaluated.
- A final enclosure has not yet been produced.
- Duplicate-command rejection is not yet implemented.
- Long-distance communication has not yet been evaluated.
- Communication through theater walls and other obstructions has not yet been
  evaluated.
- The current application messages are not authenticated or encrypted.
- The current firmware uses Serial Monitor for most status information rather
  than the onboard displays.

These limitations are areas for continued development and evaluation rather
than claims of completed functionality.

## Planned Spring Development

Planned work for the Spring 2027 semester includes:

- Complete and validate Ethernet communication.
- Integrate the base station with the theatrical lighting environment using
  OSC.
- Add the planned handheld physical controls.
- Integrate the touchscreen interface.
- Add clearer local device-status feedback.
- Add duplicate-command protection and improve failure handling.
- Evaluate communication range and latency.
- Evaluate operation in the theater environment.
- Evaluate battery-powered operation.
- Develop a durable wired prototype.
- Design and produce physical housings.
- Conduct additional empirical evaluation of the completed artifact.

The exact implementation may change as testing identifies new hardware,
software, usability, or safety requirements.

## AI-Assisted Development

Artificial intelligence tools were used as development aids during portions of
the Fall 2026 project. Assistance included activities such as:

- Explaining unfamiliar hardware and software concepts.
- Discussing implementation strategies.
- Assisting with debugging.
- Suggesting code structures for the handheld and base station.
- Assisting with the acknowledgment workflow.
- Assisting with the Ethernet test harness.
- Assisting with the OSC test utility.
- Assisting with test and repository documentation.

AI-generated or AI-assisted recommendations were not treated as experimental
results. Hardware behavior was evaluated by compiling, uploading, running, and
observing the artifact on the available hardware. Recorded test results in this
repository describe observations from those tests rather than simulated
experimental results.

Additional AI-use documentation is maintained as required by the senior
comprehensive research process.

## Academic Context

Ghost Light is being developed as a senior comprehensive research project at
Allegheny College. Development will continue during the second semester of the
two-semester senior comprehensive sequence.

The current repository represents the Fall 2026 computational artifact and is
not the final completed Ghost Light system.
