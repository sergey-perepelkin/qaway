
#ifndef LWIPOPTS_H
#define LWIPOPTS_H

/* Bare-metal configuration */
#define NO_SYS                          1
#define SYS_LIGHTWEIGHT_PROT             0

/* Memory */
#define MEM_ALIGNMENT                   4
#define MEM_SIZE                        (16 * 1024)
#define MEMP_NUM_PBUF                   16
#define MEMP_NUM_UDP_PCB                4
#define MEMP_NUM_TCP_PCB                5
#define MEMP_NUM_TCP_PCB_LISTEN         2
#define MEMP_NUM_TCP_SEG                16

/* Packet buffers */
#define PBUF_POOL_SIZE                  16
#define PBUF_POOL_BUFSIZE               1600

/* Ethernet and IPv4 */
#define LWIP_NETIF                      1
#define LWIP_ETHERNET                   1
#define LWIP_ARP                        1
#define LWIP_IPV4                       1
#define LWIP_ICMP                       1

/* Transport protocols */
#define LWIP_UDP                        1
#define LWIP_TCP                        1

/* Disable unused protocols */
#define LWIP_IPV6                       0
#define LWIP_DHCP                       0
#define LWIP_AUTOIP                     0
#define LWIP_DNS                        0
#define LWIP_IGMP                       0

/* API */
#define LWIP_RAW                        1
#define LWIP_NETCONN                    0
#define LWIP_SOCKET                     0

/* Checksums */
#define CHECKSUM_GEN_IP                 1
#define CHECKSUM_GEN_UDP                1
#define CHECKSUM_GEN_TCP                1
#define CHECKSUM_CHECK_IP               1
#define CHECKSUM_CHECK_UDP              1
#define CHECKSUM_CHECK_TCP              1

/* Diagnostics */
#define LWIP_STATS                      0
#define LWIP_DEBUG                      0

/* No OS */
#define LWIP_TIMERS                     1

#endif
