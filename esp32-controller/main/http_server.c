#include "http_server.h"

bool data_set = false;
volatile bool isStopped = false;
bool homing_req = false;
bool coordinates_set = false;

int current_mode = SYSTEM_START_MODE;

double curr_zenith = 0; 
double curr_azimuth = 0;
double zenith_to_move, azimuth_to_move;
double con_zenith, con_azimuthal;
bool home_system_at_first_run = false;

Data form_data;

bool validateData(Data *data) {
    // Validate date
    if (data->date.day < 1 || data->date.day > 31 ||
        data->date.month < 1 || data->date.month > 12 ||
        data->date.year < 0 || data->date.year > 99) {
        return false;
    }

    // Validate time
    if (data->time.hour < 0 || data->time.hour > 24 ||
        data->time.minute < 0 || data->time.minute > 59) {
        return false;
    }

    return true;
}

void parseFormData(char *buf, Data *data) {
    // Make a copy of buf because strtok modifies the original string
    char *copy = strdup(buf);
    if (copy == NULL) {
        fprintf(stderr, "Memory allocation error\n");
        exit(EXIT_FAILURE);
    }

    char *token = strtok(copy, "&");
    while (token != NULL) {
        // printf("%s\n", token);
        
        if (strstr(token, "date") != NULL){
            sscanf(token, "date=%d%%2F%d%%2F%d", &data->date.day, &data->date.month, &data->date.year);
            data->date.year -= 2000;            
            // printf("Date: %d/%d/%d\n", data->date.day, data->date.month, data->date.year);
        }
        else if (strstr(token, "time") != NULL){
            sscanf(token, "time=%d%%3A%d%%3A%d", &data->time.hour, &data->time.minute, &data->time.second);
            // printf("Time: %d:%d:%d\n", data->time.hour, data->time.minute, data->time.second);
        }
        else if (strstr(token, "manualCoordinates=on") != NULL){
            coordinates_set = true;
        }
        else if ((strstr(token, "latitude") != NULL)  &&  (!coordinates_set)){
            sscanf(token, "latitude=%f", &data->coordinates.latitude);
            // printf("Latitude: %.2f\n", data->coordinates.latitude);
        }
        else if ((strstr(token, "longitude") != NULL) &&  (!coordinates_set)){
            sscanf(token, "longitude=%f", &data->coordinates.longitude);
            // printf("Longitude: %.2f\n", data->coordinates.longitude);
        }     
        else if ((strstr(token, "manual_lat") != NULL)  &&  (coordinates_set)){
            sscanf(token, "manual_lat=%f", &data->coordinates.latitude);
            // printf("Manually Entered Latitude: %.2f\n", data->coordinates.latitude);
        }
        else if ((strstr(token, "manual_lon") != NULL) &&  (coordinates_set)){
            sscanf(token, "manual_lon=%f", &data->coordinates.longitude);
            // printf("Manually Entered Longitude: %.2f\n", data->coordinates.longitude);
        }         

        token = strtok(NULL, "&");
    }
    free(copy);  // Free the allocated memory for the copy
}

void parseDateTime(const char *dateStr, const char *timeStr) {
    // Parsing date
    sscanf(dateStr, "%d/%d/%d", &form_data.date.day, &form_data.date.month, &form_data.date.year);
    form_data.date.year -= 2000;     
    
    // Parsing time
    sscanf(timeStr, "%d:%d:%d", &form_data.time.hour, &form_data.time.minute, &form_data.time.second);

    printf("Date: %d-%d-%d\n", form_data.date.day, form_data.date.month, form_data.date.year);
    printf("Time: %d:%d:%d\n", form_data.time.hour, form_data.time.minute, form_data.time.second);

}

void wifi_event_handler(void *event_handler_arg, esp_event_base_t event_base, int32_t event_id, void *event_data)
{
    switch (event_id)
    {
        case WIFI_EVENT_STA_START:
            printf("Wifi connecting ... \n");
            break;
        case WIFI_EVENT_STA_CONNECTED:
            printf("WiFi connected ... \n");
            break;
        case WIFI_EVENT_STA_DISCONNECTED:
            printf("Wifi lost connection ... \n");
            break;
        case IP_EVENT_STA_GOT_IP:
            printf("WiFi got IP ... \n");
            break;
        default:
            break;
    }
}

void wifi_init(void)
{
    esp_err_t ret;

    // Initialize NVS
    ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    // Initialize lwIP, a lightweight TCP/IP library stack.
    ESP_ERROR_CHECK(esp_netif_init());

    // Creates the event task that receives WiFi and TCP/IP events which are also called default event loop.
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    
    esp_netif_create_default_wifi_sta();                        // WiFi station
    wifi_init_config_t wifi_init = WIFI_INIT_CONFIG_DEFAULT();  // WiFi initiation
    ESP_ERROR_CHECK(esp_wifi_init(&wifi_init));

    // 2 - Wi-Fi Configuration Phase
    esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, wifi_event_handler, NULL);
    esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, wifi_event_handler, NULL);
    
    wifi_config_t wifi_configuration = {
        .sta = {
            .ssid = SSID,
            .password = PSWD},
        };
    
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_set_config(ESP_IF_WIFI_STA,&wifi_configuration));
     
    // 3 - Wi-Fi Start Phase
    ESP_ERROR_CHECK(esp_wifi_start());
     
    // 4 - Wi-FI Connect Phase
    ESP_ERROR_CHECK(esp_wifi_connect());
}

esp_err_t root_get_handler(httpd_req_t *req)
{
    if (!data_set){
    // Open the HTML file
    FILE* file = fopen("/spiffs/page1.html", "r");
    if (file == NULL) {
        printf("Failed to open file");
        return ESP_FAIL;
    }

    // Get file length
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, 0, SEEK_SET);

    // Allocate memory for file content
    char* buffer = (char*)malloc(size + 1);
    if (buffer == NULL) {
        fclose(file);
        printf("Failed to allocate memory for file content");
        return ESP_FAIL;
    }

    // Read file content into buffer
    size_t bytes_read = fread(buffer, 1, size, file);
    if (bytes_read != size) {
        fclose(file);
        free(buffer);
        printf("Failed to read file content");
        return ESP_FAIL;
    }
    buffer[size] = '\0'; // Null-terminate the string

    // Close the file
    fclose(file);

    // Send the file contents as the HTTP response
    httpd_resp_send(req, buffer, size);

    // Free dynamically allocated memory
    free(buffer);
    } 
    else {
    // Serve the Page 2 if data has already been set
    FILE* file = fopen("/spiffs/page2.html", "r");
    if (file == NULL) {
        printf("Failed to open file");
        return ESP_FAIL;
    }

    // Get file length
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, 0, SEEK_SET);

    // Allocate memory for file content
    char* buffer = (char*)malloc(size + 1);
    if (buffer == NULL) {
        fclose(file);
        printf("Failed to allocate memory for file content");
        return ESP_FAIL;
    }

    // Read file content into buffer
    size_t bytes_read = fread(buffer, 1, size, file);
    if (bytes_read != size) {
        fclose(file);
        free(buffer);
        printf("Failed to read file content");
        return ESP_FAIL;
    }
    buffer[size] = '\0'; // Null-terminate the string

    // Close the file
    fclose(file);

    // Send the file contents as the HTTP response
    httpd_resp_send(req, buffer, size);

    // Free dynamically allocated memory
    free(buffer);

    data_set = validateData(&form_data);
    }
    return ESP_OK;
}

esp_err_t page2_handler(httpd_req_t *req)
{
    char* buf;

    // Get the content length of the request body
    int content_length = req->content_len;

    // Allocate memory for the request body
    buf = malloc(content_length + 1);
    if (buf == NULL) {
        httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "Failed to allocate memory");
        return ESP_FAIL;
    }

    // Read the request body into the buffer
    int ret = httpd_req_recv(req, buf, content_length);
    if (ret <= 0) {
        free(buf);
        httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "Failed to receive data");
        return ESP_FAIL;
    }

    // Null-terminate the buffer
    buf[ret] = '\0';

    // printf("Data: %s\n",buf);

    parseFormData(buf, &form_data);
    
    // Free dynamically allocated memory
    free(buf);

    // Serve the Page 2 first and then validate the data
    FILE* file = fopen("/spiffs/page2.html", "r");
    if (file == NULL) {
        printf("Failed to open file");
        return ESP_FAIL;
    }

    // Get file length
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, 0, SEEK_SET);

    // Allocate memory for file content
    char* buffer = (char*)malloc(size + 1);
    if (buffer == NULL) {
        fclose(file);
        printf("Failed to allocate memory for file content");
        return ESP_FAIL;
    }

    // Read file content into buffer
    size_t bytes_read = fread(buffer, 1, size, file);
    if (bytes_read != size) {
        fclose(file);
        free(buffer);
        printf("Failed to read file content");
        return ESP_FAIL;
    }
    buffer[size] = '\0'; // Null-terminate the string

    // Close the file
    fclose(file);

    // Send the file contents as the HTTP response
    httpd_resp_send(req, buffer, size);

    // Free dynamically allocated memory
    free(buffer);

    data_set = validateData(&form_data);
    
    // printf("Date: %02d-%02d-%02d\n", form_data.date.day, form_data.date.month, form_data.date.year);
    // printf("Time: %d:%d:%d\n", form_data.time.hour, form_data.time.minute, form_data.time.second);
    // printf("Latitude: %.2f\n", form_data.coordinates.latitude);
    // printf("Longitude: %.2f\n", form_data.coordinates.longitude); 
    
    return ESP_OK;
}

// Handler function for the /get_data endpoint
esp_err_t get_date_time_handler(httpd_req_t *req) {
    // Buffer to store the request body
    char buf[100];

    // Read the request body
    httpd_req_recv(req, buf, sizeof(buf));

    // Parse the request body as JSON
    cJSON *json = cJSON_Parse(buf);

    // Check if the "homing" key exists in the JSON and has a boolean value
    cJSON *curr_date = cJSON_GetObjectItemCaseSensitive(json, "curr_date");
    const char *curr_date_str = curr_date->valuestring;
    // printf("Date: %s\n", curr_date_str);

    cJSON *curr_time = cJSON_GetObjectItemCaseSensitive(json, "curr_time");
    const char *curr_time_str = curr_time->valuestring;
    // printf("Time: %s\n", curr_time_str);

    parseDateTime(curr_date_str, curr_time_str);

    // Cleanup cJSON object
    cJSON_Delete(json);

    return ESP_OK;
}

esp_err_t send_data_handler(httpd_req_t *req) {  
    get_concentrator_position(&form_data);
    
    // printf("Current Time: %s\n", get_time_string(get_time(form_data.time.hour, form_data.time.minute, form_data.time.second)));
    // printf("Sunrise: %s\n", get_time_string(form_data.time.sunrise));
    // printf("Sunset: %s\n", get_time_string(form_data.time.sunset));

    int current_time = get_time_in_min(form_data.time.hour, form_data.time.minute, form_data.time.second); 
    int sunrise_time = get_time_in_min(form_data.sunrise.hour, form_data.sunrise.minute, form_data.sunrise.second); 
    int sunset_time = get_time_in_min(form_data.sunset.hour, form_data.sunset.minute, form_data.sunset.second); 

    if (current_time >= sunrise_time && current_time <= sunset_time) {
        current_mode = SUN_TRACKING_MODE;
        printf("SUN TRACKING MODE\n");
    } else {
        current_mode = NIGHT_STOW_MODE;
        printf("NIGHT STOW MODE\n");
    }

    cJSON *root = cJSON_CreateObject();
    cJSON *currentMode = cJSON_CreateString(get_curr_mode());
    cJSON *sunrise = cJSON_CreateString(get_time_string(form_data.time.sunrise));
    cJSON *sunset = cJSON_CreateString(get_time_string(form_data.time.sunset));

    // Add cJSON objects to the root cJSON object
    cJSON_AddItemToObject(root, "current_mode", currentMode);
    cJSON_AddItemToObject(root, "sunrise", sunrise);
    cJSON_AddItemToObject(root, "sunset", sunset);
    cJSON_AddNumberToObject(root, "azimuthal_angle", form_data.con_pos.azimuthal_angle);
    cJSON_AddNumberToObject(root, "elevation_angle", form_data.con_pos.elevation_angle);
    
    // Convert cJSON object to JSON string
    const char *response_json = cJSON_Print(root);
    
    // Set content type header
    httpd_resp_set_type(req, "application/json");
    
    // Send the JSON response
    httpd_resp_send(req, response_json, strlen(response_json));
    
    // Free cJSON object and JSON string
    cJSON_Delete(root);
    free((void *)response_json);

    vTaskDelay(pdMS_TO_TICKS(3000));
    
    if (home_system_at_first_run == false){
        // x_axis_homed = false, y_axis_homed = false;
	    // Homing();
        home_system_at_first_run = true;

        // Setting origin angles 
        curr_zenith = y_axis_origin;
        printf("Current Zenith: %.2lf\n",curr_zenith);
        curr_azimuth = x_axis_origin;
        printf("Current Azimuth: %.2lf\n",curr_azimuth);
    }

    con_zenith = form_data.con_pos.zenith_angle;
    printf("Concentrator Zenith: %.2lf\n",con_zenith);
    con_azimuthal = form_data.con_pos.azimuthal_angle;
    printf("Concentrator Azimuth: %.2lf\n",con_azimuthal);

    vTaskDelay(pdMS_TO_TICKS(1500));

    // Move the system according to the required azimuthal and zenith angle
    if (current_mode == SUN_TRACKING_MODE && !isStopped){
        zenith_to_move = con_zenith - curr_zenith;
        azimuth_to_move = con_azimuthal - curr_azimuth;

        // Whole motor steps for each axis. The recorded angle advances only by what those steps turn,
        // so the rounding remainder is carried into the next update instead of building up
        unsigned long int zenith_steps = steps_required(fabs(zenith_to_move));
        unsigned long int azimuth_steps = steps_required(fabs(azimuth_to_move));

        // Move the required zenith angle. CW turns back towards the origin (larger zenith)
        if (zenith_steps > 0){
            int direction = (zenith_to_move < 0) ? CCW_DIR : CW_DIR;
            double turned = zenith_steps * STEP_ANGLE_MICROSTEP / GEAR_RATIO;
            printf("Moving y-axis by %.2lf in %s Direction\n", turned, direction == CCW_DIR ? "CCW" : "CW");
            move_stepper_y(fabs(zenith_to_move), direction);
            curr_zenith += (direction == CCW_DIR) ? -turned : turned;
        }

        // Move the required azimuthal angle. CW turns back towards the origin (smaller azimuth)
        if (azimuth_steps > 0){
            int direction = (azimuth_to_move > 0) ? CCW_DIR : CW_DIR;
            double turned = azimuth_steps * STEP_ANGLE_MICROSTEP / GEAR_RATIO;
            printf("Moving x-axis by %.2lf in %s Direction\n", turned, direction == CCW_DIR ? "CCW" : "CW");
            move_stepper_x(fabs(azimuth_to_move), direction);
            curr_azimuth += (direction == CCW_DIR) ? turned : -turned;
        }
    } 

    return ESP_OK;
}

// Handler function for the /stop_button endpoint
esp_err_t stop_btn_handler(httpd_req_t *req) {
    // Buffer to store the request body
    char buf[100];

    // Read the request body
    httpd_req_recv(req, buf, sizeof(buf));

    // Parse the request body as JSON
    cJSON *json = cJSON_Parse(buf);

    // Check if the "stop" key exists in the JSON and has a boolean value
    cJSON *stop_json = cJSON_GetObjectItemCaseSensitive(json, "stop");

    // Update the stop state based on the received value
    isStopped = cJSON_IsTrue(stop_json);

    // Cleanup cJSON object
    cJSON_Delete(json);

    // Print the updated stop state
    if (isStopped) {
        current_mode = EMERGENCY_STOP_MODE;
        printf(ANSI_COLOR_RED       "STOP SYSTEM!!!"    ANSI_COLOR_RESET   "\n");
        
        // Stop the Motors
        x_axis_steps = 0;
        x_axis_running = false;
        y_axis_steps = 0;
        y_axis_running = false;
    } 
    else {
        printf(ANSI_COLOR_GREEN     "RESUME SYSTEM!"    ANSI_COLOR_RESET   "\n");
        
        // Get Current Date & Time
        DS1307_get_date(&form_data);
        DS1307_get_time(&form_data);

        get_concentrator_position(&form_data);
        if ((get_time(form_data.time.hour, form_data.time.minute, form_data.time.second) < (form_data.time.sunset)) || 
            (get_time(form_data.time.hour, form_data.time.minute, form_data.time.second) > (form_data.time.sunrise)))
        {
            current_mode = SUN_TRACKING_MODE;
            printf("SUN TRACKING MODE");
        } else {
            current_mode = NIGHT_STOW_MODE;
            printf("NIGHT STOW MODE");
        }        
    }

    return ESP_OK;
}

// Handler function for the /homing_btn endpoint
esp_err_t homing_btn_handler(httpd_req_t *req) {
    // Buffer to store the request body
    char buf[100];

    // Read the request body
    httpd_req_recv(req, buf, sizeof(buf));

    // Parse the request body as JSON
    cJSON *json = cJSON_Parse(buf);

    // Check if the "homing" key exists in the JSON and has a boolean value
    cJSON *home_json = cJSON_GetObjectItemCaseSensitive(json, "homing");

    // Update the homing requested flag based on the received value
    homing_req = cJSON_IsTrue(home_json);

    // Cleanup cJSON object
    cJSON_Delete(json);

    // Print the updated stop state
    if (homing_req) {
        printf("Homing requested by user\n");
        
        // Stop the Motors
        x_axis_steps = 0;
        x_axis_running = false;
        vTaskDelay(pdMS_TO_TICKS(10));

        y_axis_steps = 0;
        y_axis_running = false;    
        vTaskDelay(pdMS_TO_TICKS(10));
        
        // Home the Stepper Motors
        Homing();
        vTaskDelay(pdMS_TO_TICKS(10));

        // The mirror is back at the origin, so the next move is measured from there
        curr_zenith = y_axis_origin;
        curr_azimuth = x_axis_origin;
    } 

    return ESP_OK;
}

static const httpd_uri_t root = {
    .uri       = "/",
    .method    = HTTP_GET,
    .handler   = root_get_handler
};

static const httpd_uri_t page2 = {
    .uri = "/page2",
    .method = HTTP_POST,
    .handler = page2_handler,
    .user_ctx = NULL    
};

static const httpd_uri_t get_data = {
    .uri = "/get_date_time",
    .method = HTTP_POST,
    .handler = get_date_time_handler,
    .user_ctx = NULL    
};

static const httpd_uri_t send_data = {
    .uri = "/get_data",
    .method = HTTP_GET,
    .handler = send_data_handler,
    .user_ctx = NULL    
};

static const httpd_uri_t stop_btn = {
    .uri = "/stop_button",
    .method = HTTP_POST,
    .handler = stop_btn_handler,
    .user_ctx = NULL    
};

static const httpd_uri_t homing_btn = {
    .uri = "/home_button",
    .method = HTTP_POST,
    .handler = homing_btn_handler,
    .user_ctx = NULL    
};

// HTTP Server at Port 80
httpd_handle_t start_webserver(void)
{
    httpd_handle_t server = NULL;
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    config.max_open_sockets = 7;
    config.lru_purge_enable = true;
    
    // Start the httpd server
    printf("Starting server on port: '%d'", config.server_port);
    if (httpd_start(&server, &config) == ESP_OK) {
        // Set URI handlers
        printf("\nRegistering URI handlers\n");
        httpd_register_uri_handler(server, &root);
        httpd_register_uri_handler(server, &page2);
        httpd_register_uri_handler(server, &get_data);
        httpd_register_uri_handler(server, &send_data);
        httpd_register_uri_handler(server, &stop_btn);
        httpd_register_uri_handler(server, &homing_btn);
    }

    return server;
}

// Function to initialize SPIFFS
void spiffs_init(void) {
    esp_vfs_spiffs_conf_t conf = {
        .base_path = "/spiffs",
        .partition_label = NULL,
        .max_files = 5,
        .format_if_mount_failed = true
    };

    // Mount SPIFFS
    esp_err_t ret = esp_vfs_spiffs_register(&conf);

    if (ret != ESP_OK) {
        if (ret == ESP_FAIL) {
            printf("Failed to mount or format filesystem. Please format it.\n");
        } else if (ret == ESP_ERR_NOT_FOUND) {
            printf("Failed to find SPIFFS partition.\n");
        } else {
            printf("Failed to initialize SPIFFS (%s)\n", esp_err_to_name(ret));
        }
        return;
    }
    printf("SPIFFS initialized.\n");

    size_t total = 0, used = 0;
    ret = esp_spiffs_info(conf.partition_label, &total, &used);

    if (ret != ESP_OK) {
        printf("Failed to get partition info.\n");
    } else {
        printf("Partition Size: Total Memory: %d\tUsed Memory: %d\n", total, used);
    }
}