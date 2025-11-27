idf_component_register(SRCS "t_display_s3.c"
        INCLUDE_DIRS "."
        PRIV_REQUIRES esp_lvgl_port driver freertos esp_lcd soc esp_adc)

