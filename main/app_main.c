#include "HomeClockUI.h"
#include "esp_netif_sntp.h"
#include <esp_event.h>
#include <esp_log.h>
#include <esp_netif.h>
#include <esp_timer.h>
#include <nvs_flash.h>
#include <stdio.h>

#include "utils.h"
#include "weather.h"

#ifndef QEMU_BUILD
#include "buttons.h"
#include "t_display_s3.h"
#include "wifi_prov.h"
#include <esp_wifi.h>
#include <wifi_provisioning/manager.h>
#else
#include "qemu_eth.h"
#include "qemu_setup.h"
#endif

#define TAG "HomeClock"

#define WEATHER_CARD_SIZE 5
#define MILK_TIME_SIZE 5

time_t last_time_synced = 0;
time_t last_weather_synced = 0;
time_t milk_times[MILK_TIME_SIZE] = {0};

lv_obj_t *splash_screen;
lv_obj_t *label_message;

lv_obj_t *main_screen;
lv_obj_t *label_time;
lv_obj_t *label_date;
lv_obj_t *weather_cards[WEATHER_CARD_SIZE];
lv_obj_t *milk_time_list;

void ui_init()
{
    lvgl_port_lock(0);
    HomeClockUI_init("");

    splash_screen = splash_screen_create();
    label_message = lv_obj_get_child_by_name_recursive(splash_screen, "label_message");
    lv_screen_load(splash_screen);

    main_screen = main_screen_create();
    label_time = lv_obj_get_child_by_name_recursive(main_screen, "label_time");
    label_date = lv_obj_get_child_by_name_recursive(main_screen, "label_date");
    for (size_t i = 0; i < WEATHER_CARD_SIZE; i++)
    {
        char card_name[15];
        snprintf(card_name, sizeof(card_name), "weather_card_%d", i);
        weather_cards[i] = lv_obj_get_child_by_name_recursive(main_screen, card_name);
    }

    milk_time_list = lv_obj_get_child_by_name_recursive(main_screen, "milk_time_list");
    lvgl_port_unlock();
}

void ntp_sync_cb(struct timeval *tv)
{
    ESP_LOGI(TAG, "NTP synced!");
    lvgl_port_lock(0);
    last_time_synced = tv->tv_sec;
    lvgl_port_unlock();
}

void time_update_timer_cb(void *arg)
{
    lvgl_port_lock(0);
    time_t now;
    struct tm timeinfo;
    time(&now);
    localtime_r(&now, &timeinfo);
    char time_str[6];
    char date_str[15];
    strftime(time_str, 6, "%H:%M", &timeinfo);
    strftime(date_str, 15, "%m-%d %a", &timeinfo);
    lv_label_set_text(label_time, time_str);
    lv_label_set_text(label_date, date_str);
    lvgl_port_unlock();
}

void weather_update_task(void *pvParam)
{
    while (1)
    {
        weather_data data;
        fetch_weather_data(&data);
        lvgl_port_lock(0);
        for (size_t i = 0; i < WEATHER_CARD_SIZE; i++)
        {
            weather_card_set_data(weather_cards[i], data.codes[i], data.max_temps[i], data.min_temps[i]);
        }
        lvgl_port_unlock();
        vTaskDelay(pdMS_TO_TICKS(60 * 60 * 1000));
    }
}

void milk_time_list_update(bool blink)
{
    lv_obj_clean(milk_time_list);
    for (size_t i = 0; i < MILK_TIME_SIZE; i++)
    {
        if (milk_times[i] != 0)
        {
            lv_obj_t *row = milk_time_row_create(milk_time_list);
            milk_time_row_set_time(row, &milk_times[i]);
            milk_time_row_set_highlight(row, i == 0);
            milk_time_row_set_blink(row, blink && i == 0);
        }
    }
}

void buttons_cb(int btn_index, button_event_t event)
{
    lvgl_port_lock(0);
    lv_obj_t *active_screen = lv_screen_active();
    switch (btn_index)
    {
    case 0:
        // Add milk time
        if (event == BUTTON_SINGLE_CLICK)
        {
            if (active_screen == splash_screen)
            {
                lcd_increment_brightness_step();
            }
            else
            {
                lv_obj_t *first = lv_obj_get_child(milk_time_list, 0);
                if (first && milk_time_row_get_blink_state(first))
                {
                    milk_times[0] -= 10 * 60;
                }
                else
                {
                    time_t now;
                    time(&now);
                    memmove(&milk_times[1], &milk_times[0], (MILK_TIME_SIZE - 1) * sizeof(time_t));
                    milk_times[0] = now;
                }
                milk_time_list_update(true);
            }
        }
        else if (event == BUTTON_LONG_PRESS_HOLD)
        {
            if (active_screen == splash_screen)
            {
                nvs_flash_erase();
                esp_restart();
            }
        }

        break;
    case 1:
        // Remove milk time
        if (event == BUTTON_SINGLE_CLICK)
        {
            if (active_screen == splash_screen)
            {
                lcd_decrement_brightness_step();
            }
            else
            {
                memmove(&milk_times[0], &milk_times[1], (MILK_TIME_SIZE - 1) * sizeof(time_t));
                milk_times[MILK_TIME_SIZE - 1] = 0;
                milk_time_list_update(false);
            }
        }
        break;
    }
    lvgl_port_unlock();
}

#ifndef QEMU_BUILD
static void wifi_event_handler(void *arg, esp_event_base_t event_base,
                               int32_t event_id, void *event_data)
{
    lvgl_port_lock(0);
    char *event_str = event_to_str(event_base, event_id);
    if (event_str && label_message)
    {
        lv_label_set_text(label_message, event_str);
    }
    lvgl_port_unlock();
}
#endif

void app_main()
{
    setenv("TZ", "CST-8", 1);
    tzset();

    // initialize the LCD
    // don't turn on backlight yet - demo of gradual brightness increase is shown below
    // otherwise you can set it to true to turn on the backlight at lcd init
    static lv_display_t *disp_handle;
    lcd_init(&disp_handle, false);

    // UI init
    ui_init();

    // demonstrate the lcd brightness fade using aw9364 driver
    vTaskDelay(pdMS_TO_TICKS(50));
    lcd_set_brightness_pct_fade(50, 1000);

#ifndef QEMU_BUILD
    // configure the buttons
    buttons_init(&buttons_cb);
#endif

    /* Initialize NVS partition */
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        /* NVS partition was truncated
         * and needs to be erased */
        ESP_ERROR_CHECK(nvs_flash_erase());

        /* Retry nvs_flash_init */
        ESP_ERROR_CHECK(nvs_flash_init());
    }

#ifndef QEMU_BUILD
    /* Initialize TCP/IP */
    ESP_ERROR_CHECK(esp_netif_init());

    /* Initialize the event loop */
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    // start wifi provisioning
    ESP_ERROR_CHECK(esp_event_handler_register(WIFI_PROV_EVENT, ESP_EVENT_ANY_ID, &wifi_event_handler, NULL));
    ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT, ESP_EVENT_ANY_ID, &wifi_event_handler, NULL));
    ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &wifi_event_handler, NULL));
    wifi_prov_init();
#else
    qemu_eth_init();
#endif

    // show main screen
    lvgl_port_lock(0);
    lv_obj_delete(splash_screen);
    splash_screen = NULL;
    label_message = NULL;
    lv_screen_load(main_screen);
    lvgl_port_unlock();

    // Initialize and start SNTP
    esp_sntp_config_t config = ESP_NETIF_SNTP_DEFAULT_CONFIG("pool.ntp.org");
    config.sync_cb = ntp_sync_cb;
    esp_netif_sntp_init(&config);

    const esp_timer_create_args_t timer_args = {
        .callback = &time_update_timer_cb,
        .name = "time_update"};
    esp_timer_handle_t time_timer_handle;
    ESP_ERROR_CHECK(esp_timer_create(&timer_args, &time_timer_handle));
    ESP_ERROR_CHECK(esp_timer_start_periodic(time_timer_handle, 1000 * 1000));

    xTaskCreatePinnedToCore(weather_update_task, "update_weather", 4096 * 4, NULL, 1, NULL, 1);
}