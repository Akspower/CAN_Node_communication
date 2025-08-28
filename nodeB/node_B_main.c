/*main_nodeB_interrupt.c*/

#include <LPC21xx.H>

#include "header.h"

#define LED1 (1<<17) //HL

#define LED2 (1<<18) //R IND
#define LED3 (1<<19)  // L INDI

CAN1 r1;

u8 flag;
int op;

main(){	

	can1_init();

	uart0_init(9600);

	config_vic_for_can1();

	IODIR0|=LED1|LED2|LED3;
	IOSET0|=LED1|LED2|LED3;

	//uart0_tx_string("in nodeB\r\n");

	while(1){

		//can1_rx(&r1);

		if(flag==1){

			flag=0;//for next frame

			//uart0_tx_string("isr is executed\r\n");

		switch(op){

			case 0x10: IOCLR0=LED1;
			uart0_tx_string("\r\nHead_Light On\n");
			delay_ms(50);
			//flag=1;
			 break;
			

			case 0x11: IOSET0=LED1;
			uart0_tx_string("\r\nHead_Light Off\n");
			delay_ms(50);
			//flag=1;
			 break;
			case 0x12:uart0_tx_string("\r\nLeft Indicator on\n");
			delay_ms(50);
			while(op==0x12)
			{
			  IOCLR0=LED2;
			  delay_ms(50);
			  IOSET0=LED2;
			  delay_ms(50);
			
			}
			break;
			case 0x13:
			IOSET0=LED2;
			uart0_tx_string("\r\nleft indicator off\r\n");
			//flag=1;
			break; 

			case 0x14:uart0_tx_string("\r\nRight Indicator on\n");
			delay_ms(50); 
			while(op==0x14)
			{
			  IOCLR0=LED3;
			  delay_ms(50);
			  IOSET0=LED3;
			  delay_ms(50);
			
			}
			break;
			case 0x15:
			IOSET0=LED3;
			uart0_tx_string("\r\nRight Indicator off\r\n");
			//flag=1;
			break; 
			
			 
		

		}

	}

	}

}


