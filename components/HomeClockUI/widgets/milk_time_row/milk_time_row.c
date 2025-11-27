

#include "HomeClockUI.h"
#include "milk_time_row_private_gen.h"

#ifndef LV_EDITOR_PREVIEW

#include "esp_log.h"
#include "esp_lvgl_port.h"
#include "esp_timer.h"
#include "time.h"

#define TAG "milk_time_row"

#define BLINK_DURATION_MS 5000
#define BLINK_INTERVAL_MS 1000
#define HIGHLIGHT_BG_OPA LV_OPA_50
#define NORMAL_BG_OPA LV_OPA_10

typedef struct
{
    int blink_counter;
    bool is_blinking;
    esp_timer_handle_t blink_timer;
} blink_state;

void blink_timer_cb(void *arg)
{
    lvgl_port_lock(0);
    lv_obj_t *milk_time_row = (lv_obj_t *)arg;
    milk_time_row_t *p = (milk_time_row_t *)milk_time_row;
    blink_state *state = (blink_state *)lv_obj_get_user_data(milk_time_row);
    if (state == NULL)
        return;

    bool flag = ++state->blink_counter % 2 == 1;
    lv_opa_t opa = flag ? NORMAL_BG_OPA : p->highlight ? HIGHLIGHT_BG_OPA
                                                       : NORMAL_BG_OPA;
    lv_obj_set_style_bg_opa(milk_time_row, opa, 0);

    if (state->blink_counter * BLINK_INTERVAL_MS >= BLINK_DURATION_MS)
    {
        ESP_LOGI(TAG, "Blink duration expired. Stopping periodic timer.");
        esp_timer_stop(state->blink_timer);
        state->is_blinking = false;
        lv_obj_set_style_bg_opa(milk_time_row, p->highlight ? HIGHLIGHT_BG_OPA : NORMAL_BG_OPA, 0);
    }
    lvgl_port_unlock();
}

void milk_time_row_constructor_hook(lv_obj_t *obj)
{
    blink_state *state = (blink_state *)calloc(1, sizeof(blink_state));
    if (state == NULL)
    {
        return;
    }
    const esp_timer_create_args_t blink_timer_args = {
        .callback = &blink_timer_cb,
        .arg = obj,
        .name = "blink_timer"};
    ESP_ERROR_CHECK(esp_timer_create(&blink_timer_args, &state->blink_timer));
    lv_obj_set_user_data(obj, state);
}

void milk_time_row_destructor_hook(lv_obj_t *obj)
{
    blink_state *state = lv_obj_get_user_data(obj);
    if (state == NULL)
        return;
    if (esp_timer_is_active(state->blink_timer))
    {
        ESP_ERROR_CHECK(esp_timer_stop(state->blink_timer));
    }
    ESP_ERROR_CHECK(esp_timer_delete(state->blink_timer));
    free(state);
    lv_obj_set_user_data(obj, NULL);
}

void milk_time_row_event_hook(lv_event_t *e)
{
}

void milk_time_row_set_time(lv_obj_t *milk_time_row, void *time)
{
    milk_time_row_t *p = (milk_time_row_t *)milk_time_row;
    struct tm timeinfo;
    localtime_r(time, &timeinfo);
    char time_str[6];
    strftime(time_str, 6, "%H:%M", &timeinfo);
    lv_label_set_text(p->label_milk_time, time_str);
}

void milk_time_row_set_blink(lv_obj_t *milk_time_row, bool blink)
{
    milk_time_row_t *p = (milk_time_row_t *)milk_time_row;
    blink_state *state = lv_obj_get_user_data(milk_time_row);
    if (state == NULL)
        return;
    if (blink)
    {
        if (!state->is_blinking)
        {
            state->is_blinking = true;
            state->blink_counter = 0;
            ESP_ERROR_CHECK(esp_timer_start_periodic(state->blink_timer, BLINK_INTERVAL_MS * 1000));
        }
    }
    else if (!blink && state->is_blinking)
    {
        state->is_blinking = false;
        ESP_ERROR_CHECK(esp_timer_stop(state->blink_timer));
        lv_obj_set_style_bg_opa(milk_time_row, p->highlight ? HIGHLIGHT_BG_OPA : NORMAL_BG_OPA, 0);
    }
}

void milk_time_row_set_highlight(lv_obj_t *milk_time_row, bool highlight)
{
    milk_time_row_t *p = (milk_time_row_t *)milk_time_row;
    p->highlight = highlight;
    lv_obj_t *parent = lv_obj_get_parent(p->label_milk_time);
    lv_obj_set_style_bg_opa(parent, highlight ? HIGHLIGHT_BG_OPA : NORMAL_BG_OPA, 0);
}

bool milk_time_row_get_blink_state(lv_obj_t *milk_time_row)
{
    blink_state *state = lv_obj_get_user_data(milk_time_row);
    if (state == NULL)
        return false;
    return state->is_blinking;
}

#else
void milk_time_row_constructor_hook(lv_obj_t *obj)
{
}

void milk_time_row_destructor_hook(lv_obj_t *obj)
{
}

void milk_time_row_event_hook(lv_event_t *e)
{
}

void milk_time_row_set_time(lv_obj_t *milk_time_row, void *time)
{
}

void milk_time_row_set_highlight(lv_obj_t *milk_time_row, bool highlight)
{
}

void milk_time_row_set_blink(lv_obj_t *milk_time_row, bool blink)
{
}

bool milk_time_row_get_blink_state(lv_obj_t *milk_time_row)
{
    return NULL;
}
#endif