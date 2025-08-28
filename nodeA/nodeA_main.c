#include <LPC21xx.H>
#include "header.h"
int h_light=0;
int l_indi=0;
int r_indi=0;
CAN1 v1;
main()
{
//int flag1=0;

	can1_init();
	

	v1.id=0x501;//range of 11bits id: 0-7ff

	v1.dlc=1;

  v1.rtr=0;

  v1.byteA=0;

  v1.byteB=0;

eint_init();
uart0_init(9600);

while(1)
{
uart0_tx_string("q\n");

 }

}

