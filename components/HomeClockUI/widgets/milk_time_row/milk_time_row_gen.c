/**
 * @file milk_time_row_gen.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "milk_time_row_private_gen.h"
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

void milk_time_row_constructor_hook(lv_obj_t * obj);
void milk_time_row_destructor_hook(lv_obj_t * obj);
void milk_time_row_event_hook(lv_event_t * e);

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void milk_time_row_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void milk_time_row_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void milk_time_row_event(const lv_obj_class_t * class_p, lv_event_t * e);

/**********************
 *  STATIC VARIABLES
 **********************/

const lv_obj_class_t milk_time_row_class = {
    .base_class = &lv_obj_class,
    .constructor_cb = milk_time_row_constructor,
    .destructor_cb = milk_time_row_destructor,
    .event_cb = milk_time_row_event,
    .instance_size = sizeof(milk_time_row_t),
    .editable = 1,
    .name = "milk_time_row"
};

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * milk_time_row_create(lv_obj_t * parent)
{
    LV_LOG_INFO("begin");
    lv_obj_t * obj = lv_obj_class_create_obj(&milk_time_row_class, parent);
    lv_obj_class_init_obj(obj);

    return obj;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/
static void milk_time_row_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    LV_TRACE_OBJ_CREATE("begin");

    milk_time_row_t * widget = (milk_time_row_t *)obj;

    static bool style_inited = false;

    if (!style_inited) {

        style_inited = true;
    }
    lv_obj_set_flex_flow(obj, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_flex_cross_place(obj, LV_FLEX_ALIGN_CENTER, 0);
    lv_obj_set_style_pad_left(obj, -2, 0);
    lv_obj_set_style_pad_right(obj, 4, 0);

    lv_obj_add_style(obj, &style_default_container, 0);
    lv_obj_t * image_icon = lv_image_create(obj);
    lv_obj_set_name(image_icon, "image_icon");
    lv_image_set_src(image_icon, ic_pediatrics);
    widget->image_icon = image_icon;
    
    lv_obj_t * label_milk_time = lv_label_create(obj);
    lv_obj_set_name(label_milk_time, "label_milk_time");
    lv_label_set_text(label_milk_time, "");
    lv_obj_set_style_text_color(label_milk_time, lv_color_hex(0xe3e3e3), 0);
    lv_obj_set_style_text_font(label_milk_time, font_30, 0);
    lv_obj_set_style_margin_top(label_milk_time, 2, 0);
    lv_obj_set_style_margin_left(label_milk_time, -2, 0);
    widget->label_milk_time = label_milk_time;


    milk_time_row_constructor_hook(obj);

    LV_TRACE_OBJ_CREATE("finished");
}

static void milk_time_row_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);

    milk_time_row_destructor_hook(obj);
}

static void milk_time_row_event(const lv_obj_class_t * class_p, lv_event_t * e)
{
    LV_UNUSED(class_p);

    lv_result_t res;

    /* Call the ancestor's event handler */
    res = lv_obj_event_base(&milk_time_row_class, e);
    if(res != LV_RESULT_OK) return;

    milk_time_row_event_hook(e);
}

