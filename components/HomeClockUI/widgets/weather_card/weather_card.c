#include "HomeClockUI.h"
#include "weather_card_private_gen.h"

#ifndef LV_EDITOR_PREVIEW

#include <stdio.h>

void weather_card_constructor_hook(lv_obj_t *obj)
{
}

void weather_card_destructor_hook(lv_obj_t *obj)
{
}

void weather_card_event_hook(lv_event_t *e)
{
}

const void *getIconFromCode(int32_t icon_code)
{
    const void *icon;
    switch (icon_code)
    {
    case 0:
    case 1:
        icon = ic_01;
        break;
    case 2:
        icon = ic_02;
        break;
    case 3:
        icon = ic_03;
        break;
    case 45:
    case 48:
        icon = ic_50;
        break;
    case 51:
    case 53:
    case 55:
    case 56:
    case 57:
    case 80:
    case 81:
    case 82:
        icon = ic_10;
        break;
    case 61:
    case 63:
    case 65:
    case 66:
    case 67:
        icon = ic_09;
        break;
    case 71:
    case 73:
    case 75:
    case 77:
    case 85:
    case 86:
        icon = ic_13;
        break;
    case 95:
    case 96:
    case 99:
        icon = ic_11;
        break;
    default:
        icon = NULL;
        break;
    }
    return icon;
}

void weather_card_set_data(lv_obj_t *weather_card, int32_t code, int32_t min_temp, int32_t max_temp)
{
    weather_card_t *p = (weather_card_t *)weather_card;
    lv_img_set_src(p->image_weather_icon, getIconFromCode(code));
    char temp_str[4];
    snprintf(temp_str, sizeof(temp_str), "%ld", max_temp);
    lv_label_set_text(p->label_max_temp, temp_str);
    snprintf(temp_str, sizeof(temp_str), "%ld", min_temp);
    lv_label_set_text(p->label_min_temp, temp_str);
}

#else

void weather_card_constructor_hook(lv_obj_t *obj)
{
}

void weather_card_destructor_hook(lv_obj_t *obj)
{
}

void weather_card_event_hook(lv_event_t *e)
{
}

void weather_card_set_data(lv_obj_t *weather_card, int32_t code, int32_t min_temp, int32_t max_temp)
{
}

#endif