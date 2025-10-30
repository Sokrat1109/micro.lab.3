#include <stdint.h>
#include "stm32f10x.h"

void delay(uint32_t ticks) {
    for (uint32_t i = 0; i < ticks; i++) {
        __NOP();
    }
}

int main(void) {
    // включаем тактирование портов C и A (светодиод и кнопка)
    RCC->APB2ENR |= RCC_APB2ENR_IOPCEN | RCC_APB2ENR_IOPAEN;

    // настраиваем PC13 как выход push-pull (LED)
    GPIOC->CRH &= ~GPIO_CRH_CNF13;
    GPIOC->CRH |= GPIO_CRH_MODE13_0; // скорость 10 МГц

    // настраиваем PA0 как вход с подтяжкой (кнопка)
    GPIOA->CRL &= ~GPIO_CRL_MODE0;
    GPIOA->CRL &= ~GPIO_CRL_CNF0;
    GPIOA->CRL |= GPIO_CRL_CNF0_1;  // вход с подтяжкой
    GPIOA->ODR |= GPIO_ODR_ODR0;    // включаем внутреннюю подтяжку к 1

    uint32_t delay_time = 1000000;

    while (1) {
        // проверяем кнопку (нажата — значит логический 0)
        if ((GPIOA->IDR & GPIO_IDR_IDR0) == 0) {
            // при каждом нажатии уменьшаем задержку, чтобы ускорить мигание
            delay_time /= 2;
            if (delay_time < 100000) {
                delay_time = 1000000; // сбрасываем обратно на медленное мигание
            }

            // ждём, пока кнопку отпустят (антидребезг)
            while ((GPIOA->IDR & GPIO_IDR_IDR0) == 0);
            delay(50000);
        }

        // мигание светодиода
        GPIOC->ODR ^= (1U << 13);
        delay(delay_time);
    }
}
