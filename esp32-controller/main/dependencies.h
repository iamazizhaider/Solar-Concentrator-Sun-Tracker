#ifndef DEPENDENCIES_H
#define DEPENDENCIES_H

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <dirent.h>
#include <math.h>
#include <cJSON.h>
#include <inttypes.h>
#include <sys/param.h>

#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"

#include "nvs_flash.h"
#include "esp_eth.h"
#include "esp_timer.h"
#include "esp_err.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_tls.h"
#include "esp_mac.h"
#include "esp_wifi.h"
#include "esp_system.h"
#include "esp_spiffs.h"
#include "esp_netif.h"
#include "lwip/inet.h"
#include "esp_http_server.h"
#include <esp_https_server.h>
#include "sdkconfig.h"
#include <rom/ets_sys.h>
#include "esp_task_wdt.h"

#include "driver/gpio.h"
#include "driver/ledc.h"
#include "driver/i2c.h"

// Different color modes for printing 
#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"

// Different modes of operation
#define SYSTEM_START_MODE       0
#define SUN_TRACKING_MODE       1
#define NIGHT_STOW_MODE         2
#define EMERGENCY_STOP_MODE     3

#define y_axis_origin 		85
#define x_axis_origin 		0

// 10 Minutes System Refresh Interval
#define SYSTEM_REFRESH_INTERVAL   600000  

#endif