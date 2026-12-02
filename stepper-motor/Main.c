#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

// Clock for GPIO Pin 
#define	 SYSCTL_RCGC_GPIO_R			(*((volatile unsigned long*)0x400FE608))

//GPIO Ports Base Addresses
#define PORT_A									0x40004000
#define PORT_B									0x40005000
#define PORT_C									0x40006000
#define PORT_D									0x40007000
#define PORT_E									0x40024000
#define PORT_F									0x40025000

/* GPIO registers for Port D*/
#define GPIO_PORTD_AFSEL_R 			(*((volatile unsigned long*)(PORT_D + 0x420)))
#define	GPIO_PORTD_AMSEL_R 			(*((volatile unsigned long*)(PORT_D + 0x528)))
#define	GPIO_PORTD_PCTL_R 			(*((volatile unsigned long*)(PORT_D + 0x52C)))
#define	GPIO_PORTD_DEN_R 				(*((volatile unsigned long*)(PORT_D + 0x51C)))
#define	GPIO_PORTD_DATA_R				(*((volatile unsigned long*)(PORT_D + 0x3FC)))
#define	GPIO_PORTD_DIR_R				(*((volatile unsigned long*)(PORT_D + 0x400)))
#define GPIO_PORTD_OD_R       	(*((volatile unsigned long*)(PORT_D + 0x50C)))
#define GPIO_PORTD_PUR_R       	(*((volatile unsigned long*)(PORT_D + 0x510)))
#define GPIO_PORTD_PDR_R       	(*((volatile unsigned long*)(PORT_D + 0x514)))

// Definitions for Systick registers
# define ST_CTRL_R 					(*(( volatile unsigned long *)0xE000E010 ))
# define ST_RELOAD_R 				(*(( volatile unsigned long *)0xE000E014 ))
# define ST_CURRENT_R 			(*(( volatile unsigned long *)0xE000E018 ))
# define ST_CTRL_COUNT 			0x00010000 // Count underflow flag
# define ST_CTRL_ENABLE 		0x00000001 // Timer enable control
# define ST_CTRL_INTEN 			0x00000002 // Interrupt enable control
# define ST_CTRL_CLK_SRC 		0x00000004 // Clock source is system clock
// 1 s interval when system clock frequency is 16 MHz
// 1 *16 ,000 ,000 = 16, 000 ,000 = 0xF42400
# define ST_RELOAD_VALUE 		0xF42400 // Counter reload value for

void SysTick_Init(void);

void Delay(long count);
void Stepper_Setup(void);
void Stepper_Step(int val); 

// PD0 --> STEP
// PD1 --> DIR 
#define STEP_PIN	0x1
#define DIR_PIN		0x2

int main(void){
	Stepper_Setup();
	while(1){
		Stepper_Step(10);
		//Delay(3000);
	}
}

void Stepper_Setup(void){
	SYSCTL_RCGC_GPIO_R |= 0x08; // Enable Port D
	GPIO_PORTD_DEN_R |= (STEP_PIN + DIR_PIN);
	GPIO_PORTD_DIR_R |= (STEP_PIN + DIR_PIN);
}

void Stepper_Step(int val){
	int i;
	for (i = 1; i <= val; i++){
		GPIO_PORTD_DATA_R |= STEP_PIN;
		Delay(500);
		GPIO_PORTD_DATA_R &= ~(STEP_PIN);
		Delay(500);
	}
}

void Delay(long count){
	long i, j;
	for (i = 0; i <= count; i++){
		for (j = 0; j <= count; j++){}
	}
}
