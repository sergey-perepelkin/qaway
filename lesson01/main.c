#include <stdint.h>

#define RCC_BASE       0x40023800
#define GPIOA_BASE     0x40020000
#define USART2_BASE    0x40004400

#define REG(addr) (*(volatile uint32_t *)(addr))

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

int main(void)
{
    uart_init();

    while (1) {
        uart_puts("Hello from STM32F4!\r\n");

        for (volatile uint32_t i = 0; i < 2000000; i++);
    }
}
