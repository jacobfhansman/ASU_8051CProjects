#include<REG52.H>
unsigned char bdata character;
sbit char0 = character^0;
sbit char1 = character^1;
sbit char2 = character^2;
sbit char3 = character^3;
sbit char4 = character^4;
sbit char5 = character^5;
sbit char6 = character^6;
sbit char7 = character^7;
bit parity;
bit flag1;
bit flag2;
bit flag3;
main(){
	TMOD = 0x20;
	TH1 = -3;
	SCON = 0x50;
	PCON = PCON & 0x7F;
	TR1 = 1;
	IE = 0x90;
	while(1);
}

void SPISR(void) interrupt 4{
	if(RI == 1){
		RI = 0;
		character = SBUF;
		char7 = 0;
//		parity = ~(char0^char1^char2^char3^char4^char5^char6);
//		char7 = parity;
//		TI = 0;
//		SBUF = character;
//		char7 = 0;

		if(flag1 && flag2 && !flag3){
			if(character == 0x63){
				character = 0x2A;
				parity = ~(char0^char1^char2^char3^char4^char5^char6);
				char7 = parity;
				TI = 0;
				SBUF = character;
				char7 = 0;
				flag1 = 0;
				flag2 = 0;}
			else{
				flag1 = 0;
				flag2 = 0;
				flag3 = 0;}
			}

		if(flag1 && !flag2 && character != 0x61){
			if(character == 0x62){
				flag2 = 1;}
			else{
				flag1 = 0;
				flag2 = 0;
				flag3 = 0;}
			}

		if(!flag1 || character == 0x61){ // aabc
			if(character == 0x61){
				flag1 = 1;}
			else{
				flag1 = 0;
				flag2 = 0;
				flag3 = 0;}
			}
		}

	else{
		TI = 0;}
}