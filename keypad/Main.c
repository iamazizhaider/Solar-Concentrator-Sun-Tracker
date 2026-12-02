#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
///////////////////////////////////////////////////////////////////////////////

// Clock for GPIO Pin 
#define	 SYSCTL_RCGC_GPIO_R			(*((volatile unsigned long*)0x400FE608))

// Default clock frequency and delay definition
# define SYSTEM_CLOCK_FREQUENCY               16000000
# define DELAY_COUNT                 SYSTEM_CLOCK_FREQUENCY /1000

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
#define GPIO_PORTA_OD_R       	(*((volatile unsigned long*)(PORT_A + 0x50C)))
#define GPIO_PORTA_PUR_R       	(*((volatile unsigned long*)(PORT_A + 0x510)))
#define GPIO_PORTA_PDR_R       	(*((volatile unsigned long*)(PORT_A + 0x514)))

#define NVIC_EN0_R       	      (*((volatile unsigned long*)(0xE000E100)))
#define NVIC_EN0_INT4				  	0x00000010 			  // IRQ = 4  for Port E
#define NVIC_EN0_INT30					0x40000000				// IRQ = 30 for Port F

// IRQ = 4 for PORT-E
// We will use PRI1, n=1
// Bits 7:5 
#define NVIC_PRI1_R       	      (*((volatile unsigned long*)(0xE000E404)))
#define NVIC_PORTE_PRI1_R				 0x00000040				// Setting the priority 2

// IRQ = 30 for PORT-F
// We will use PRI7, n=7
// Bits 23:21
#define NVIC_PRI7_R       	      (*((volatile unsigned long*)(0xE000E41C)))
#define NVIC_PORTF_PRI7_R 				0x00400000				// Setting the priority 2

/* GPIO registers for Port E*/
#define	GPIO_PORTE_DEN_R 				(*((volatile unsigned long*)(PORT_E + 0x51C)))
#define	GPIO_PORTE_DIR_R				(*((volatile unsigned long*)(PORT_E + 0x400)))
#define GPIO_PORTE_PUR_R       	(*((volatile unsigned long*)(PORT_E + 0x510)))
#define GPIO_PORTE_IS_R       	(*((volatile unsigned long*)(PORT_E + 0x404)))
#define GPIO_PORTE_IBE_R       	(*((volatile unsigned long*)(PORT_E + 0x408)))
#define GPIO_PORTE_IEV_R       	(*((volatile unsigned long*)(PORT_E + 0x40C)))
#define GPIO_PORTE_IM_R       	(*((volatile unsigned long*)(PORT_E + 0x410)))
#define GPIO_PORTE_ICR_R       	(*((volatile unsigned long*)(PORT_E + 0x41C)))
#define GPIO_PORTE_RIS_R       	(*((volatile unsigned long*)(PORT_E + 0x414)))
#define	GPIO_PORTE_DATA_R				(*((volatile unsigned long*)(PORT_E + 0x3FC)))

/* GPIO registers for Port F*/
#define	GPIO_PORTF_DEN_R 				(*((volatile unsigned long*)(PORT_F + 0x51C)))
#define	GPIO_PORTF_DIR_R				(*((volatile unsigned long*)(PORT_F + 0x400)))
#define GPIO_PORTF_PUR_R       	(*((volatile unsigned long*)(PORT_F + 0x510)))
#define GPIO_PORTF_IS_R       	(*((volatile unsigned long*)(PORT_F + 0x404)))
#define GPIO_PORTF_IBE_R       	(*((volatile unsigned long*)(PORT_F + 0x408)))
#define GPIO_PORTF_IEV_R       	(*((volatile unsigned long*)(PORT_F + 0x40C)))
#define GPIO_PORTF_IM_R       	(*((volatile unsigned long*)(PORT_F + 0x410)))
#define GPIO_PORTF_ICR_R       	(*((volatile unsigned long*)(PORT_F + 0x41C)))
#define GPIO_PORTF_RIS_R       	(*((volatile unsigned long*)(PORT_F + 0x414)))
#define	GPIO_PORTF_DATA_R				(*((volatile unsigned long*)(PORT_F + 0x3FC)))

///////////////////////////////////////////////////////////////////////////////

// Clock for UART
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

#define UART_FR_TXFF            0x00000020  // UART Transmit FIFO Full
#define UART_FR_RXFE            0x00000010  // UART Receive FIFO Empty
#define UART_0_CTL_UARTEN       0x00000001  // UART Enable
#define CR											13
#define BS											8
#define LF											10

///////////////////////////////////////////////////////////////////////////////

// Clock for I2C
#define SYSCTL_RCGC_I2C_R     *((volatile unsigned long *)0x400FE620)

// I2C1 base address for Module 1 
#define I2C_1          		0x40021000

#define I2CM_SLAVE_ADDR_R     *(volatile long *)(I2C_1 + 0x000)
#define I2CM_CONTROL_R        *(volatile long *)(I2C_1 + 0x004)
#define I2CM_STATUS_R         *(volatile long *)(I2C_1 + 0x004)
#define I2CM_DATA_R           *(volatile long *)(I2C_1 + 0x008)
#define I2CM_TIME_PERIOD_R    *(volatile long *)(I2C_1 + 0x00C)
#define I2CM_CONFIG_R         *(volatile long *)(I2C_1 + 0x020)
#define I2CM_BUS_MONITOR_R    *(volatile long *)(I2C_1 + 0x02C)
#define I2CM_CONFIG2_R        *(volatile long *)(I2C_1 + 0x038)

// I2C command definitions for control register
#define I2CM_CMD_SINGLE_SEND              0x00000007
#define I2CM_CMD_SINGLE_RECEIVE           0x00000007
#define I2CM_CMD_BURST_SEND_START         0x00000003
#define I2CM_CMD_BURST_SEND_CONT          0x00000001                                
#define I2CM_CMD_BURST_SEND_FINISH        0x00000005
#define I2CM_CMD_BURST_SEND_STOP          0x00000004
#define I2CM_CMD_BURST_RECEIVE_START      0x0000000B
#define I2CM_CMD_BURST_RECEIVE_CONT       0x00000009
#define I2CM_CMD_BURST_RECEIVE_FINISH     0x00000005

#define LCD_Disp_ADDR											0x27

///////////////////////////////////////////////////////////////////////////////

void UART_Init(void);
void UART_0_OutChar(char data);
void OutCRLF(void);
void UART_0_OutString(char *pt);
char UART_0_InChar(void);
void UART_0_InString(char *bufPt, uint8_t max) ;

void I2C_Init(void);
int I2C_LCD_Write(unsigned char Slave_addr, uint8_t *pData, uint16_t Size); 
void LCD_Disp_Init (void);   // initialize lcd
void LCD_send_cmd (char cmd);  // send command to the lcd
void LCD_send_data (char data);  // send data to the lcd
void LCD_send_string (char *str);  // send string to the lcd
void LCD_set_cursor(int row, int col);  // put cursor at the entered position row (0 or 1), col (0-15);
void LCD_clear (void);

void Keypad_Init(void);
void GPIOPortC_Handler(void);
void GPIOPortE_Handler(void);
void GPIOPortF_Handler(void);
extern void DisableInterrupts( void );
extern void EnableInterrupts ( void ) ;

void Delay ( volatile unsigned int delay );

///////////////////////////////////////////////////////////////////////////////
#define UP 0x02
#define DOWN 0x04
#define ENTER 0x04
#define MENU 0x08

int main(void){
	UART_Init();
	I2C_Init();
	LCD_Disp_Init();
	Delay(100); // Delay of 10us
	
	LCD_clear();
	LCD_set_cursor(0,0);
	LCD_send_string("   Heliostat    ");
	LCD_set_cursor(1,0);
	LCD_send_string("  Controller    ");

	Keypad_Init();

	while(1)
	{}
}

void Keypad_Init(void){
	SYSCTL_RCGC_GPIO_R |= 0x30;     //  Enable clock for GPIO Port E and F	
	GPIO_PORTE_DEN_R |=  0x04;		 //  Enable digital pin for PE2
	GPIO_PORTF_DEN_R |=  0x0E;		 //  Enable digital pin for PF1,PF2,PF3
	GPIO_PORTE_DIR_R &= ~(0x04);	 // Enable PE2 as input
	GPIO_PORTF_DIR_R &= ~(0x0E);	 // Enable PF1,,PF2,PF3 as input
	GPIO_PORTE_PUR_R |= 0x04;			 //  Enable pull-up pin for PE2
	GPIO_PORTF_PUR_R |= 0x0E;			 //  Enable pull-up pin for PF1,PF2,PF3	

	DisableInterrupts () ;
	NVIC_PRI7_R |= NVIC_PORTF_PRI7_R;
	NVIC_PRI1_R |= NVIC_PORTE_PRI1_R;
	NVIC_EN0_R =  NVIC_EN0_INT30 + NVIC_EN0_INT4 ;

	GPIO_PORTE_IS_R &= ~(0x04);		 // PE2 is edge - sensitive
	GPIO_PORTF_IS_R &= ~(0x0E);		 // PF1,,PF2,PF3 is edge - sensitive
	GPIO_PORTE_IBE_R &= ~(0x04);	 // PE2, interrupt on single edge
	GPIO_PORTF_IBE_R &= ~(0x0E);	 // PF1,,PF2,PF3 interrupt on single edge
	GPIO_PORTE_IEV_R &= ~(0x04);	 // Interrupt for falling edge on PE2
	GPIO_PORTF_IEV_R &= ~(0x0E);	 // Interrupt for falling edge on PF1,PF2,PF3
	GPIO_PORTE_ICR_R = 0x04;			// clear interrupt flag for PE2
	GPIO_PORTF_ICR_R = 0x0E;			// clear interrupt flag for PF1,PF2,PF3
	GPIO_PORTE_IM_R |= 0x04;			// unmask interrupt flag for PE2
	GPIO_PORTF_IM_R |= 0x0E;			// unmask interrupt flag for PF1,PF2,PF3
	EnableInterrupts () ;	
} 

void GPIOPortE_Handler(void)
{
	// Insert delay for switch debouncing
 if (!(GPIO_PORTE_DATA_R & DOWN)) {
			Delay ( DELAY_COUNT );
			LCD_clear();
			LCD_set_cursor(0, 0);
			LCD_send_string("Down Pressed");
	}
	GPIO_PORTE_ICR_R |= 0x04;
}

void GPIOPortF_Handler(void){
	
		if (GPIO_PORTF_RIS_R & 0x02)
		{
			if (!(GPIO_PORTF_DATA_R & UP)) {
					Delay ( DELAY_COUNT );
					LCD_clear();
					LCD_set_cursor(0, 0);
					LCD_send_string("Up Pressed");
			}
		}
		
		if (GPIO_PORTF_RIS_R & 0x04)
		{
			if (!(GPIO_PORTF_DATA_R & ENTER)) {
					Delay ( DELAY_COUNT );
					LCD_clear();
					LCD_set_cursor(0, 0);
					LCD_send_string("Enter Pressed");			
			}
		}		
		
		if (GPIO_PORTF_RIS_R & 0x08)
		{
		 if (!(GPIO_PORTF_DATA_R & MENU)) {
					Delay ( DELAY_COUNT );
					LCD_clear();
					LCD_set_cursor(0, 0);
					LCD_send_string("Menu Pressed");
			}
		}	
}

void UART_Init(void){
	// Provide Clock to the UART Module 0 & 4
  SYSCTL_RCGC_UART_R = (SYSCTL_RCGC_UART_R & (~(0x11))) + 0x11;
  
	// Provide Clock to the Port A & C 
	SYSCTL_RCGC_GPIO_R = (SYSCTL_RCGC_GPIO_R & (~(0x05))) + 0x05;										
	Delay(100); // Delay of 10us
	// Configure UART0 
  UART_0_CONTROL_R &= ~(0x01);   					 
  UART_0_BAUD_INT_R = 104;       
  UART_0_BAUD_FRAC_R = 11;     
  UART_0_LINE_CONTROL_R = 0x70;
  UART_0_CONTROL_R |= 0x01;    						 

	// Configure PORT PA0 & PA1 for UART0
	GPIO_PORTA_AFSEL_R |= 0x03;   
  GPIO_PORTA_DEN_R |= 0x03;     						
  GPIO_PORTA_PCTL_R = (GPIO_PORTA_PCTL_R & 0xFFFFFF00) + 0x00000011;
  GPIO_PORTA_AMSEL_R &= ~0x03;  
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
	OutCRLF();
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

// Enabling I2C Module 1 - Connected with PA6 (SCL) & PA7 (SDA)
void I2C_Init(void)
{	
	// Enable the clock for port A 
  SYSCTL_RCGC_GPIO_R |=0x01  ;
	
	// Assert DEN for port A pins 6 and 7
	GPIO_PORTA_DEN_R |= 0xC0;
		
	// Configure Port A pins 6 and 7 as I2C1
	GPIO_PORTA_AFSEL_R |= 0xC0;
  GPIO_PORTA_PCTL_R  |= 0x33000000;
	
	// Configure SDA pin (PA7) as open drain
	GPIO_PORTA_OD_R |= 0x80;
	
	// Configure Pull-Up resistors on PA6 and PA7 both
	GPIO_PORTA_PUR_R |= 0xC0;
	
	// Enable the clock for I2C1
	SYSCTL_RCGC_I2C_R |= 0x02;
	
	// Stable the system
	Delay(10);
	
	// Enable I2C1 master function 
	I2CM_CONFIG_R = 0x10;	//Setting the fifth bit
	
	// Configure I2C1 clock frequency
	/*
	(1 + TIME_PERIOD) = SYS_CLK_FREQ/(2*(SCL_LP + SCL_HP) * SCK_CLK)
	TIME_PERIOD = 16,000,000/(2(6+4)*100000) - 1 = 7
	*/
	I2CM_TIME_PERIOD_R = 0x07;
}

int I2C_LCD_Write(unsigned char Slave_addr, uint8_t *pData, uint16_t Size) {
    uint16_t i;
    // Wait for the master to become idle
    while (I2CM_STATUS_R & 0x01) { }

    // Configure the slave address for write operation
    I2CM_SLAVE_ADDR_R = (Slave_addr << 1);

    // Configure the command to be performed (burst send start)
    I2CM_CONTROL_R = I2CM_CMD_BURST_SEND_START;

    // Wait until master is done 
    while (I2CM_STATUS_R & 0x01) { }

    // Loop to send each data byte
    for (i = 0; i < Size; i++) {
        // Configure the register to be written
        I2CM_DATA_R = pData[i];

        // Configure the command to be performed (burst send continue)
        if (i < Size - 1) {
            I2CM_CONTROL_R = I2CM_CMD_BURST_SEND_CONT;

            // Wait until master is done 
            while (I2CM_STATUS_R & 0x01) { }
						
						if (I2CM_STATUS_R & 0x02) {return 1;}
        }
    }

    // Configure the command to be performed (burst send finish)
    I2CM_CONTROL_R = I2CM_CMD_BURST_SEND_FINISH;

    // Wait until master is done 
    while (I2CM_STATUS_R & 0x01) { }
		
		return 0;
}

void LCD_Disp_Init(void) {
    // 4 bit initialization in three step initialization sequence 
    Delay(170);
    LCD_send_cmd(0x30);
    Delay(170);   
    LCD_send_cmd(0x30);
    Delay(170);   
    LCD_send_cmd(0x30);
    Delay(1100);
    LCD_send_cmd(0x20);  // 4bit mode
    Delay(1100);

    // Display initialization
    LCD_send_cmd(0x28); // Function set --> DL=0 (4 bit mode), N = 1 (2 line display) F = 0 (5x8 characters)
    Delay(1000);
    LCD_send_cmd(0x08); // Display on/off control --> D=0, C=0, B=0  ---> display off
    Delay(1000);
    LCD_send_cmd(0x01); // clear display
    Delay(1000);
    Delay(1000);
    LCD_send_cmd(0x06); // Entry mode set --> I/D = 1 (increment cursor) & S = 0 (no shift)
    Delay(1000);
    LCD_send_cmd(0x0C); // Display on/off control --> D = 1, C and B = 0. (Cursor and blink, last two bits)
}

void LCD_send_cmd (char cmd)
{
  char data_u, data_l;
	int check;
	
	// Data is sent in two halves
	uint8_t data_t[4];
	data_u = (cmd&0xF0);			// Upper Half
	data_l = ((cmd<<4)&0xF0);	// Lower Half
	data_t[0] = data_u|0x0C;  //en=1, rs=0
	data_t[1] = data_u|0x08;  //en=0, rs=0
	data_t[2] = data_l|0x0C;  //en=1, rs=0
	data_t[3] = data_l|0x08;  //en=0, rs=0
	
	check = I2C_LCD_Write(LCD_Disp_ADDR, (uint8_t *) data_t, 4);
	if (check){UART_0_OutString("Unsuccessful Write Operation");}
	else {UART_0_OutString("Successful Write Operation");}
}

void LCD_send_data (char data)
{
	char data_u, data_l;
	int check;
	
	// Data is sent in two halves or nibbles
	uint8_t data_t[4];
	data_u = (data&0xF0);			// Upper Half
	data_l = ((data<<4)&0xF0);// Lower Half
	data_t[0] = data_u|0x0D;  //en=1, rs=1
	data_t[1] = data_u|0x09;  //en=0, rs=1
	data_t[2] = data_l|0x0D;  //en=1, rs=1
	data_t[3] = data_l|0x09;  //en=0, rs=1
	
	check = I2C_LCD_Write(LCD_Disp_ADDR, (uint8_t *) data_t, 4);
	if (check){UART_0_OutString("Unsuccessful Write Operation");}
	else {UART_0_OutString("Successful Write Operation");}
}

void LCD_clear (void)
{	
	int i;
	
	LCD_send_cmd (0x80);
	for (i=0; i<70; i++)
	{
		LCD_send_data (' ');
	}
}

void LCD_set_cursor (int row, int col)
{
	switch (row)
  {
		case 0:
			col |= 0x80;
			break;
		case 1:
			col |= 0xC0;
			break;
  }
	LCD_send_cmd (col);
}

void LCD_send_string (char *str)
{
	while (*str) LCD_send_data (*str++);
}

/* This function generates the delay . */
void Delay ( volatile unsigned int delay )
{
	volatile unsigned int i;
	for (i = 0; i < delay ; i++);
	 // introduces a delay of about 10 us at 16 MHz

}
