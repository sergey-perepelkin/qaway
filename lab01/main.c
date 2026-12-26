#include <stdint.h>

#include "lwip/init.h"
#include "lwip/netif.h"
#include "lwip/ip4_addr.h"
#include "lwip/timeouts.h"
#include "lwip/sys.h"

#include "network/lwip/netif_port.h"

#include "netif/ethernet.h"

#define REG(addr) (*(volatile uint32_t *)(addr))

static struct netif stm32_netif;
static void uart_puts(const char *s);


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


static void network_init(void)
{
    ip4_addr_t ipaddr;
    ip4_addr_t netmask;
    ip4_addr_t gw;

    IP4_ADDR(&ipaddr, 192, 168, 7, 10);
    IP4_ADDR(&netmask, 255, 255, 255, 0);
    IP4_ADDR(&gw, 192, 168, 7, 1);

    lwip_init();

    netif_add(&stm32_netif,
              &ipaddr,
              &netmask,
              &gw,
              NULL,
              ethernetif_init,
              netif_input);

    netif_set_default(&stm32_netif);
    netif_set_up(&stm32_netif);
}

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
void systick_init(void);


int main(void)
{
    uart_init();
    systick_init();

    ethernetif_hw_init();
    network_init();

    uart_puts("lwIP initialized\r\n");
    err_t tx_result = ethernetif_test_tx(&stm32_netif);

    if (tx_result == ERR_OK) {
        uart_puts("TX test frame submitted\r\n");
    } else {
        uart_puts("TX test frame failed\r\n");
    }

    uint32_t tx_start = sys_now();

    while ((uint32_t)(sys_now() - tx_start) < 100U) {
    }

    uart_puts("TX descriptor status: ");
    uart_puthex(ethernetif_tx_status());
    uart_puts("\r\n");

    uart_puts("RX descriptor status: ");
    uart_puthex(ethernetif_rx_status());
    uart_puts("\r\n");

   static uint32_t last_rx_count = 0;

    while (1) {
    sys_check_timeouts();
    ethernetif_input(&stm32_netif);

    uint32_t count = ethernetif_rx_count();

    if (count != last_rx_count) {
        last_rx_count = count;

        uart_puts("RX frame count: ");
        uart_puthex(count);

        uart_puts(" status: ");
        uart_puthex(ethernetif_rx_last_status());

        uart_puts("\r\n");
         uart_puts("\r\n");
    }
}
}
