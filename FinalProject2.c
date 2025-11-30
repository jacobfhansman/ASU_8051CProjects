#include<REG52.H>
unsigned char linecount = 1;
unsigned char linenumber = 1;
sbit nEnter = P3^6;
sbit nCancel = P3^7;
unsigned char bdata character;
unsigned char bdata readval;
sbit pin0 = readval^0;
sbit pin1 = readval^1;
sbit pin2 = readval^2;
sbit pin3 = readval^3;

void delay(signed int);
signed char high(signed int);
signed char low(signed int);
void initialize_LCD(void);
void OUTCHR_LCD(void);
void send_lcd_8b(unsigned char, unsigned char, signed int);
void send_lcd_4b(unsigned char, unsigned char);
void custom_character(unsigned char code *, unsigned char);

unsigned char code pixelmap1[8] = {0x00, 0x0C, 0x0A, 0x09, 0x09, 0x0A, 0x0C, 0x00};
unsigned char code pixelmap2[8] = {0x00, 0x0C, 0x12, 0x11, 0x11, 0x12, 0x0C, 0x00};
unsigned char code pixelmap3[8] = {0x00, 0x0E, 0x0E, 0x04, 0x1F, 0x04, 0x0A, 0x00};
unsigned char code pixelmap4[8] = {0x00, 0x0C, 0x0E, 0x06, 0x0E, 0x07, 0x0E, 0x00};
unsigned char code *pointer;


main(){
	unsigned char keypad[4][4] = {{'1', '2', '3', 0x00},
																{'4', '5', '6', 0x01},
																{'7', '8', '9', 0x02},
																{'*', '0', '#', 0x03}};
	unsigned char i = 0;
	unsigned char j = 0;
	unsigned char row;
	unsigned char col;
	unsigned char welcome_message_line1[16] = {"Helllloooooooooo"};
	unsigned char welcome_message_line2[16] = {"Please hit enter"};
	TMOD = 0x01;
	P0 = 0xFF;
	P2 = 0x00;
	initialize_LCD();																					//Initialize the LCD
	pointer = &pixelmap1[i];
	custom_character(pointer, 0x00);	//Generate the custom characters
	pointer = &pixelmap2[i];
	custom_character(pointer, 0x08);
	pointer = &pixelmap3[i];
	custom_character(pointer, 0x10);
	pointer = &pixelmap4[i];
	custom_character(pointer, 0x18);
	send_lcd_8b(0,(0x80|0x00),-39);
	for(i=0;i<16;i++){
		send_lcd_8b(1,welcome_message_line1[i],-43);}						//Send out first line of welcome message
	send_lcd_8b(0,0xC0,-39);																	//Move cursor to beginning of 2nd line
	for(j=0;j<16;j++){
		send_lcd_8b(1,welcome_message_line2[j],-43);}						//Send out second line of welcome message
	while(nEnter);																						//Hangup until Enter button pressed
	send_lcd_8b(0,0x01,-1530);																//Clear the screen
	while(1){																									//Normal operation, scanning P0 and Cancel button
		while(nCancel){
			for(col = 0; col<4; col++){
			P0 = ~(1<<col);
			delay(-35000);
			readval = P0;
			readval = (~readval)>>4;
			if(pin0 == 1){
				character = keypad[0][col];
				OUTCHR_LCD();}
			if(pin1 == 1){
				character = keypad[1][col];
				OUTCHR_LCD();}
			if(pin2 == 1){
				character = keypad[2][col];
				OUTCHR_LCD();}
			if(pin3 == 1){
				character = keypad[3][col];
				OUTCHR_LCD();}
			}
		}
		send_lcd_8b(0,0x01,-1530);																	//Clear the screen if nCancel is pressed
		linecount = 1;																						//Reset the cursor position trackers
		linenumber = 1;
	}
}

//function: high
//This function takes the 16bit count, masks the low byte and returns the signed
//high byte for the reload of the timer
//inputs: signed integer count
//outputs: high byte of integer count for reload of timer
signed char high(signed int count){
	signed char temp = 0;
	temp = (count&0xFF00)>>8;
	return(temp);
}

//function: low
//This function takes the 16bit count, masks the high byte and returns the signed
//low byte for the reload of the timer
//inputs: signed integer count
//outputs: low byte of integer count for reload of timer
signed char low(signed int count){
	signed char temp = 0;
	temp = (count&0x00FF);
	return(temp);
}

//function: delay
//This function delays operation for the given count (in microseconds)
//inputs: signed integer count for the delay time
//outputs: nothing
void delay(signed int count){
	TH0 = high(count);
	TL0 = low(count);
	TR0 = 1;
	while(!TF0);
	TR0 = 0;
	TF0 = 0;
}

//function: send_8b_lcd
//This function sends either 1 character of data or 1 8bit command to the LCD by calling the below send_lcd_4b function
//inputs: Data_nCommand (1 for data, 0 to send command), Data (associated data nibble), and Delay (the desired delay count in microseconds)
//outputs: nothing
void send_lcd_8b(unsigned char Data_nCommand, unsigned char Data, signed int Delay){
	unsigned char highnibData = (Data&0xF0)>>4;
	unsigned char lownibData = (Data&0x0F);
	send_lcd_4b(Data_nCommand, highnibData);
	send_lcd_4b(Data_nCommand, lownibData);
	delay(Delay);
}

//function: send_lcd_4b
//This function will take in the passed in parameters, and utilize bitshifting / bitwise OR to place the bits in the correct location
//This function is then called by send_lcd_8b to send out the high and then low nibbles to the LCD
//inputs: Data_nCommand (1 for data,0 to send command) and Data (associated data nibble)
//outputs: nothing
void send_lcd_4b(unsigned char Data_nCommand, unsigned char Data){
	unsigned char hold = 0;
	hold = (Data << 2) | (0x01 << 1) | (Data_nCommand);
	P2 = hold;
	hold = hold & 0xFD; //clear E
	P2 = hold;
}

//function: initialize_LCD
//This function runs through the LCD init sequence
//inputs: none
//outputs: none
void initialize_LCD(void){
	delay(-10000);
	send_lcd_4b(0,0x03);
	delay(-39);
	send_lcd_4b(0,0x02);
	send_lcd_4b(0,0x08);
	delay(-39);
	send_lcd_4b(0,0x02);
	send_lcd_4b(0,0x08);
	delay(-37);
	send_lcd_4b(0,0x00);
	send_lcd_4b(0,0x0F);
	delay(-37);
	send_lcd_4b(0,0x00);
	send_lcd_4b(0,0x01);
	delay(-1530);
	send_lcd_4b(0,0x00);
	send_lcd_4b(0,0x06);
	delay(-39);
}

//function: OUTCHR_LCD
//This function keeps track of the cursor position and sends out the value stored within "character" from the keypad
//If linecount goes beyond 16, it switches to either line 2 (if line 1 before) or line 1 (if line 2 before) before sending out new keyboard press
//inputs: none
//outputs: none
void OUTCHR_LCD(void){
	if(linecount<=16){
		send_lcd_8b(1,character,-43);		//send out character
		linecount++;}										//inc line count
	else{
		linecount = 1; 									//reset linecount after 16
		if(linenumber == 1){
			send_lcd_8b(0,0xC0,-39); 			//if line number 1, send to line 2
			linenumber = 2;									//inc linenumber to 2
			send_lcd_8b(1,character,-43);	//send out character
			linecount++;}									//inc linecount
		else if(linenumber == 2){
			send_lcd_8b(0,0x80,-39);			//if line number 2, send to line 1
			linenumber = 1;								//dec linenumber to 1
			send_lcd_8b(1,character,-43);	//send out character
			linecount++;}									//inc linecount
		}
}

//function: custom_character
//This function creates the custom characters to replace A, B, C, D
//inputs: pointer to step through the pixel map array, base address for where the character will be stored
//outputs: custom characters
void custom_character(unsigned char code *ptr, unsigned char addr){
	unsigned char j = 0;
	unsigned char temp;
	for(j=0;j<8;j++){
		temp = addr|0x40;
		send_lcd_8b(0,temp, -39);
		send_lcd_8b(1,*ptr, -43);
		ptr++;
		addr++;
		}
}