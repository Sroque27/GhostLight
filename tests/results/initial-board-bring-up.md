# Initial Heltec Board Bring-Up

## Test information

- Hardware: Three Heltec WiFi LoRa 32 V3 boards
- Board identifiers: H1, B1, and S1
- Radio region: US915
- Test frequency: 915 MHz
- Development environment: Arduino IDE with the Heltec ESP32 framework and library

## Test objectives

1. Confirm that all three boards can connect through USB.
2. Confirm that firmware can compile and upload to each board.
3. Confirm that each board can execute the Heltec factory test.
4. Confirm direct LoRa communication between H1 and B1.
5. Confirm that the custom B1 receiver initializes and enters receive mode.

## Results

- H1 passed the individual factory test.
- B1 passed the individual factory test.
- S1 passed the individual factory test.
- H1 and B1 automatically established a LoRa ping-pong connection.
- H1 and B1 exchanged increasing packet numbers at 915 MHz.
- Neither board crashed during the observed factory communication test.
- B1 became slightly warm during continuous communication but did not display failure symptoms.
- The custom B1 receiver compiled and uploaded successfully.
- The custom B1 receiver entered continuous receive mode.

## Debugging notes

The OLED was blank after uploading the custom B1 receiver because the custom receiver did not initialize or write to the OLED. This was expected behavior.

The Serial Monitor initially appeared blank because the startup messages were sent before the monitor connected. Opening Serial Monitor at 115200 baud and pressing the RST button caused the expected receiver output to appear.

The receiver firmware limits copied packet data to the available receive-buffer size before adding a null terminator.

## Current conclusion

The selected Heltec hardware passed initial bring-up. Direct LoRa communication at 915 MHz is feasible, and B1 can run the first custom Ghost Light receiver firmware.

## Next test

Develop the H1 transmitter and verify that custom numbered Ghost Light packets are delivered intact to the custom B1 receiver.
