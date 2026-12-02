#include <stdint.h>

/* Bit 7 of Register 0 is the clock halt (CH) bit. 
	 When this bit is set to 1, the oscillator is disabled. 
	 When cleared to 0, the oscillator is enabled. 
	 
	 The DS1307 can be run in either 12-hour or 24-hour mode. 
	 Bit 6 of the hours register is defined as the 12-hour or 24-hour mode-select bit.*/

#define DS1307_ADDR_SECOND	0x00
#define DS1307_ADDR_MINUTE	0x01
#define DS1307_ADDR_HOUR		0x02
#define DS1307_ADDR_DAY			0x03
#define DS1307_ADDR_DATE		0x04
#define DS1307_ADDR_MONTH		0x05
#define DS1307_ADDR_YEAR		0x06

#define DS1307_I2C_ADDR			0x68

#define Monday							1
#define Tuesday							2
#define Wednesday						3
#define Thursday						4
#define Friday							5
#define Saturday						6
#define Sunday							7

typedef struct 
{
	uint8_t second;
	uint8_t minute;
	uint8_t hour;
}RTC_time_t;

typedef struct 
{
	uint8_t day;
	uint8_t date;
	uint8_t month;
	uint8_t year;
}RTC_date_t;

void I2C_Reg_Write(unsigned char Slave_addr, unsigned char Reg_addr, uint8_t Value);
uint8_t I2C_Reg_Read(unsigned char Slave_addr, unsigned char Reg_addr);
void I2C_Init(void);
uint8_t DS1307_Init(void);
void DS1307_set_time(RTC_time_t *rtc_time);
void DS1307_get_time(RTC_time_t *rtc_time);
void DS1307_set_date(RTC_date_t *rtc_date);
void DS1307_get_date(RTC_date_t *rtc_date);
char* get_day_of_week(uint8_t i);
char* date_to_string (RTC_date_t *rtc_date);
char* time_to_string (RTC_time_t *rtc_time);
void number_to_string (uint8_t num, char* buf);
