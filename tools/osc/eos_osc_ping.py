#!/usr/bin/env python3

"""Build and test OSC ping messages for ETC Eos."""

import argparse
import socket
import time


def encode_osc_string(value: str) -> bytes:
    """Encode a null-terminated OSC string with four-byte padding."""
    encoded = value.encode("ascii") + b"\x00"
    padding = (-len(encoded)) % 4
    return encoded + (b"\x00" * padding)


def build_osc_message(address: str) -> bytes:
    """Build an OSC message with no arguments."""
    return encode_osc_string(address) + encode_osc_string(",")


def decode_osc_address(packet: bytes) -> str:
    """Decode the first OSC string as the address."""
    null_index = packet.find(b"\x00")

    if null_index == -1:
        return "<invalid OSC packet>"

    return packet[:null_index].decode("ascii", errors="replace")


def run_loopback_test() -> None:
    """Send and receive /eos/ping locally on the Mac."""
    host = "127.0.0.1"
    port = 9001
    packet = build_osc_message("/eos/ping")

    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as sock:
        sock.bind((host, port))
        sock.settimeout(2.0)

        print("Ghost Light local OSC test")
        print(f"Sending to {host}:{port}")
        print(f"Packet length: {len(packet)} bytes")
        print(f"Packet bytes: {packet.hex(' ')}")

        sock.sendto(packet, (host, port))

        received, sender = sock.recvfrom(1024)
        address = decode_osc_address(received)

        print(f"Received from {sender[0]}:{sender[1]}")
        print(f"Decoded OSC address: {address}")

        if received == packet and address == "/eos/ping":
            print("PASS: OSC packet survived local UDP transmission.")
        else:
            print("FAIL: Received data did not match the sent packet.")


def ping_eos(
    eos_ip: str,
    eos_rx_port: int,
    local_rx_port: int,
    timeout: float,
) -> None:
    """Send /eos/ping and wait for /eos/out/ping."""
    packet = build_osc_message("/eos/ping")

    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as sock:
        sock.bind(("0.0.0.0", local_rx_port))
        sock.settimeout(timeout)

        print("Ghost Light Eos OSC ping")
        print(f"Sending /eos/ping to {eos_ip}:{eos_rx_port}")
        print(f"Listening for a reply on UDP port {local_rx_port}")

        start_time = time.perf_counter()
        sock.sendto(packet, (eos_ip, eos_rx_port))

        try:
            received, sender = sock.recvfrom(4096)
        except TimeoutError:
            print("TIMEOUT: No OSC response arrived.")
            return

        elapsed_ms = (time.perf_counter() - start_time) * 1000
        address = decode_osc_address(received)

        print(f"Reply from {sender[0]}:{sender[1]}")
        print(f"Decoded OSC address: {address}")
        print(f"Round-trip time: {elapsed_ms:.2f} ms")

        if address == "/eos/out/ping":
            print("PASS: Eos returned the documented ping response.")
        else:
            print("RECEIVED: OSC arrived, but it was not /eos/out/ping.")


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Build and test ETC Eos OSC ping messages."
    )

    parser.add_argument(
        "--loopback",
        action="store_true",
        help="Run a local Mac-only UDP test.",
    )

    parser.add_argument(
        "--eos-ip",
        help="IP address of the ETC Eos console.",
    )

    parser.add_argument(
        "--eos-rx-port",
        type=int,
        default=8000,
        help="UDP port on which Eos receives OSC.",
    )

    parser.add_argument(
        "--local-rx-port",
        type=int,
        default=8001,
        help="UDP port on which this Mac listens for Eos replies.",
    )

    parser.add_argument(
        "--timeout",
        type=float,
        default=3.0,
        help="Seconds to wait for an Eos response.",
    )

    arguments = parser.parse_args()

    if arguments.loopback:
        run_loopback_test()
        return

    if arguments.eos_ip:
        ping_eos(
            arguments.eos_ip,
            arguments.eos_rx_port,
            arguments.local_rx_port,
            arguments.timeout,
        )
        return

    parser.error("Use --loopback or provide --eos-ip.")


if __name__ == "__main__":
    main()