#include "tm4c123gh6pm.h"
#include "ds1307.h"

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

void UART_Init(void){
	// Provide Clock to the UART Module 0, 2, 4 & 7
  SYSCTL_RCGC_UART_R = (SYSCTL_RCGC_UART_R & (~(0x95))) + (0x95);
	
	// Provide Clock to the Port A, C, D & E 
	SYSCTL_RCGC_GPIO_R = (SYSCTL_RCGC_GPIO_R & (~(GPIO_A + GPIO_C + GPIO_D + GPIO_E))) + (GPIO_A + GPIO_C + GPIO_D + GPIO_E);
	
	Delay(10);
	
	// Set Baud Rate = 9600 for UART Module 0
	// IBRD = int(16,000,000 / (16 * 9600)) = int(104.1667)
	// FBRD = int(0.1667 * 64 + 0.5) = 11
	// 8 bit word length (no parity bits, one stop bit, FIFOs)													
	
	// Configure UART0 
  UART_0_CONTROL_R &= ~(0x01);   					 
  UART_0_BAUD_INT_R = 104;       
  UART_0_BAUD_FRAC_R = 11;     
  UART_0_LINE_CONTROL_R = 0x70;
  UART_0_CONTROL_R |= 0x01;    						 
	Delay(10);
  
	// Set Baud Rate = 9600 for UART Module 2
	// IBRD = int(16,000,000 / (16 * 9600)) = int(104.1667)
	// FBRD = int(0.1667 * 64 + 0.5) = 11
	// 8 bit word length (no parity bits, one stop bit, FIFOs)													
	
	// Configure UART2
  UART_2_CONTROL_R &= ~(0x01);						 
  UART_2_BAUD_INT_R = 104;       
  UART_2_BAUD_FRAC_R = 11;     
  UART_2_LINE_CONTROL_R = 0x70;
  UART_2_CONTROL_R |= 0x01;	
	Delay(10);
	
	// Set Baud Rate = 9600 for UART Module 4
	// IBRD = int(16,000,000 / (16 * 9600)) = int(104.1667)
	// FBRD = int(0.1667 * 64 + 0.5) = 11
	// 8 bit word length (no parity bits, one stop bit, FIFOs)
	
	// Configure UART4 
  UART_4_CONTROL_R &= ~(0x01);						 
  UART_4_BAUD_INT_R = 104;       
  UART_4_BAUD_FRAC_R = 11;     
  UART_4_LINE_CONTROL_R = 0x70;
  UART_4_CONTROL_R |= 0x01;							   
  Delay(10);

	// Configure PORT PA0 (Rx) & PA1 (Tx) for UART0
	GPIO_PORTA_AFSEL_R |= 0x03;   
  GPIO_PORTA_DEN_R |= 0x03;     						
  GPIO_PORTA_PCTL_R = (GPIO_PORTA_PCTL_R & 0xFFFFFF00) + 0x00000011;
  GPIO_PORTA_AMSEL_R &= ~0x03;  
	Delay(10);
	
	// Configure PORT PD6 (Rx) & PD7 (Tx) for UART2
	// Unlock Port PD7 
	GPIO_PORTD_LOCK_R = 0x4C4F434B;	//Page 684 of datasheet
	GPIO_PORTD_CR_R = 0x80;	
	GPIO_PORTD_AFSEL_R |= 0xC0;
  GPIO_PORTD_DEN_R |= 0xC0;  					
  GPIO_PORTD_PCTL_R = (GPIO_PORTD_PCTL_R & 0x00FFFFFF) + 0x11000000;   
  GPIO_PORTD_AMSEL_R &= ~(0xC0);
	Delay(10);
	
	// Configure PORT PC4 (Rx) & PC5 (Tx) for UART4
	GPIO_PORTC_AFSEL_R |= 0x30;
  GPIO_PORTC_DEN_R |= 0x30;  					
  GPIO_PORTC_PCTL_R = (GPIO_PORTC_PCTL_R & 0xFF00FFFF) + 0x00110000;   
  GPIO_PORTC_AMSEL_R &= ~(0x30);
	Delay(10);
}

void UART_0_OutChar(char data){
  while((UART_0_FLAG_R & UART_FR_TXFF) != 0);
  UART_0_DATA_R = data;
}

void UART_0_NextLine(void){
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

void UART_2_OutChar(char data) {
  while((UART_2_FLAG_R & UART_FR_TXFF) != 0);
  UART_2_DATA_R = data;
}

void UART_2_NextLine(void) {
  UART_2_OutChar(CR);
  UART_2_OutChar(LF);
}

void UART_2_OutString(char *pt) {
  while(*pt) {
    UART_2_OutChar(*pt);
    pt++;
  }
}

char UART_2_InChar(void) {
  while((UART_2_FLAG_R & UART_FR_RXFE) != 0);
  return ((char)(UART_2_DATA_R & 0xFF));
}

void UART_2_InString(char *bufPt, uint8_t max) {
  int length = 0;
  char character;
  character = UART_2_InChar();
  while(character != CR) {
    if(character == BS) {
      if(length) {
        bufPt--;
        length--;
        UART_2_OutChar(BS);
      }
    }
    else if(length < max) {
      *bufPt = character;
      bufPt++;
      length++;
      UART_2_OutChar(character);
    }
    character = UART_2_InChar();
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

void Delay(long count){
	long i, j;
	for (i = 0; i <= count; i++){
		for (j = 0; j <= count; j++){}
	}
}

void print_str(char *pt){
  while(*pt) {
    UART_0_OutChar(*pt);
		UART_2_OutChar(*pt);
    pt++;
  }
	UART_0_NextLine();
	UART_2_NextLine();
}

int str2int(const char *str) {
    int result = 0;
    bool negative = false;

    if (*str == '-') {
        negative = true;
        str++;
    }

    while (*str != '\0') {
        if (*str >= '0' && *str <= '9') {
            result = result * 10 + (*str - '0');
        } 
				/*
				else {
            // Invalid character in the string
            return 0;
        }
				*/
        str++;
    }

    if (negative) {
        result = -result;
    }

    return result;
}

void Enable_FPU(void){
	FPU_CPAC_R |= (0xF << 20);
	Delay(250);
	
	if ((FPU_CPAC_R >> 20) == 0xF){
		print_str("FPU is enabled");
	}
}
