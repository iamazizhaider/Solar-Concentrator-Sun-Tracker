#ifndef STEPPER_MOTOR_H
#define STEPPER_MOTOR_H

#include "dependencies.h"
#include "http_server.h"
#include "typedef_structs.h"
#include "spa.h"

#define STEPPER_EN				27

#define X_AXIS_DIR				18
#define X_AXIS_STEP         	23
#define X_AXIS_STEP_IN		   	34
#define LIMIT_X		         	25

#define Y_AXIS_DIR				14
#define Y_AXIS_STEP				19
#define Y_AXIS_STEP_IN		   	33
#define LIMIT_Y		         	26

#define STEP_ANGLE		    	1.8                 // Single step of stepper motor (no micro-stepping)
#define STEP_ANGLE_MICROSTEP    (STEP_ANGLE / 16.0) // Single step of stepper motor (1/16 micro-stepping)
#define SMALL_GEAR_TEETH		15.0
#define LARGE_GEAR_TEETH		90.0
#define GEAR_RATIO				(LARGE_GEAR_TEETH / SMALL_GEAR_TEETH)

#define X_AXIS_FREQ             850 // 8.5kHz
#define Y_AXIS_FREQ             850 // 8.5kHz

// Duty cycle of 35% [((2^13)-1) * 35%] = 2800 (approx)
#define X_AXIS_DUTY             2800
#define Y_AXIS_DUTY             2800

#define CW_DIR					0
#define CCW_DIR					1

extern unsigned long int x_axis_steps;
extern unsigned long int y_axis_steps;

// Flag to indicate whether the motors are running or static
extern bool x_axis_running;
extern bool y_axis_running;

// Flag to indicate whether the motors are mid-homing process or not
extern bool x_axis_homing;
extern bool y_axis_homing;

// Flag to Indicate whether the motors haved been homed or not
extern bool x_axis_homed;
extern bool y_axis_homed;

void pwm_init(void);
void stepper_init(void);
unsigned long int steps_required(double degrees_to_move);
void Homing_X_Axis(void);
void Homing_Y_Axis(void);
void Homing(void);
void move_stepper_x(double degrees, int direction);
void move_stepper_y(double degrees, int direction);

#endif