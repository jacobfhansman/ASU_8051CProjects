#include<REG52.H>
unsigned char code SevSegPatterns[16] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F, 0x77, 0x7C, 0x39, 0x5E, 0x79, 0x71};
sbit DIS0 = P1^0;
sbit DIS1 = P1^1;
sbit DIS2 = P1^2;
sbit DIS3 = P1^3;
unsigned char i = 0;
main(){
	IT1 = 1;		//P3.3 edge
	IT0 = 0;		//P3.2 level
	DIS0 = 1;
	DIS1 = 0;
	DIS2 = 0;
	DIS3 = 0;
	P0 = ~SevSegPatterns[0];
	IE = 0x85; //Global enable, enable EI1/EI0
	while(1);
}

void IE0ISR(void) interrupt 0{
	i++;
	if (i==16){
		i = 0;}
	P0 = ~SevSegPatterns[i];
}


void IE1ISR(void) interrupt 2{
	i++;
	if (i==16){
		i = 0;}
	P0 = ~SevSegPatterns[i];
}

