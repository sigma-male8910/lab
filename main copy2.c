#define RCC_BASE 0x40021000
#define GPIOC_BASE 0x40011000

#define RCC_APB2ENR (RCC_BASE + 0x18)
#define GPIOC_CRH (GPIOC_BASE + 0x04)
#define GPIOC_ODR (GPIOC_BASE + 0x0C)

// Peripheral Bit-Banding
#define BITBAND(addr, bit) \
(*(volatile unsigned int *)(0x42000000 + \
(((addr) - 0x40000000) * 32) + ((bit) * 4)))

void delay(void)
{
for(volatile unsigned int i = 0; i < 100000; i++);
}

int main(void)
{
// Enable GPIOC Clock
BITBAND(RCC_APB2ENR, 4) = 1;

// Configure PC13 as Output Push-Pull, 2 MHz
BITBAND(GPIOC_CRH, 20) = 0;
BITBAND(GPIOC_CRH, 21) = 1;
BITBAND(GPIOC_CRH, 22) = 0;
BITBAND(GPIOC_CRH, 23) = 0;

while(1)
{
// LED ON
BITBAND(GPIOC_ODR, 13) = 0;
delay();

// LED OFF
BITBAND(GPIOC_ODR, 13) = 1;
delay();
}
}
