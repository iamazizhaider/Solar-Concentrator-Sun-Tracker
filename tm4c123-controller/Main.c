// Include Custom Libraries
#include "tm4c123gh6pm.h"
#include "neo6mgps.h"
#include "ds1307.h"
#include "stepper_motor.h"
#include "spa.h"

// Global Variables
bool check;
int count = 0;

static double curr_zenith, curr_azimuth;
double zenith_to_move, azimuth_to_move;

#define y_axis_origin 		83
#define x_axis_origin 		0

// Main function
int main(){
	// Defining variables local to the main function
	RTC_time_t rtc_time; RTC_date_t rtc_date;		
	char ZenithAngle[20], AzimuthAngle[20], Sunrise[20], SolarNoon[20], Sunset[20], data[128], print[128];
	double* Sun_pos; double curr_time;
	RTC_time_t current_time; RTC_date_t current_date;
	uint8_t I2C_check = 0;

	uint16_t hour, min, sec, date, month; 

	// In case if GPS module isn't connected, Use hardcoded coordinates of Lahore, Pakistan
	double lat = 31.58; double lon = 74.36;

/*
	char lat_str[20], lon_str[20];
	double lat, lon; 
*/

	// Add Delay to avoid Lockout
	Delay(10);
	
	// Initializes UART0 for Serial Communication
	// UART2 for Bluetooth, 
	// UART4 for NEO 6M GPS Module 
	UART_Init();	
	print_str("UART is enabled");
	Delay(10);
	
	// Initialize Floating Point Unit of MCU
	Enable_FPU();
	Delay(10);
	
	// Initializes Stepper Motors and Limit Switches
	Stepper_Init();
	print_str("Stepper Motors & Limit Switches are enabled");
	Delay(10);

	// Initialize RTC Chip 
	I2C_check = I2C_Init();
	Delay(10);

/*
	Step 1: Get Latitude & Longitude Data from NEO 6M GPS Module

	lat = get_latitude();
	Delay(100);
	
	lon = get_longitude();
	Delay(100);
	
	float_to_str(lat, lat_str, 3);
	float_to_str(lon, lon_str, 3);
	sprintf(print,"Latitude: %s, Longitude: %s", lat_str, lon_str);
	print_str(print);
*/
	
/*
	Step 2: Get Current Date and Time from the User and feed it to RTC chip

*/

	if (I2C_check != 0){
		print_str("RTC Module Ininitialization Failed");

		// Set dummy time variables for time
		hour = 9; min = 15; sec = 20; date = 9; month = 11; 
		
		Sun_pos = Solar_pos_calc(month, date, hour, min, sec, lat, lon);
		
		curr_time = get_time(hour, min, sec);
	}
	else {
		print_str("Getting Date/Time Details");
		UART_0_OutString("\r\nEnter Date (1-31): ");
		UART_0_InString(data,128);
		current_date.date = str2int(data);
		
		UART_0_OutString("\r\nEnter Month (1-12): ");
		UART_0_InString(data,128);
		current_date.month = str2int(data);
		
		UART_0_OutString("\r\nEnter Year (00-99): ");
		UART_0_InString(data,128);
		current_date.year = str2int(data);
		
		DS1307_set_date(&current_date);
		
		UART_0_OutString("\r\nEnter Hour (0-24): ");
		UART_0_InString(data,128);
		current_time.hour = str2int(data);

		UART_0_OutString("\r\nEnter Minutes (0-59): ");
		UART_0_InString(data,128);
		current_time.minute = str2int(data);
		
		UART_0_OutString("\r\nEnter Seconds (0-59): ");
		UART_0_InString(data,128);
		current_time.second = str2int(data);	
		
		DS1307_set_time(&current_time);

		// Getting Current Date & Time from the RTC Chip DS1307
		DS1307_get_date(&rtc_date);
		DS1307_get_time(&rtc_time);
		
		sprintf(print,"\r\nDate: %s Time: %s\r\n", date_to_string(&rtc_date), time_to_string(&rtc_time));
		print_str(print);

		Sun_pos = Solar_pos_calc(rtc_date.month, rtc_date.date, rtc_time.hour, rtc_time.minute, rtc_time.second, lat, lon);
	
		curr_time = get_time(rtc_time.hour, rtc_time.minute, rtc_time.second);
	}	

/*
	Step 3: Home the linear parabolic reflector
*/
	

	//curr_azimuth = x_axis_origin;

/*
	Step 4: Use SPA (Sun Position Algorithm to find Solar Azimuthal and Solar Elevation Angles)

	Sun_pos[2] = Sunrise
	Sun_pos[3] = Solar Noon
	Sun_pos[4] = Sunset
	Sun_pos[5] = Zenith Angle
	Sun_pos[6] = Elevation Angle
	Sun_pos[7] = Azimuthal Angle
*/
	
	float_to_str(Sun_pos[2],Sunrise,2);
	float_to_str(Sun_pos[3],SolarNoon,2);
	float_to_str(Sun_pos[4],Sunset,2);
	float_to_str(Sun_pos[5],ZenithAngle,2);
	float_to_str(Sun_pos[7],AzimuthAngle,2);
	
	sprintf(print,"Sunrise: %s\r\nSolar Noon: %s\r\nSunset: %s",Sunrise,SolarNoon,Sunset);
	print_str(print);
	sprintf(print,"Current Solar Zenith Angle: %s\r\nCurrent Solar Azimuthal Angle: %s",ZenithAngle,AzimuthAngle);
	print_str(print);

	print_str("Homing the Concentrator");
	//Homing();
	
	while (GPIO_PORTE_DATA_R && LIMIT_y_axis == 0x01) {
		move_y_axis(1,CW);
	}
	print_str("Successfully Homed Concentrator");
	curr_zenith = y_axis_origin;
	
	// Between Sunrise and Solar Noon, where Zenith Angle decreases from 90 degrees to 0 degrees
	if ((curr_time > Sun_pos[2]) && (curr_time < (Sun_pos[3] - get_time(0,10,0)))){
		curr_zenith = y_axis_origin;
		curr_azimuth = x_axis_origin;
		
		if (curr_zenith > Sun_pos[5]){
			zenith_to_move = curr_zenith - Sun_pos[5];
			move_y_axis(zenith_to_move,CCW);
			curr_zenith = Sun_pos[5];
		}
		
		// For times like 6 - 9 am when zenith angle is greater than y_axis_origin degrees, the system won't 
		// move to the required angle, else it would just stay at origin 
	
		Delay(3000);
		
		//curr_azimuth = Sun_pos[7];
		//move_x_axis(curr_azimuth,CCW);
		
		//Delay(3000);
		
		// Initially the system has basically set the current azimuth and current zenith angle respectively and 
		// will move every 10 minutes as the azimuth and zenith changes during the day with Sun's movement
	}
	
	// Solar Noon Time (It gives a margin of 20 minutes where system will have zero zenith angle)
	else if ((curr_time >= (Sun_pos[3] - get_time(0,10,0))) && (curr_time <= (Sun_pos[3] + get_time(0,10,0)))){
		curr_zenith = y_axis_origin;
		curr_azimuth = 0;
	
		move_y_axis(curr_zenith,CCW);
		curr_zenith = 0;

		Delay(3000);
		
		//curr_azimuth = Sun_pos[7];
		//move_x_axis(curr_azimuth,CCW);
	
		//Delay(3000);
	}
	
	// Between Solar Noon and Sunset, where Zenith Angle increases from 0 degrees to 90 degrees
	else if ((curr_time > (Sun_pos[3] + get_time(0,10,0))) && (curr_time < Sun_pos[4])){
		move_y_axis(curr_zenith,CCW);
		curr_zenith = 0;
		Delay(1500);
		
		if (Sun_pos[5] > curr_zenith){
			zenith_to_move = Sun_pos[5] - curr_zenith;
			move_y_axis(zenith_to_move,CCW);
		}

		Delay(3000);
		
		//curr_azimuth = Sun_pos[7];
		//move_x_axis(curr_azimuth,CCW);
		
		//Delay(3000);
	}	
	
	// Time after Sunset till Sunrise
	else if ((curr_time >= Sun_pos[4]) && (curr_time <= Sun_pos[2])){
		curr_zenith = y_axis_origin;
		//curr_azimuth = x_axis_origin;
	}	
			
	count = 0;
	// Initialize Systick Timer for continous working of the model
	SysTick_Init();
	
	while(true){
		if ((check == true) && (count == 900)){	//runs every 15 minutes (15*60 = 900 seconds)
				
			check = false;
			count = 0;
			
			// Getting Current Date & Time from the RTC Chip DS1307
			DS1307_get_date(&rtc_date);
			DS1307_get_time(&rtc_time);
			
			sprintf(print,"Date: %s Time: %s", date_to_string(&rtc_date), time_to_string(&rtc_time));
			print_str(print);
			
			// Get current time in hours
			curr_time = get_time(rtc_time.hour, rtc_time.minute, rtc_time.second);
			
			// Get current solar azimuthal and zenith angle
			Sun_pos = Solar_pos_calc(rtc_date.month, rtc_date.date, rtc_time.hour, rtc_time.minute, rtc_time.second, lat, lon);
			
			// Between Sunrise and Sunset
			if ((curr_time > Sun_pos[2]) && (curr_time < Sun_pos[4])){
				float_to_str(Sun_pos[5],ZenithAngle,2);
				float_to_str(Sun_pos[7],AzimuthAngle,2);
				sprintf(print,"Current Solar Zenith Angle: %s\r\nCurrent Solar Azimuthal Angle: %s",ZenithAngle,AzimuthAngle);
				print_str(print);
				
				// Between Sunrise and Solar Noon, where Zenith Angle decreases from 90 degrees to 0 degrees
				if ((curr_time > Sun_pos[2]) && (curr_time < (Sun_pos[3] - get_time(0,10,0)))){
					if (curr_zenith > Sun_pos[5]){
						zenith_to_move = curr_zenith - Sun_pos[5];
						move_y_axis(zenith_to_move,CCW);
						curr_zenith = Sun_pos[5];
					}
					
					// For times like 6 - 9 am when zenith angle is greater than y_axis_origin degrees, the system won't 
					// move to the required angle, else it would just stay at origin 
					
					Delay(3000);
					
					azimuth_to_move = Sun_pos[7] - curr_azimuth;
					move_x_axis(azimuth_to_move,CCW);
					curr_azimuth = Sun_pos[7];
					
					Delay(3000);
				}
				
				// Solar Noon Time
				else if ((curr_time >= (Sun_pos[3] - get_time(0,10,0))) && (curr_time <= (Sun_pos[3] + get_time(0,10,0)))){		
					move_y_axis(curr_zenith,CCW);
					curr_zenith = 0;
	
					Delay(3000);
				
					azimuth_to_move = Sun_pos[7] - curr_azimuth;
					move_x_axis(azimuth_to_move,CCW);
					curr_azimuth = Sun_pos[7];				
				
					Delay(3000);
				}
				
				// Between Solar Noon and Sunset, where Zenith Angle increases from 0 degrees to 90 degrees
				else if ((curr_time > (Sun_pos[3] + get_time(0,10,0))) && (curr_time < Sun_pos[4])){
					if (Sun_pos[5] > curr_zenith){
						zenith_to_move = Sun_pos[5] - curr_zenith;
						move_y_axis(zenith_to_move,CCW);
					}

					Delay(3000);

					azimuth_to_move = Sun_pos[7] - curr_azimuth;
					move_x_axis(azimuth_to_move,CCW);
					curr_azimuth = Sun_pos[7];				
					
					Delay(3000);
				}	
							
				Delay(10000);
			}
		else {
				if ((curr_zenith != y_axis_origin) && (curr_azimuth !=0)){
					Homing();
				}
			}
		}
	}
}

// Systick interrupt handler -- runs every 1 second
void SysTick_Handler(void){	
	count++;
	check = true;
	ST_CTRL_R &= ~(ST_CTRL_COUNT); // Clear the count flag
}
