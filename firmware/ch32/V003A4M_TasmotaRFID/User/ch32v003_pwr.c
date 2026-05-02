#include "ch32v003.h"

//void SystemInit(void) {}  // §Ö§ã§Ý§Ú §Ú§ã§á§à§Ý§î§Ù§å§Ö§ä§Ö bare-metal §Ò§Ö§Ù startup
///////////////////////////////////////////////////////////////////////////////////

#define   RV_STATIC_INLINE  static  inline
#define EXTI_Line9     ((uint32_t)0x00200) /* External interrupt line 9 Connected to the PWR Auto Wake-up event*/

/* APB1_peripheral */
#define RCC_APB1Periph_TIM2              ((uint32_t)0x00000001)
#define RCC_APB1Periph_WWDG              ((uint32_t)0x00000800)
#define RCC_APB1Periph_I2C1              ((uint32_t)0x00200000)
#define RCC_APB1Periph_PWR               ((uint32_t)0x10000000)

/* PVD_detection_level  */
#define PWR_PVDLevel_MODE0          ((uint32_t)0x00000000)
#define PWR_PVDLevel_MODE1          ((uint32_t)0x00000020)
#define PWR_PVDLevel_MODE2          ((uint32_t)0x00000040)
#define PWR_PVDLevel_MODE3          ((uint32_t)0x00000060)
#define PWR_PVDLevel_MODE4          ((uint32_t)0x00000080)
#define PWR_PVDLevel_MODE5          ((uint32_t)0x000000A0)
#define PWR_PVDLevel_MODE6          ((uint32_t)0x000000C0)
#define PWR_PVDLevel_MODE7          ((uint32_t)0x000000E0)

#define PWR_PVDLevel_2V9            PWR_PVDLevel_MODE0
#define PWR_PVDLevel_3V1            PWR_PVDLevel_MODE1
#define PWR_PVDLevel_3V3            PWR_PVDLevel_MODE2
#define PWR_PVDLevel_3V5            PWR_PVDLevel_MODE3
#define PWR_PVDLevel_3V7            PWR_PVDLevel_MODE4
#define PWR_PVDLevel_3V9            PWR_PVDLevel_MODE5
#define PWR_PVDLevel_4V1            PWR_PVDLevel_MODE6
#define PWR_PVDLevel_4V4            PWR_PVDLevel_MODE7


/* STOP_mode_entry */
#define PWR_STANDBYEntry_WFI      ((uint8_t)0x01)
#define PWR_STANDBYEntry_WFE      ((uint8_t)0x02)

/* PWR_Flag */
#define PWR_FLAG_PVDO             ((uint32_t)0x00000004)

/*********************************************************************
 * @fn      __WFI
 *
 * @brief   Wait for Interrupt
 *
 * @return  none
 */
__attribute__( ( always_inline ) ) RV_STATIC_INLINE void __WFI(void)
{
  NVIC->SCTLR &= ~(1<<3);   // wfi
  asm volatile ("wfi");
}

/*********************************************************************
 * @fn      _SEV
 *
 * @brief   Set Event
 *
 * @return  none
 */
__attribute__( ( always_inline ) ) RV_STATIC_INLINE void _SEV(void)
{
  uint32_t t;

  t = NVIC->SCTLR;
  NVIC->SCTLR |= (1<<3)|(1<<5);
  NVIC->SCTLR = (NVIC->SCTLR & ~(1<<5)) | ( t & (1<<5));
}

/*********************************************************************
 * @fn      _WFE
 *
 * @brief   Wait for Events
 *
 * @return  none
 */
__attribute__( ( always_inline ) ) RV_STATIC_INLINE void _WFE(void)
{
  NVIC->SCTLR |= (1<<3);
  asm volatile ("wfi");
}

/*********************************************************************
 * @fn      __WFE
 *
 * @brief   Wait for Events
 *
 * @return  none
 */
__attribute__( ( always_inline ) ) RV_STATIC_INLINE void __WFE(void)
{
  _SEV();
  _WFE();
  _WFE();
}




//////////////////////////////////////////////////////////////////////////////////
// §£§Ü§Ý§ð§é§Ú§ä§î LSI §Ú §ß§Ñ§ã§ä§â§à§Ú§ä§î AWU §ß§Ñ ~5 §ã§Ö§Ü§å§ß§Õ
void AWU_Init_5sec(void)
{
    // 1. §£§Ü§Ý§ð§é§Ú§ä§î §ä§Ñ§Ü§ä§Ú§â§à§Ó§Ñ§ß§Ú§Ö PWR
    RCC->APB1PCENR |= RCC_PWREN;

    // 2. §£§Ü§Ý§ð§é§Ú§ä§î LSI (128 §Ü§¤§è)
    RCC->RSTSCKR |= RCC_LSION;
    while (!(RCC->RSTSCKR & RCC_LSIRDY));   // §Ø§Õ§×§Þ §Ô§à§ä§à§Ó§ß§à§ã§ä§Ú LSI

    // 3. §¯§Ñ§ã§ä§â§à§Ú§ä§î AWU
    PWR->AWUPSC = 6;                        // §á§â§Ö§Õ§Õ§Ö§Ý§Ú§ä§Ö§Ý§î 10240
    PWR->AWUWR  = 63;                       // §Þ§Ñ§Ü§ã§Ú§Þ§Ñ§Ý§î§ß§à§Ö §à§Ü§ß§à
    PWR->AWUCSR |= 1;                       // AWUEN = 1 ¡ú §Ó§Ü§Ý§ð§é§Ú§ä§î AWU
}

void AWU_Init_Xsec(uint32_t pwr_awu_prescaler){

	// enable power interface module clock
	RCC->APB1PCENR |= RCC_APB1Periph_PWR;

	// enable low speed oscillator (LSI)
	RCC->RSTSCKR |= RCC_LSION;
	while ((RCC->RSTSCKR & RCC_LSIRDY) == 0) {}

	// enable AutoWakeUp event
	EXTI->EVENR |= EXTI_Line9;
	EXTI->FTENR |= EXTI_Line9;

	// configure AWU prescaler
	// WATperiod [mS] = LSI ostilation (128KHz) / PWR_AWU_Prescaler
	//PWR->AWUPSC |= PWR_AWU_Prescaler_256; // 0,5Sek
	PWR->AWUPSC |= pwr_awu_prescaler; 

	// configure AWU window comparison value
	PWR->AWUWR &= ~0x3f;
	PWR->AWUWR |= 63;

	// enable AWU
	PWR->AWUCSR |= (1 << 1);

	// select standby on power-down
	PWR->CTLR |= PWR_CTLR_PDDS;

	// peripheral interrupt controller send to deep sleep
	PFIC->SCTLR |= (1 << 2);

}

/*
// §£§ç§à§Õ §Ó Standby (§ã§Ñ§Þ§í§Û §ß§Ú§Ù§Ü§Ú§Û §ä§à§Ü)
 void Enter_Standby(void)
{
    // §°§é§Ú§ã§ä§Ú§ä§î §æ§Ý§Ñ§Ô§Ú §á§â§à§Ò§å§Ø§Õ§Ö§ß§Ú§ñ
    PWR->CTLR |= PWR_CTLR_CWUF;

    // §£§Ü§Ý§ð§é§Ú§ä§î deep sleep + standby
    SCB->SCR |= SCB_SCR_SLEEPDEEP_Msk;
    PWR->CTLR |= PWR_CTLR_PDDS;             // PDDS = 1 ¡ú Standby

    __WFI();                                // §Ú§Ý§Ú __WFE() ¡ª §Ó§ç§à§Õ §Ó Standby
} 
*/

// §±§â§Ú§Þ§Ö§â §à§ã§ß§à§Ó§ß§à§Ô§à §è§Ú§Ü§Ý§Ñ
/* int main(void)
{
    // §¯§Ñ§ã§ä§â§à§Û§Ü§Ñ GPIO, UART §Ú §ä.§Õ. (§à§Õ§Ú§ß §â§Ñ§Ù §á§à§ã§Ý§Ö §ã§Ò§â§à§ã§Ñ)

    while(1)
    {
        // §©§Õ§Ö§ã§î §Ó§Ñ§ê §Ü§à§Õ, §Ü§à§ä§à§â§í§Û §ß§å§Ø§ß§à §Ó§í§á§à§Ý§ß§ñ§ä§î §Ü§Ñ§Ø§Õ§í§Ö ~5 §ã§Ö§Ü
        // §¯§Ñ§á§â§Ú§Þ§Ö§â: §Þ§Ú§Ô§ß§å§ä§î §ã§Ó§Ö§ä§à§Õ§Ú§à§Õ§à§Þ, §à§á§â§à§ã§Ú§ä§î §Õ§Ñ§ä§é§Ú§Ü §Ú §ä.§Õ.

        AWU_Init_5sec();                    // §ß§Ñ§ã§ä§â§à§Ú§ä§î AWU §á§Ö§â§Ö§Õ §ã§ß§à§Þ
        Enter_Standby();                    // §å§ç§à§Õ§Ú§Þ §Ó §ã§à§ß

        // §³§ð§Õ§Ñ §á§à§á§Ñ§Õ§Ñ§Ö§Þ §á§à§ã§Ý§Ö §á§â§à§Ò§å§Ø§Õ§Ö§ß§Ú§ñ §à§ä AWU
        // §¹§Ñ§ã§í §å§Ø§Ö §ß§Ñ HSI, LSI §Ó§ã§× §Ö§ë§× §â§Ñ§Ò§à§ä§Ñ§Ö§ä
    }
} */


/*

// based on https://paste.sr.ht/blob/b9b4fb45cbc70f2db7e31a77a6ef7dd2a7f220fb

#include "ch32fun.h"
#include <stdio.h>


int main()
{
	SystemInit();

	// This delay gives us some time to reprogram the device. 
	// Otherwise if the device enters standby mode we can't 
	// program it any more.
	Delay_Ms(5000);

	printf("\r\n\r\nlow power example\r\n\r\n");

	// Set all GPIOs to input pull up
	RCC->APB2PCENR |= RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOC | RCC_APB2Periph_GPIOD;
	// GPIOA: Set to output
	GPIOA->CFGLR = (GPIO_CNF_IN_PUPD<<(4*2)) |	
				   (GPIO_CNF_IN_PUPD<<(4*1));
	GPIOA->BSHR = GPIO_BSHR_BS2 | GPIO_BSHR_BR1;
	GPIOC->CFGLR = (GPIO_CNF_IN_PUPD<<(4*7)) |
				   (GPIO_CNF_IN_PUPD<<(4*6)) |
				   (GPIO_CNF_IN_PUPD<<(4*5)) |
				   (GPIO_CNF_IN_PUPD<<(4*4)) |
				   (GPIO_CNF_IN_PUPD<<(4*3)) |
				   (GPIO_CNF_IN_PUPD<<(4*2)) |
				   (GPIO_CNF_IN_PUPD<<(4*1)) |
				   (GPIO_CNF_IN_PUPD<<(4*0));
	GPIOC->BSHR = GPIO_BSHR_BS7 |
				  GPIO_BSHR_BS6 |
				  GPIO_BSHR_BS5 |
				  GPIO_BSHR_BS4 |
				  GPIO_BSHR_BS3 |
				  GPIO_BSHR_BS2 |
				  GPIO_BSHR_BS1 |
				  GPIO_BSHR_BS0;
	GPIOD->CFGLR = (GPIO_CNF_IN_PUPD<<(4*7)) |
				   (GPIO_CNF_IN_PUPD<<(4*6)) |
				   (GPIO_CNF_IN_PUPD<<(4*5)) |
				   (GPIO_CNF_IN_PUPD<<(4*4)) |
				   (GPIO_CNF_IN_PUPD<<(4*3)) |
				   (GPIO_CNF_IN_PUPD<<(4*2)) |
				   (GPIO_CNF_IN_PUPD<<(4*0));
	GPIOD->BSHR = GPIO_BSHR_BS7 |
				  GPIO_BSHR_BS6 |
				  GPIO_BSHR_BS5 |
				  GPIO_BSHR_BS4 |
				  GPIO_BSHR_BS3 |
				  GPIO_BSHR_BS2 |
				  GPIO_BSHR_BS0;
	

	// enable power interface module clock
	RCC->APB1PCENR |= RCC_APB1Periph_PWR;

	// enable low speed oscillator (LSI)
	RCC->RSTSCKR |= RCC_LSION;
	while ((RCC->RSTSCKR & RCC_LSIRDY) == 0) {}

	// enable AutoWakeUp event
	EXTI->EVENR |= EXTI_Line9;
	EXTI->FTENR |= EXTI_Line9;

	// configure AWU prescaler
	PWR->AWUPSC |= PWR_AWU_Prescaler_4096;

	// configure AWU window comparison value
	PWR->AWUWR &= ~0x3f;
	PWR->AWUWR |= 63;

	// enable AWU
	PWR->AWUCSR |= (1 << 1);

	// select standby on power-down
	PWR->CTLR |= PWR_CTLR_PDDS;

	// peripheral interrupt controller send to deep sleep
	PFIC->SCTLR |= (1 << 2);

	uint16_t counter = 0;
	printf("entering sleep loop\r\n");

	for (;;) {
		__WFE();
		// restore clock to full speed
		SystemInit();
		printf("\r\nawake, %u\r\n", counter++);
	}
}


*/