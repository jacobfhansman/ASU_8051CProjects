#include <REG52.H>
#define count -35000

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
bit flag;
unsigned char bdata readval;
unsigned char bdata portMatrix[8] = {0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87};
sbit pin0 = readval^0;
sbit pin1 = readval^1;
sbit pin2 = readval^2;
sbit pin3 = readval^3;

void delay(void);
void outchr(void);
signed char HIGH(signed int);
signed char LOW(signed int);

main(){
	unsigned char matrixP0[4][4] = {{0xEE, 0xED, 0xEB, 0xE7},
																	{0xDE, 0xDD, 0xDB, 0xD7},
																	{0xBE, 0xBD, 0xBB, 0xB7},
																	{0x7E, 0x7D, 0x7B, 0x77}};
	unsigned char matrixASCII[4][4] = {{'1', '2', '3', 0x0A},
																		 {'4', '5', '6', 0x07},
																		 {'7', '8', '9', 0x08},
																		 {'*', '0', '#', 0x0D}};
	unsigned char row = 0;
	unsigned char col = 0;
	unsigned char rowP0 = 0;
	unsigned char colP0 = 0;
	unsigned char i = 0;
	SCON = 0x52;
	TMOD = 0x20;
	T2CON = 0x00;
	TH2 = HIGH(count);
	TL2 = LOW(count);
	RCAP2L = LOW(count);
	RCAP2H = HIGH(count);
	TH1 = -3;
	TR1 = 1;
	P0 = 1;
	PCON = PCON & 0x7F;
	while(1){
		for(col = 0; col<4; col++){
			P0 = ~(1<<col);
			delay();
			readval = P0;
			readval = (~readval)>>4;
			P1 = readval;
			if(pin0 == 1){
				character = matrixASCII[0][col];
				outchr();}
			if(pin1 == 1){
				character = matrixASCII[1][col];
				outchr();}
			if(pin2 == 1){
				character = matrixASCII[2][col];
				outchr();}
			if(pin3 == 1){
				character = matrixASCII[3][col];
				outchr();}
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

//function: HIGH
//This function takes the 16bit count, masks the low byte and returns the signed
//high byte for the reload of the timer
//inputs: signed integer count
//outputs: high byte of integer count for reload of timer
signed char HIGH(signed int x){
	signed char temp = 0;
	temp = (x&0xFF00)>>8;
	return(temp);
}

//function: LOW
//This function takes the 16bit count, masks the high byte and returns the signed
//low byte for the reload of the timer
//inputs: signed integer count
//outputs: low byte of integer count for reload of timer
signed char LOW(signed int x){
	signed char temp = 0;
	temp = (x&0x00FF);
	return(temp);
}

//function: delay
//This function delays the toggling of the light for 1 second and reloads the timer
//inputs: nothing
//outputs:nothing
void delay(void){
	TR2 = 1;
	while(!TF2);
	TR2 = 0;
	TF2 = 0;
	}