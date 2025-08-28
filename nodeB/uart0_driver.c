#include<lpc21xx.h>

#include"header.h"

void uart0_init(unsigned int baud)

{

// Set the PCLK values for VPBDIV=(0,1,2,3)

int a[]={15, 60,30,0,15};

int pclk, result;

//calculate PCLK (peripheral clock)

pclk=a[VPBDIV]*1000000;

//calculate baud rate

result=pclk/(16*baud);


PINSEL0|=0X5; // TxD0(P0.0), RxD0(P0.1)


U0LCR=0X83;//8bit word length select, 1stop bit, parity disabled

						// unlock baud rate

U0DLL= result &0xff; // Extract lower 8bits

U0DLM= result >>8 &0xff;//Extract Higher 8bits


U0LCR=0X3;//8bit word length select, 1stop bit, parity disabled

						//lock baud rate

}


// Transmit data 

#define THRE (U0LSR>>5&1)

void uart0_tx(unsigned char data)

{

  U0THR=data; // load data into U0THR Register

	while(THRE==0); // loop run until THRE flag becomes 1.

}	





#define RDR (U0LSR&1)

unsigned char  uart0_rx(void)

{

	while(RDR==0); // loop run until RDR Flag becomes 1

	return U0RBR; // return Received string 

}


void uart0_tx_string(u8 *ptr)

{

while(*ptr!=0)

{

uart0_tx(*ptr);

ptr++;

}

}


void uart0_binary(int num)

{

int pos, temp;

for(pos=7;pos>=0;pos--)

{

temp=(num>>pos&1);

uart0_tx(temp+48);

}

}


#include <stdio.h>

void uart0_integer(s32 num){

	u8 arr[10];

	sprintf((char*)arr,"%d",num);

	uart0_tx_string(arr);

}
