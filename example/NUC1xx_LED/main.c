#include "NUC1xx.h"
#include "DrvGPIO.h"


int main(void)
{
	int i,j;
	DrvGPIO_Open(GPC,DRVGPIO_BIT3, IO_OUTPUT);

	while(1) {

		/* Delay some time */
		for(i=0; i<20; i++) {
			for(j=0; j<10000; j++) {
			}
		}

		/* Output high level */
		DrvGPIO_SetBit(GPC, DRVGPIO_BIT3);

		/* Delay some time */
		for(i=0; i<20; i++) {
			for(j=0; j<10000; j++) {
			}
		}

		/* Output low level */
		DrvGPIO_ClrBit(GPC, DRVGPIO_BIT3);
	}
}


