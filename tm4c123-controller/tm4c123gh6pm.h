#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

///////////////////////////////////////////////////////////////////////////////
#define	 FPU_CPAC_R							(*((volatile unsigned long*)0xE000ED88))
// Clock for GPIO Pin 
#define	 SYSCTL_RCGC_GPIO_R			(*((volatile unsigned long*)0x400FE608))

// Default clock frequency and delay definition
# define SYSTEM_CLOCK_FREQUENCY      16000000
# define DELAY_COUNT                 SYSTEM_CLOCK_FREQUENCY /1000

//GPIO Ports Base Addresses
#define PORT_A									0x40004000
#define PORT_B									0x40005000
#define PORT_C									0x40006000
#define PORT_D									0x40007000
#define PORT_E									0x40024000
#define PORT_F									0x40025000

//GPIO Ports 
#define GPIO_A									0x01
#define GPIO_B									0x02
#define GPIO_C									0x04
#define GPIO_D									0x08
#define GPIO_E									0x10
#define GPIO_F									0x20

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

/* GPIO registers for Port B*/
#define GPIO_PORTB_AFSEL_R 			(*((volatile unsigned long*)(PORT_B + 0x420)))
#define	GPIO_PORTB_AMSEL_R 			(*((volatile unsigned long*)(PORT_B + 0x528)))
#define	GPIO_PORTB_PCTL_R 			(*((volatile unsigned long*)(PORT_B + 0x52C)))
#define	GPIO_PORTB_DEN_R 				(*((volatile unsigned long*)(PORT_B + 0x51C)))
#define	GPIO_PORTB_DATA_R				(*((volatile unsigned long*)(PORT_B + 0x3FC)))
#define	GPIO_PORTB_DIR_R				(*((volatile unsigned long*)(PORT_B + 0x400)))
#define GPIO_PORTB_PUR_R        (*((volatile unsigned long*)(PORT_B + 0x510)))
#define GPIO_PORTB_IS_R         (*((volatile unsigned long*)(PORT_B + 0x404)))
#define GPIO_PORTB_IBE_R        (*((volatile unsigned long*)(PORT_B + 0x408)))
#define GPIO_PORTB_IEV_R        (*((volatile unsigned long*)(PORT_B + 0x40C)))
#define GPIO_PORTB_IM_R         (*((volatile unsigned long*)(PORT_B + 0x410)))
#define GPIO_PORTB_ICR_R        (*((volatile unsigned long*)(PORT_B + 0x41C)))
#define GPIO_PORTB_RIS_R        (*((volatile unsigned long*)(PORT_B + 0x414)))

#define NVIC_EN0_R       	      (*((volatile unsigned long*)(0xE000E100)))
#define NVIC_EN0_INT1				  	0x00000002 			  // IRQ = 1  for Port B

// IRQ = 1 for PORT-B
// We will use PRI0, n=0
// Bits 15:13
#define NVIC_PRI_0_R     	      (*((volatile unsigned long*)(0xE000E400)))
#define NVIC_PORTB_PRI0_R				0x00004000				// Setting the priority 2

/* GPIO registers for Port C*/
#define GPIO_PORTC_AFSEL_R 			(*((volatile unsigned long*)(PORT_C + 0x420)))
#define	GPIO_PORTC_AMSEL_R 			(*((volatile unsigned long*)(PORT_C + 0x528)))
#define	GPIO_PORTC_PCTL_R 			(*((volatile unsigned long*)(PORT_C + 0x52C)))
#define	GPIO_PORTC_DEN_R 				(*((volatile unsigned long*)(PORT_C + 0x51C)))
#define	GPIO_PORTC_DATA_R				(*((volatile unsigned long*)(PORT_C + 0x3FC)))
#define	GPIO_PORTC_DIR_R				(*((volatile unsigned long*)(PORT_C + 0x400)))

/* GPIO registers for Port D */
#define GPIO_PORTD_AFSEL_R      (*((volatile unsigned long*)(PORT_D + 0x420)))
#define GPIO_PORTD_AMSEL_R      (*((volatile unsigned long*)(PORT_D + 0x528)))
#define GPIO_PORTD_PCTL_R       (*((volatile unsigned long*)(PORT_D + 0x52C)))
#define GPIO_PORTD_DEN_R        (*((volatile unsigned long*)(PORT_D + 0x51C)))
#define GPIO_PORTD_DATA_R       (*((volatile unsigned long*)(PORT_D + 0x3FC)))
#define GPIO_PORTD_DIR_R        (*((volatile unsigned long*)(PORT_D + 0x400)))
#define GPIO_PORTD_LOCK_R				(*((volatile unsigned long*)(PORT_D + 0x520)))
#define GPIO_PORTD_CR_R					(*((volatile unsigned long*)(PORT_D + 0x524)))
#define GPIO_PORTD_PUR_R        (*((volatile unsigned long*)(PORT_D + 0x510)))
#define GPIO_PORTD_IS_R         (*((volatile unsigned long*)(PORT_D + 0x404)))
#define GPIO_PORTD_IBE_R        (*((volatile unsigned long*)(PORT_D + 0x408)))
#define GPIO_PORTD_IEV_R        (*((volatile unsigned long*)(PORT_D + 0x40C)))
#define GPIO_PORTD_IM_R         (*((volatile unsigned long*)(PORT_D + 0x410)))
#define GPIO_PORTD_ICR_R        (*((volatile unsigned long*)(PORT_D + 0x41C)))
#define GPIO_PORTD_RIS_R        (*((volatile unsigned long*)(PORT_D + 0x414)))

/* GPIO registers for Port E */
#define GPIO_PORTE_AFSEL_R      (*((volatile unsigned long*)(PORT_E + 0x420)))
#define GPIO_PORTE_AMSEL_R      (*((volatile unsigned long*)(PORT_E + 0x528)))
#define GPIO_PORTE_PCTL_R       (*((volatile unsigned long*)(PORT_E + 0x52C)))
#define GPIO_PORTE_DEN_R        (*((volatile unsigned long*)(PORT_E + 0x51C)))
#define GPIO_PORTE_DATA_R       (*((volatile unsigned long*)(PORT_E + 0x3FC)))
#define GPIO_PORTE_DIR_R        (*((volatile unsigned long*)(PORT_E + 0x400)))
#define GPIO_PORTE_LOCK_R				(*((volatile unsigned long*)(PORT_E + 0x520)))
#define GPIO_PORTE_CR_R					(*((volatile unsigned long*)(PORT_E + 0x524)))
#define GPIO_PORTE_PUR_R        (*((volatile unsigned long*)(PORT_E + 0x510)))
#define GPIO_PORTE_IS_R         (*((volatile unsigned long*)(PORT_E + 0x404)))
#define GPIO_PORTE_IBE_R        (*((volatile unsigned long*)(PORT_E + 0x408)))
#define GPIO_PORTE_IEV_R        (*((volatile unsigned long*)(PORT_E + 0x40C)))
#define GPIO_PORTE_IM_R         (*((volatile unsigned long*)(PORT_E + 0x410)))
#define GPIO_PORTE_ICR_R        (*((volatile unsigned long*)(PORT_E + 0x41C)))
#define GPIO_PORTE_RIS_R        (*((volatile unsigned long*)(PORT_E + 0x414)))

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
	
// Register definitions for UART module 0
#define UART_0_DATA_R 						(*((volatile unsigned long*)(UART_0 + 0x000)))
#define UART_0_RX_STATUS_R 				(*((volatile unsigned long*)(UART_0 + 0x004)))
#define UART_0_ERR_CLEAR_R 				(*((volatile unsigned long*)(UART_0 + 0x004)))
#define UART_0_FLAG_R 						(*((volatile unsigned long*)(UART_0 + 0x018)))
#define UART_0_BAUD_INT_R 				(*((volatile unsigned long*)(UART_0 + 0x024)))
#define UART_0_BAUD_FRAC_R 				(*((volatile unsigned long*)(UART_0 + 0x028)))
#define UART_0_LINE_CONTROL_R 		(*((volatile unsigned long*)(UART_0 + 0x02C)))
#define UART_0_CONTROL_R 					(*((volatile unsigned long*)(UART_0 + 0x030)))

// Register definitions for UART module 2
#define UART_2_DATA_R            (*((volatile unsigned long*)(UART_2 + 0x000)))
#define UART_2_RX_STATUS_R       (*((volatile unsigned long*)(UART_2 + 0x004)))
#define UART_2_ERR_CLEAR_R       (*((volatile unsigned long*)(UART_2 + 0x004)))
#define UART_2_FLAG_R            (*((volatile unsigned long*)(UART_2 + 0x018)))
#define UART_2_BAUD_INT_R        (*((volatile unsigned long*)(UART_2 + 0x024)))
#define UART_2_BAUD_FRAC_R       (*((volatile unsigned long*)(UART_2 + 0x028)))
#define UART_2_LINE_CONTROL_R    (*((volatile unsigned long*)(UART_2 + 0x02C)))
#define UART_2_CONTROL_R         (*((volatile unsigned long*)(UART_2 + 0x030)))

// Register definitions for UART module 4
#define UART_4_DATA_R 						(*((volatile unsigned long*)(UART_4 + 0x000)))
#define UART_4_RX_STATUS_R 				(*((volatile unsigned long*)(UART_4 + 0x004)))
#define UART_4_ERR_CLEAR_R 				(*((volatile unsigned long*)(UART_4 + 0x004)))
#define UART_4_FLAG_R 						(*((volatile unsigned long*)(UART_4 + 0x018)))
#define UART_4_BAUD_INT_R 				(*((volatile unsigned long*)(UART_4 + 0x024)))
#define UART_4_BAUD_FRAC_R 				(*((volatile unsigned long*)(UART_4 + 0x028)))
#define UART_4_LINE_CONTROL_R 		(*((volatile unsigned long*)(UART_4 + 0x02C)))
#define UART_4_CONTROL_R 					(*((volatile unsigned long*)(UART_4 + 0x030)))

// Register definitions for UART module 7
#define UART_7_DATA_R 						(*((volatile unsigned long*)(UART_7 + 0x000)))
#define UART_7_RX_STATUS_R 				(*((volatile unsigned long*)(UART_7 + 0x004)))
#define UART_7_ERR_CLEAR_R 				(*((volatile unsigned long*)(UART_7 + 0x004)))
#define UART_7_FLAG_R 						(*((volatile unsigned long*)(UART_7 + 0x018)))
#define UART_7_BAUD_INT_R 				(*((volatile unsigned long*)(UART_7 + 0x024)))
#define UART_7_BAUD_FRAC_R 				(*((volatile unsigned long*)(UART_7 + 0x028)))
#define UART_7_LINE_CONTROL_R 		(*((volatile unsigned long*)(UART_7 + 0x02C)))
#define UART_7_CONTROL_R 					(*((volatile unsigned long*)(UART_7 + 0x030)))

#define UART_FR_TXFF            0x00000020  // UART Transmit FIFO Full
#define UART_FR_RXFE            0x00000010  // UART Receive FIFO Empty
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

///////////////////////////////////////////////////////////////////////////////

// Definitions for Systick registers
# define ST_CTRL_R 					(*(( volatile unsigned long *)0xE000E010 ))
# define ST_RELOAD_R 				(*(( volatile unsigned long *)0xE000E014 ))
# define ST_CURRENT_R 			(*(( volatile unsigned long *)0xE000E018 ))
# define ST_CTRL_COUNT 			0x00010000 // Count underflow flag
# define ST_CTRL_ENABLE 		0x00000001 // Timer enable control
# define ST_CTRL_INTEN 			0x00000002 // Interrupt enable control
# define ST_CTRL_CLK_SRC 		0x00000004 // Clock source is system clock
// 1 Second interval when system clock frequency is 16 MHz
// (1) * 16 ,000 ,000 = 16000000
# define ST_RELOAD_VALUE 		16000000

///////////////////////////////////////////////////////////////////////////////

// Clock for TIMER
#define SYSCTL_RCGC_TIMER_R       (*((volatile unsigned long*)0x400FE604))

//page 726 of Data Sheet
#define 	CFG											0x000
#define 	MODE_A									0x004
#define 	MODE_B									0x008
#define 	CTL											0x00C
#define 	IL_A										0x028
#define 	IL_B										0x02C
#define 	MATCH_A									0x030
#define 	MATCH_B									0x034

#define 	TIMER0									0x40030000
#define 	TIMER1									0x40031000
#define 	TIMER2									0x40032000
#define 	TIMER3									0x40033000
#define 	TIMER4									0x40034000
#define 	TIMER5									0x40035000

//Registers for Timer 1
#define		TIMER_3_CFG_R						(*((volatile unsigned long*)(TIMER3 + CFG)))	
#define		TIMER_3A_CTL_R					(*((volatile unsigned long*)(TIMER3 + CTL)))
#define		TIMER_3B_CTL_R					(*((volatile unsigned long*)(TIMER3 + CTL)))
#define		TIMER_3A_MODE_R					(*((volatile unsigned long*)(TIMER3 + MODE_A)))
#define		TIMER_3B_MODE_R					(*((volatile unsigned long*)(TIMER3 + MODE_B)))
#define		TIMER_3A_ILR_R					(*((volatile unsigned long*)(TIMER3 + IL_A)))	
#define		TIMER_3B_ILR_R					(*((volatile unsigned long*)(TIMER3 + IL_B)))	
#define		TIMER_3A_MATCH_R				(*((volatile unsigned long*)(TIMER3 + MATCH_A)))
#define		TIMER_3B_MATCH_R				(*((volatile unsigned long*)(TIMER3 + MATCH_B)))
#define 	Reload									16000

void SysTick_Handler(void);
void SysTick_Init(void);
void UART_Init(void);
void UART_0_OutChar(char data);
void UART_0_NextLine(void);
void UART_0_OutString(char *pt);
char UART_0_InChar(void);
void UART_0_InString(char *bufPt, uint8_t max) ;
void UART_2_OutChar(char data);
void UART_2_NextLine(void);
void UART_2_OutString(char *pt);
char UART_2_InChar(void);
void UART_2_InString(char *bufPt, uint8_t max);
void UART_4_OutChar(char data);
void UART_4_OutString(char *pt);
char UART_4_InChar(void);
void UART_4_InString(char *bufPt, uint8_t max);
void Delay(long count);
uint8_t decToBcd(uint8_t val);
uint8_t bcdToDec(uint8_t val);
void print_str(char *pt);
int str2int(const char* str);
void Enable_FPU(void);
extern void DisableInterrupts(void);
extern void EnableInterrupts(void);
void GPIOPortB_Handler(void);
void GPIOPortE_Handler(void);
