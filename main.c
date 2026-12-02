#define RCC_BASE        0x40021000
#define GPIOC_BASE      0x40011000

#define RCC_APB2ENR     (*(volatile unsigned int *)(RCC_BASE + 0x18))
#define GPIOC_CRH       (*(volatile unsigned int *)(GPIOC_BASE + 0x04))
#define GPIOC_ODR       (*(volatile unsigned int *)(GPIOC_BASE + 0x0C))

void delay(void)
{
    for(volatile unsigned int i = 0; i < 500000; i++);
}

int main(void)
{
    // Enable GPIOC clock
    RCC_APB2ENR |= (1 << 4);

    // Set PC13 as output
    GPIOC_CRH &= ~(0xF << 20);
    GPIOC_CRH |= (0x2 << 20);

    while(1)
    {
        GPIOC_ODR &= ~(1 << 13);   // LED ON
        delay();

        GPIOC_ODR |= (1 << 13);    // LED OFF
        delay();
    }
}
