#ifndef SHT30_I2C
#define SHT30_I2C

#include "dependencies.h"
#include "typedef_structs.h"

#define I2C_PORT_NUM        I2C_NUM_0       // I2C port number for master device
#define SHT30_I2C_ADDR      0x44            // SHT30 I2C address

void SHT30_Read(unsigned char Reg_addr, uint8_t* data, size_t size);
void SHT30_Write(unsigned char Reg_addr, uint8_t* data, size_t size);
float get_rel_humdity(void);    // Function to get relative humidity (Output is in percentage)
float get_temperature(void);    // Function to get temperature (Output is in Celcius Centigrade)

#endif