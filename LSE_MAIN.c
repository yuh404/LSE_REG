#include "LSE.h"

void SYSCLK(void){
	RCC_APB1ENR |= RCC_APB1ENR_PWREN1; // SET THANH GHI PWR
	PWR_CR |= DBP; // SET Disable Backup Domain Write Protection
	RCC_BDCR |= LSE_ON;
	uint32_t time_out = LSE_STARTUP_TIME;
	while ((READ_BIT1(RCC_BDCR, LSE_RDY) != LSE_RDY) && (--time_out));
	if(time_out == 0){
        // Handle error: LSE failed to start
        return;
    }

	
	RCC_BDCR &= ~(0x3 << 8); //clear 
	RCC_BDCR |= RTC_SRC;// set LSE as source
	RCC_BDCR |= RCC_BDCR_RTCEN1 ;// TURN ON RTC
		
	time_out = RTCOFF_STARTUP_TIME;
	while ((READ_BIT1(RTC_CRL,RTC_CRL_RTCOFF)!= RTC_CRL_RTCOFF) && (--time_out)); // WAIT FOR RTCOFF
	
	RTC_CRL |= RTC_CRL_CNF1;// ENTER CONFIG MODE
		
	RTC_PRLH = 0;   					// upper 4 bits =0
  RTC_PRLL = 0x7FFF;       	// lower 16 bits =0x7FFF = 32767
														//f_TR_CLK = f_RTCCLK/(PRL[19:0]+1)
	
	RTC_CRL &= ~RTC_CRL_CNF1;// exit config mode, clear CNF bit so that the operation write can be processed
		
	while(!(RTC_CRL & RTC_CRL_RTCOFF));// WAIT FOR RTCOFF to check the end of writing operation
	
	
	
	RTC_CRH |= RTC_CRH_SECIEN;
	NVIC_ISER1 |= (1 << NVIC_ISER1_RTC_Pos);
}
