#include <stdint.h>

#include "netif_port.h"

#include "lwip/etharp.h"
#include "lwip/pbuf.h"
#include "netif/ethernet.h"

/* STM32F407 Ethernet registers */

#define ETH_BASE       0x40028000U
#define REG(addr)      (*(volatile uint32_t *)(addr))

#define ETH_MACCR      REG(ETH_BASE + 0x00)
#define ETH_MACA0HR    REG(ETH_BASE + 0x40)
#define ETH_MACA0LR    REG(ETH_BASE + 0x44)

#define ETH_DMABMR     REG(ETH_BASE + 0x1000)
#define ETH_DMATPDR    REG(ETH_BASE + 0x1004)
#define ETH_DMARPDR    REG(ETH_BASE + 0x1008)
#define ETH_DMARDLAR   REG(ETH_BASE + 0x100C)
#define ETH_DMATDLAR   REG(ETH_BASE + 0x1010)
#define ETH_DMAOMR     REG(ETH_BASE + 0x1018)

#define RCC_AHB1ENR    REG(0x40023830U)

#define ETH_DMABMR_SR  (1U << 0)

#define ETH_DMAOMR_SR  (1U << 1)
#define ETH_DMAOMR_ST  (1U << 13)

#define ETH_DESC_OWN   (1U << 31)

#define ETH_RDES1_RCH  (1U << 14)
#define ETH_RDES0_ES   (1U << 15)
#define ETH_RDES0_FS   (1U << 9)
#define ETH_RDES0_LS   (1U << 8)

#define ETH_RDES0_FL_MASK  0x3FFFU

#define ETH_TDES0_TCH  (1U << 20)

#define ETH_TDES0_FS   (1U << 28)
#define ETH_TDES0_LS   (1U << 29)

#define ETH_BUFFER_SIZE 1536U

#define ETH_DMA __attribute__((section(".eth_dma"), aligned(4)))

typedef struct {
    volatile uint32_t status;
    volatile uint32_t control;
    volatile uint32_t buffer;
    volatile uint32_t next;
} ETH_DMADesc;

static ETH_DMADesc rx_desc ETH_DMA;
static ETH_DMADesc tx_desc ETH_DMA;

static volatile uint32_t rx_frame_count = 0;
static volatile uint32_t rx_last_status = 0;

static uint8_t rx_buffer[ETH_BUFFER_SIZE] ETH_DMA;
static uint8_t tx_buffer[ETH_BUFFER_SIZE] ETH_DMA;

static const struct eth_addr mac_address = {
    .addr = { 0x02, 0x00, 0x00, 0x00, 0x00, 0x01 }
};

/* Hardware initialization */

void ethernetif_hw_init(void)
{
    /* Enable Ethernet clocks */
    RCC_AHB1ENR |= (7U << 25);

    /* Reset DMA */
    ETH_DMABMR |= ETH_DMABMR_SR;

    while (ETH_DMABMR & ETH_DMABMR_SR) {
    }

    /* Configure MAC address */
    ETH_MACA0HR = 0x80000001U;
    ETH_MACA0LR = 0x00000002U;

    /* Initialize RX descriptor */
    rx_desc.status  = ETH_DESC_OWN;
    rx_desc.control = ETH_RDES1_RCH | ETH_BUFFER_SIZE;
    rx_desc.buffer  = (uint32_t)rx_buffer;
    rx_desc.next    = (uint32_t)&rx_desc;

    /* Initialize TX descriptor */
    tx_desc.status  = ETH_TDES0_TCH;
    tx_desc.control = 0;
    tx_desc.buffer  = (uint32_t)tx_buffer;
    tx_desc.next    = (uint32_t)&tx_desc;

    /* Set descriptor list addresses */
    ETH_DMARDLAR = (uint32_t)&rx_desc;
    ETH_DMATDLAR = (uint32_t)&tx_desc;

    /* Enable MAC transmitter and receiver */
    ETH_MACCR = (1U << 2) | (1U << 3);

    /* Start DMA */
    ETH_DMAOMR |= ETH_DMAOMR_SR | ETH_DMAOMR_ST;
}

uint32_t ethernetif_tx_status(void)
{
    return tx_desc.status;
}

static err_t ethernetif_linkoutput(struct netif *netif,
                                   struct pbuf *p)
{
    (void)netif;

    if (p == NULL || p->tot_len == 0 ||
        p->tot_len > ETH_BUFFER_SIZE) {
        return ERR_IF;
    }

    /* Check whether DMA still owns the TX descriptor */
    if (tx_desc.status & ETH_DESC_OWN) {
        return ERR_MEM;
    }

    /* Copy the complete pbuf chain into the DMA buffer */
    if (pbuf_copy_partial(p,
                          tx_buffer,
                          p->tot_len,
                          0) != p->tot_len) {
        return ERR_IF;
    }

    /* Set buffer address and frame length */
    tx_desc.buffer  = (uint32_t)tx_buffer;
    tx_desc.control = p->tot_len;

    /* Ensure buffer and descriptor writes complete before DMA ownership */
    __asm volatile ("dmb" ::: "memory");

    /* First and last segment, chained descriptor, DMA ownership */
    tx_desc.status = ETH_TDES0_TCH |
                     ETH_TDES0_FS  |
                     ETH_TDES0_LS  |
                     ETH_DESC_OWN;

    /* Start DMA transmission */
    ETH_DMATPDR = 0;

    return ERR_OK;
}

err_t ethernetif_test_tx(struct netif *netif)
{
    static uint8_t frame[60] = {
        /* Destination MAC: broadcast */
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,

        /* Source MAC */
        0x02, 0x00, 0x00, 0x00, 0x00, 0x01,

        /* EtherType: experimental */
        0x88, 0xB5,

        /* Payload */
        'R', 'E', 'N', 'O', 'D', 'E'
    };

    struct pbuf *p = pbuf_alloc(PBUF_RAW,
                                sizeof(frame),
                                PBUF_RAM);

    if (p == NULL) {
        return ERR_MEM;
    }

    pbuf_take(p, frame, sizeof(frame));

    err_t result = ethernetif_linkoutput(netif, p);

    pbuf_free(p);

    return result;
}

void ethernetif_input(struct netif *netif)
{
    uint32_t status = rx_desc.status;

    /* DMA still owns the descriptor: no packet available */
    if (!(status & ETH_DESC_OWN)) {
        rx_last_status = status;
        rx_frame_count++;
}

    struct pbuf *p = NULL;

    /* Accept only complete frames without DMA errors */
    if ((status & (ETH_RDES0_FS | ETH_RDES0_LS)) ==
                 (ETH_RDES0_FS | ETH_RDES0_LS) &&
        !(status & ETH_RDES0_ES)) {

        uint32_t frame_len = status & ETH_RDES0_FL_MASK;

        /*
         * STM32 Ethernet DMA frame length includes
         * the 4-byte Ethernet CRC.
         */
        if (frame_len >= 4U && frame_len <= ETH_BUFFER_SIZE) {
            frame_len -= 4U;

            p = pbuf_alloc(PBUF_RAW, frame_len, PBUF_POOL);

            if (p != NULL) {
                if (pbuf_take(p, rx_buffer, frame_len) != ERR_OK) {
                    pbuf_free(p);
                    p = NULL;
                }
            }
        }
    }

    /* Return RX descriptor to DMA */
    __asm volatile ("dmb" ::: "memory");
    rx_desc.status = ETH_DESC_OWN;

    /* Resume RX DMA polling */
    ETH_DMARPDR = 0;

    /* Pass received Ethernet frame to lwIP */
    if (p != NULL) {
        if (netif->input(p, netif) != ERR_OK) {
            pbuf_free(p);
        }
    }
}

err_t ethernetif_init(struct netif *netif)
{
    netif->name[0] = 'e';
    netif->name[1] = 'n';

    netif->hwaddr_len = ETH_HWADDR_LEN;

    for (unsigned int i = 0; i < ETH_HWADDR_LEN; i++) {
        netif->hwaddr[i] = mac_address.addr[i];
    }

    netif->mtu = 1500;

    netif->flags = NETIF_FLAG_BROADCAST |
                   NETIF_FLAG_ETHARP |
                   NETIF_FLAG_LINK_UP;

    netif->output = etharp_output;
    netif->linkoutput = ethernetif_linkoutput;

    return ERR_OK;
}

uint32_t ethernetif_rx_status(void)
{
    return rx_desc.status;
}

uint32_t ethernetif_rx_count(void)
{
    return rx_frame_count;
}

uint32_t ethernetif_rx_last_status(void)
{
    return rx_last_status;
}
