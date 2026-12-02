#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "tm4c123gh6pm.h"
#include "ds1307.h"

// This function is used to send one byte of data to the slave device  
void I2C_Reg_Write(unsigned char Slave_addr, unsigned char Reg_addr, uint8_t Value){
	
  // Wait for the master to become idle
	while(I2CM_STATUS_R & 0x01)
	{ };
	
	// Configure the slave address for write operation
	I2CM_SLAVE_ADDR_R = (Slave_addr << 1);

	// Configure the register to be written
	I2CM_DATA_R = Reg_addr;

	// Congigure the command to be performed
	I2CM_CONTROL_R = I2CM_CMD_BURST_SEND_START;

	// Wait until master is done 
	while(I2CM_STATUS_R & 0x01)
	{ };

	// Configure the register to be written
	I2CM_DATA_R = Value;

	// Congigure the command to be performed
	I2CM_CONTROL_R = I2CM_CMD_BURST_SEND_CONT;

	// Wait until master is done 
	while(I2CM_STATUS_R & 0x01)
	{ };

	// Congigure the command to be performed
	I2CM_CONTROL_R = I2CM_CMD_BURST_SEND_FINISH;

	// Wait until master is done 
	while(I2CM_STATUS_R & 0x01)
	{ };
}

// This function is used to receive one byte of data. First, the master will 
// perform write operation to the slave using the slave address and register address
// and then read from the register address by first specifying the slave address again 
// along with the RS (Receive/Send) Signal set to 1
uint8_t I2C_Reg_Read(unsigned char Slave_addr, unsigned char Reg_addr){
  
  uint8_t value = 0;

	// Wait for the master to become idle
	while(I2CM_STATUS_R & 0x01)
	{ };
	
	// Configure the slave address for write operation
	I2CM_SLAVE_ADDR_R = (Slave_addr << 1);

	// Configure the register address to be read
	I2CM_DATA_R = Reg_addr;

	// Congigure the command to be performed
	I2CM_CONTROL_R = I2CM_CMD_SINGLE_SEND;

	// Wait until master is done 
	while(I2CM_STATUS_R & 0x01)
	{ };

	// Configure the slave address for read operation
	I2CM_SLAVE_ADDR_R = ((Slave_addr << 1) | 0x01);

	// Congigure the command to be performed
	I2CM_CONTROL_R = I2CM_CMD_SINGLE_RECEIVE;

	// Wait until master is done 
	while(I2CM_STATUS_R & 0x01)
	{ };

	// Read the data received
	value = I2CM_DATA_R;
	
	return value;
}

// Enabling I2C Module 1 - Connected with PA6 (SCL) & PA7 (SDA)
// If it return 1, Initialization of I2C is failed else successfull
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

uint8_t DS1307_Init(void)
{	
	uint8_t clock_state;
	
	I2C_Init();
	
	// Make Clock Halt = 0 in Reg_Addr = 0x00 of RTC Chip to start the clock
	I2C_Reg_Write(DS1307_I2C_ADDR,DS1307_ADDR_SECOND,0x00);
	
	// Confirm whether the Clock Halt is set to 0 or not
	clock_state = I2C_Reg_Read(DS1307_I2C_ADDR,DS1307_ADDR_SECOND);
	
	return ((clock_state >> 7) & 0x1);
}

void DS1307_set_time(RTC_time_t *rtc_time){
	uint8_t second, hour; 
	
	// For second
	second = decToBcd(rtc_time->second);
	second &= ~(1 << 7);
	I2C_Reg_Write(DS1307_I2C_ADDR,DS1307_ADDR_SECOND,second);
	
	// For minute
	I2C_Reg_Write(DS1307_I2C_ADDR,DS1307_ADDR_MINUTE,decToBcd(rtc_time->minute));
	
	// For hour
	hour = decToBcd(rtc_time->hour);
	hour &= ~(1 << 6);
	I2C_Reg_Write(DS1307_I2C_ADDR,DS1307_ADDR_HOUR,hour);
}

void DS1307_get_time(RTC_time_t *rtc_time){
	uint8_t second, minute, hour; 
	
	second = I2C_Reg_Read(DS1307_I2C_ADDR,DS1307_ADDR_SECOND);
	rtc_time->second = bcdToDec(second);
	
	minute = I2C_Reg_Read(DS1307_I2C_ADDR,DS1307_ADDR_MINUTE);
	rtc_time->minute = bcdToDec(minute);
	
	hour = I2C_Reg_Read(DS1307_I2C_ADDR,DS1307_ADDR_HOUR);
	rtc_time->hour = bcdToDec(hour);
}

void DS1307_set_date(RTC_date_t *rtc_date){	
	// For day
	I2C_Reg_Write(DS1307_I2C_ADDR,DS1307_ADDR_DAY,decToBcd(rtc_date->day));

	// For date
	I2C_Reg_Write(DS1307_I2C_ADDR,DS1307_ADDR_DATE,decToBcd(rtc_date->date));

	// For month
	I2C_Reg_Write(DS1307_I2C_ADDR,DS1307_ADDR_MONTH,decToBcd(rtc_date->month));

	// For year
	I2C_Reg_Write(DS1307_I2C_ADDR,DS1307_ADDR_YEAR,decToBcd(rtc_date->year));	
}

void DS1307_get_date(RTC_date_t *rtc_date){
	rtc_date->day = bcdToDec(I2C_Reg_Read(DS1307_I2C_ADDR,DS1307_ADDR_DAY));
	rtc_date->date = bcdToDec(I2C_Reg_Read(DS1307_I2C_ADDR,DS1307_ADDR_DATE));
	rtc_date->month = bcdToDec(I2C_Reg_Read(DS1307_I2C_ADDR,DS1307_ADDR_MONTH));
	rtc_date->year = bcdToDec(I2C_Reg_Read(DS1307_I2C_ADDR,DS1307_ADDR_YEAR));
}

char* get_day_of_week(uint8_t i){
	switch(i){
	case Monday: 			return "Monday"; 
	case Tuesday: 		return "Tuesday"; 
	case Wednesday: 	return "Wednesday"; 
	case Thursday: 		return "Thursday"; 
	case Friday: 			return "Friday"; 
	case Saturday: 		return "Saturday"; 	
	case Sunday: 			return "Sunday"; 		
}
	return NULL;
}

void number_to_string (uint8_t num, char* buf){
	if (num < 10){
		buf[0] = '0';
		buf[1] = num + 48; // Convert to ASCII
	}
	else {
		buf[0] = (num/10) + 48;	// Convert to ASCII
		buf[1] = (num%10) + 48; // Convert to ASCII
	}
}

// hh:mm:ss
char* time_to_string (RTC_time_t *rtc_time){
	static char buf[9];
	
	buf[2] = ':';
	buf[5] = ':';
	
	number_to_string(rtc_time->hour,&buf[0]);
	number_to_string(rtc_time->minute,&buf[3]);
	number_to_string(rtc_time->second,&buf[6]);
	
	buf[8] = '\0';
	return buf;
}

// dd/mm/yy
char* date_to_string (RTC_date_t *rtc_date){
	static char buf[11];
	
	buf[2] = '/';
	buf[5] = '/';
	buf[6] = '2';
	buf[7] = '0';
	
	number_to_string(rtc_date->date,&buf[0]);
	number_to_string(rtc_date->month,&buf[3]);
	number_to_string(rtc_date->year,&buf[8]);
	
	buf[10] = '\0';
	return buf;
}
