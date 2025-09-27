
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stdbool.h>
#include <string.h>

#include "atag.h"

#include "lcd.h"

#define UINT32 uint32_t

#define Fin_MHZ  12

#define	GPIO_REG_PA_BASE	0x56000000

uint8_t params_dat[1024];

struct tag *params = (struct tag *)params_dat;
//linuxrc
char cmdline[] = "noinitrd root=/dev/mmcblk1p1 init=/sbin/init rootwait console=ttyS0 console=ttySAC1,115200  earlyprintk ignore_loglevel";

//------------------------------------------------------------------------------
typedef struct {
	
	UINT32 rGPACON;                  // Port A - offset 0
	UINT32 rGPADAT;                  // Data
	
    UINT32 rPAD1[2];

    UINT32 rGPBCON;                  // Port B - offset 0x10
    UINT32 rGPBDAT;                  // Data
    UINT32 rGPBUDP;                   // Pull-up disable
    UINT32 rPAD2;

    UINT32 rGPCCON;                  // Port C - offset 0x20
    UINT32 rGPCDAT;                  // Data
    UINT32 rGPCUDP;                   // Pull-up disable
    UINT32 rPAD3;
    
    UINT32 rGPDCON;                  // Port D - offset 0x30
    UINT32 rGPDDAT;                  // Data
    UINT32 rGPDUDP;                   // Pull-up disable
    UINT32 rPAD4;
    
    UINT32 rGPECON;                  // Port E - offset 0x40
    UINT32 rGPEDAT;                  // Data
    UINT32 rGPEUDP;                   // Pull-up disable
    UINT32 rPAD5;                 
    
    UINT32 rGPFCON;                  // Port F - offset 0x50
    UINT32 rGPFDAT;
    UINT32 rGPFUDP; 
    UINT32 rPAD6;
    
    UINT32 rGPGCON;                  // Port G - offset 0x60
    UINT32 rGPGDAT;
    UINT32 rGPGUDP; 
    UINT32 rPAD7;
    
    UINT32 rGPHCON;                  // Port H - offset 0x70
    UINT32 rGPHDAT;
    UINT32 rGPHUDP; 
    UINT32 rPAD8;

    UINT32 rMISCCR;                  // misc control reg - offset 0x80
    UINT32 rDCLKCON;                 // DCLK0/1 control reg
    
    UINT32 rEXTINT0;                 // external interrupt control reg 0
    UINT32 rEXTINT1;                 // external interrupt control reg 1
    UINT32 rEXTINT2;                 // external interrupt control reg 2
    
    UINT32 rEINTFLT0;                // reserved
    UINT32 rEINTFLT1;                // reserved
    UINT32 rEINTFLT2;                // external interrupt filter reg 2
    UINT32 rEINTFLT3;                // external interrupt filter reg 3

    UINT32 rEINTMASK;                // external interrupt mask reg
    UINT32 rEINTPEND;                // external interrupt pending reg

    UINT32 rGSTATUS0;                // external pin status
    UINT32 rGSTATUS1;                // chip ID
    UINT32 rGSTATUS2;                // reset status
    UINT32 rGSTATUS3;                // inform register
    UINT32 rGSTATUS4;                // inform register

	UINT32 rDSC0;					// C0 - added by simon
	UINT32 rDSC1;
	UINT32 rDSC2;
	UINT32 rMSLCON;

	UINT32 rGPJCON;					// D0
	UINT32 rGPJDAT;
	UINT32 rGPJUDP;
	UINT32 rPDA9;

	UINT32 rGPKCON;					// E0
	UINT32 rGPKDAT;
	
	UINT32 rGPKUDP;
	
	UINT32 rPDA10;
    
	UINT32 rGPLCON;					// F0
	UINT32 rGPLDAT;
	UINT32 rGPLUDP;
	UINT32 rPDA11;

	UINT32 rGPMCON;					// 100
	UINT32 rGPMDAT;
	UINT32 rGPMUDP;
	UINT32 rPDA12;
} GPIO_REG;  

#define UART0_REG_PA_BASE                  0x50000000            
#define UART1_REG_PA_BASE                  0x50004000            
#define UART2_REG_PA_BASE                  0x50008000    
#define UART3_REG_PA_BASE                  0x5000C000    

typedef struct {
    UINT32 rULCON;                   // line control reg
    UINT32 rUCON;                    // control reg
    UINT32 rUFCON;                   // FIFO control reg
    UINT32 rUMCON;                   // modem control reg

    UINT32 rUTRSTAT;                 // tx/rx status reg
    UINT32 rUERSTAT;                 // rx error status reg
    UINT32 rUFSTAT;                  // FIFO status reg
    UINT32 rUMSTAT;                  // modem status reg

    UINT32 rUTXH;                    // tx buffer reg
    UINT32 rURXH;                    // rx buffer reg
    UINT32 rUBRDIV;                  // baud rate divisor
    UINT32 rUDIVSLOT;                // baud rate divisor
} UART_REG;


#define	 SYSCON_REG_PA_BASE	(0x4C000000)

typedef struct 
{

    UINT32   rLOCKCON0;           // 0x00    // MPLL lock time count register
    UINT32   rLOCKCON1;           // 0x04    // EPLL lock time count register
    UINT32   rOSCSET;             // 0x08
    UINT32   rPAD1;               // 0x0C
    UINT32   rMPLLCON;            // 0x10    // MPLL configuration register
    UINT32   rPAD2;               // 0x14
    UINT32   rEPLLCON;            // 0x18    // EPLL configuration register
    UINT32   rEPLLCON_K;               // 0x1C
    UINT32   rCLKSRC;             // 0x20
    UINT32   rCLKDIV0;            // 0x24
    UINT32   rCLKDIV1;            // 0x28
    UINT32   rCLKDIV2;               // 0x2C
    UINT32   rHCLKCON;            // 0x30
    UINT32   rPCLKCON;            // 0x34
    UINT32   rSCLKCON;            // 0x38
    UINT32   rPAD5;               // 0x3C
    UINT32   rPWRMODE;            // 0x40
    UINT32   rSWRST;              // 0x44        // Software reset control
    UINT32   rPAD6;               // 0x48
    UINT32   rPAD7;               // 0x4C
    UINT32   rBUSPRI0;            // 0x50
    UINT32   rPAD8;               // 0x54
    UINT32   rPAD9;            // 0x58
    UINT32   rENDIAN;              // 0x5C
    UINT32   rPWRCFG;             // 0x60
    UINT32   rRSTCON;             // 0x64
    UINT32   rRSTSTAT;            // 0x68
    UINT32   rWKUPSTAT;           // 0x6C
    UINT32   rINFORM0;            // 0x70
    UINT32   rINFORM1;            // 0x74
    UINT32   rINFORM2;            // 0x78
    UINT32   rINFORM3;            // 0x7C
    UINT32   rUSB_PHYCTRL;               // 0x80
    UINT32   rUSB_PHYPWR;               // 0x84
    UINT32   rUSB_RSTCON;               // 0x88
    UINT32   rUSB_CLKCON;               // 0x8C

//    UINT32   rCLKCON;                 // clock generator control register
//    UINT32   rCLKSLOW;                // slow clock control register
//    UINT32   rCLKDIVN;                // clock divider control register
//    UINT32	 CAMDIVN;				 // camera clock divider register

} SYSCON_REG;


volatile UART_REG *uart0 = (volatile UART_REG *)UART0_REG_PA_BASE;
volatile UART_REG *uart1 = (volatile UART_REG *)UART1_REG_PA_BASE;
volatile GPIO_REG *gpio = (volatile GPIO_REG *)GPIO_REG_PA_BASE;

volatile void _init() __attribute__((naked)) __attribute__((section(".init"))) __attribute__((naked));
volatile void _init()
{
	
	__asm volatile("ldr pc,.Lreset");
	__asm volatile(".Lreset: 		.long 	 _boot");


}
/*

; Clock Base Address

CLOCK_BASE        EQU              0x4C000000
LOCKCON0_OFS      EQU              0x00
LOCKCON1_OFS      EQU              0x04
MPLLCON_OFS      EQU              0x10
EPLLCON_OFS      EQU              0x18

CLKSRC_OFS       EQU              0x20
CLKDIV0_OFS      EQU              0x24
CLKDIV1_OFS      EQU              0x28
CLKDIV2_OFS      EQU              0x2C

WT_BASE         EQU    0x53000000 

48000000 = 00049253 44000050 005D0035 44400632
48000010 = 0000040D 00000000 00000000 00000000

4C000000 = 00000E10 00000800 00008000 DEADDEAD
4C000010 = 80640061 DEADDEAD 80200103 00000000
4C000020 = 00000050 0000022D 00000000 00000000
4C000030 = FFFFFFFF FFFFFFFF FFFFDFFF


4C800000 = 00000133 012C5060 001C0C02 0027272F
4C800010 = 000EFB1F 00000000 0001001D 00000000
4C800020 = 00000000 00000000 00000000 00000000
4C800030 = 00000000 00000000 0018F9DF 00000000
4C800040 = 00000000 00000000 00000000 00000000
4C800050 = 00000000 00000000 00000000 00000000
4C800060 = 00000000 00000000 00000000 33900000
4C800070 = 00000000 00000000 00000000 00000000
4C800080 = 00000000 009BB800 00000000 00000000
4C800090 = 00000000 00000000 00000000 00000640
4C8000A0 = 00000000 00000000 00000000 03F00000
4C8000B0 = 00000000 00000000 00000000 00000000
4C8000C0 = 00000000 00000000 00000000 00000000
4C8000D0 = 00000000 00000000 00000000 00000000
4C8000E0 = 00000000 00000000 00000000 00000000
4C8000F0 = 00000000 00000000 00000000 00000000
4C800100 = 00000000 00000000 00000000 00000000
4C800110 = 00000000 00000000 00000000 00000000
4C800120 = 00000000 00000000 00000000 00000000
4C800130 = 00000000 00000000 00000000 00000000
4C800140 = 00000000 00035F5F CAFEBADA CAFEBADA
4C800150 = CAFEBADA CAFEBADA CAFEBADA 000000FF
4C800160 = 00000000 00000000 00000000 CAFEBADA
4C800170 = CAFEBADA CAFEBADA CAFEBADA CAFEBADA
4C800180 = CAFEBADA CAFEBADA CAFEBADA CAFEBADA


56000000 = 0FFFFFFD 0001AA8A 00000000 00000000
56000010 = 00000045 00000048 00154554 00000001
56000020 = AAAA02A9 00005FBF FFFFFFFC 00000000
56000030 = AAAAAAAA 00005F5F FFFFFFFF 00000000
56000040 = 00000000 0000C200 55555555 00000000
56000050 = 00000100 00000000 00000155 00000000
56000060 = 00000000 000000FF 5555AAAA 00000000 G
56000070 = 280005AA 0000203D 15555500 00000000 H
56000080 = D0000120 00000000 00000000 00000000
56000090 = 00000000 00000000 00000000 00000000
560000A0 = 00000000 00FFFFF0 00000000 0000000B
560000B0 = 32450003 00000000 00000000 00000000
560000C0 = 2AAAAAAA 0AAAAAAA 0AA8AAAA 00000000
560000D0 = 00000000 00000000 55555555 00000000

560000E0 = 00040000 00000000 55555555 00000000 K
560000F0 = 15500000 00007D0F 15555555 00000000
56000100 = 0000000A 00000002 00000000 00000000
56000110 = 000002AA 00411540 05451500 00000000
56000120 = 00000000 00000000 00000000 00000000
56000130 = 00000000 00000000 00000000 00000000
56000140 = 00000000 00000000 00000000 00000000
56000150 = 00000000 00000000 00000000 00000000
56000160 = 00000000 00000000 00000000 00000000
56000170 = 00000000 00000000 00000000 00000000
56000180 = 00000000 00000000 00000000 00000000
*/

#define CLOCK_BASE  0x4C000000
#define LOCKCON0_OFS *((volatile uint32_t *)(CLOCK_BASE + 0x00))
#define LOCKCON1_OFS *((volatile uint32_t *)(CLOCK_BASE + 0x04))
#define MPLLCON_OFS *((volatile uint32_t *)(CLOCK_BASE + 0x10))
#define EPLLCON_OFS *((volatile uint32_t *)(CLOCK_BASE + 0x18))
#define CLKSRC_OFS *((volatile uint32_t *)(CLOCK_BASE + 0x20))
#define CLKDIV0_OFS *((volatile uint32_t *)(CLOCK_BASE + 0x24))
#define CLKDIV1_OFS *((volatile uint32_t *)(CLOCK_BASE + 0x28))
#define CLKDIV2_OFS *((volatile uint32_t *)(CLOCK_BASE + 0x2C))

#define BANKCFG *((volatile uint32_t *)(0x48000000))
#define BANKCON1 *((volatile uint32_t *)(0x48000004))
#define BANKCON2 *((volatile uint32_t *)(0x48000008))
#define BANKCON3 *((volatile uint32_t *)(0x4800000C))
#define REFRESH *((volatile uint32_t *)(0x48000010))
#define TIMEOUT *((volatile uint32_t *)(0x48000014))

#define WT_BASE  *((volatile uint32_t *)(0x53000000))


extern unsigned int __bss_start;
extern unsigned int __bss_end; 


extern unsigned int __HEAP_START;
static void *heap = NULL;
#define HEAP_END 0x40002FFF
caddr_t _sbrk(int incr) {
    void *prev_heap;

    if (heap == NULL) {
        heap = &__HEAP_START;
    }
    prev_heap = heap;
    if (((uint32_t)heap + incr) > HEAP_END) {
        //printf("heap:%p, incr:%d\r\n", heap, incr);
        for(;;);
//        return 0;
    }
    heap += incr;

    return (caddr_t)prev_heap;
}

void putch(char c)
{
    while(uart1->rUFSTAT>>14);
    uart1->rUTXH = c;
}

char prbuf[128];
int uart1_printf(char *format, ...)
{
    
    va_list ap;
    int n, i;
    va_start(ap, format);
    n = vsprintf(prbuf, format, ap);
    i = 0;
    while(prbuf[i])putch(prbuf[i++]);
    va_end(ap);
    return n;
}


uint32_t powu32(int x, int y)
{
    while(--y)x = x*x;
    return x;
}

uint32_t CPU_GetFclkHZ(void)
{
	int 	fclk,mdiv,pdiv,sdiv;
	volatile SYSCON_REG *clk= (SYSCON_REG*)SYSCON_REG_PA_BASE;
	
	sdiv=clk->rMPLLCON;
	pdiv=(clk->rMPLLCON>>5);
	mdiv=(clk->rMPLLCON>>14);
	
	sdiv&=0x03;
	pdiv&=0x3f;
	mdiv&=0x3ff;
	
	fclk	=(mdiv*Fin_MHZ)/(pdiv*powu32(2,sdiv));
	return	(fclk*1000000);

}

uint32_t	CPU_GetHclkHZ(void)
{

	uint32_t	pre_div,hclk_div;
	uint32_t hclk_ratio;
	volatile	SYSCON_REG	*sys=(SYSCON_REG*)SYSCON_REG_PA_BASE;
	////

	pre_div		=(sys->rCLKDIV0>>4)&0x03;
	hclk_div	=(sys->rCLKDIV0)&0x03;
	hclk_ratio	=(pre_div+1)*(hclk_div+1);
	////
	
//	Uart_Printf(0,"HclkRatio =%d\r\n",hclk_ratio);
	
	return	CPU_GetFclkHZ()/hclk_ratio;
}

uint32_t	CPU_GetPclkHZ(void)
{ 
	volatile SYSCON_REG *sys=(SYSCON_REG*)SYSCON_REG_PA_BASE;
	//return	66000000; 
	if(sys->rCLKDIV0&(1<<2))
	{
		return CPU_GetHclkHZ()>>1;
	}
	else
	{
		return CPU_GetHclkHZ();
	}
}

#define CopyMovitoMem(a,b,c,d) (((bool(*)(uint32_t,uint16_t,uint32_t*, bool))(0x1B68))(a,b,c,d))
#define globalBlockSizeHide *((volatile unsigned int*)0x40003FFC)
#define globalSDHCInfoBit *((volatile unsigned int*)0x40003FF8)

void clock_init()
{
    volatile SYSCON_REG *sys=(SYSCON_REG*)SYSCON_REG_PA_BASE;

/*
; Clock setting(External Crystal12M):
; MPLLCLK = 800M, EPLLCLK = 96M
; ARMCLK = 400M, HCLK = 133M
; DDRCLK = 266M, SSMCCLK = 66M,PCLK = 66M
; HSMMC1 = 24M
*/
    LOCKCON0_OFS = 3600;
    LOCKCON1_OFS = 3600;

    //ARMCLK Ratio=(ARMDIV+1),
    //HCLKRatio=(PREDIV+1)*(HCLKDIV+1)
    CLKDIV0_OFS =   (1<<0)|   // HCLKDIV = 1 
                    (1<<2)|   // PCLK = HCLK/2
                    (1<<3)|   // HCLKx1_2(SSMC) =  HCLK/2
                    (2<<4)|   // PREDIV HCLK = 2
                    (1<<9);   // ARMDIV = 1 

    //EPLL
    CLKDIV1_OFS =   (0x1<<4)| // USBHOSTDIV = 0+1
                    (0x3<<6)| // HSMMCDIV_1 = 3+1
                    (1<<0)| // UART clock divider ratio, ratio = (UARTDIV + 1) 4bit
                    (0x0<<12)| // I2S0 clock divider ratio, ratio = (I2SDIV_0 + 1)
                    (0x0<<16)| // Display controller clock divider ratio,ratio = (DISPDIV + 1)
                    (0x0<<24); // HS-SPI clock divider ratio, ratio = (SPIDIV +1)
    
    CLKDIV2_OFS =   (0x0<<0)| // HS-SPI0 clock divider ratio(MPLL), ratio = (SPIDIV_1 +1)
                    (0x3<<6); // HSMMC_0 clock divider ratio(EPLL), ratio = (HSMMCDIV_1 + 1)

    sys->rEPLLCON_K = 0;

    //MDIV=32,PDIV=1,SDIV=2,Fout=((MDIV+(KDIV/2^16))*Fin)/(PDIV*2^SDIV),KDIV=0
    EPLLCON_OFS =   (2<<0)|   //S
                    (1<<8)|   //P
                    (32<<16)| //M
                    (0x0<<24)|(0x0<<25);  // 96MHz


    //MDIV=400,PDIV=3,SDIV=1,Fout=(MDIV*Fin)/(PDIV*2^SDIV)
    MPLLCON_OFS =   (1<<0)|    //S
                    (3<<5)|    //P
                    (510<<14)| //M
                    (0x0<<24)|(0x0<<25); // 800MHz

/*


    //ARMCLK Ratio=(ARMDIV+1),
    //HCLKRatio=(PREDIV+1)*(HCLKDIV+1)
    CLKDIV0_OFS =   (1<<0)|   // HCLKDIV = 1 
                    (0<<2)|   // PCLK = HCLK/2
                    (1<<3)|   // HCLKx1_2(SSMC) =  HCLK/2
                    (0x2<<4)| // PREDIV HCLK = 2
                    (0x1<<9); // ARMDIV = 1 

    //EPLL
    CLKDIV1_OFS =   (0x1<<4)| // USBHOSTDIV = 0+1
                    (0x3<<6)| // HSMMCDIV_1 = 3+1
                    (0x0<<0)| // UART clock divider ratio, ratio = (UARTDIV + 1)
                    (0x0<<12)| // I2S0 clock divider ratio, ratio = (I2SDIV_0 + 1)
                    (0x0<<16)| // Display controller clock divider ratio,ratio = (DISPDIV + 1)
                    (0x0<<24); // HS-SPI clock divider ratio, ratio = (SPIDIV +1)
    
    CLKDIV2_OFS =   (0x0<<0)| // HS-SPI0 clock divider ratio(MPLL), ratio = (SPIDIV_1 +1)
                    (0x3<<6); // HSMMC_0 clock divider ratio(EPLL), ratio = (HSMMCDIV_1 + 1)

    sys->rEPLLCON_K = 0;

    //MDIV=32,PDIV=1,SDIV=2,Fout=((MDIV+(KDIV/2^16))*Fin)/(PDIV*2^SDIV),KDIV=0
    EPLLCON_OFS =   (2<<0)|   //S
                    (1<<8)|   //P
                    (32<<16)| //M
                    (0x0<<24)|(0x0<<25);  // 96MHz


    //MDIV=400,PDIV=3,SDIV=1,Fout=(MDIV*Fin)/(PDIV*2^SDIV)
    MPLLCON_OFS =   (1<<0)|    //S
                    (3<<5)|    //P
                    (400<<14)| //M
                    (0x0<<24)|(0x0<<25); // 800MHz

*/

/*

    //ARMCLK Ratio=(ARMDIV+1),
    //HCLKRatio=(PREDIV+1)*(HCLKDIV+1)
    CLKDIV0_OFS =   (1<<0)|   // HCLKDIV = 1 
                    (0<<2)|   // PCLK = HCLK/2
                    (1<<3)|   // HCLKx1_2(SSMC) =  HCLK/2
                    (0x1<<4)| // PREDIV HCLK = 2
                    (0x1<<9); // ARMDIV = 1 

    //EPLL
    CLKDIV1_OFS =   (0x0<<4)| // USBHOSTDIV = 0+1
                    (0x3<<6)| // HSMMCDIV_1 = 3+1
                    (0x0<<0)| // UART clock divider ratio, ratio = (UARTDIV + 1)
                    (0x0<<12)| // I2S0 clock divider ratio, ratio = (I2SDIV_0 + 1)
                    (0x0<<16)| // Display controller clock divider ratio,ratio = (DISPDIV + 1)
                    (0x0<<24); // HS-SPI clock divider ratio, ratio = (SPIDIV +1)
    
    CLKDIV2_OFS =   (0x0<<0)| // HS-SPI0 clock divider ratio(MPLL), ratio = (SPIDIV_1 +1)
                    (0x3<<6); // HSMMC_0 clock divider ratio(EPLL), ratio = (HSMMCDIV_1 + 1)

    //MDIV=32,PDIV=1,SDIV=2,Fout=((MDIV+(KDIV/2^16))*Fin)/(PDIV*2^SDIV),KDIV=0
    EPLLCON_OFS =   (4<<0)|   //S
                    (2<<8)|   //P
                    (60<<16)| //M
                    (0x0<<24)|(0x0<<25);  // 22.5MHz


    //MDIV=400,PDIV=3,SDIV=1,Fout=(MDIV*Fin)/(PDIV*2^SDIV)
    MPLLCON_OFS =   (2<<0)|    //S
                    (4<<5)|    //P
                    (320<<14)| //M
                    (0x0<<24)|(0x0<<25); // 240MHz
*/
    CLKSRC_OFS = (1<<4)|(1<<6);



}


void dram_init()
{

    volatile uint32_t tmpv = 0;
    BANKCFG =   (1 << 0)|   //16bit BW
                (0b001 << 1)| //DDR2
                (0b01 << 4)| 
                (0b01 << 6)|
                (0b10 << 8)|
                (0b10 << 11)|
                (0b10 << 14)|
                (0b10 << 17)
                ;
    //44000050 
    BANKCON1 = 0x44000050;
    //BANKCON2 = 0x005D0035;
    //BANKCON2 = (6<<20)+(13<<16)+(3<<4)+(2<<2)+(2<<0);
    BANKCON2 = (5<<20)+(12<<16)+(3<<4)+(2<<2)+(2<<0);
//    BANKCON3 = 0x40400030;

    // issue a PALL(pre-charge all) command
    
    tmpv = BANKCON1;
    tmpv &= ~(3);
    tmpv |= 1;
    BANKCON1 = tmpv;

    // issue an EMRS(extern mode register) command to EMR(2)
    tmpv = BANKCON3;
    tmpv &= 0xFFFF;
    tmpv |= (2<<30);
    BANKCON3 = tmpv;
    BANKCON1 |= 3;

    // issue an EMRS(extern mode register) command to EMR(3)
    tmpv = BANKCON3;
    tmpv &= 0xFFFF;
    tmpv |= (3<<30);
    BANKCON3 = tmpv;
    BANKCON1 |= 3;

    // issue an EMRS to enable DLL and RDQS, nDQS, ODT disable
    tmpv = BANKCON3;
    tmpv &= 0x0000FFFF;
    tmpv |= (0x1<<30)+(0<<28)+(0<<27)+(1<<26)+ \
                             (7<<23)+(0<<19)+(0<<22)+(0<<18)+\
                             (0x0<<17)+(0<<16);
    BANKCON3 = tmpv;
    BANKCON1 |= 3;

    // issue a mode register set command for DLL reset 
    tmpv = BANKCON3;
    tmpv &= 0xFFFF0000;
    tmpv |= (0x1<<9)+(1<<8)+(0<<7)+(3<<4);
    BANKCON3 = tmpv;
    tmpv = BANKCON1;
    tmpv &= ~(3);
    tmpv |= 2;
    BANKCON1 = tmpv;

    // Issue a PALL(pre-charge all) command	
    tmpv = BANKCON1;
    tmpv &= ~(3);
    tmpv |= 1;
    BANKCON1 = tmpv;

    // Issue 2 or more auto-refresh commands
    REFRESH = 0x20;

    // Issue a MRS command with LOW to A8 to initialize device operation
    tmpv = BANKCON3;
    tmpv &= 0xFFFF0000;
    tmpv |= (0x1<<9)+(0<<8)+(0<<7)+(3<<4);
    BANKCON3 = tmpv;
    tmpv = BANKCON1;
    tmpv &= ~(3);
    tmpv |= 2;
    BANKCON1 = tmpv;

    // Wait 200 clock, execute OCD Calibration
    for(int i=300;i>0;i--);

    // Issue a EMRS1 command to over OCD Mode Calibration
    tmpv = BANKCON3;
    tmpv &= 0x0000FFFF;
    tmpv |= (0x1<<30)+(0<<27)+(1<<26)+ \
			(0<<23)+(0<<19)+(0<<22)+(0<<18)+ \
			(0x0<<17)+(0<<16);
    BANKCON3 = tmpv;
    BANKCON1 |= 3;

    REFRESH = 880;

    BANKCON1 &= ~(3);
}


static uint32_t _randSeed = 1;
void _randSetSeed(uint32_t seed)
{
  _randSeed = seed;
}


uint32_t _rand(void)
{
    uint32_t value;
    //Use a linear congruential generator (LCG) to update the state of the PRNG
    _randSeed *= 1103515245;
    _randSeed += 12345;
    value = (_randSeed >> 16) & 0x07FF;
    _randSeed *= 1103515245;
    _randSeed += 12345;
    value <<= 10;
    value |= (_randSeed >> 16) & 0x03FF;
    _randSeed *= 1103515245;
    _randSeed += 12345;
    value <<= 10;
    value |= (_randSeed >> 16) & 0x03FF;
    //Return the random value
    return value;
}



void memtest(uint32_t *base)
{
    #define TEST_SZ (1048576 * 64 / 4)
    #define STEP (16 * 1024 / 4)
    volatile uint32_t *ramBase = base;// (uint32_t *)0x30000000;
    _randSetSeed(114514);
    for(int i = 0; i < TEST_SZ;i += STEP)
    {
        if(i % (1048576/4) == 0)
            uart1_printf("MEM CHECK: Writing at 0x%08x\r\n", &ramBase[i]);
        ramBase[i] = _rand();
    }

    _randSetSeed(114514);
    for(int i = 0; i < TEST_SZ;i += STEP)
    {
        
        if(i % (1048576/4) == 0)
            uart1_printf("MEM CHECK: Reading at 0x%08x\r\n", &ramBase[i]);
        uint32_t testVal = _rand();
        if(ramBase[i] != testVal)
        {
            uart1_printf("MEM ERROR:%x == %x,at:%x\r\n", ramBase[i] ,testVal, &ramBase[i]);
            for(;;);
            //break;
        }
        ramBase[i] = 0;
    }

    uart1_printf("mem ok\r\n");

}

void PrepareATAGS()
{

    params->hdr.tag = ATAG_CORE;  /*0x54410001，标识是起始tag的参数*/
	params->hdr.size = tag_size (tag_core);
 
	params->u.core.flags = 0;
	params->u.core.pagesize = 0;
	params->u.core.rootdev = 0;
	params = tag_next (params);

	params->hdr.tag = ATAG_MEM;  /*0x54410002*/
	params->hdr.size = tag_size (tag_mem32);
	params->u.mem.start = 0x30000000; /*内存其实地址*/
	params->u.mem.size = 64*1024*1024; //内存大小为64MB
	params = tag_next (params);

	params->hdr.tag = ATAG_MEM;  /*0x54410002*/
	params->hdr.size = tag_size (tag_mem32);
	params->u.mem.start = 0x38000000; /*内存其实地址*/
	params->u.mem.size = 64*1024*1024; //内存大小为64MB
	params = tag_next (params);

    
	char *p;
	/* eat leading white space */
	for (p = cmdline; *p == ' '; p++);
	params->hdr.tag = ATAG_CMDLINE;  /*0x54410009*/
	params->hdr.size =
		(sizeof(struct tag_header) + strlen(p));
	strcpy(params->u.cmdline.cmdline, p);
    uart1_printf("cmdline len:%d\r\n",params->hdr.size);
	params = tag_next (params);


	params->hdr.tag = ATAG_NONE; /*0x00000000*/
	params->hdr.size = 0;

    uart1_printf("atagsz:%d\r\n", (uint32_t)params - (uint32_t)params_dat);
}


// s3c2450 AT070TN 7.0"    (800x480)
/*
#define VBPD	    	(23)	
#define VFPD		    (23)	
#define VSPW		    (23)

#define HBPD		    (46)
#define HFPD		    (46)	
#define HSPW		    (46)	*/

#define VBPD	    	(23)	
#define VFPD		    (22)	
#define VSPW		    (23)

#define HBPD		    (46)
#define HFPD		    (100)	
#define HSPW		    (20)	

#define FRAME_RATE	30
#define	LCD_XSIZE	800
#define	LCD_YSIZE	480
#define	LCD_BPP		16
#define	LCD_ROTATE	0

//* VIDCON0	

#define	VIDOUT		(0)
#define	L1_DATA16	(4)
#define	L0_DATA16	(4)
#define	PNRMODE		(0)	
#define	CLKVALUP	(1)
#define	CLKVAL_F	(6)
#define	CLKDIR		(1)
#define	CLKSEL_F	(0)


//* VIDCON1
#define VCLK_INVERTED			(0)
#define HSYNC_INVERTED			(1)
#define VSYNC_INVERTED			(1)
#define VDEN_INVERTED			(0)

//* WINCON1to4
#if(LCD_BPP==16)
#define BITSWP		(0)	//shift on basis of half-word swap
#define BYTSWP		(0)	//shift on basis of half-word swap
#define HAWSWP		(1)	//shift on basis of half-word swap
#endif

#if(LCD_BPP==24)
#define BITSWP		(0)	//shift on basis of half-word swap
#define BYTSWP		(0)	//shift on basis of half-word swap
#define HAWSWP		(0)	//shift on basis of half-word swap
#endif


#define WINCONx_4WORD_BURST			(2)
#define WINCONx_8WORD_BURST			(1)
#define WINCONx_16WORD_BURST		(0)
#define WINCONx_PLANE_BLENDING		(0)
#define WINCONx_PIXEL_BLENDING		(1)
#define WINCONx_1BPP_PALLET			(0)
#define WINCONx_2BPP_PALLET			(1)
#define WINCONx_4BPP_PALLET			(2)
#define WINCONx_8BPP_PALLET			(3)
#define WINCONx_8BPP_NO_PALLET		(4)
#define WINCONx_16BPP_565			(5)
#define WINCONx_16BPP_A555			(6)
#define WINCONx_16BPP_1555			(7)
#define WINCONx_18BPP_666			(8)
#define WINCONx_18BPP_A665			(9)
#define WINCONx_19BPP_A666			(10)
#define WINCONx_24BPP_888			(11)
#define WINCONx_24BPP_A887			(12)
#define WINCONx_25BPP_A888			(13)
#define WINCONx_ALPHA_MODE_0		(0)
#define WINCONx_ALPHA_MODE_1		(1)

#if	(LCD_BPP==16)
#define	LCD_COLOR	uint16_t
#endif

#if	(LCD_BPP==24)
#define	LCD_COLOR	uint32_t
#endif

#define	LCD_BUF_SIZE	(LCD_XSIZE*LCD_YSIZE*sizeof(LCD_COLOR))

#define LCD_BUF_PA_BASE  ((LCD_COLOR *)0x38000000)

//* VIDWxADD2
//bit shift
//#define VIDWxADD2_OFFSET_SIZE_S		(13)
//#define VIDWxADD2_PAGE_WIDTH_S		(0)
//static	LCD_COLOR LCD_Buffer[LCD_XSIZE*LCD_YSIZE];

LCD_REG *lcd = (LCD_REG *)LCD_REG_PA_BASE;
void lcd_init()
{

    int x,y,m,n;
	uint8_t pagewidth_in_byte=0,offsize_in_byte=0;	
	uint8_t clkval=0;
	uint16_t hsync_cnt,vclk_cnt;
	uint16_t lcd_horizon_value,lcd_line_value;
	uint8_t lcd_vbpd,lcd_vfpd,lcd_vspw,lcd_hbpd,lcd_hfpd,lcd_hspw;
	uint8_t lcd_frame_rate;	
	int i;


    gpio->rGPBCON &= ~(3 << (3*2)); //set output
    gpio->rGPBCON |= (1 << (3*2)); //set output
    gpio->rGPBDAT |= 0b1000; //GPB3 = LCD Backlight
    


    gpio->rMISCCR |= (1<<28);  // select LCD controller for TFT lcd controller
	//gpio->rGPCUDP   = 0xAAAAAAAA;
	gpio->rGPCCON   = 0xAAAAAAAA;
	//gpio->rGPDUDP   = 0xAAAAAAAA;
	gpio->rGPDCON   = 0xAAAAAAAA; 
	//gpio->rGPLCON = gpio->rGPLCON & ~(0x3ff<<20) | (0x1<< 28) | (0x1<< 26) | (0x1<< 24) | (0x1<< 22) | (0x1<< 20);
	//gpio->rGPLDAT |= (0x1f<<10);

	lcd_horizon_value = LCD_XSIZE;
	lcd_line_value = LCD_YSIZE;
	lcd_vbpd = VBPD;
	lcd_vfpd = VFPD;
	lcd_vspw = VSPW;
	lcd_hbpd = HBPD;
	lcd_hfpd = HFPD;
	lcd_hspw = HSPW;
	lcd_frame_rate = FRAME_RATE;

	pagewidth_in_byte = lcd_horizon_value/8*16;		
	offsize_in_byte = 0;
	
	hsync_cnt 	= (lcd_vbpd+lcd_vfpd+lcd_vspw+lcd_line_value);
	vclk_cnt  	= (lcd_hbpd+lcd_hfpd+lcd_hspw+lcd_horizon_value);
	//clkval = (U8)(((float)CPU_GetHclkHZ()/(float)(hsync_cnt*vclk_cnt*lcd_frame_rate*2))+0.5)-1;	
	clkval		= 1;	


	lcd->rWINCON0 &= ~0x01;
	lcd->rWINCON1 &= ~0x01;
	
	lcd->rVIDCON0 &= (~3); // ENVID Off using Per Frame method

	lcd->rVIDCON0 = (VIDOUT<<22)|(PNRMODE<<13)|(CLKVALUP<<12)|(clkval<<6)|(0<<5)|(CLKDIR<<4)|(CLKSEL_F<<2)|(0<<0);
  
	
	lcd->rVIDCON1 = (HSYNC_INVERTED<<6)|(VSYNC_INVERTED<<5);
    //(VCLK_INVERTED<<7)|(HSYNC_INVERTED<<6)|(VSYNC_INVERTED<<5)|(VDEN_INVERTED<<4);

	lcd->rVIDTCON0 = ((lcd_vbpd-1)<<16)|((lcd_vfpd-1)<<8)|(lcd_vspw-1);
	lcd->rVIDTCON1 = ((lcd_hbpd-1)<<16)|((lcd_hfpd-1)<<8)|(lcd_hspw-1);
	lcd->rVIDTCON2 = ((lcd_line_value-1)<<11)|(lcd_horizon_value-1);

	#if(LCD_BPP==16)
	lcd->rWINCON0 = (BITSWP<<18)|(BYTSWP<<17)|(HAWSWP<<16)|(WINCONx_16WORD_BURST<<9)|(WINCONx_16BPP_565<<2); // 16word burst, 16bpp, 
	#endif
	
	#if(LCD_BPP==24)    //R G B
	lcd->rWINCON0 = (BITSWP<<18)|(BYTSWP<<17)|(HAWSWP<<16)|(WINCONx_16WORD_BURST<<9)|(WINCONx_24BPP_888<<2); // 16word burst, 24bpp, 
	#endif
	
	lcd->rVIDOSD0A = (0<<11)|(0);
	lcd->rVIDOSD0B = (lcd_horizon_value-1)<<11|(lcd_line_value-1);	
	
	lcd->rVIDW00ADD0B0 = (uint32_t)LCD_BUF_PA_BASE;		
	lcd->rVIDW00ADD1B0 = (uint32_t)LCD_BUF_PA_BASE + LCD_BUF_SIZE;
	lcd->rVIDW00ADD2B0 = (offsize_in_byte<<13)|(LCD_XSIZE*sizeof(LCD_COLOR));
	
	//lcd->rDITHMODE = (1<<5)|(1<<3)|(1<<1)|(1<<0);
	lcd->rDITHMODE = 0;
    //rDITHMODE = 0;
	
	lcd->rWINCON0 |= 0x1;
	lcd->rVIDCON0 |= (1<<5)|0x3;    //



    for(y = 0; y < 480; y++)
    for(x = 0; x < 800; x++)
    {
        {
            //m = x/100;
            m = x/50;
            #if(LCD_BPP==16)
                //LCD_BUF_PA_BASE[x+y*800] = (((m&1)*0b11111)<<0) | (((m&2)*0b11111)<<5) | (((m&4)*0b11111)<<10);
                //LCD_BUF_PA_BASE[x+y*800] = (((m&1)*0b11111)<<0) | (((m&2)*0b111111)<<5) | (((m&4)*0b11111)<<11);
                if(m < 16)
                {
                    LCD_BUF_PA_BASE[x+y*800] = 1 << m;
                }
                if(x < 400)
                {
                   // LCD_BUF_PA_BASE[x+y*800] = 0b1111110111110111;
                }else{
                    //LCD_BUF_PA_BASE[x+y*800] = 0xFFFF;
                }
            #endif
            #if(LCD_BPP==24)
                LCD_BUF_PA_BASE[x+y*800] = (((m&1)*0xFF)<<0) | (((m&2)*0xFF)<<8) | (((m&4)*0xFF)<<16);
            #endif
            //LCD_BUF_PA_BASE[x+y*800] = x % 0xff;
        }
    }


}

void delay()
{
    uint32_t volatile *s = (uint32_t volatile *)0x38000000;
    *s = 0;
    while(*s < 0xFFF00000)
    {
        *s++;
    }

}

void start_linux()
{

    uint8_t *ddram_base = (uint8_t *)0x30000000;
    uint8_t *load_base = (uint8_t *)0x30008000;
    
    uint8_t *dtb_src = &load_base[(16384 - 1)*512];

    bool res = CopyMovitoMem(1, (10*1048576)/(512), (uint32_t *)load_base, 0);
    uart1_printf("CopyTest1:%d\r\n", res);
    if(res)
    {

        for(int i = 0; i < 512; i ++)
        {
            uart1_printf("%02x ", load_base[i]);
        }
        uart1_printf("\r\ndtb:\r\n");


        memcpy(ddram_base, dtb_src, 16384);

        for(int i = 0; i < 512; i ++)
        {
            uart1_printf("%02x ", ddram_base[i]);
        }
        uart1_printf("\r\n");

    }

    uart1_printf("Starting Linux...\r\n");


    //lcd->rVIDCON0 &= ~(0x3);

    //((void(*)(uint32_t,uint32_t,uint32_t*))(0x30008000))(0, 0x695, (uint32_t *)ddram_base);

    PrepareATAGS();
    ((void(*)(uint32_t,uint32_t,uint32_t*))(0x30008000))(0, 0x695, (uint32_t *)params_dat);

}

#define GPIO_COL  gpio->rGPKDAT
#define GPIO_ROW  gpio->rGPGDAT

uint32_t scan_keyboard()
{
    //GPIO_COL = ~1;

    for(int col=0;col<16;col++)
    {
        GPIO_COL = ~(1<<col);
        delay();

        for(int row = 0; row <8;row++)
        {
            if(!((GPIO_ROW >> row) & 1))
            {
                uart1_printf("K:row:%d  col:%d\r\n",   row, col);
            }
        }

        
       
        
    }
}

volatile void _boot() __attribute__((naked));
volatile void _boot(){
	

    WT_BASE = 0; //turn off watch dog

    gpio->rGPHCON &= ~((3<<(4*2)));
    gpio->rGPHCON |= ((1<<(4*2))); //set output
    gpio->rGPHDAT |= (1<<4); //GPH4 = power on


	for(char *i = (char *)&__bss_start; i < (char *)&__bss_end; i++){
		*i = 0;		//clear bss
	}

    __asm volatile("mrs r1, cpsr_all");
    __asm volatile("orr r1, r1, #0xc0");
    __asm volatile("msr cpsr_all, r1");	//Disable interrupt
 

    clock_init();

    gpio->rGPHCON &= ~((3<<(2*2))|(3<<(3*2))); //set gpio for uart1
    gpio->rGPHCON |= (2<<(2*2))|(2<<(3*2));

    uart1->rULCON = 0x3;
    uart1->rUCON = 0x5 ;
    uart1->rUFCON = 0x7;
    uart1->rUMCON = 0;
    uart1->rUBRDIV = (CPU_GetPclkHZ()/(16*115200))-1;
    uart1->rUDIVSLOT = 0x0888;

    // uart0->rULCON = 0x3;
    // uart0->rUCON = 0x5 ;
    // uart0->rUFCON = 0x7;
    // uart0->rUMCON = 0;
    // uart0->rUBRDIV = (CPU_GetPclkHZ()/(16*115200))-1;
    // uart0->rUDIVSLOT = 0x0888;

    uart1_printf("Starting Tinyloader...\r\n");
    uart1_printf("PCLK:%d MHz, HCLK:%d MHz, FCLK:%d MHz\r\n", 
                CPU_GetPclkHZ()/1000000, CPU_GetHclkHZ()/1000000, CPU_GetFclkHZ()/1000000);

    dram_init();

    memtest((uint32_t *)0x30000000);
    memtest((uint32_t *)0x38000000);

    uart1_printf("SDCardBlocks:%d, SDInfo:0x%x \r\n",globalBlockSizeHide,globalSDHCInfoBit);

    lcd_init();




    // start_linux();

    //gpio->rGPGUDP = 0xAAAAAAAA;
    //*timcon = (6<<5) | 1;

    /*
    gpio->rGPGCON = 0x5555; // output
    gpio->rGPGDAT = 0;
    gpio->rGPGUDP = 0xAAAA; //pull up

    
    gpio->rGPKCON = 0;
    gpio->rGPKUDP = 0x55555555;
    */

    gpio->rGPGCON = 0; // input
    gpio->rGPGDAT = 0xFFFF;
    gpio->rGPGUDP = 0xAAAA; //pull up

    
    gpio->rGPKCON = 0x55555555; // output
    gpio->rGPKDAT = 0;
    gpio->rGPKUDP = 0x55555555; // pull down

    //gpio->rGPFCON = 0;
    //gpio->rGPMCON = 0;
    
    gpio->rGPFUDP = 0xAAAA; //pull up
    //gpio->rGPLUDP = 0xAAAAAAAA; //pull up

    start_linux();
 
    for(;;)
    {
        //uart1_printf("GPC:%08x\r\n", gpio->rGPCDAT);
        //uart1_printf("GPD:%08x\r\n", gpio->rGPDDAT);
        //uart1_printf("GPIOK 0-16:");
        /*
        for(int i = 0; i <8;i++)
        {
            //if(!((gpio->rGPGDAT >> i) & 1))
            //    uart1_printf("G:%d\n", i);
            uart1_printf("%d ",(gpio->rGPGDAT >> i) & 1);
        }
        uart1_printf("\r\n");*/

        /*
        for(int i = 0; i <16;i++)
        {
            //if(!((gpio->rGPKDAT >> i) & 1))
            //    uart1_printf("K:%d\n", i);
            uart1_printf("%d ",(gpio->rGPKDAT >> i) & 1);
        }
        uart1_printf("\r\n");*/
        
        //uart1_printf("GPF:%x\r\n",gpio->rGPFDAT);
        //uart1_printf("GPM:%x\r\n",gpio->rGPMDAT);

        delay();
        scan_keyboard();
        //uart1->rUTXH = 0x34;
    }

}



