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
- Integrate FreeRTOS and LwIP.
- Establish TCP communication between the emulated STM32 and a Linux host.

## Current Progress

### 1. Platform Setup

- Renode environment installed and configured.
- STM32F4 Discovery platform loaded.
- ARM Cortex-M4 firmware successfully built and executed.
- Basic platform and peripheral register inspection performed.

### 2. Ethernet MAC and DMA Investigation

The current implementation explores the Synopsys Ethernet MAC model available in Renode.

The firmware contains:
- Ethernet MAC register definitions.
- DMA software reset initialization.
- MAC address configuration.
- RX and TX descriptor structures.
- DMA descriptor list address configuration.
- DMA transmit and receive start configuration.

Current descriptor layout:

| Descriptor | Address |
|---|---:|
| RX descriptor | `0x20000000` |
| TX descriptor | `0x20000010` |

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

**Important:** This confirms descriptor processing, but does not yet prove that an Ethernet frame was successfully delivered through the virtual network.

## Current Limitations

The following functionality has not yet been verified:

- Successful Ethernet frame transmission.
- Ethernet frame reception.
- Bidirectional communication through the Renode virtual network.
- Ethernet interrupt handling in a complete networking scenario.
- TCP/IP communication with the Linux host.

FreeRTOS and LwIP integration is also pending.

## Planned Work

| Task | Status |
|---|---|
| STM32F4 platform setup | Done |
| Firmware build and execution | Done |
| Peripheral register investigation | In progress |
| Ethernet MAC initialization | In progress |
| DMA descriptor processing | Partially verified |
| Ethernet TX/RX communication | Planned |
| FreeRTOS integration | Planned |
| LwIP integration | Planned |
| TCP client/server communication | Planned |
| Final documentation and test results | Planned |

## Expected Final Result

The target is a working TCP communication path between the emulated STM32F4 Discovery board and a Linux host.

The STM32 firmware will use FreeRTOS for task management and LwIP for TCP/IP networking.

An example application-level message:

```text
speed=65
door=closed
alarm=0
```

This will serve as the foundation for the larger metro information system simulation.

## Repository Structure

```text
lesson01/
├── README.md
├── src/
├── platform/
└── ...
```

*The directory structure will evolve as the lesson progresses.*

## Notes

This lesson is an ongoing engineering exercise, not a finished tutorial.

The implementation and documentation will be updated as new functionality is verified. Emulator-specific limitations and differences from physical STM32 hardware will be documented separately.