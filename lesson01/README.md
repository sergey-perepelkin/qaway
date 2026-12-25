# Lesson 01 — STM32F4 Discovery on Renode

**Status:** In Progress  
**Platform:** STM32F4 Discovery  
**Architecture:** ARM Cortex-M4  
**Emulator:** Renode 1.17.1  
**Toolchain:** ARM GNU Toolchain (`arm-none-eabi-gcc`)

## Overview

This lesson introduces the STM32F4 Discovery platform in the Renode simulation environment.

The goal is to build a foundation for a larger embedded systems project: a simulated metro information and control system with real-time tasks, peripheral interaction, and network communication.

The lesson starts with platform initialization and low-level peripheral configuration, then moves towards Ethernet communication using FreeRTOS and LwIP.

## Objectives

- Set up and run an STM32F4 Discovery platform in Renode.
- Build and execute firmware for ARM Cortex-M4.
- Explore the STM32 memory map and peripheral registers.
- Investigate Ethernet MAC and DMA initialization.
- Configure RX and TX descriptor lists.
- Establish Ethernet communication between the emulated STM32 and a Linux host.
- Integrate FreeRTOS and LwIP.
- Implement TCP communication between the emulated STM32 and a Linux host.

## Current Progress

### 1. Platform Setup

- Renode environment installed and configured.
- STM32F4 Discovery platform loaded.
- ARM Cortex-M4 firmware successfully built and executed.
- Basic platform and peripheral register inspection performed.
- UART analyzer configured for firmware debugging.

### 2. Ethernet MAC and DMA Investigation

The implementation explores the Synopsys Ethernet MAC model available in Renode.

The firmware contains:

- Ethernet MAC register definitions.
- Ethernet peripheral clock initialization.
- DMA software reset initialization.
- MAC address configuration.
- RX and TX descriptor structures.
- DMA descriptor list address configuration.
- DMA transmit and receive start configuration.
- Test Ethernet frame generation and transmission.

Current descriptor layout:

| Descriptor | Address |
|---|---:|
| RX descriptor | `0x20000000` |
| TX descriptor | `0x20000010` |
| RX buffer | `0x20000020` |
| TX buffer | `0x20000620` |

### 3. TX Descriptor Processing

A TX descriptor was submitted to the emulated Ethernet MAC.

The descriptor status changed from:

```text
0xB0100000
```

to:

```text
0x30100000
```

The OWN bit was cleared by the emulated device, indicating that the TX descriptor was processed and ownership was returned to the CPU.

### 4. Ethernet Frame Transmission — Verified

The STM32 successfully transmitted a test Ethernet frame through the emulated MAC and DMA to the Linux host.

| Field | Value |
|---|---|
| Destination MAC | `FF:FF:FF:FF:FF:FF` |
| Source MAC | `02:00:00:00:00:01` |
| EtherType | `0x88B5` |
| Payload | `RENODE-DMA-TEST` |

Successful delivery was verified using `tcpdump` on Linux:

```text
02:00:00:00:00:01 > ff:ff:ff:ff:ff:ff,
ethertype Unknown (0x88b5), length 68:
```

This confirms the complete transmission path from STM32 firmware through Ethernet DMA, Renode MAC and virtual switch to the Linux TAP interface.

5. Ethernet Frame Reception — Verified

A test Ethernet frame was sent from Linux to STM32 through the Renode virtual Ethernet network.

The RX DMA descriptor was updated:

0x00400300

The received frame was verified directly in the RX buffer at 0x20000020.

Field

Value

Destination MAC

FF:FF:FF:FF:FF:FF

Source MAC

3E:38:FD:69:3A:2A

EtherType

0x88B5

Payload

0xDEADCE11CAFEBEEF

The payload was successfully read from the buffer, confirming that the Ethernet MAC and RX DMA delivered the received data to STM32 memory.

### 6. Linux TAP Integration

The Linux host is connected to the Renode Ethernet switch through the existing `tap0` interface, represented inside Renode as `host.tap`.

Renode configuration (`lesson01.resc`):

```text
mach create

machine LoadPlatformDescription @/opt/renode/platforms/boards/stm32f4_discovery-kit.repl

emulation CreateSwitch "lan"
lan AttachTo ethernet

emulation CreateTap "tap0" "tap"
connector Connect host.tap lan

showAnalyzer sysbus.usart2
```

Verify the interface:

```bash
ip -br link show tap0
```

Expected state: `UP ... LOWER_UP`.

### 7. Ethernet Traffic Inspection

The Linux-to-STM32 RX test is performed using a Python raw socket script.

Run the script while Renode is active:

sudo ./send_rx_test.py

The script sends an Ethernet frame with EtherType 0x88B5 and payload 0xDEADCE11CAFEBEEF through the Linux TAP interface.

Capture Ethernet traffic directly from Linux:

```bash
tcpdump -i tap0 -nn -e -XX
```

This provides visibility into Ethernet headers, MAC addresses, EtherType values and packet payloads.

## Current Limitations

The following functionality has not yet been verified:

- Ethernet frame reception by STM32 through RX DMA.
- Bidirectional Ethernet communication.
- ARP resolution.
- ICMP communication (ping).
- Ethernet interrupt handling in a complete networking scenario.
- TCP/IP communication with the Linux host.
- FreeRTOS and LwIP integration.

The current milestone verifies Ethernet transmission from STM32 to Linux. It does not yet demonstrate a complete networking stack.

## Planned Work

| Task | Status |
|---|---|
| STM32F4 platform setup | Done |
| Firmware build and execution | Done |
| Peripheral register investigation | Done |
| Ethernet MAC initialization | Done |
| TX DMA descriptor processing | Done |
| Ethernet TX: STM32 → Linux | Done |
| Linux TAP integration | Done |
| Ethernet RX: Linux → STM32 | Next |
| Bidirectional Ethernet communication | Planned |
| ARP implementation / LwIP integration | Planned |
| ICMP communication | Planned |
| FreeRTOS integration | Planned |
| TCP client/server communication | Planned |
| Final documentation and test results | Planned |

## Expected Final Result

The target is a working TCP communication path between the emulated STM32F4 Discovery board and a Linux host.

The STM32 firmware will use FreeRTOS for task management and LwIP for TCP/IP networking.

The target application-level protocol will exchange status information for the simulated metro information system.

Example request:

```text
GET_STATUS
```

Example response:

```text
SPEED=65
DOORS=CLOSED
TEMP=24
```

This will serve as the foundation for the larger metro information system simulation.

## Repository Structure

```text
lesson01/
├── README.md
├── lesson01.resc
├── startup.c
├── main.c
├── linker.ld
└── ...
```

*The directory structure will evolve as the lesson progresses.*

## Notes

This lesson is an ongoing engineering exercise, not a finished tutorial.

The implementation and documentation will be updated as new functionality is verified.

Emulator-specific limitations and differences from physical STM32 hardware will be documented separately.

Verified milestones will be preserved in Git to maintain reproducible working states throughout the project.