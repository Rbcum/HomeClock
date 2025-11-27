/**
 * @file HomeClockUI_gen.h
 */

#ifndef HOMECLOCKUI_GEN_H
#define HOMECLOCKUI_GEN_H

#ifndef UI_SUBJECT_STRING_LENGTH
#define UI_SUBJECT_STRING_LENGTH 256
#endif

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl/lvgl.h"
#endif

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL VARIABLES
 **********************/

/*-------------------
 * Permanent screens
 *------------------*/

/*----------------
 * Global styles
 *----------------*/

extern lv_style_t style_default_container;

/*----------------
 * Fonts
 *----------------*/

extern lv_font_t * font_16;

extern lv_font_t * font_20;

extern lv_font_t * font_24;

extern lv_font_t * font_30;

extern lv_font_t * font_60;

/*----------------
 * Images
 *----------------*/

extern const void * ic_01;
extern const void * ic_02;
extern const void * ic_03;
extern const void * ic_09;
extern const void * ic_10;
extern const void * ic_11;
extern const void * ic_13;
extern const void * ic_50;
extern const void * ic_pediatrics;
extern const void * yeye;

/*----------------
 * Subjects
 *----------------*/

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/*----------------
 * Event Callbacks
 *----------------*/

/**
 * Initialize the component library
 */

void HomeClockUI_init_gen(const char * asset_path);

/**********************
 *      MACROS
 **********************/

/**********************
 *   POST INCLUDES
 **********************/

/*Include all the widget and components of this library*/
#include "widgets/milk_time_row/milk_time_row_gen.h"
#include "widgets/weather_card/weather_card_gen.h"
#include "screens/main_screen_gen.h"
#include "screens/splash_screen_gen.h"

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*HOMECLOCKUI_GEN_H*/