#ifndef __SYSCLOCK_H
#define __SYSCLOCK_H
typedef unsigned int uint32_t;

#define RCC_CR             	(*((volatile unsigned long *) 0x40021000))
#define RCC_CFGR           	(*((volatile unsigned long *) 0x40021004))
#define RCC_CIR            	(*((volatile unsigned long *) 0x40021008))
#define FLASH_ACR          	(*((volatile unsigned long *) 0x40022000))
#define RCC_APB2ENR        	(*((volatile unsigned long *) 0x40021018))
#define RCC_BDCR						(*((volatile unsigned long *) 0x40021020))
#define PWR_CR							(*((volatile unsigned long *) 0x40007000))
#define RCC_APB1ENR        	(*((volatile unsigned long *) 0x4002101C))
#define RTC_PRLH						(*((volatile unsigned long *) 0x40002808))
#define RTC_PRLL						(*((volatile unsigned long *) 0x4000280C))
#define RTC_CRL							(*((volatile unsigned long *) 0x40002804))
#define RTC_CRH             (*((volatile unsigned long *) 0x40002800))
#define NVIC_ISER1          (*((volatile unsigned long *) 0xE000E100))
#define GPIOC_ODR  					(*((volatile unsigned long *) 0x4001100C))
#define GPIOC_CRH  					(*((volatile unsigned long *) 0x40011004))
	
// NVIC bits
#define NVIC_ISER1_RTC_Pos  		(3)        // RTC global interrupt position (IRQ #3 trong ISER1)


// RTC_CRL bits
#define RTC_CRL_RTCOFF						(0x1UL << 5)
#define RTC_CRL_CNF1							(0x1UL << 4)
#define RTC_CRL_SECF1							(0x1UL)

//RTC_CRH bits
#define RTC_CRH_SECIEN       		(1 << 0)   // Second interrupt enable
	

//RCC_APB1ENR
#define RCC_APB1ENR_PWREN1				(0x1UL << 28)
#define RCC_APB1ENR_WWDGEN1			(0x1UL << 11)

	
//BDCR bits
#define LSE_ON									(0x1UL)
#define LSE_RDY									(0x2UL)
#define RCC_BDCR_RTCEN1 					(0x1UL << 15)
#define RTC_SRC									(0x1UL << 8)


//PWR bits
#define DBP											(0x1UL << 8)


// Timeout
#define LSE_STARTUP_TIME       0x5000
#define RTCOFF_STARTUP_TIME    0x5000

// Macro
#define READ_BIT1(REG, BIT)    ((uint32_t)((REG) & (BIT)))

void SYSCLK(void);






#endif /* __SYSCLOCK_H */