FILE(GLOB_RECURSE app_sources ${CMAKE_SOURCE_DIR}/main/*.c)

idf_component_register(SRCS ${app_sources}
        INCLUDE_DIRS .
        PRIV_REQUIRES 
                esp_wifi
                esp_http_client
                nvs_flash
                wifi_provisioning
                tdisplays3
                HomeClockUI
)