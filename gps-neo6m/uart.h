//Peripheral clock enabling for GPIO 
//page 340 of Data Sheet
#define	 SYSCTL_RCGC_GPIO_R			(*((volatile unsigned long*)0x400FE608))

//Clock for UART
# define SYSCTL_RCGC_UART_R 		(*((volatile unsigned long*)0x400FE618))

#define UART_0									0x4000C000
#define UART_1									0x4000D000
#define UART_2									0x4000E000
#define UART_3									0x4000F000
#define UART_4									0x40010000
#define UART_5									0x40011000
#define UART_6									0x40012000	
#define UART_7									0x40013000	
	
//Register definitions for UART module 0
#define UART_0_DATA_R 						(*((volatile unsigned long*)(UART_0 + 0x000)))
#define UART_0_RX_STATUS_R 				(*((volatile unsigned long*)(UART_0 + 0x004)))
#define UART_0_ERR_CLEAR_R 				(*((volatile unsigned long*)(UART_0 + 0x004)))
#define UART_0_FLAG_R 						(*((volatile unsigned long*)(UART_0 + 0x018)))
#define UART_0_BAUD_INT_R 				(*((volatile unsigned long*)(UART_0 + 0x024)))
#define UART_0_BAUD_FRAC_R 				(*((volatile unsigned long*)(UART_0 + 0x028)))
#define UART_0_LINE_CONTROL_R 		(*((volatile unsigned long*)(UART_0 + 0x02C)))
#define UART_0_CONTROL_R 					(*((volatile unsigned long*)(UART_0 + 0x030)))

// Register definitions for UART module 4
#define UART_4_DATA_R 						(*((volatile unsigned long*)(UART_4 + 0x000)))
#define UART_4_RX_STATUS_R 				(*((volatile unsigned long*)(UART_4 + 0x004)))
#define UART_4_ERR_CLEAR_R 				(*((volatile unsigned long*)(UART_4 + 0x004)))
#define UART_4_FLAG_R 						(*((volatile unsigned long*)(UART_4 + 0x018)))
#define UART_4_BAUD_INT_R 				(*((volatile unsigned long*)(UART_4 + 0x024)))
#define UART_4_BAUD_FRAC_R 				(*((volatile unsigned long*)(UART_4 + 0x028)))
#define UART_4_LINE_CONTROL_R 		(*((volatile unsigned long*)(UART_4 + 0x02C)))
#define UART_4_CONTROL_R 					(*((volatile unsigned long*)(UART_4 + 0x030)))

#define UART_FR_TXFF            0x00000020  // UART Transmit FIFO Full
#define UART_FR_RXFE            0x00000010  // UART Receive FIFO Empty
#define UART_0_CTL_UARTEN       0x00000001  // UART Enable
#define CR											13
#define BS											8
#define LF											10

//GPIO Ports Base Addresses
#define PORT_A									0x40004000
#define PORT_B									0x40005000
#define PORT_C									0x40006000
#define PORT_D									0x40007000
#define PORT_E									0x40024000
#define PORT_F									0x40025000

/* GPIO registers for Port A*/
#define GPIO_PORTA_AFSEL_R 			(*((volatile unsigned long*)(PORT_A + 0x420)))
#define	GPIO_PORTA_AMSEL_R 			(*((volatile unsigned long*)(PORT_A + 0x528)))
#define	GPIO_PORTA_PCTL_R 			(*((volatile unsigned long*)(PORT_A + 0x52C)))
#define	GPIO_PORTA_DEN_R 				(*((volatile unsigned long*)(PORT_A + 0x51C)))
#define	GPIO_PORTA_DATA_R				(*((volatile unsigned long*)(PORT_A + 0x3FC)))
#define	GPIO_PORTA_DIR_R				(*((volatile unsigned long*)(PORT_A + 0x400)))

/* GPIO registers for Port C*/
#define GPIO_PORTC_AFSEL_R 			(*((volatile unsigned long*)(PORT_C + 0x420)))
#define	GPIO_PORTC_AMSEL_R 			(*((volatile unsigned long*)(PORT_C + 0x528)))
#define	GPIO_PORTC_PCTL_R 			(*((volatile unsigned long*)(PORT_C + 0x52C)))
#define	GPIO_PORTC_DEN_R 				(*((volatile unsigned long*)(PORT_C + 0x51C)))
#define	GPIO_PORTC_DATA_R				(*((volatile unsigned long*)(PORT_C + 0x3FC)))
#define	GPIO_PORTC_DIR_R				(*((volatile unsigned long*)(PORT_C + 0x400)))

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

void UART_0_InString(char *bufPt, unsigned int max) {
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

void UART_4_InString(char *bufPt, unsigned int max) {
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
