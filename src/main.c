// Минимальный main.c без системных вызовов
void delay(void) {
    for (volatile unsigned int i = 0; i < 100000; i++);
}

int main(void) {
    // Простые указатели на регистры
    volatile unsigned int *RCC_AHB1ENR   = (unsigned int*)0x40023830;
    volatile unsigned int *GPIOA_MODER   = (unsigned int*)0x40020000;
    volatile unsigned int *GPIOA_ODR     = (unsigned int*)0x40020014;
    
    // Enable GPIOA clock
    *RCC_AHB1ENR |= (1 << 0);
    
    // Configure PA5 as output
    *GPIOA_MODER |= (1 << 10);
   
    while (1) {
        // Toggle PA6
        *GPIOA_ODR ^= (1 << 5);
        delay();
    }
    
    return 0;
}