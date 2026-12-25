#!/usr/bin/env python3

import socket
from pathlib import Path

IFACE = "tap0"
ETHERTYPE = 0x88B5
PAYLOAD = 0xDEADCE11CAFEBEEF

# Read the MAC address assigned to the Linux TAP interface.
src_mac = bytes.fromhex(
    Path(f"/sys/class/net/{IFACE}/address").read_text().strip().replace(":", "")
)

# Broadcast destination.
dst_mac = bytes.fromhex("ff ff ff ff ff ff")

# Build Ethernet frame.
frame = dst_mac + src_mac + ETHERTYPE.to_bytes(2, "big") + PAYLOAD.to_bytes(8, "big")

# Ethernet minimum frame size without FCS: 60 bytes.
frame += bytes(max(0, 60 - len(frame)))

# Send through the Linux TAP interface.
sock = socket.socket(
    socket.AF_PACKET,
    socket.SOCK_RAW,
    socket.htons(0x0003)
)

try:
    sock.bind((IFACE, 0))
    sent = sock.send(frame)

    print(f"Interface: {IFACE}")
    print(f"Source MAC: {src_mac.hex(':')}")
    print(f"Destination MAC: {dst_mac.hex(':')}")
    print(f"EtherType: 0x{ETHERTYPE:04X}")
    print(f"Payload:  0x{PAYLOAD:04X}")
    print(f"Frame size: {sent} bytes")
finally:
    sock.close()