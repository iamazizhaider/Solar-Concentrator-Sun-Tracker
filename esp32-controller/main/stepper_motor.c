#include "stepper_motor.h"

unsigned long int x_axis_steps = 0;
unsigned long int y_axis_steps = 0;

// Flag to indicate whether the motors are running or static
bool x_axis_running = false;
bool y_axis_running = false;

// Flag to indicate whether the motors are mid-homing process or not
bool x_axis_homing = false;
bool y_axis_homing = false;

// Flag to Indicate whether the motors haved been homed or not
bool x_axis_homed = false;
bool y_axis_homed = false;

static QueueHandle_t interputQueue = NULL;

static void IRAM_ATTR gpio_isr_handler(void* args) {
	uint32_t pinNumber = (uint32_t)args;
    xQueueSendFromISR(interputQueue, &pinNumber, NULL);

}

/*
 * use esp_timer_get_time() here for time stamp
*/

static void gpio_task(void *params)
{
	int pinNumber = 0;
    while (true)
    {
        if (xQueueReceive(interputQueue, &pinNumber, portMAX_DELAY))
        {
        	// For X-Axis
        	if (pinNumber == X_AXIS_STEP_IN){
        		if (x_axis_homing){	// In case of Homing operation
					if (current_mode == EMERGENCY_STOP_MODE){
						x_axis_steps = 0;
						x_axis_running = false;
						x_axis_homing = false;
						x_axis_homed = false;
						return;
					}
        			if (x_axis_running == true && gpio_get_level(LIMIT_X) == 1){
            			// printf("Steps for X-Axis Left: %ld\n",x_axis_steps);
            			if (x_axis_steps > 1){
            				x_axis_steps--;
            			} else {
            			    ESP_ERROR_CHECK(ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, 0));
            			    ESP_ERROR_CHECK(ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0));
            			    x_axis_running = false;
            			    x_axis_homing = false;
            			    x_axis_homed = false;
            			    printf("Homing of X-Axis Failed.\n");
            			}
            		} else if (gpio_get_level(LIMIT_X) == 0) {
            			printf("Limit Switch Pressed. Homing of X-Axis Successful.\n");
        			    ESP_ERROR_CHECK(ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, 0));
        			    ESP_ERROR_CHECK(ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0));
        			    x_axis_running = false;
        			    x_axis_homing = false;
        			    x_axis_homed = true;
            		}
        		} else {	// In case of normal operation
					if (current_mode == EMERGENCY_STOP_MODE){
						x_axis_steps = 0;
						x_axis_running = false;
						return;
					}
        			x_axis_homed = false;
            		if (x_axis_running == true){
            			// printf("Steps for X-Axis Left: %ld\n",x_axis_steps);
            			if (x_axis_steps > 1){
            				x_axis_steps--;
            		} else {
            			printf("X-Axis Motor Stopped.\n");
        			    ESP_ERROR_CHECK(ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, 0));
        			    ESP_ERROR_CHECK(ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0));
        			    x_axis_running = false;
            			}
            		}
        		}
        	}
        	// For Y-Axis
        	else if (pinNumber == Y_AXIS_STEP_IN) {
        	    if (y_axis_homing) {  // In case of Homing operation
					if (current_mode == EMERGENCY_STOP_MODE){
						y_axis_steps = 0;
						y_axis_running = false;
						y_axis_homing = false;
						y_axis_homed = false;
						return;
					}
        	        if (y_axis_running == true && gpio_get_level(LIMIT_Y) == 1) {
        	            // printf("Steps for Y-Axis: %ld\n", y_axis_steps);
        	            if (y_axis_steps > 1) {
        	                y_axis_steps--;
        	            } else {
        	                ESP_ERROR_CHECK(ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_1, 0));
        	                ESP_ERROR_CHECK(ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_1));
        	                y_axis_running = false;
        	                y_axis_homing = false;
        	                y_axis_homed = false;
        	                printf("Homing of Y-Axis Failed.\n");
        	            }
        	        } else if (gpio_get_level(LIMIT_Y) == 0) {
        	            printf("Limit Switch Pressed. Homing of Y-Axis Successful.\n");
        	            ESP_ERROR_CHECK(ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_1, 0));
        	            ESP_ERROR_CHECK(ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_1));
        	            y_axis_running = false;
        	            y_axis_homing = false;
        	            y_axis_homed = true;
        	        }
        	    } else {  // In case of normal operation
					if (current_mode == EMERGENCY_STOP_MODE){
						y_axis_steps = 0;
						y_axis_running = false;
						return;
					}				
        	        y_axis_homed = false;
        	        if (y_axis_running == true) {
        	            // printf("Steps for Y-Axis: %ld\n", y_axis_steps);
        	            if (y_axis_steps > 1) {
        	                y_axis_steps--;
        	            } else {
        	                printf("Y-Axis Motor Stopped.\n");
        	                ESP_ERROR_CHECK(ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_1, 0));
        	                ESP_ERROR_CHECK(ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_1));
        	                y_axis_running = false;
        	            }
        	        }
        	    }
        	}
        }
    }
}

void pwm_init(void){
	// Timer Configurations
    ledc_timer_config_t pwm_x_axis = {
        .speed_mode       = LEDC_LOW_SPEED_MODE,
        .timer_num        = LEDC_TIMER_0,
        .duty_resolution  = LEDC_TIMER_13_BIT,
        .freq_hz          = X_AXIS_FREQ,	
        .clk_cfg          = LEDC_AUTO_CLK
    };
    ESP_ERROR_CHECK(ledc_timer_config(&pwm_x_axis));

    // Channel Configurations
    ledc_channel_config_t pwm_channel_x_axis = {
        .speed_mode     = LEDC_LOW_SPEED_MODE,
        .channel        = LEDC_CHANNEL_0,
        .timer_sel      = LEDC_TIMER_0,
        .intr_type      = LEDC_INTR_DISABLE,
        .gpio_num       = X_AXIS_STEP,	
        .duty           = 0,
    };
    ESP_ERROR_CHECK(ledc_channel_config(&pwm_channel_x_axis));

    // Timer Configurations
    ledc_timer_config_t pwm_y_axis = {
        .speed_mode       = LEDC_LOW_SPEED_MODE,
        .timer_num        = LEDC_TIMER_1,
        .duty_resolution  = LEDC_TIMER_13_BIT,
        .freq_hz          = Y_AXIS_FREQ,
        .clk_cfg          = LEDC_AUTO_CLK
    };
    ESP_ERROR_CHECK(ledc_timer_config(&pwm_y_axis));

    // Channel Configurations
    ledc_channel_config_t pwm_channel_y_axis = {
        .speed_mode     = LEDC_LOW_SPEED_MODE,
        .channel        = LEDC_CHANNEL_1,
        .timer_sel      = LEDC_TIMER_1,
        .intr_type      = LEDC_INTR_DISABLE,
        .gpio_num       = Y_AXIS_STEP,	
        .duty           = 0,
    };
    ESP_ERROR_CHECK(ledc_channel_config(&pwm_channel_y_axis));
}

void stepper_init(void){
    // Make configurations for Stepper Enable Pin
    gpio_config_t stepper_en_pin = {
        .pin_bit_mask = (1ULL << STEPPER_EN),
		.mode = GPIO_MODE_OUTPUT
    };
    ESP_ERROR_CHECK(gpio_config(&stepper_en_pin));

	printf("Initialize Stepper X-AXIS GPIO\n");

    // Make configurations for X-Axis DIR Pin
    gpio_config_t x_axis_dir_pin = {
        .pin_bit_mask = (1ULL << X_AXIS_DIR),
		.mode = GPIO_MODE_OUTPUT,
    };
    ESP_ERROR_CHECK(gpio_config(&x_axis_dir_pin));

    // Make configurations for Limit X-Axis Pin
    gpio_config_t limit_x_axis_pin = {
        .pin_bit_mask = (1ULL << LIMIT_X),
		.mode = GPIO_MODE_INPUT,
		.pull_up_en = GPIO_PULLUP_ENABLE,  // Enable pull-up resistor
    };
    ESP_ERROR_CHECK(gpio_config(&limit_x_axis_pin));

    // Make configurations for X-Axis Step Input Pin
    gpio_config_t x_axis_step_pin = {
        .pin_bit_mask = (1ULL << X_AXIS_STEP_IN),
		.mode = GPIO_MODE_INPUT,
        .intr_type = GPIO_INTR_NEGEDGE, // Set to GPIO_INTR_NEGEDGE for falling edge
    };
    ESP_ERROR_CHECK(gpio_config(&x_axis_step_pin));

    printf("Initialize Stepper Y-AXIS GPIO\n");

    // Make configurations for Y-Axis DIR Pin
    gpio_config_t y_axis_dir_pin = {
        .pin_bit_mask = (1ULL << Y_AXIS_DIR),
		.mode = GPIO_MODE_OUTPUT,
    };
    ESP_ERROR_CHECK(gpio_config(&y_axis_dir_pin));

    // Make configurations for Limit Y-Axis Pin
    gpio_config_t limit_y_axis_pin = {
        .pin_bit_mask = (1ULL << LIMIT_Y),
		.mode = GPIO_MODE_INPUT,
		.pull_up_en = GPIO_PULLUP_ENABLE,  // Enable pull-up resistor
    };
    ESP_ERROR_CHECK(gpio_config(&limit_y_axis_pin));

    // Make configurations for Y-Axis Step Input Pin
    gpio_config_t y_axis_step_pin = {
        .pin_bit_mask = (1ULL << Y_AXIS_STEP_IN),
		.mode = GPIO_MODE_INPUT,
        .intr_type = GPIO_INTR_NEGEDGE, // Set to GPIO_INTR_NEGEDGE for falling edge
    };
    ESP_ERROR_CHECK(gpio_config(&y_axis_step_pin));

    // Enable both stepper motors
    printf("Enabling Both Stepper Motors\n");
    gpio_set_level(STEPPER_EN, 0);

    printf("Interrupts Configuration for Limit-X, Limit-Y, STEP-X and STEP-Y pins\n");
    //Create a queue of size 20 to handle GPIO event from ISR
    interputQueue = xQueueCreate(20, sizeof(uint32_t));
    if( interputQueue == 0 ){
    	printf("Queue was not created and must not be used.\n");
    }
    else {
    	printf("Interrupt Queue was created successfully.\n");
    }

    //Start GPIO task
    xTaskCreate(gpio_task, "gpio_task", 4096, NULL, 1, NULL);

    gpio_install_isr_service(0);
    ESP_ERROR_CHECK(gpio_isr_handler_add(X_AXIS_STEP_IN, gpio_isr_handler, (void*) X_AXIS_STEP_IN));
    ESP_ERROR_CHECK(gpio_isr_handler_add(Y_AXIS_STEP_IN, gpio_isr_handler, (void*) Y_AXIS_STEP_IN));

    pwm_init();
}

// Motor microsteps needed to turn the mirror by the given angle, to the nearest step
unsigned long int steps_required(double degrees_to_move) {
	return (unsigned long int)lround(degrees_to_move * GEAR_RATIO / STEP_ANGLE_MICROSTEP);
}

void Homing_X_Axis(void){
	if (((x_axis_homed == false) || (gpio_get_level(LIMIT_X) == 1)) &&
		current_mode != EMERGENCY_STOP_MODE){
		// Adjust it according to the hardware configurations for reverse direction
		gpio_set_level(X_AXIS_DIR, CW_DIR);

		printf("Homing X-Axis Motor.\n");
		x_axis_running = true;
		x_axis_homing = true;
		x_axis_steps = steps_required(360.0);
	    
	    ESP_ERROR_CHECK(ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, X_AXIS_DUTY));
	    ESP_ERROR_CHECK(ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0));

	    while (x_axis_homing) {
			vTaskDelay(pdMS_TO_TICKS(300));
		}
	}
	else if (current_mode == EMERGENCY_STOP_MODE){
		printf("System in Emergency Stop Mode");
	}
	else if (gpio_get_level(LIMIT_X) != 1){
		printf("X-Axis Already Homed.\n");
	}
}

void Homing_Y_Axis(void){
	if (((y_axis_homed == false) || (gpio_get_level(LIMIT_Y) == 1)) && 
		current_mode != EMERGENCY_STOP_MODE){
		// Adjust it according to the hardware configurations for reverse direction
		gpio_set_level(Y_AXIS_DIR, CW_DIR);

		printf("Homing Y-Axis Motor.\n");
		y_axis_running = true;
		y_axis_homing = true;
		y_axis_steps = steps_required(360.0);

	    ESP_ERROR_CHECK(ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_1, Y_AXIS_DUTY));
	    ESP_ERROR_CHECK(ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_1));

	    while (y_axis_homing) {
			vTaskDelay(pdMS_TO_TICKS(300));
		}
	}
	else if (current_mode == EMERGENCY_STOP_MODE){
		printf("System in Emergency Stop Mode");
	}else {
		printf("Y-Axis Already Homed.\n");
	}
}

void Homing(void){
	while (y_axis_homed == false && gpio_get_level(LIMIT_Y) == 1){
		Homing_Y_Axis();
	}

	printf("Y-Axis Homed\n");
	y_axis_homed = true;
	
	vTaskDelay(pdMS_TO_TICKS(1000));

	while (x_axis_homed == false && gpio_get_level(LIMIT_X) == 1){
		Homing_X_Axis();
	}

	printf("X-Axis Homed\n");
	x_axis_homed = true;

	vTaskDelay(pdMS_TO_TICKS(1000));

	printf("System Homed\n");
}

void move_stepper_x(double degrees, int direction){
	gpio_set_level(X_AXIS_DIR, direction);
	x_axis_running = true;
	x_axis_steps = steps_required(degrees);
	x_axis_homed = false;

	if (current_mode != EMERGENCY_STOP_MODE || current_mode != NIGHT_STOW_MODE){
    	ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, X_AXIS_DUTY);
    	ESP_ERROR_CHECK(ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0));
	}
	else {
		printf("System Not Allowed to Move\n");
	}

	while (x_axis_running) {
		vTaskDelay(pdMS_TO_TICKS(300));
	}
}

void move_stepper_y(double degrees, int direction){
	gpio_set_level(Y_AXIS_DIR, direction);
	y_axis_running = true;
	y_axis_steps = steps_required(degrees);
	y_axis_homed = false;
	
	if (current_mode != EMERGENCY_STOP_MODE || current_mode != NIGHT_STOW_MODE){
		ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_1, Y_AXIS_DUTY);
    	ESP_ERROR_CHECK(ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_1));
	}
	else {
		printf("System Not Allowed to Move\n");
	}

	while (y_axis_running) {
		vTaskDelay(pdMS_TO_TICKS(300));
	}
}