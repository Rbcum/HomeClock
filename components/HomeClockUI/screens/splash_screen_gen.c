/**
 * @file splash_screen_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "splash_screen_gen.h"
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

lv_obj_t * splash_screen_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    static bool style_inited = false;

    if (!style_inited) {

        style_inited = true;
    }

    lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
    lv_obj_set_name_static(lv_obj_0, "splash_screen_#");
    lv_obj_set_style_bg_color(lv_obj_0, lv_color_hex3(0x000), 0);
    lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_column(lv_obj_0, 0, 0);
    lv_obj_set_style_flex_cross_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);

    lv_obj_t * lv_image_0 = lv_image_create(lv_obj_0);
    lv_image_set_src(lv_image_0, yeye);
    
    lv_obj_t * label_message = lv_label_create(lv_obj_0);
    lv_obj_set_name(label_message, "label_message");
    lv_label_set_text(label_message, "");
    lv_obj_set_style_pad_all(label_message, 8, 0);
    lv_obj_set_width(label_message, lv_pct(51));
    lv_obj_set_style_text_color(label_message, lv_color_hex3(0xFFF), 0);
    lv_obj_set_style_text_font(label_message, font_16, 0);

    LV_TRACE_OBJ_CREATE("finished");

    return lv_obj_0;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

