#include <REG52.H>
#define count -9216
sbit LED = P1^0;

void delay(void);
signed char HIGH(signed int);
signed char LOW(signed int);

main(){
	TMOD = 1;
	while(1){
		delay();
		LED = ~LED;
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