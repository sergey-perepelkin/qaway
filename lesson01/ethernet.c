#include <stdint.h>

#define ETH_BASE       0x40028000UL
#define ETH_MACCR      (*(volatile uint32_t *)(ETH_BASE + 0x0000))
#define ETH_MACFFR     (*(volatile uint32_t *)(ETH_BASE + 0x0004))
#define ETH_DMAOMR     (*(volatile uint32_t *)(ETH_BASE + 0x1018))
#define RCC_AHB1ENR    (*(volatile uint32_t *)0x40023830)

void ethernet_init(void)
{
    /* Enable Ethernet clocks */
    RCC_AHB1ENR |= (1U << 25) | (1U << 26) | (1U << 27);

    /* Configure MAC */
    ETH_MACCR = (1U << 11); /* Full duplex */

    /* Accept all frames */
    ETH_MACFFR = (1U << 31);

    /* Enable receiver and transmitter */
    ETH_MACCR |= (1U << 2) | (1U << 3);
}

void main(void)
{
    ethernet_init();

    while (1) {
        __asm volatile ("nop");
    }
}
