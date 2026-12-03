#include "sht30.h"

void SHT30_Write(unsigned char Reg_addr, uint8_t* data, size_t size) {
    i2c_cmd_handle_t cmd = i2c_cmd_link_create();
    i2c_master_start(cmd);
    i2c_master_write_byte(cmd, (SHT30_I2C_ADDR << 1) | I2C_MASTER_WRITE, true);
    i2c_master_write_byte(cmd, Reg_addr, true);
    i2c_master_write(cmd, data, size, true);
    i2c_master_stop(cmd);
    esp_err_t ret = i2c_master_cmd_begin(I2C_PORT_NUM, cmd, pdMS_TO_TICKS(1000));
    i2c_cmd_link_delete(cmd);

    if (ret != ESP_OK) {
        printf("Failed to write data\n");
    }
}

void SHT30_Read(unsigned char Reg_addr, uint8_t* data, size_t size) {
    i2c_cmd_handle_t cmd = i2c_cmd_link_create();
    i2c_master_start(cmd);
    i2c_master_write_byte(cmd, (SHT30_I2C_ADDR << 1) | I2C_MASTER_WRITE, true);
    i2c_master_write_byte(cmd, Reg_addr, true);
    i2c_master_start(cmd);
    i2c_master_write_byte(cmd, (SHT30_I2C_ADDR << 1) | I2C_MASTER_READ, true);

    if (size > 1) {
        i2c_master_read(cmd, data, size - 1, I2C_MASTER_ACK);
    }

    i2c_master_read_byte(cmd, data + size - 1, I2C_MASTER_NACK);
    i2c_master_stop(cmd);

    esp_err_t ret = i2c_master_cmd_begin(I2C_PORT_NUM, cmd, pdMS_TO_TICKS(1000));
    i2c_cmd_link_delete(cmd);

    if (ret != ESP_OK) {
        printf("Failed to read data\n");
    }
}

float get_rel_humdity(void){
    float relative_humidity;

    // Command to measure high precision with clock stretching enabled
    uint8_t data_to_write[2] = {0x2C, 0x06};
    SHT30_Write(0x24, data_to_write, 2);

    // Delay to allow the sensor to complete the measurement
    vTaskDelay(pdMS_TO_TICKS(50)); 

    // 6 bytes to read temperature and humidity data
    uint8_t data_to_read[6]; 
    SHT30_Read(0x00, data_to_read, 6);

    // Third and Fourth Bytes are Relative Humidity
    // Sixth Byte for Checksum of Relative Humidity

    // Process received data for temperature and humidity
    uint16_t srh_raw = (data_to_read[3] << 8) | data_to_read[4];
    uint16_t st_raw = (data_to_read[0] << 8) | data_to_read[1];

    relative_humidity = 100 * ((float)srh_raw / 65535); // SRH conversion formula

    return relative_humidity;
}

float get_temperature(void){
    float temperature_celsius;

    // Command to measure high precision with clock stretching enabled
    uint8_t data_to_write[2] = {0x2C, 0x06};
    SHT30_Write(0x24, data_to_write, 2);

    // Delay to allow the sensor to complete the measurement
    vTaskDelay(pdMS_TO_TICKS(50)); 

    // 6 bytes to read temperature and humidity data
    uint8_t data_to_read[6]; 
    SHT30_Read(0x00, data_to_read, 6);
        
    // First Two Bytes are Temperature
    // Third Byte for Checksum of Temperature

    // Process received data for temperature and humidity
    uint16_t srh_raw = (data_to_read[3] << 8) | data_to_read[4];
    uint16_t st_raw = (data_to_read[0] << 8) | data_to_read[1];

    temperature_celsius = -45 + 175 * ((float)st_raw / 65535); // ST conversion formula

    return temperature_celsius;
}