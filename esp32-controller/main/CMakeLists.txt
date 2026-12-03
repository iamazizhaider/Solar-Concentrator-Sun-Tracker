idf_component_register(SRCS "sht30.c" "ds1307.c" "stepper_motor.c" "http_server.c" "spa.c" "main.c"
                    INCLUDE_DIRS ".")

spiffs_create_partition_image(spiffs ../files FLASH_IN_PROJECT)