#include<REG52.H>
#define count -9216
void delay(void);
signed char HIGH(signed int);
signed char LOW(signed int);
unsigned char state = 0;
sbit NightButton = P3^5;
sbit NSG = P1^2;
sbit NSY = P1^1;
sbit NSR = P1^0;
sbit EWG = P2^2;
sbit EWY = P2^1;
sbit EWR = P2^0;
main(){
	TMOD = 0x01;
//	P2 = 1;
//	P1 = 1;
	while(1){
		switch(state){
			case 0:
				NSG = 0;
				EWR = 0;
				NSY = 1;
				NSR = 1;
				EWG = 1;
				EWY = 1;
				delay();
				if(!NightButton){
					state = 4;}
				else{
					state = 1;}
				break;
			case 1:
				NSY = 0;
				EWR = 0;
				NSG = 1;
				NSR = 1;
				EWG = 1;
				EWY = 1;
				delay();
				if(!NightButton){
					state = 4;}
				else{
					state = 2;}
				break;
			case 2:
				NSR = 0;
				EWG = 0;
				NSG = 1;
				NSY = 1;
				EWY = 1;
				EWR = 1;
				delay();
				if(!NightButton){
					state = 4;}
				else{
					state = 3;}
				break;
			case 3:
				NSR = 0;
				EWY = 0;
				NSG = 1;
				NSY = 1;
				EWG = 1;
				EWR = 1;
				delay();
				if(!NightButton){
					state = 4;}
				else{
					state = 0;}
				break;
			case 4:
				NSY = 0;
				NSG = 1;
				NSR = 1;
				EWG = 1;
				EWY = 1;
				EWR = 1;
				delay();
				if(!NightButton){
					state = 5;}
				else{
					state = 0;}
				break;
			case 5:
				EWR = 0;
				EWY = 1;
				EWG = 1;
				NSG = 1;
				NSY = 1;
				NSR = 1;
				delay();
				if(!NightButton){
					state = 4;}
				else{
					state = 0;}
				break;
			}
	}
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
	int i = 0;
	for(i=0;i < 100;i++){
		TH0 = HIGH(count);
		TL0 = LOW(count);
		TR0 = 1;
		while(!TF0);
		TR0 = 0;
		TF0 = 0;
	}
}