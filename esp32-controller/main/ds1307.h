#ifndef DS1307_I2C
#define DS1307_I2C

#include "dependencies.h"
#include "typedef_structs.h"

#define I2C_SCL_IO          22              // GPIO number for I2C master clock
#define I2C_SDA_IO          21              // GPIO number for I2C master data
#define I2C_FREQ_HZ         100000          // I2C master clock frequency
#define I2C_PORT_NUM        I2C_NUM_0       // I2C port number for master device
#define ACK_VAL             0x0             // I2C ack value
#define NACK_VAL            0x1             // I2C nack value

#define DS1307_ADDR_SECOND  0x00
#define DS1307_ADDR_MINUTE  0x01
#define DS1307_ADDR_HOUR    0x02
#define DS1307_ADDR_DAY     0x03
#define DS1307_ADDR_DATE    0x04
#define DS1307_ADDR_MONTH   0x05
#define DS1307_ADDR_YEAR    0x06

#define DS1307_I2C_ADDR     0x68

#define Monday              1
#define Tuesday             2
#define Wednesday           3
#define Thursday            4
#define Friday              5
#define Saturday            6
#define Sunday              7

void I2C_DS1307_Write(unsigned char Reg_addr, uint8_t Value, size_t size);
uint8_t I2C_DS1307_Read(unsigned char Reg_addr, size_t size);
void ds1307_init(void);
void DS1307_set_time(Data *data);
void DS1307_get_time(Data *data);
void DS1307_set_date(Data *data);
void DS1307_get_date(Data *data);
char* get_day_of_week(uint8_t i);
void time_to_string(Data *data, char *buf);
void date_to_string(Data *data, char *buf);
void number_to_string(uint8_t num, char* buf);
uint8_t decToBcd(uint8_t val);
uint8_t bcdToDec(uint8_t val);

#endif