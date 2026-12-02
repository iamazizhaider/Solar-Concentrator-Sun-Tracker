#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "tm4c123gh6pm.h"
#include "ds1307.h"

void Delay(long count){
	long i, j;
	for (i = 0; i <= count; i++){
		for (j = 0; j <= count; j++){}
	}
}

uint8_t decToBcd(uint8_t val) {
    uint8_t bcd;
    if (val >= 10){
        bcd = (uint8_t)(((val / 10) << 4) | (val % 10));
    }
    return bcd;
}

uint8_t bcdToDec(uint8_t val) {
    return (uint8_t)((val >> 4) * 10) | (val & ((uint8_t)0x0F));
}

void SysTick_Init(void){
	ST_CTRL_R &= (~ ST_CTRL_ENABLE ); // Disable SysTick
	ST_RELOAD_R = ST_RELOAD_VALUE ; // Reload initialization
	// Any write to current value register clears it
	ST_CURRENT_R = 0; 
	// Enable SysTick , its interrupt and system clock as its clock source
	ST_CTRL_R = ST_CTRL_ENABLE + ST_CTRL_CLK_SRC + ST_CTRL_INTEN ;
}

// Systick interrupt handler
void SysTick_Handler(void){	
	RTC_time_t rtc_time; RTC_date_t rtc_date;
	char print[128];

	ST_CTRL_R &= ~(ST_CTRL_COUNT); // Clear the count flag

	// Getting Current Date & Time from the RTC Chip DS1307
	DS1307_get_date(&rtc_date);
	DS1307_get_time(&rtc_time);
	
	sprintf(print,"Date: %s Day: %s Time: %s\r", date_to_string(&rtc_date), get_day_of_week(rtc_date.day), time_to_string(&rtc_time));
	
	// Display results on the putty terminal via UART 0 Module
	UART_0_OutString(print);
}

void UART_Init(void){
	// Provide Clock to the UART Module 0 & 4
  SYSCTL_RCGC_UART_R = (SYSCTL_RCGC_UART_R & (~(0x11))) + 0x11;
  
	// Provide Clock to the Port A & C 
	SYSCTL_RCGC_GPIO_R = (SYSCTL_RCGC_GPIO_R & (~(0x05))) + 0x05;
 
	// Set Baud Rate = 9600 for both modules
	// IBRD = int(16,000,000 / (16 * 9600)) = int(104.1667)
	// FBRD = int(0.1667 * 64 + 0.5) = 11
	// 8 bit word length (no parity bits, one stop bit, FIFOs)													
	
	// Configure UART0 
  UART_0_CONTROL_R &= ~(0x01);   					 
  UART_0_BAUD_INT_R = 104;       
  UART_0_BAUD_FRAC_R = 11;     
  UART_0_LINE_CONTROL_R = 0x70;
  UART_0_CONTROL_R |= 0x01;    						 

	// Configure UART4 
  UART_4_CONTROL_R &= ~(0x01);						 
  UART_4_BAUD_INT_R = 104;       
  UART_4_BAUD_FRAC_R = 11;     
  UART_4_LINE_CONTROL_R = 0x70;
  UART_4_CONTROL_R |= 0x01;							   
  
	// Configure PORT PA0 & PA1 for UART0
	GPIO_PORTA_AFSEL_R |= 0x03;   
  GPIO_PORTA_DEN_R |= 0x03;     						
  GPIO_PORTA_PCTL_R = (GPIO_PORTA_PCTL_R & 0xFFFFFF00) + 0x00000011;
  GPIO_PORTA_AMSEL_R &= ~0x03;  
	
	// Configure PORT PC4 & PC5 for UART4
	GPIO_PORTC_AFSEL_R |= 0x30;
  GPIO_PORTC_DEN_R |= 0x30;  					
  GPIO_PORTC_PCTL_R = (GPIO_PORTC_PCTL_R & 0xFF00FFFF) + 0x00110000;   
  GPIO_PORTC_AMSEL_R &= ~(0x30);
}

void UART_0_OutChar(char data){
  while((UART_0_FLAG_R & UART_FR_TXFF) != 0);
  UART_0_DATA_R = data;
}

void OutCRLF(void){
  UART_0_OutChar(CR);
  UART_0_OutChar(LF);
}

void UART_0_OutString(char *pt){
  while(*pt){
    UART_0_OutChar(*pt);
    pt++;
  }
}

char UART_0_InChar(void){
  while((UART_0_FLAG_R & UART_FR_RXFE) != 0);
  return((char)(UART_0_DATA_R & 0xFF));
}

void UART_0_InString(char *bufPt, uint8_t max) {
int length=0;
char character;
  character = UART_0_InChar();
  while(character != CR){
    if(character == BS){
      if(length){
        bufPt--;
        length--;
        UART_0_OutChar(BS);
      }
    }
    else if(length < max){
      *bufPt = character;
      bufPt++;
      length++;
      UART_0_OutChar(character);
    }
    character = UART_0_InChar();
  }
  *bufPt = 0;
}

void UART_4_OutChar(char data){
  while((UART_4_FLAG_R & UART_FR_TXFF) != 0);
  UART_4_DATA_R = data;
}

void UART_4_OutString(char *pt){
  while(*pt){
    UART_4_OutChar(*pt);
    pt++;
  }
}

char UART_4_InChar(void){
  while((UART_4_FLAG_R & UART_FR_RXFE) != 0);
  return((char)(UART_4_DATA_R & 0xFF));
}

void UART_4_InString(char *bufPt, uint8_t max) {
	int length=0;
	char character;
  character = UART_4_InChar();
  while(character != CR){
    if(character == BS){
      if(length){
        bufPt--;
        length--;
        UART_4_OutChar(BS);
      }
    }
    else if(length < max){
      *bufPt = character;
      bufPt++;
      length++;
      UART_4_OutChar(character);
    }
    character = UART_4_InChar();
  }
  *bufPt = 0;
}
