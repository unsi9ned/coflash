#include "efm32.h"
#include "dvk.h"

void BlinkExp();

int main(void)
{

    //automatically added by CoBuilder
	BlinkExp();

	while(1)
    {
    }
}

//automatically added by CoBuilder
void BlinkExp()
{
	int i,j;	/* Used to delay */

	/* Initialize DVK board register access */
	DVK_init();

	/* Blink forever */
	while (1)
	{
		/* Turn on User Led 15, 13, 11, 9, 7, 5, 3, 1 and
		 * turn off User Led  14, 12, 10, 8, 6, 4, 2, 0 */
		DVK_setLEDs(0xAAAA);

		/* Delay Some Time */
		for(i=0; i<20; i++) {
			for(j=0; j<10000; j++) {
				;
			}
		}

		/* Turn on User Led   14, 12, 10, 8, 6, 4, 2, 0 and
		 * turn off User Led 15, 13, 11, 9, 7, 5, 3, 1 */
		DVK_setLEDs(0x5555);

		/* Delay Some Time */
		for(i=0; i<20; i++) {
			for(j=0; j<10000; j++) {
				;
			}
		}
	}
}
