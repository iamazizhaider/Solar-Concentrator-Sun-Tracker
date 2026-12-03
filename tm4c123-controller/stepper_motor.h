#include "spa.h"
#include "tm4c123gh6pm.h"

// Define GPIO pins for horizontal axis A4988 motor driver
#define HORIZONTAL_EN		  0x01 // PD0
#define HORIZONTAL_DIR    0x02 // PD1
#define HORIZONTAL_STEP   0x04 // PB2

// Define GPIO pins for vertical axis A4988 motor driver
#define VERTICAL_EN		    0x04 // PD2
#define VERTICAL_DIR      0x08 // PD3
#define VERTICAL_STEP     0x08 // PB3

// Define GPIO pins for Limit Switch
#define LIMIT_y_axis 	    0x08 // PE3
#define LIMIT_x_axis 	    0x04 // PE2

#define STEP_ANGLE		    			1.8   // Single step of stepper motor (no micro-stepping)
#define STEP_ANGLE_MICROSTEP    (STEP_ANGLE / 16.0) // Single step of stepper motor (1/16 micro-stepping)

// Gear ratio constants
#define N_TEETH_SMALL     15 // Number of teeth on the smaller gear
#define N_TEETH_LARGE     90 // Number of teeth on the larger gear

// Define macros for stepper direction in both axis
#define CW								1
#define CCW								2

#define PWM_EN_x_axis			0x0001
#define PWM_EN_y_axis			0x0100

unsigned long steps_required(double degrees_to_move);
void Stepper_Init(void);
void move_x_axis(float degrees_to_move, unsigned int DIR);
void move_y_axis(float degrees_to_move, unsigned int DIR);
void Homing(void);
void HOMING_x_axis(float degrees_to_move, unsigned int DIR);
void HOMING_y_axis(float degrees_to_move, unsigned int DIR);
