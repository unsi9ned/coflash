#include "M051Series.h"
#include "DrvGPIO.h"
#include "DrvSYS.h"

/**Define the port and pin number.*/
#define   GPIOPORT     E_PORT3
#define   GPIOPIN      E_PIN6 

/***************************************************************************//**
 * @brief      Blink LED example
 * @param      None
 * @return     None
*******************************************************************************/
void BlinkExp( void ) 
{
    int i, j;
  
    UNLOCKREG();
    SYSCLK->PWRCON.XTL12M_EN = 1;
    /* Waiting for 12M Xtal stable */
    while (DrvSYS_GetChipClockSourceStatus(E_SYS_XTL12M) != 1);
        
    /* Configure GPIOPORT GPIOPIN for LED control */
    DrvGPIO_Open(GPIOPORT, GPIOPIN, E_IO_OUTPUT);

    while(1)
    {
        /* Delay */
        for(i=0; i<20; i++) {
            for(j=0; j<10000; j++) {
            }
        }

        /* Output high level */
        DrvGPIO_SetBit(GPIOPORT,GPIOPIN);

        /* Delay some time */
        for(i=0; i<20; i++) {
            for(j=0; j<10000; j++) {
            }
        }

        /* Output low level */
        DrvGPIO_ClrBit(GPIOPORT,GPIOPIN);
    }  
}