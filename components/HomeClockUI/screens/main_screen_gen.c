/**
 * @file main_screen_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "main_screen_gen.h"
#include "HomeClockUI.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * main_screen_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    static bool style_inited = false;

    if (!style_inited) {

        style_inited = true;
    }

    lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
    lv_obj_set_name_static(lv_obj_0, "main_screen_#");
    lv_obj_set_style_bg_color(lv_obj_0, lv_color_hex3(0x000), 0);
    lv_obj_set_scrollbar_mode(lv_obj_0, LV_SCROLLBAR_MODE_OFF);

    lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
    lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(lv_obj_1, 0, 0);
    lv_obj_set_align(lv_obj_1, LV_ALIGN_LEFT_MID);
    lv_obj_set_x(lv_obj_1, 6);
    lv_obj_set_y(lv_obj_1, 0);
    lv_obj_set_width(lv_obj_1, 160);
    lv_obj_set_style_flex_track_place(lv_obj_1, LV_FLEX_ALIGN_CENTER, 0);
    lv_obj_add_style(lv_obj_1, &style_default_container, 0);
    lv_obj_t * label_time = lv_label_create(lv_obj_1);
    lv_obj_set_name(label_time, "label_time");
    lv_label_set_text(label_time, "");
    lv_obj_set_style_text_color(label_time, lv_color_hex3(0xFFF), 0);
    lv_obj_set_style_text_font(label_time, font_60, 0);
    
    lv_obj_t * label_date = lv_label_create(lv_obj_1);
    lv_obj_set_name(label_date, "label_date");
    lv_label_set_text(label_date, "");
    lv_obj_set_style_text_color(label_date, lv_color_hex(0xe0e0e0), 0);
    lv_obj_set_style_text_font(label_date, font_20, 0);
    lv_obj_set_style_margin_top(label_date, -3, 0);
    
    lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
    lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_margin_top(lv_obj_2, 1, 0);
    lv_obj_set_style_pad_column(lv_obj_2, 5, 0);
    lv_obj_add_style(lv_obj_2, &style_default_container, 0);
    lv_obj_t * weather_card_0 = weather_card_create(lv_obj_2);
    lv_obj_set_name(weather_card_0, "weather_card_0");
    
    lv_obj_t * weather_card_1 = weather_card_create(lv_obj_2);
    lv_obj_set_name(weather_card_1, "weather_card_1");
    
    lv_obj_t * weather_card_2 = weather_card_create(lv_obj_2);
    lv_obj_set_name(weather_card_2, "weather_card_2");
    
    lv_obj_t * weather_card_3 = weather_card_create(lv_obj_2);
    lv_obj_set_name(weather_card_3, "weather_card_3");
    
    lv_obj_t * weather_card_4 = weather_card_create(lv_obj_2);
    lv_obj_set_name(weather_card_4, "weather_card_4");
    
    lv_obj_t * milk_time_list = lv_obj_create(lv_obj_0);
    lv_obj_set_name(milk_time_list, "milk_time_list");
    lv_obj_set_align(milk_time_list, LV_ALIGN_RIGHT_MID);
    lv_obj_set_x(milk_time_list, -4);
    lv_obj_set_y(milk_time_list, 0);
    lv_obj_set_flex_flow(milk_time_list, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(milk_time_list, 1, 0);
    lv_obj_set_height(milk_time_list, 154);
    lv_obj_add_style(milk_time_list, &style_default_container, 0);

    LV_TRACE_OBJ_CREATE("finished");

    return lv_obj_0;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

