CC = arm-none-eabi-gcc

CPU = -mcpu=cortex-m4 -mthumb

CFLAGS = $(CPU) \
         -O0 -g \
         -ffreestanding -fno-builtin \
         -nostdlib -nostartfiles \
         -Wall -Wextra \
         -I. \
         -Inetwork/lwip \
         -I../third_party/lwip/src/include \
         -I../third_party/cmsis-device-f4/Include \
         -I../third_party/cmsis-core/CMSIS/Core/Include/

CFLAGS += -DSTM32F407xx

LDFLAGS = $(CPU) \
          -T linker.ld \
          -Wl,-Map=firmware.map \
          -Wl,--gc-sections

LWIP_DIR = ../third_party/lwip/src

LWIP_CORE = \
    $(LWIP_DIR)/core/init.c \
    $(LWIP_DIR)/core/def.c \
    $(LWIP_DIR)/core/inet_chksum.c \
    $(LWIP_DIR)/core/ip.c \
    $(LWIP_DIR)/core/mem.c \
    $(LWIP_DIR)/core/memp.c \
    $(LWIP_DIR)/core/netif.c \
    $(LWIP_DIR)/core/pbuf.c \
    $(LWIP_DIR)/core/raw.c \
    $(LWIP_DIR)/core/stats.c \
    $(LWIP_DIR)/core/sys.c \
    $(LWIP_DIR)/core/tcp.c \
    $(LWIP_DIR)/core/tcp_in.c \
    $(LWIP_DIR)/core/tcp_out.c \
    $(LWIP_DIR)/core/timeouts.c \
    $(LWIP_DIR)/core/udp.c

LWIP_IPV4 = \
    $(LWIP_DIR)/core/ipv4/etharp.c \
    $(LWIP_DIR)/core/ipv4/ip4.c \
    $(LWIP_DIR)/core/ipv4/ip4_addr.c \
    $(LWIP_DIR)/core/ipv4/ip4_frag.c \
    $(LWIP_DIR)/core/ipv4/icmp.c

LWIP_NETIF = \
    $(LWIP_DIR)/netif/ethernet.c


SOURCES = \
    startup.c \
    main.c \
    timebase.c \
    network/lwip/netif_port.c \
    $(LWIP_CORE) \
    $(LWIP_IPV4) \
    $(LWIP_NETIF)

OBJECTS = $(SOURCES:.c=.o)

TARGET = firmware.elf

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) $(LDFLAGS) -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET) firmware.map

.PHONY: all clean
