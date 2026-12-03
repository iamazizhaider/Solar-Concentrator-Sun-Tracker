#include "dependencies.h"
#include "typedef_structs.h"
#include "spa.h"
#include "http_server.h"
#include "stepper_motor.h"
#include "ds1307.h"
#include "sht30.h"

void app_main(void)
{
    // Add delay to avoid blockout
    vTaskDelay(pdMS_TO_TICKS(10));

    // Turn of warnings from HTTP server as redirecting traffic will yield
    // lots of invalid requests
    esp_log_level_set("httpd_uri", ESP_LOG_ERROR);
    esp_log_level_set("httpd_txrx", ESP_LOG_ERROR);
    esp_log_level_set("httpd_parse", ESP_LOG_ERROR);
    
    // Initialize SPIFFS
    spiffs_init();
    vTaskDelay(pdMS_TO_TICKS(10));
        
    // Initialize Stepper Motors
    stepper_init();	
    vTaskDelay(pdMS_TO_TICKS(10));
	
    // Home the Stepper Motors
    x_axis_homed = false, y_axis_homed = false;
	Homing();

    // Initialize WiFi Driver
    wifi_init();
   
    // Start the server for the first time
    start_webserver();    
    vTaskDelay(pdMS_TO_TICKS(10));
}