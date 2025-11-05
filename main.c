// main.c
#include <stdint.h>

// Простая задержка
void delay(void) {
    for (volatile uint32_t i = 0; i < 500000; i++);
}

int main(void) {
    // Включение тактирования GPIOA
    volatile uint32_t *RCC_AHB1ENR = (uint32_t*)0x40023830;
    *RCC_AHB1ENR |= (1 << 0);
    
    // Настройка PA5 как выхода
    volatile uint32_t *GPIOA_MODER = (uint32_t*)0x40020000;
    *GPIOA_MODER &= ~(3U << 10);   // Clear bits
    *GPIOA_MODER |= (1U << 10);    // Output mode
    
    volatile uint32_t *GPIOA_ODR = (uint32_t*)0x40020014;
    
    // Бесконечный цикл
    while(1) {
        *GPIOA_ODR ^= (1 << 5);  // Toggle LED
        delay();
    }
    
    return 0;
}