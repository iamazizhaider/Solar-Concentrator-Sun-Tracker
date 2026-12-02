#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

#include "tm4c123gh6pm.h"
#include "ds1307.h"

int main() {
	char print[128];
	RTC_time_t current_time; RTC_date_t current_date;
	RTC_time_t rtc_time; RTC_date_t rtc_date;
	uint8_t I2C_check;
	
	UART_Init(); 
	UART_0_OutString("\r\nProgram for RTC Chip DS1307 via 12C\r\n");
/*		
	I2C_check = DS1307_Init();
	if (I2C_check == 0) {UART_0_OutString("Successfully Interfaced RTC Chip DS1307 with TIVA-C MCU\r\n");}

	// Setting Current Date
	current_date.date = 30;
	current_date.month = 7;
	current_date.year = 23;
	current_date.day = Sunday;
	DS1307_set_date(&current_date);
	
	// Setting Current Time
	current_time.hour = 22;
	current_time.minute = 55;
	current_time.second = 00;
	DS1307_set_time(&current_time);
	
	// Getting Current Date & Time from the RTC Chip DS1307
	DS1307_get_date(&rtc_date);
	DS1307_get_time(&rtc_time);
	
	sprintf(print,"RTC-- Date: %s Day: %s Time: %s\r\n", date_to_string(&rtc_date), get_day_of_week(rtc_date.day), time_to_string(&rtc_time));
	UART_0_OutString(print);
*/	
	// Once the date and time is set, one can easily just initialize the I2C and read data
	I2C_Init();
	
	// Initialize the Systick Timer
	SysTick_Init();
	
	while (true) {

	}
}
