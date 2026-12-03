#include "tm4c123gh6pm.h"
#include "neo6mgps.h"
#include "stepper_motor.h"

unsigned long steps_to_move_x_axis, steps_to_move_y_axis;
char str[20];

unsigned long steps_required(double degrees_to_move) {
  //return (unsigned long)ceil(((degrees_to_move / STEP_ANGLE)*(N_TEETH_LARGE/N_TEETH_SMALL))/1.75);
	return (unsigned long)ceil(((degrees_to_move / STEP_ANGLE_MICROSTEP)*(N_TEETH_LARGE/N_TEETH_SMALL)));
}


void Stepper_Init(void){
	SYSCTL_RCGC_GPIO_R |= 0x0A; // Enable clock for GPIO Port B and D

	// Configurations of DIR and EN pin as Output Pins for both steppers 
  GPIO_PORTD_DEN_R |= (HORIZONTAL_EN | HORIZONTAL_DIR | VERTICAL_EN | VERTICAL_DIR);	// Digitally Enable them for Input/Output
  GPIO_PORTD_DIR_R |= (HORIZONTAL_EN | HORIZONTAL_DIR | VERTICAL_EN | VERTICAL_DIR);	// Output Pins
	
	// Enable both steppers initially by making both pins HIGH(active low driver)
	GPIO_PORTD_DATA_R &= ~(HORIZONTAL_EN | VERTICAL_EN);
		
	// Configuration of STEP pin in TIMER PWM Mode. Interrupt has also been enabled on the respective pins
  DisableInterrupts();
  NVIC_PRI_0_R = NVIC_PORTB_PRI0_R;
  NVIC_EN0_R |= NVIC_EN0_INT1;

	GPIO_PORTB_IS_R &= ~(HORIZONTAL_STEP | VERTICAL_STEP);		// PB2,PB3 is edge - sensitive
	GPIO_PORTB_IBE_R &= ~(HORIZONTAL_STEP | VERTICAL_STEP);	 	// PB2,PB3 interrupt on single edge
	GPIO_PORTB_IEV_R &= ~(HORIZONTAL_STEP | VERTICAL_STEP);	 	// Interrupt for falling edge on PB2,PB3
	GPIO_PORTB_ICR_R = (HORIZONTAL_STEP | VERTICAL_STEP);			// clear interrupt flag for PB2,PB3
	GPIO_PORTB_IM_R |= (HORIZONTAL_STEP | VERTICAL_STEP);			// unmask interrupt flag for PB2,PB3
  EnableInterrupts();

	//Ports For Timer In PWM Mode
	GPIO_PORTB_DEN_R |= (HORIZONTAL_STEP | VERTICAL_STEP);
	GPIO_PORTB_AFSEL_R |= (HORIZONTAL_STEP | VERTICAL_STEP);
	GPIO_PORTB_PCTL_R |= 0x00007700;  
	GPIO_PORTB_DIR_R |= (HORIZONTAL_STEP | VERTICAL_STEP);	//Direction set as output 	
	
	// Provide Clock to TIMER Module 3
	SYSCTL_RCGC_TIMER_R |= 0x08;

	/* Disable Timer before setup */
	TIMER_3A_CTL_R &= ~(PWM_EN_x_axis);	
	TIMER_3B_CTL_R &= ~(PWM_EN_y_axis);	
	
	/* Configure 16-bit timer mode */
	//Put 4 in GPTM_R for the 32 bit timer to be used as 16 bit timer
	TIMER_3_CFG_R |= 0x00000004; //Page 727 of Data Sheet									
	
	/* Configure periodic mode */
	//Setting it in periodic as well as in PWM mode & as a down counter
	TIMER_3A_MODE_R |= 0x0000000A;					

	TIMER_3B_MODE_R |= 0x0000000A;					

	/* Set initial load value or reload value*/
	//We want PWM frequency of 1kHz which means (1/1000)s of interval
	//Reload = (Interval)*(clk_frequency)
	//Reload = (1/1000)*(16MHz)
	TIMER_3A_ILR_R = Reload;																		
	TIMER_3B_ILR_R = Reload;																		
	
	// Set 50% duty cycle 
	TIMER_3A_MATCH_R = 8000;
	TIMER_3B_MATCH_R = 8000;

	// Initialization of GPIO for Limit Switches
	SYSCTL_RCGC_GPIO_R |= 0x10; // Enable clock for GPIO Port E
	GPIO_PORTE_DEN_R |= (LIMIT_y_axis + LIMIT_x_axis);
  GPIO_PORTE_DIR_R &= ~((LIMIT_y_axis + LIMIT_x_axis));				// Input Pins
	GPIO_PORTE_PUR_R |= (LIMIT_y_axis + LIMIT_x_axis);					// Enable Internal Pullup on Switch
}

void move_x_axis(float degrees_to_move, unsigned int DIR){
	steps_to_move_x_axis = steps_required(degrees_to_move);
	if (steps_to_move_x_axis > 0){
		sprintf(str, "Steps to be taken for X-Axis --> %lu", steps_to_move_x_axis);
		print_str(str);
		
		// Set DIRECTION of the motor
		if (DIR == CW){
			GPIO_PORTD_DATA_R &= ~(HORIZONTAL_DIR);
		}
		else if (DIR == CCW){
			GPIO_PORTD_DATA_R |= (HORIZONTAL_DIR);
		}
		
		// Enable PWM Timer to generate pulses on STEP Pin (PB2)
		TIMER_3A_CTL_R |= (PWM_EN_x_axis);	
		
		while (steps_to_move_x_axis != 0){}
		print_str("X-Axis Motor moved to required angle");
			
		// Disable PWM Timer
		TIMER_3A_CTL_R &= ~(PWM_EN_x_axis);	
	}
	else {
		print_str("X-Axis Motor already at desired position");
	}
}

void move_y_axis(float degrees_to_move, unsigned int DIR){
	steps_to_move_y_axis = steps_required(degrees_to_move);
	if (steps_to_move_y_axis > 0){
		sprintf(str, "Steps to be taken for Y-Axis --> %lu", steps_to_move_y_axis);
		print_str(str);
		
		// Set DIRECTION of the motor
		if (DIR == CW){
			GPIO_PORTD_DATA_R &= ~(VERTICAL_DIR);
		}
		else if (DIR == CCW){
			GPIO_PORTD_DATA_R |= (VERTICAL_DIR);
		}

		// Enable PWM Timer to generate pulses on STEP Pin (PB3)
		TIMER_3B_CTL_R |= (PWM_EN_y_axis);	
		
		while (steps_to_move_y_axis != 0){}
		
		print_str("Y-Axis Motor moved to required angle");
			
		// Disable PWM Timer
		TIMER_3B_CTL_R &= ~(PWM_EN_y_axis);	
	}
	else {
		print_str("Y-Axis Motor already at desired position");
	}
}

void HOMING_y_axis(float degrees_to_move, unsigned int DIR){
	if ((GPIO_PORTE_DATA_R & LIMIT_y_axis) == 1){
		steps_to_move_y_axis = steps_required(degrees_to_move);
		
		// Set DIRECTION of the motor
		if (DIR == CW){
			GPIO_PORTD_DATA_R &= ~(VERTICAL_DIR);
		}
		else if (DIR == CCW){
			GPIO_PORTD_DATA_R |= (VERTICAL_DIR);
		}

		TIMER_3B_CTL_R |= (PWM_EN_y_axis);	
		
		while (GPIO_PORTE_DATA_R && LIMIT_y_axis == 0x01) {}
			
		// Disable PWM Timer
		TIMER_3B_CTL_R &= ~(PWM_EN_y_axis);	
	}
	else {
		print_str("Y-Axis Motor Already Homed");
	}
}

void HOMING_x_axis(float degrees_to_move, unsigned int DIR){
	if ((GPIO_PORTE_DATA_R & LIMIT_x_axis) == 1){
		steps_to_move_x_axis = steps_required(degrees_to_move);
		
		// Set DIRECTION of the motor
		if (DIR == CW){
			GPIO_PORTD_DATA_R &= ~(HORIZONTAL_DIR);
		}
		else if (DIR == CCW){
			GPIO_PORTD_DATA_R |= (HORIZONTAL_DIR);
		}

		TIMER_3A_CTL_R |= (PWM_EN_x_axis);	
		
		while (GPIO_PORTE_DATA_R & LIMIT_x_axis) {}
		
		// Disable PWM Timer
		TIMER_3A_CTL_R &= ~(PWM_EN_x_axis);	
	}
	else {
		print_str("X-Axis Motor Already Homed");
	}
}

void GPIOPortB_Handler(void){
	if (GPIO_PORTB_RIS_R & HORIZONTAL_STEP){
		if (steps_to_move_x_axis > 0){
			steps_to_move_x_axis--;
		}
		GPIO_PORTB_ICR_R |= HORIZONTAL_STEP;	
	}
	else if (GPIO_PORTB_RIS_R & VERTICAL_STEP){
		if (steps_to_move_y_axis > 0){
			steps_to_move_y_axis--;
		}
		GPIO_PORTB_ICR_R |= VERTICAL_STEP;
	}	
}

void Homing(void){
	// Move the y-axis motor untill the body touches the limit switch
	HOMING_y_axis(360,CW);

	Delay(1500);
	
	// Move the x-axis motor untill the body touches the limit switch
	//HOMING_x_axis(360,CW);

	//Delay(1500);
}
