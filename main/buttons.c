#include <button_gpio.h>
#include <esp_log.h>

#include "buttons.h"
#include "t_display_s3.h"

#define TAG "buttons"
#define NUM_BUTTONS 2

// gpio nums of the buttons
static gpio_num_t btn_gpio_nums[NUM_BUTTONS] = {
    BTN_PIN_NUM_1,
    BTN_PIN_NUM_2,
};

static button_callback_t external_callback = NULL;

// store button handles
button_handle_t btn_handles[NUM_BUTTONS];

static int get_button_idx(button_handle_t btn_hdl)
{
    for (int i = 0; i < NUM_BUTTONS; i++)
    {
        if (btn_handles[i] == btn_hdl)
        {
            return i;
        }
    }
    return -1;
}

// Callback function when buttons are released
static void button_event_handler_cb(void *arg, void *usr_data)
{
    button_handle_t button_hdl = (button_handle_t)arg;
    button_event_t btn_event = iot_button_get_event(button_hdl);
    int btn_idx = get_button_idx(button_hdl);

    ESP_LOGI(TAG, "button %d, event %s", btn_idx, iot_button_get_event_str(btn_event));
    if (external_callback != NULL)
    {
        external_callback(btn_idx, btn_event);
    }
}

// Function to configure the boo & GPIO14 buttons using espressif/button component
void buttons_init(button_callback_t cb)
{
    external_callback = cb;
    for (size_t i = 0; i < NUM_BUTTONS; i++)
    {
        ESP_LOGI(TAG, "Configuring button %ld", ((int32_t)i) + 1);
        button_config_t btn_cfg = {0};
        button_gpio_config_t btn_gpio_cfg = {
            .gpio_num = (int32_t)btn_gpio_nums[i],
            .active_level = 0,
        };
        button_handle_t btn_handle;
        esp_err_t err = iot_button_new_gpio_device(&btn_cfg, &btn_gpio_cfg, &btn_handle);
        if (err != ESP_OK)
        {
            ESP_LOGE(TAG, "error iot_button_new_gpio_device [button %d]: %s", i + 1, esp_err_to_name(err));
        }
        if (NULL == btn_handle)
        {
            ESP_LOGE(TAG, "Button %d create failed", i + 1);
        }
        iot_button_set_param(btn_handle, BUTTON_SHORT_PRESS_TIME_MS, (void *)100);
        err = iot_button_register_cb(btn_handle, BUTTON_SINGLE_CLICK, NULL, button_event_handler_cb, NULL);
        if (err != ESP_OK)
        {
            ESP_LOGE(TAG, "error iot_button_register_cb [button %d]: %s", i + 1, esp_err_to_name(err));
        }
        button_event_args_t long_press_start_args = {
            .long_press = {
                .press_time = 300,
            }};
        err = iot_button_register_cb(btn_handle, BUTTON_LONG_PRESS_START, &long_press_start_args, button_event_handler_cb, NULL);
        if (err != ESP_OK)
        {
            ESP_LOGE(TAG, "error iot_button_register_cb [button %d]: %s", i + 1, esp_err_to_name(err));
        }
        err = iot_button_register_cb(btn_handle, BUTTON_LONG_PRESS_HOLD, NULL, button_event_handler_cb, NULL);
        if (err != ESP_OK)
        {
            ESP_LOGE(TAG, "error iot_button_register_cb [button %d]: %s", i + 1, esp_err_to_name(err));
        }
        btn_handles[i] = btn_handle;
    }
}