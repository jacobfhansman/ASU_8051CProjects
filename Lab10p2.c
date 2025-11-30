#include <REG52.H>
unsigned char bdata character;
sbit char7 = character^7;
sbit char6 = character^6;
sbit char5 = character^5;
sbit char4 = character^4;
sbit char3 = character^3;
sbit char2 = character^2;
sbit char1 = character^1;
sbit char0 = character^0;
bit parity;
bit parity_error;

void inchar(void);
void outchr(void);

main(){
	unsigned char key = 0;
	SCON = 0x52;
	TMOD = 0x20;
	TH1 = -3;
	TR1 = 1;
	PCON = PCON & 0x7F;
	while(1){
		inchar();
		key = character;
		if (key >= 0x61 && key <= 0x7A)
		{
			key = key - 0x20;
			character = key;
			outchr();
		}
		else
		{
			outchr();
		}
	}
}

//function: outchr
//outputs the inputted character to SBUF
//inputs: none
//outputs: none
void outchr(void){
	parity = ~(char6^char5^char4^char3^char2^char1^char0);
	char7 = parity;
	while(!TI);
	TI = 0;
	SBUF = character;
	char7 = 0;
}

//function: inchr
//takes in the key press in SBUF and stores in character
//inputs: none
//outputs: none
void inchar(void){
	while(!RI);
	RI = 0;
	character = SBUF;
	parity_error = ~(char7^char6^char5^char4^char3^char2^char1^char0);
	char7 = 0;
}

