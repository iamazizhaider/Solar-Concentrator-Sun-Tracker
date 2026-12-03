#include "ds1307.h"

uint8_t decToBcd(uint8_t val) {
    uint8_t bcd = 0;
    if (val >= 10){
        bcd = (uint8_t)(((val / 10) << 4) | (val % 10));
    }
    return bcd;
}

uint8_t bcdToDec(uint8_t val) {
    return (uint8_t)((val >> 4) * 10) | (val & ((uint8_t)0x0F));
}

void I2C_DS1307_Write(unsigned char Reg_addr, uint8_t Value, size_t size) {
    i2c_cmd_handle_t cmd = i2c_cmd_link_create();
    i2c_master_start(cmd);
    i2c_master_write_byte(cmd, (DS1307_I2C_ADDR << 1) | I2C_MASTER_WRITE, true);
    i2c_master_write_byte(cmd, Reg_addr, true);
    i2c_master_write_byte(cmd, Value, true);
    i2c_master_stop(cmd);
    esp_err_t ret = i2c_master_cmd_begin(I2C_PORT_NUM, cmd, pdMS_TO_TICKS(1000));
    i2c_cmd_link_delete(cmd);

    if (ret != ESP_OK) {
        printf("Failed to write data\n");
    }
}

uint8_t I2C_DS1307_Read(unsigned char Reg_addr, size_t size) {
    uint8_t value;
    i2c_cmd_handle_t cmd = i2c_cmd_link_create();
    i2c_master_start(cmd);
    i2c_master_write_byte(cmd, (DS1307_I2C_ADDR << 1) | I2C_MASTER_WRITE, true);
    i2c_master_write_byte(cmd, Reg_addr, true);
    i2c_master_start(cmd);
    i2c_master_write_byte(cmd, (DS1307_I2C_ADDR << 1) | I2C_MASTER_READ, true);

    if (size > 1) {
        i2c_master_read(cmd, &value, size - 1, I2C_MASTER_ACK);
    }

    i2c_master_read_byte(cmd, &value, I2C_MASTER_NACK);
    i2c_master_stop(cmd);

    esp_err_t ret = i2c_master_cmd_begin(I2C_PORT_NUM, cmd, pdMS_TO_TICKS(1000));
    i2c_cmd_link_delete(cmd);

    if (ret != ESP_OK) {
        printf("Failed to read data\n");
        return 0; // Return an invalid value on failure
    } else {
        return value;
    }
}

// Here we have used pin 21 as SDA and pin 22 as SCL
void ds1307_init(void) {
    i2c_config_t conf = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = I2C_SDA_IO,
        .scl_io_num = I2C_SCL_IO,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = I2C_FREQ_HZ,
    };
    i2c_param_config(I2C_PORT_NUM, &conf);

    ESP_ERROR_CHECK(i2c_driver_install(I2C_PORT_NUM, conf.mode, 0, 0, 0));
}

void DS1307_set_time(Data *data){
    I2C_DS1307_Write(DS1307_ADDR_SECOND, decToBcd(0), 1);
    I2C_DS1307_Write(DS1307_ADDR_MINUTE, decToBcd(data->time.minute), 1);
    I2C_DS1307_Write(DS1307_ADDR_HOUR, decToBcd(data->time.hour), 1);
}

void DS1307_set_date(Data *data) {
    I2C_DS1307_Write(DS1307_ADDR_DATE, decToBcd(data->date.day), 1);
    I2C_DS1307_Write(DS1307_ADDR_MONTH, decToBcd(data->date.month), 1);
    I2C_DS1307_Write(DS1307_ADDR_YEAR, decToBcd(data->date.year), 1);
}


void DS1307_get_time(Data *data) {
    data->time.minute = bcdToDec(I2C_DS1307_Read(DS1307_ADDR_MINUTE, 1));
    data->time.hour = bcdToDec(I2C_DS1307_Read(DS1307_ADDR_HOUR, 1));
}

void DS1307_get_date(Data *data) {
    data->date.day = bcdToDec(I2C_DS1307_Read(DS1307_ADDR_DATE, 1));
    data->date.month = bcdToDec(I2C_DS1307_Read(DS1307_ADDR_MONTH, 1));
    data->date.year = bcdToDec(I2C_DS1307_Read(DS1307_ADDR_YEAR, 1));
}

char* get_day_of_week(uint8_t i) {
    switch(i) {
        case Monday:     return "Monday";
        case Tuesday:    return "Tuesday";
        case Wednesday:  return "Wednesday";
        case Thursday:   return "Thursday";
        case Friday:     return "Friday";
        case Saturday:   return "Saturday";
        case Sunday:     return "Sunday";
    }
    return NULL;
}

void number_to_string(uint8_t num, char* buf) {
    if (num < 10) {
        buf[0] = '0';
        buf[1] = num + 48; // Convert to ASCII
    } else {
        buf[0] = (num / 10) + 48;    // Convert to ASCII
        buf[1] = (num % 10) + 48;    // Convert to ASCII
    }
}

void time_to_string(Data *data, char *buf) {
    number_to_string(data->time.hour, &buf[0]);
    buf[2] = ':';
    number_to_string(data->time.minute, &buf[3]);
    buf[5] = '\0';
}

void date_to_string(Data *data, char *buf) {
    if (buf == NULL) {
        // Handle invalid buffer
        return;
    }

    buf[2] = '/';
    buf[5] = '/';
    buf[6] = '2';
    buf[7] = '0';

    number_to_string(data->date.day, &buf[0]);
    number_to_string(data->date.month, &buf[3]);
    number_to_string(data->date.year, &buf[8]);

    buf[10] = '\0';
}
