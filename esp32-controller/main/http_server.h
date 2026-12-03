#ifndef HTTP_SERVER_H
#define HTTP_SERVER_H

#include "dependencies.h"
#include "typedef_structs.h"
#include "spa.h"
#include "stepper_motor.h"
#include "ds1307.h"




#define SSID        "YOUR_WIFI_SSID"
#define PSWD        "YOUR_WIFI_PASSWORD"

bool validateData(Data *data);
void parseFormData(char *buf, Data *data);
void parseDateTime(const char *dateStr, const char *timeStr);
// void get_coordinates_from_location(Data *data);
void wifi_event_handler(void *event_handler_arg, esp_event_base_t event_base, int32_t event_id, void *event_data);
void wifi_init(void);
esp_err_t root_get_handler(httpd_req_t *req);
esp_err_t page2_handler(httpd_req_t *req);
esp_err_t get_date_time_handler(httpd_req_t *req);
esp_err_t send_data_handler(httpd_req_t *req);
esp_err_t stop_btn_handler(httpd_req_t *req);
esp_err_t homing_btn_handler(httpd_req_t *req);
esp_err_t date_time_handler(httpd_req_t *req);
httpd_handle_t start_webserver(void);
void spiffs_init(void);

extern bool coordinates_set;
extern bool data_set;
extern volatile bool isStopped;
extern bool homing_req;
extern Data form_data;

extern int current_mode;

#endif