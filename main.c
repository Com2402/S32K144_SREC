/*!
** Copyright 2020 NXP
** @file main.c
** @brief
**         Main module.
**         This module contains user's application code.
*/
/*!
**  @addtogroup main_module main module documentation
**  @{
*/
/* MODULE main */


/* Including necessary configuration files. */
#include "sdk_project_config.h"
#include "S32K144.h"
#include "queue.h"
#include "srec_line.h"
#include "srec_parser.h"
#include <stdio.h>
volatile int exit_code = 0;
uint32_t baud = 0;
static uint8_t rxBuf[128];
static volatile Queue_t rxQueue;
static char lineBuf[128];
static SrecLineCtx_t lineCtx;

void LPUART1_Init(void)
{
    /*1. Enable Clock Port C*/
    PCC->PCCn[PCC_PORTC_INDEX] |= PCC_PCCn_CGC_MASK;

    /*2. Configure LPUART1 Pins*/
    PORTC->PCR[6] = PORT_PCR_MUX(2);  //RX
    PORTC->PCR[7] = PORT_PCR_MUX(2);  //TX

    /*3. Enable and Configure SIRC*/
    SCG->SIRCCSR &= ~SCG_SIRCCSR_SIRCEN_MASK;
    while ((SCG->SIRCCSR & SCG_SIRCCSR_SIRCVLD_MASK) != 0U);
    SCG->SIRCCFG = SCG_SIRCCFG_RANGE(1);
    SCG->SIRCDIV = SCG_SIRCDIV_SIRCDIV2(1);
    SCG->SIRCCSR |= SCG_SIRCCSR_SIRCEN_MASK;
    while ((SCG->SIRCCSR & SCG_SIRCCSR_SIRCVLD_MASK) == 0U);

    /*4. Enable clock for LPUART1*/
    PCC->PCCn[PCC_LPUART1_INDEX] &= ~PCC_PCCn_CGC_MASK;  // Disable LPUART1 trước
    PCC->PCCn[PCC_LPUART1_INDEX] |= PCC_PCCn_PCS(2)      // SIRC
                                  | PCC_PCCn_CGC_MASK;   // Enable clock

    /*5. Disable TX/RX trước khi config*/
    LPUART1->CTRL = 0x00000000;  // Disable

    /*6. Configure BAUD register*/
    LPUART1->BAUD &= ~(LPUART_BAUD_M10_MASK | LPUART_BAUD_SBNS_MASK);
    LPUART1->STAT &= ~(LPUART_STAT_MSBF_MASK | LPUART_STAT_RXINV_MASK);

    /*7. Set Baudrate */
    baud = LPUART1->BAUD;
    baud &= ~(LPUART_BAUD_OSR_MASK | LPUART_BAUD_SBR_MASK);
    baud |= LPUART_BAUD_OSR(9);
    baud |= LPUART_BAUD_SBR(7);

    LPUART1->BAUD = baud;

    /*8. Configure: 8-bit data, No parity*/
    LPUART1->CTRL &= ~(LPUART_CTRL_M_MASK | LPUART_CTRL_PE_MASK);

    /*9. Enable TX and RX*/
    LPUART1->CTRL |= (LPUART_CTRL_TE_MASK | LPUART_CTRL_RE_MASK);
}

void LPUART1_EnableRxInterrupt(void){

	LPUART1->CTRL |= LPUART_CTRL_RIE_MASK;

	S32_NVIC->IP[LPUART1_RxTx_IRQn] = (2 << 4);

	S32_NVIC->ISER[LPUART1_RxTx_IRQn / 32] = (1UL << (LPUART1_RxTx_IRQn % 32));
}


void LPUART1_RxTx_IRQHandler(void)
{
    if (LPUART1->STAT & LPUART_STAT_RDRF_MASK)
    {
        uint8_t ch = (uint8_t)LPUART1->DATA;

        switch (state)
        {
        case S32_WAIT_START:
            if (ch == 'S') {
                Queue_Push(&rxQueue, ch);
                state = S32_GOT_S;
            }
            break;

        case S32_GOT_S:
            if (ch >= '0' && ch <= '9') {
                Queue_Push(&rxQueue, ch);
                state = S32_GOT_DATA;
            } else {
                state = S32_IGNORE_DATA;
            }
            break;

        case S32_GOT_DATA:
            Queue_Push(&rxQueue, ch);

            if (ch == '\n' || ch == '\r') {
                state = S32_WAIT_START;
            }
            break;

        case S32_IGNORE_DATA:
            if (ch == '\n' || ch == '\r') {
                state = S32_WAIT_START;
            }
            break;
        }
    }
}


void LPUART1_Transmit_Char(char c)
{

    while (!(LPUART1->STAT & LPUART_STAT_TDRE_MASK));

    LPUART1->DATA = c;
}

void LPUART1_Transmit_String(const char *str)
{
    while (*str != '\0') {
        LPUART1_Transmit_Char(*str);
        str++;
    }
}


int main(void)
{
	//uint8_t ch;
	//static uint32_t lastPushFailCount = 0;
    LPUART1_Init();
    //LPUART1_Transmit_String("Hello World");
    Queue_Init(&rxQueue, rxBuf, sizeof(rxBuf));
    SrecLine_Init(&lineCtx, lineBuf, sizeof(lineBuf));
    LPUART1_EnableRxInterrupt();

//    while (1)
//    {
//    	if (Queue_Pop(&rxQueue, &ch))
//    	    {
//    	        LPUART1_Transmit_Char(ch);
//    	    }
////        for (volatile int i = 0; i < 10000000; i++);
////        LPUART1_Transmit_String("Hello World");
//    }
    while (1)
       {
           uint8_t ch;
//           if (pushFailCount != lastPushFailCount) {
//                 char buf[64];
//                 sprintf(buf, "Queue full count: %lu\r\n", pushFailCount);
//                 LPUART1_Transmit_String(buf);
//                 lastPushFailCount = pushFailCount;
//             }

           if (Queue_Pop(&rxQueue, &ch))
           {
               LineStatus_t st = SrecLine_Feed(&lineCtx, ch);

               if (st == LINE_READY)
               {
            	   SrecStatus_t ps = Srec_ParseLine(lineBuf);

            	   if (ps == SREC_OK)
            	         LPUART1_Transmit_String(">>\r\n");
            	   else {
            	         LPUART1_Transmit_String("Error\r\n");
            	       // while (1);
            	    }
            	    SrecLine_Init(&lineCtx, lineBuf, sizeof(lineBuf));

                   //LPUART1_Transmit_String("LINE OK\r\n");

               }
               else if (st == LINE_ERROR)
               {
                   LPUART1_Transmit_String("LINE ERROR\r\n");
                   while(1);
               }
           }
       }
}

