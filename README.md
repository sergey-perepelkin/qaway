# QAWAY

**Systems Software & Virtualization Lab**

Hands-on projects exploring system emulation, networking, Linux, and embedded software using Renode and QEMU.

A separate train control and information system project will serve as a practical application scenario, bringing together selected technologies and experiments.

## Overview
QAWAY is a collection of practical engineering projects focused on the interaction between software, virtualized hardware, operating systems, and network infrastructure.

The lab explores how complex systems can be built, connected, tested, and analyzed using hardware emulators, Linux, embedded platforms, and networking tools.

## Roadmap

| # | Lesson | Status |
|---:|---|---|
| 01 | TCP Renode ↔ QEMU | In Progress |
| 02 | WebSocket + CLI | Planned |
| 03 | QEMU + Linux + Buildroot | Planned |
| 04 | I²C/SPI in Renode | Planned |
| 05 | TCP Stack Profiling | Planned |
| 06 | TLS / mbedTLS | Planned |
| 07 | HIL with I²C Sensor | Planned |
| 08 | Jenkins + CI/CD | Planned |
| 09 | Prometheus / Logging | Planned |
| 10 | MQTT + Cloud | Planned |
| 11 | FreeRTOS + Zephyr | Planned |
| 12 | TLM Models | Planned |
| 13 | Tracing / Visualization | Planned |
| 14 | TCP / LwIP Fuzzing | Planned |
| 15 | FPGA Co-simulation | Planned |
| 16 | XDP + eBPF | Planned |
| 17 | Custom QEMU Device Modeling | Planned |

## Tech Stack

C · C++ · Python · Linux · QEMU · Renode · Buildroot · TCP/IP · FreeRTOS · Zephyr

## Build & Run

**Requirements:** Renode, ARM GNU Toolchain (`arm-none-eabi-gcc`).

### Build

```bash
cd lesson01

arm-none-eabi-gcc \
  -mcpu=cortex-m4 -mthumb \
  -O0 -g -ffreestanding -fno-builtin \
  -nostdlib -nostartfiles \
  -T linker.ld \
  startup.c main.c \
  -Wl,-Map=firmware.map \
  -o firmware.elf
```

### Run

Start Renode:

```bash
renode
```

In the Renode monitor:

```text
include @/path/to/lesson01/lesson01.resc
sysbus LoadELF @/path/to/lesson01/firmware.elf
start
```

Replace `/path/to/lesson01/` with the actual absolute path to the lesson directory.

The platform configuration loads the STM32F4 Discovery model, creates a virtual Ethernet switch, attaches the Ethernet interface, and opens the UART analyzer.

**Firmware:** `firmware.elf`

**Build artifacts:** `firmware.map`

**Lesson documentation:** [Lesson 01](lessons/01-tcp-renode-qemu/README.md)

## Status

Work in Progress