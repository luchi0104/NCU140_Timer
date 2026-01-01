#include "mygpio.h"

void SystemInit (void)
{
	
} 

void Init_LED()
{	
	// initialize GPIO pins LED
	DrvGPIO_Open(E_GPC, 12, E_IO_OUTPUT); // GPA12 pin set to output mode
	DrvGPIO_Open(E_GPC, 13, E_IO_OUTPUT); // GPA13 pin set to output mode
	DrvGPIO_Open(E_GPC, 14, E_IO_OUTPUT); // GPA14 pin set to output mode
	DrvGPIO_Open(E_GPC, 15, E_IO_OUTPUT); // GPA14 pin set to output mode
}    

void TMR0_IRQHandler(void)
{
    unsigned int *TISR0 = (unsigned int *)(TMR_BA01 + TISR);
		*TISR0 |= 1;
}
	

int main(void) {
    Init_LED();
		Initial_clock();
    while(1) {
			DrvGPIO_ClrBit(E_GPC,12);
			DrvSYS_Delay(1000); 
			DrvGPIO_SetBit(E_GPC,12);
			DrvGPIO_ClrBit(E_GPB,11);
			DrvSYS_Delay(1000); 
			DrvGPIO_SetBit(E_GPB,11);
    }
}


