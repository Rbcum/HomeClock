/**
 * @file weather_card_gen.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "weather_card_private_gen.h"
#include "lvgl__lvgl/src/core/lv_obj_class_private.h"
#include "HomeClockUI.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  GLOBAL PROTOTYPES
 **********************/

void weather_card_constructor_hook(lv_obj_t * obj);
void weather_card_destructor_hook(lv_obj_t * obj);
void weather_card_event_hook(lv_event_t * e);

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void weather_card_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void weather_card_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void weather_card_event(const lv_obj_class_t * class_p, lv_event_t * e);

/**********************
 *  STATIC VARIABLES
 **********************/

const lv_obj_class_t weather_card_class = {
    .base_class = &lv_obj_class,
    .constructor_cb = weather_card_constructor,
    .destructor_cb = weather_card_destructor,
    .event_cb = weather_card_event,
    .instance_size = sizeof(weather_card_t),
    .editable = 1,
    .name = "weather_card"
};

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * weather_card_create(lv_obj_t * parent)
{
    LV_LOG_INFO("begin");
    lv_obj_t * obj = lv_obj_class_create_obj(&weather_card_class, parent);
    lv_obj_class_init_obj(obj);

    return obj;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/
static void weather_card_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    LV_TRACE_OBJ_CREATE("begin");

    weather_card_t * widget = (weather_card_t *)obj;

    static bool style_inited = false;

    if (!style_inited) {

        style_inited = true;
    }
    lv_obj_set_flex_flow(obj, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_flex_cross_place(obj, LV_FLEX_ALIGN_CENTER, 0);

    lv_obj_add_style(obj, &style_default_container, 0);
    lv_obj_t * image_weather_icon = lv_image_create(obj);
    lv_obj_set_name(image_weather_icon, "image_weather_icon");
    lv_obj_set_width(image_weather_icon, 26);
    lv_obj_set_height(image_weather_icon, 26);
    widget->image_weather_icon = image_weather_icon;
    
    lv_obj_t * label_max_temp = lv_label_create(obj);
    lv_obj_set_name(label_max_temp, "label_max_temp");
    lv_label_set_text(label_max_temp, "");
    lv_obj_set_style_text_color(label_max_temp, lv_color_hex3(0xFFF), 0);
    lv_obj_set_style_text_font(label_max_temp, font_16, 0);
    lv_obj_set_style_margin_top(label_max_temp, 2, 0);
    widget->label_max_temp = label_max_temp;
    
    lv_obj_t * label_min_temp = lv_label_create(obj);
    lv_obj_set_name(label_min_temp, "label_min_temp");
    lv_label_set_text(label_min_temp, "");
    lv_obj_set_style_text_color(label_min_temp, lv_color_hex3(0xFFF), 0);
    lv_obj_set_style_text_font(label_min_temp, font_16, 0);
    widget->label_min_temp = label_min_temp;


    weather_card_constructor_hook(obj);

    LV_TRACE_OBJ_CREATE("finished");
}

static void weather_card_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);

    weather_card_destructor_hook(obj);
}

static void weather_card_event(const lv_obj_class_t * class_p, lv_event_t * e)
{
    LV_UNUSED(class_p);

    lv_result_t res;

    /* Call the ancestor's event handler */
    res = lv_obj_event_base(&weather_card_class, e);
    if(res != LV_RESULT_OK) return;

    weather_card_event_hook(e);
}

