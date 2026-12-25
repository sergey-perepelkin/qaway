#include <stdint.h>

#define ETH_DMA __attribute__((section(".eth_dma"), aligned(4)))

typedef struct {
    volatile uint32_t status;
    volatile uint32_t control;
    volatile uint32_t buffer;
    volatile uint32_t next;
} ETH_DMADesc;

#define ETH_BUFFER_SIZE  1536

#define ETH_BASE       0x40028000U

#define REG(addr) (*(volatile uint32_t *)(addr))

#define ETH_MACCR      REG(ETH_BASE + 0x00)
#define ETH_MACFFR     REG(ETH_BASE + 0x04)
#define ETH_MACMIIAR   REG(ETH_BASE + 0x10)
#define ETH_MACMIIDR   REG(ETH_BASE + 0x14)
#define ETH_MACA0HR    REG(ETH_BASE + 0x40)
#define ETH_MACA0LR    REG(ETH_BASE + 0x44)

#define ETH_DMABMR     REG(ETH_BASE + 0x1000)
#define ETH_DMATPDR    REG(ETH_BASE + 0x1004)
#define ETH_DMARPDR    REG(ETH_BASE + 0x1008)
#define ETH_DMARDLAR   REG(ETH_BASE + 0x100C)
#define ETH_DMATDLAR   REG(ETH_BASE + 0x1010)
#define ETH_DMASR      REG(ETH_BASE + 0x1014)
#define ETH_DMAOMR     REG(ETH_BASE + 0x1018)
#define ETH_DMAIER     REG(ETH_BASE + 0x101C)

#define RCC_AHB1ENR_REG REG(0x40023830)

#define ETH_MACCR_REG   REG(0x40028000)
#define ETH_MACA0HR_REG REG(0x40028040)
#define ETH_MACA0LR_REG REG(0x40028044)

#define ETH_MACCR_DM    (1U << 11)

#define ETH_DMABMR_REG REG(0x40029000U)
#define ETH_DMABMR_SR  (1U << 0)

static ETH_DMADesc rx_desc ETH_DMA;
static ETH_DMADesc tx_desc ETH_DMA;

static uint8_t rx_buffer[ETH_BUFFER_SIZE] ETH_DMA;
static uint8_t tx_buffer[ETH_BUFFER_SIZE] ETH_DMA;

#define ETH_TDES0_FS  (1U << 28)
#define ETH_TDES0_LS  (1U << 29)

#define ETH_DESC_OWN  (1U << 31)
#define ETH_RDES1_RCH (1U << 14)
#define ETH_TDES0_TCH (1U << 20)

#define ETH_DMARDLAR_REG REG(0x4002900CU)
#define ETH_DMATDLAR_REG REG(0x40029010U)

#define ETH_DMAOMR_REG REG(0x40029018U)

#define ETH_DMAOMR_SR  (1U << 1)
#define ETH_DMAOMR_ST  (1U << 13)
#define ETH_DMAOMR_FTF (1U << 20)

#define ETH_DMATPDR_REG REG(0x40029004U)

#define ETH_TDES0_FS (1U << 28)
#define ETH_TDES0_LS (1U << 29)


static void eth_dma_init(void)
{
    ETH_DMARDLAR_REG = (uint32_t)&rx_desc;
    ETH_DMATDLAR_REG = (uint32_t)&tx_desc;
}

static void eth_dma_start(void)
{
    ETH_DMAOMR_REG |= ETH_DMAOMR_SR;
    ETH_DMAOMR_REG |= ETH_DMAOMR_ST;
}

static void eth_clock_init(void)
{
    /* ETHMACEN, ETHMACTXEN, ETHMACRXEN */
    RCC_AHB1ENR_REG |= (7U << 25);

    /* Проверка включения тактирования */
    volatile uint32_t clock_status = RCC_AHB1ENR_REG;
    (void)clock_status;
}

static void eth_dma_reset(void)
{
    ETH_DMABMR_REG |= (1U << 0);

    while (ETH_DMABMR_REG & (1U << 0)) {
    }
}

static void eth_mac_init(void)
{
    /* MAC address: 02:00:00:00:00:01 */
    ETH_MACA0HR_REG = 0x80000000 | 0x0001;
    ETH_MACA0LR_REG = 0x00000002;

    /* Enable MAC receiver and transmitter */
    ETH_MACCR_REG = (1U << 2) | (1U << 3);
}

static void eth_desc_init(void)
{
    /* RX descriptor */
    rx_desc.status  = ETH_DESC_OWN;
    rx_desc.control = ETH_RDES1_RCH | ETH_BUFFER_SIZE;
    rx_desc.buffer  = (uint32_t)rx_buffer;
    rx_desc.next    = (uint32_t)&rx_desc;

    /* TX descriptor */
    tx_desc.status  = ETH_TDES0_TCH;
    tx_desc.control = 0;
    tx_desc.buffer  = (uint32_t)tx_buffer;
    tx_desc.next    = (uint32_t)&tx_desc;
}

static void eth_send_test_frame(void)
{
    /* Clear buffer */
    for (uint32_t i = 0; i < 60; i++) {
        tx_buffer[i] = 0;
    }

    /* Destination MAC: broadcast */
    for (uint32_t i = 0; i < 6; i++) {
        tx_buffer[i] = 0xFF;
    }

    /* Source MAC: 02:00:00:00:00:01 */
    tx_buffer[6]  = 0x02;
    tx_buffer[7]  = 0x00;
    tx_buffer[8]  = 0x00;
    tx_buffer[9]  = 0x00;
    tx_buffer[10] = 0x00;
    tx_buffer[11] = 0x01;

    /* EtherType: experimental */
    tx_buffer[12] = 0x88;
    tx_buffer[13] = 0xB5;

    /* Payload */
    const char message[] = "RENODE-DMA-TEST";

    for (uint32_t i = 0; i < sizeof(message) - 1; i++) {
        tx_buffer[14 + i] = message[i];
    }

    /* Frame length: 60 bytes */
    tx_desc.control = 60;

    /* Give descriptor to DMA */
    tx_desc.status =
        ETH_DESC_OWN |
        ETH_TDES0_FS |
        ETH_TDES0_LS |
        ETH_TDES0_TCH;

    /* Notify DMA */
    ETH_DMATPDR_REG = 0;
}

#define RCC_BASE       0x40023800
#define GPIOA_BASE     0x40020000
#define USART2_BASE    0x40004400

#define RCC_AHB1ENR    REG(RCC_BASE + 0x30)
#define RCC_APB1ENR    REG(RCC_BASE + 0x40)

#define GPIOA_MODER    REG(GPIOA_BASE + 0x00)
#define GPIOA_AFRL     REG(GPIOA_BASE + 0x20)

#define USART2_SR      REG(USART2_BASE + 0x00)
#define USART2_DR      REG(USART2_BASE + 0x04)
#define USART2_BRR     REG(USART2_BASE + 0x08)
#define USART2_CR1     REG(USART2_BASE + 0x0C)



static void uart_init(void)
{
    RCC_AHB1ENR |= (1U << 0);   // GPIOA clock
    RCC_APB1ENR |= (1U << 17);  // USART2 clock

    // PA2, PA3 -> Alternate Function
    GPIOA_MODER &= ~((3U << 4) | (3U << 6));
    GPIOA_MODER |=  ((2U << 4) | (2U << 6));

    // AF7 = USART2
    GPIOA_AFRL &= ~((15U << 8) | (15U << 12));
    GPIOA_AFRL |=  ((7U << 8) | (7U << 12));

    // 115200 baud at 16 MHz
    USART2_BRR = 139;

    // USART enable, transmitter enable, receiver enable
    USART2_CR1 = (1U << 13) | (1U << 3) | (1U << 2);
}

static void uart_putc(char c)
{
    while (!(USART2_SR & (1U << 7)));
    USART2_DR = c;
}

static void uart_puts(const char *s)
{
    while (*s)
        uart_putc(*s++);
}

static void uart_puthex(uint32_t value)
{
    const char hex[] = "0123456789ABCDEF";
    uart_puts("0x");

    for (int i = 7; i >= 0; i--) {
        uart_putc(hex[(value >> (i * 4)) & 0xF]);
    }
}

int main(void)
{
    uart_init();

    eth_clock_init();
    eth_dma_reset();
    eth_desc_init();
    eth_dma_init();
    eth_mac_init();
    eth_dma_start();

    eth_send_test_frame();

    uart_puts("Ethernet test frame submitted\r\n");

    while (1) {
        for (volatile uint32_t i = 0; i < 2000000; i++);
    }
}
