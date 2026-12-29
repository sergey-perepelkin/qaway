#include "stm32f4xx.h"

#include <stdint.h>

#include "lwip/init.h"
#include "lwip/netif.h"
#include "lwip/ip4_addr.h"
#include "lwip/timeouts.h"
#include "lwip/sys.h"

#include "network/lwip/netif_port.h"

#include "netif/ethernet.h"

static struct netif stm32_netif;
static void uart_puts(const char *s);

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
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN_Msk;   // GPIOA clock
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN_Msk;  // USART2 clock

    // PA2, PA3 -> Alternate Function
    GPIOA->MODER &= ~((GPIO_MODER_MODE2_Msk) | (GPIO_MODER_MODE3_Msk));
    GPIOA->MODER |= (2U << GPIO_MODER_MODE2_Pos) | (2U << GPIO_MODER_MODE3_Pos);

    // AF7 = USART2
    GPIOA->AFR[0] &= ~(GPIO_AFRL_AFSEL2_Msk | GPIO_AFRL_AFSEL3_Msk);
    GPIOA->AFR[0] |= (7U << GPIO_AFRL_AFSEL2_Pos) | (7U << GPIO_AFRL_AFSEL3_Pos);

    // 115200 baud at 16 MHz
    USART2->BRR = 139;

    // USART enable, transmitter enable, receiver enable
    USART2->CR1 = USART_CR1_UE | USART_CR1_TE |  USART_CR1_RE;
}

static void uart_putc(char c)
{
    while (!(USART2->SR & USART_SR_TXE_Msk));
    USART2->DR = c;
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
