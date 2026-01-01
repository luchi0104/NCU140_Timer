#include "mygpio.h"

void DrvGPIO_Open (E_DrvGPIO_PORT port, unsigned int num, E_DrvGPIO_IO mode)
{
	unsigned int  *PMD;
	PMD	= (unsigned int *)(GP_BA + (port * 0x40) + GP_PMD);
	*PMD &= ~(0x3 << (num*2));
	*PMD |= (mode << (num*2));
}

void DrvGPIO_ClrBit (E_DrvGPIO_PORT port, unsigned int num)
{
	unsigned int  *DOUT;
	DOUT = (unsigned int *)(GP_BA + (port * 0x40) + GP_DOUT);
	*DOUT &= ~(1 << num);
}

void DrvGPIO_SetBit (E_DrvGPIO_PORT port, unsigned int num)
{
	unsigned int  *DOUT;
	DOUT = (unsigned int *)(GP_BA + (port * 0x40) + GP_DOUT);
	*DOUT |= (1 << num);
}

//2025/10/30
void DrvGPIO_Bounce(E_DrvGPIO_PORT port, unsigned int num)
{
	unsigned int *BOUNCE; 
	BOUNCE = (unsigned int *)(GP_BA + (port * 0x40) + GP_DBEN);
	*BOUNCE |= (1 << num);
}

unsigned int DrvGPIO_GetBit(E_DrvGPIO_PORT port)
{
	unsigned int *PIN;
  PIN = (unsigned int *)(GP_BA + (port * 0x40) + GP_PIN);
  return *PIN;
}

unsigned int DrvGPIO_GetBit_n(E_DrvGPIO_PORT port, unsigned num)
{
	unsigned int *PIN;
  PIN = (unsigned int *)(GP_BA + (port * 0x40) + GP_PIN);
  return ((*PIN >> num) & 0x1);
}

//keyboard_scan
unsigned int scan_KeyBOARD(){
	unsigned int input;
	unsigned int key;
	for (int col = 0; col < 3; col++){
		DrvGPIO_SetBit(E_GPA, 0);
		DrvGPIO_SetBit(E_GPA, 1);
		DrvGPIO_SetBit(E_GPA, 2);
		DrvGPIO_ClrBit(E_GPA, col);
		
		DrvSYS_Delay(10000);
		
		input = DrvGPIO_GetBit(E_GPA) >> 3 &0x07;
		if (input != 0x07){
			for (int row = 0; row < 3; row++){
				if (!(input & (1 << row))){
					key = row *3 + col + 1;
					return key;
				}
		}
	}
 }
	return 0;
}

//INT
void DrvGPIO_IMD (E_DrvGPIO_PORT port, unsigned int num, E_DrvGPIO_TIG mode){
	unsigned int *IMD;
	IMD = (unsigned int *)(GP_BA + (port * 0x40) + GP_IMD);
	if (mode == 0){
		*IMD &= ~(1 << num);
	}
	else {
		*IMD |= (1 << num);
	}
}

void DrvGPIO_IEN (E_DrvGPIO_PORT port, unsigned int num, E_DrvGPIO_Edge edge){
	unsigned int *IEN;
	IEN = (unsigned int *)(GP_BA + (port * 0x40) + GP_IEN);
	if (edge == GPIO_EDGE_RISING)
	{
		*IEN |= (1<<(16+num));
	}
	else
	{
		*IEN |= (1<<num);
	}
}

void NVIC_EnableIRQ(unsigned int num){
	unsigned int *NVICISER;
	NVICISER = (unsigned int *)(SCS_BA + NVIC_ISER);
	*NVICISER |=(1 << num);
}
//

void Clock_SEL1(unsigned int pos, unsigned int f, unsigned int m, unsigned int e)
{
    unsigned int *CLKSEL1_REG = (unsigned int *)(CLK_BA + CLKSEL1);
 
    // 3-bit
    *CLKSEL1_REG &= ~(0x7 << pos);
    *CLKSEL1_REG |=  f << pos;
		*CLKSEL1_REG |=  f << (pos+1);
		*CLKSEL1_REG |=  f << (pos+2);
    
}

void APB_Enable (unsigned int pos, unsigned int able){
	unsigned int *APB_CLK = (unsigned int *)(CLK_BA + 0x08);
	if (able == 0)
		*APB_CLK &= ~(1 << pos);
	else if (able == 1)
		*APB_CLK |= (1 << pos);
}


void Initial_clock()
{
	unsigned int *REGWRPROT = (unsigned int *) (GCR_BA + 0x100);
	*REGWRPROT = 0x59;
	*REGWRPROT = 0x16;
	*REGWRPROT = 0x88;
		
	unsigned int *PWRCON = (unsigned int *)(CLK_BA + 0x0);
	*PWRCON |= (1 << 0) | (1 << 1) | (1 << 2) | (1 << 3);
	APB_Enable(2,1);
	unsigned int *TCSR0  = (unsigned int *)(TMR_BA01 + TCSR);
	*TCSR0 |= (1 << 16);
	*TCSR0 |= (0x01 << 27);
  *TCSR0 |= (127 << 0);
	*TCSR0 |= (1 << 29);
}

static unsigned int source = 0;
void DrvSYS_Delay(unsigned int us)
{		
		
    unsigned int *TCSR0  = (unsigned int *)(TMR_BA01 + TCSR);
    unsigned int *TCMPR0 = (unsigned int *)(TMR_BA01 + TCMPR);
    unsigned int *TISR0  = (unsigned int *)(TMR_BA01 + TISR);
		unsigned int *TDR0 = (unsigned int *)(TMR_BA01 + TDR);
	
		if (source == 0){
			Clock_SEL1(8,1,1,1);
			*TCMPR0 = (22118400 / 128) * (us/1000);
			source = 1;
		}
		else{
			Clock_SEL1(8,0,0,0);
			*TCMPR0 = (12000000/128) * (us/1000);
			source = 0;
		}
	
		NVIC_EnableIRQ(TMR0_INT);
	
    *TISR0 |= (1 << 1); 
			
		*TCSR0 |= (1 << 26);
		*TCSR0 &= ~(1 << 26);
		
    *TCSR0 |= (1 << 30);

		while(*TDR0 < *TCMPR0);
		
		
	}