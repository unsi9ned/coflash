/****************************************************************************//**
 * @file :    startup_sam3.c
 * @brief : CMSIS Cortex-M3 Core Device Startup File
 * @version : V1.01
 * @date :    4. Feb. 2009
 *
 *----------------------------------------------------------------------------
 *
 * Copyright (C) 2009 ARM Limited. All rights reserved.
 *
 * ARM Limited (ARM) is supplying this software for use with Cortex-Mx
 * processor based microcontrollers.  This file can be freely distributed
 * within development tools that are supporting such ARM based processors.
 *
 * THIS SOFTWARE IS PROVIDED "AS IS".  NO WARRANTIES, WHETHER EXPRESS, IMPLIED
 * OR STATUTORY, INCLUDING, BUT NOT LIMITED TO, IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE APPLY TO THIS SOFTWARE.
 * ARM SHALL NOT, IN ANY CIRCUMSTANCES, BE LIABLE FOR SPECIAL, INCIDENTAL, OR
 * CONSEQUENTIAL DAMAGES, FOR ANY REASON WHATSOEVER.
 *
 ******************************************************************************/

#define WEAK __attribute__ ((weak))
//*****************************************************************************
//
// Forward declaration of the default fault handlers.
//
//*****************************************************************************
/* System exception vector handler */
void WEAK 		Reset_Handler(void);             /* Reset Handler */
void WEAK 		NMI_Handler(void);               /* NMI Handler */
void WEAK 		HardFault_Handler(void);         /* Hard Fault Handler */
void WEAK 		MemManage_Handler(void);         /* MPU Fault Handler */
void WEAK 		BusFault_Handler(void);          /* Bus Fault Handler */
void WEAK 		UsageFault_Handler(void);        /* Usage Fault Handler */
void WEAK 		SVC_Handler(void);               /* SVCall Handler */
void WEAK 		DebugMon_Handler(void);          /* Debug Monitor Handler */
void WEAK 		PendSV_Handler(void);            /* PendSV Handler */
void WEAK 		SysTick_Handler(void);           /* SysTick Handler */

/* External interrupt vector handler */
void WEAK     SUPC_IrqHandler(void);           /* 0  SUPPLY CONTROLLER */
void WEAK     RSTC_IrqHandler(void);           /* 1  RESET CONTROLLER */
void WEAK     RTC_IrqHandler(void);            /* 2  REAL TIME CLOCK */
void WEAK     RTT_IrqHandler(void);            /* 3  REAL TIME TIMER */
void WEAK     WDT_IrqHandler(void);            /* 4  WATCHDOG TIMER */
void WEAK     PMC_IrqHandler(void);            /* 5  PMC */
void WEAK     EFC0_IrqHandler(void);           /* 6  EFC0 */
void WEAK     EFC1_IrqHandler(void);           /* 7  EFC1 */
void WEAK     DBGU_IrqHandler(void);           /* 8  DBGU */
void WEAK     HSMC4_IrqHandler(void);          /* 9  HSMC4 */
void WEAK     PIOA_IrqHandler(void);           /* 10 Parallel IO Controller A */
void WEAK     PIOB_IrqHandler(void);           /* 11 Parallel IO Controller B */
void WEAK     PIOC_IrqHandler(void);           /* 12 Parallel IO Controller C */
void WEAK     USART0_IrqHandler(void);         /* 13 USART 0 */
void WEAK     USART1_IrqHandler(void);         /* 14 USART 1 */
void WEAK     USART2_IrqHandler(void);         /* 15 USART 2 */
void WEAK     USART3_IrqHandler(void);         /* 16 USART 3 */
void WEAK     MCI0_IrqHandler(void);           /* 17 Multimedia Card Interface */
void WEAK     TWI0_IrqHandler(void);           /* 18 TWI 0 */
void WEAK     TWI1_IrqHandler(void);           /* 19 TWI 1 */
void WEAK     SPI0_IrqHandler(void);           /* 20 Serial Peripheral Interface */
void WEAK     SSC0_IrqHandler(void);           /* 21 Serial Synchronous Controller 0 */
void WEAK     TC0_IrqHandler(void);            /* 22 Timer Counter 0 */
void WEAK     TC1_IrqHandler(void);            /* 23 Timer Counter 1 */
void WEAK     TC2_IrqHandler(void);            /* 24 Timer Counter 2 */
void WEAK     PWM_IrqHandler(void);            /* 25 Pulse Width Modulation Controller */
void WEAK     ADCC0_IrqHandler(void);          /* 26 ADC controller0 */
void WEAK     ADCC1_IrqHandler(void);          /* 27 ADC controller1 */
void WEAK     HDMA_IrqHandler(void);           /* 28 HDMA */
void WEAK     UDPD_IrqHandler(void);           /* 29 USB Device High Speed UDP_HS */
void WEAK     IrqHandlerNotUsed(void);         /* 30 not used */
 


/* Exported types --------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
extern unsigned long _etext;
extern unsigned long _sidata;		/* start address for the initialization values of the .data section. defined in linker script */
extern unsigned long _sdata;		/* start address for the .data section. defined in linker script */
extern unsigned long _edata;		/* end address for the .data section. defined in linker script */

extern unsigned long _sbss;			/* start address for the .bss section. defined in linker script */
extern unsigned long _ebss;			/* end address for the .bss section. defined in linker script */

extern void _estack;		/* init value for the stack pointer. defined in linker script */



/* Private typedef -----------------------------------------------------------*/
/* function prototypes ------------------------------------------------------*/
void Reset_Handler(void) __attribute__((__interrupt__));
extern int main(void);


/******************************************************************************
*
* The minimal vector table for a Cortex M3.  Note that the proper constructs
* must be placed on this to ensure that it ends up at physical address
* 0x0000.0000.
*
******************************************************************************/
#define STACK_SIZE                              0x00000200

__attribute__ ((section(".stackarea")))
/* static */ unsigned long pulStack[STACK_SIZE];


__attribute__ ((section(".isr_vector")))
void (* const g_pfnVectors[])(void) =
{
        /* &_estack,                   // The initial stack pointer */
		(void (*)(void))((unsigned long)pulStack + sizeof(pulStack)),  // The initial stack pointer
    Reset_Handler,             /* Reset Handler */
    NMI_Handler,               /* NMI Handler */
    HardFault_Handler,         /* Hard Fault Handler */
    MemManage_Handler,         /* MPU Fault Handler */
    BusFault_Handler,          /* Bus Fault Handler */
    UsageFault_Handler,        /* Usage Fault Handler */
    0,                         /* Reserved */
    0,                         /* Reserved */
    0,                         /* Reserved */
    0,                         /* Reserved */
    SVC_Handler,               /* SVCall Handler */
    DebugMon_Handler,          /* Debug Monitor Handler */
    0,                         /* Reserved */
    PendSV_Handler,            /* PendSV Handler */
    SysTick_Handler,           /* SysTick Handler */

    // Configurable interrupts
    SUPC_IrqHandler,           /* 0  SUPPLY CONTROLLER */
    RSTC_IrqHandler,           /* 1  RESET CONTROLLER */
    RTC_IrqHandler,            /* 2  REAL TIME CLOCK */
    RTT_IrqHandler,            /* 3  REAL TIME TIMER */
    WDT_IrqHandler,            /* 4  WATCHDOG TIMER */
    PMC_IrqHandler,            /* 5  PMC */
    EFC0_IrqHandler,           /* 6  EFC0 */
    EFC1_IrqHandler,           /* 7  EFC1 */
    DBGU_IrqHandler,           /* 8  DBGU */
    HSMC4_IrqHandler,          /* 9  HSMC4 */
    PIOA_IrqHandler,           /* 10 Parallel IO Controller A */
    PIOB_IrqHandler,           /* 11 Parallel IO Controller B */
    PIOC_IrqHandler,           /* 12 Parallel IO Controller C */
    USART0_IrqHandler,         /* 13 USART 0 */
    USART1_IrqHandler,         /* 14 USART 1 */
    USART2_IrqHandler,         /* 15 USART 2 */
    USART3_IrqHandler,         /* 16 USART 3 */
    MCI0_IrqHandler,           /* 17 Multimedia Card Interface */
    TWI0_IrqHandler,           /* 18 TWI 0 */
    TWI1_IrqHandler,           /* 19 TWI 1 */
    SPI0_IrqHandler,           /* 20 Serial Peripheral Interface */
    SSC0_IrqHandler,           /* 21 Serial Synchronous Controller 0 */
    TC0_IrqHandler,            /* 22 Timer Counter 0 */
    TC1_IrqHandler,            /* 23 Timer Counter 1 */
    TC2_IrqHandler,            /* 24 Timer Counter 2 */
    PWM_IrqHandler,            /* 25 Pulse Width Modulation Controller */
    ADCC0_IrqHandler,          /* 26 ADC controller0 */
    ADCC1_IrqHandler,          /* 27 ADC controller1 */
    HDMA_IrqHandler,           /* 28 HDMA */
    UDPD_IrqHandler,           /* 29 USB Device High Speed UDP_HS */
    IrqHandlerNotUsed          /* 30 not used */
};

/*******************************************************************************
* Function Name  : Reset_Handler
* Description    : This is the code that gets called when the processor first starts execution
*		       following a reset event.  Only the absolutely necessary set is performed,
*		       after which the application supplied main() routine is called.
* Input          :
* Output         :
* Return         :
*******************************************************************************/
void Reset_Handler(void)
{
    unsigned long *pulSrc, *pulDest;

    //
    // Copy the data segment initializers from flash to SRAM in ROM mode
    //
#if (__RAM_MODE__==0)
    pulSrc = &_sidata;
    for(pulDest = &_sdata; pulDest < &_edata; )
    {
        *(pulDest++) = *(pulSrc++);
    }
#endif


    //
    // Zero fill the bss segment.
    //
    for(pulDest = &_sbss; pulDest < &_ebss; )
    {
        *(pulDest++) = 0;
    }

    //
    // Call the application's entry point.
    //
    main();
}

//*****************************************************************************
//
// Provide weak aliases for each Exception handler to the Default_Handler.
// As they are weak aliases, any function with the same name will override
// this definition.
//
//*****************************************************************************
#pragma weak MemManage_Handler = Default_Handler          /* MPU Fault Handler */
#pragma weak BusFault_Handler = Default_Handler           /* Bus Fault Handler */
#pragma weak UsageFault_Handler = Default_Handler         /* Usage Fault Handler */
#pragma weak SVC_Handler = Default_Handler                /* SVCall Handler */
#pragma weak DebugMon_Handler = Default_Handler           /* Debug Monitor Handler */
#pragma weak PendSV_Handler = Default_Handler             /* PendSV Handler */
#pragma weak SysTick_Handler = Default_Handler            /* SysTick Handler */

/* External interrupt vector handler */
#pragma weak SUPC_IrqHandler = Default_Handler            /* 0  SUPPLY CONTROLLER */
#pragma weak RSTC_IrqHandler = Default_Handler            /* 1  RESET CONTROLLER */
#pragma weak RTC_IrqHandler = Default_Handler             /* 2  REAL TIME CLOCK */
#pragma weak RTT_IrqHandler = Default_Handler             /* 3  REAL TIME TIMER */
#pragma weak WDT_IrqHandler = Default_Handler             /* 4  WATCHDOG TIMER */
#pragma weak PMC_IrqHandler = Default_Handler             /* 5  PMC */ 
#pragma weak EFC0_IrqHandler = Default_Handler            /* 6  EFC0 */
#pragma weak EFC1_IrqHandler = Default_Handler            /* 7  EFC1 */
#pragma weak DBGU_IrqHandler = Default_Handler            /* 8  DBGU */
#pragma weak HSMC4_IrqHandler = Default_Handler           /* 9  HSMC4 */
#pragma weak PIOA_IrqHandler = Default_Handler            /* 10 Parallel IO Controller A */
#pragma weak PIOB_IrqHandler = Default_Handler            /* 11 Parallel IO Controller B */
#pragma weak PIOC_IrqHandler = Default_Handler            /* 12 Parallel IO Controller C */
#pragma weak USART0_IrqHandler = Default_Handler          /* 13 USART 0 */
#pragma weak USART1_IrqHandler = Default_Handler          /* 14 USART 1 */
#pragma weak USART2_IrqHandler = Default_Handler          /* 15 USART 2 */
#pragma weak USART3_IrqHandler = Default_Handler          /* 16 USART 3 */
#pragma weak MCI0_IrqHandler = Default_Handler            /* 17 Multimedia Card Interface */
#pragma weak TWI0_IrqHandler = Default_Handler            /* 18 TWI 0 */
#pragma weak TWI1_IrqHandler = Default_Handler            /* 19 TWI 1 */
#pragma weak SPI0_IrqHandler = Default_Handler            /* 20 Serial Peripheral Interface */
#pragma weak SSC0_IrqHandler = Default_Handler            /* 21 Serial Synchronous Controller 0 */
#pragma weak TC0_IrqHandler = Default_Handler             /* 22 Timer Counter 0 */
#pragma weak TC1_IrqHandler = Default_Handler             /* 23 Timer Counter 1 */
#pragma weak TC2_IrqHandler = Default_Handler             /* 24 Timer Counter 2 */
#pragma weak PWM_IrqHandler = Default_Handler             /* 25 Pulse Width Modulation Controller */
#pragma weak ADCC0_IrqHandler = Default_Handler           /* 26 ADC controller0 */
#pragma weak ADCC1_IrqHandler = Default_Handler           /* 27 ADC controller1 */
#pragma weak HDMA_IrqHandler = Default_Handler            /* 28 HDMA */
#pragma weak UDPD_IrqHandler = Default_Handler            /* 29 USB Device High Speed UDP_HS */
#pragma weak IrqHandlerNotUsed = Default_Handler          /* 30 not used */

//*****************************************************************************
//
// This is the code that gets called when the processor receives an unexpected
// interrupt.  This simply enters an infinite loop, preserving the system state
// for examination by a debugger.
//
//*****************************************************************************
void Default_Handler(void) {
	// Go into an infinite loop.
	//
	while (1) {
	}
}
