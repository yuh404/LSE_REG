#include "stm32f10x.h"                  // Device header
#include "GPIO_STM32F10x.h"             // Device:GPIO
#include "LSE.h"

void RTC_IRQHandler(void){
    if (RTC_CRL & RTC_CRL_SECF1) {
        RTC_CRL &= ~(RTC_CRL_SECF1);   // clear SECF 
        
        
        GPIOC->ODR ^= (1 << 13);
    }
}

int main(void){
	SYSCLK();
	RCC_APB2ENR |= 0x10;
	GPIOC_CRH &= 0xFF0FFFFF;
	GPIOC_CRH |=  0x00300000;
	GPIOC_ODR |= 0x2000;
	volatile uint32_t check = RCC_BDCR;
	volatile uint32_t freg =  RTC_PRLL;
	while(1){
		__WFI();
	
	}
}