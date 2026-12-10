# Mac OSC Loopback Test

## Objective

Verify that the Ghost Light MacBook test utility can create a properly
structured OSC `/eos/ping` message, send it through UDP, receive it intact, and
decode the OSC address.

## Configuration

- Computer: MacBook Air
- Language: Python 3
- Transport: UDP
- Destination address: `127.0.0.1`
- Destination port: `9001`
- OSC address: `/eos/ping`
- OSC arguments: None
- Tool: `tools/osc/eos_osc_ping.py`

## Observed output

```text
Ghost Light local OSC test
Sending to 127.0.0.1:9001
Packet length: 16 bytes
Packet bytes: 2f 65 6f 73 2f 70 69 6e 67 00 00 00 2c 00 00 00
Received from 127.0.0.1:9001
Decoded OSC address: /eos/ping
PASS: OSC packet survived local UDP transmission.
```

## Evaluation

- [x] The tool created an OSC message using the `/eos/ping` address.
- [x] The OSC address was null-terminated.
- [x] The address string was padded to a four-byte boundary.
- [x] The message included the no-argument OSC type-tag string.
- [x] The UDP packet was received successfully.
- [x] The received packet matched the transmitted packet.
- [x] The received OSC address decoded as `/eos/ping`.

## Conclusion

The Ghost Light MacBook OSC tool successfully created, transmitted, received,
and decoded a local `/eos/ping` OSC message. The utility is ready for a network
connectivity test with ETC Eos once the approved console IP address and OSC
ports are known.

## Limitations

This test used the MacBook loopback interface. It does not demonstrate
communication with ETC Eos, the theater network, the WIZ5500 breakout, or the B1
base station.

## Theater test procedure

1. Obtain the approved Eos console IP address.
2. Record the console's configured OSC receive and transmit ports.
3. Confirm OSC communication is enabled on the approved network interface.
4. Connect the MacBook to the approved lighting network.
5. Run the tool using the real console IP and configured ports.
6. Confirm that Eos responds with `/eos/out/ping`.
7. Record the measured round-trip time and any timeout.
