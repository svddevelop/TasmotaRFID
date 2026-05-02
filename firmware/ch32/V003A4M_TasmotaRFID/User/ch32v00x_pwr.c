#include "ch32v003.h"

#define SCB_SCR_SLEEPONEXIT_Msk   (1UL << 1)

// Sleep mode (самый простой вариант)
void Enter_Sleep(void) {
    SCB->SCR |= SCB_SCR_SLEEPONEXIT_Msk;           // опционально: sleep после прерывания
    __WFI();                                       // Wait For Interrupt → вход в Sleep
}

// Standby mode
void Enter_Standby(void) {
    // 1. Включить доступ к PWR регистру (если нужно)
    RCC->APB1PCENR |= RCC_PWREN;

    // 2. Очистить флаги пробуждения / сброса (важно!)
    PWR->CTLR |= PWR_CTLR_CWUF;                    // Clear Wakeup Flag

    // 3. Выбрать Standby (PDDS = 1)
    PWR->CTLR |= PWR_CTLR_PDDS;                    // Power Down Deep Sleep

    // 4. Включить deep sleep в Cortex
    SCB->SCR |= SCB_SCR_SLEEPDEEP_Msk;

    // 5. Вход
    __WFI();                                       // → Standby
}