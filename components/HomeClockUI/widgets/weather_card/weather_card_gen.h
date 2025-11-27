/**
 * @file weather_card_gen.h
 *
 */

#ifndef WEATHER_CARD_GEN_H
#define WEATHER_CARD_GEN_H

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

#include "HomeClockUI_gen.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**
 * Create a weather_card object
 * @param parent pointer to an object, it will be the parent of the new weather_card
 * @return pointer to the created weather_card
 */
lv_obj_t * weather_card_create(lv_obj_t * parent);
/**
 * weather_card data
 * @param obj   pointer to a weather_card
 * @param code  code
 * @param min_temp  min_temp
 * @param max_temp  max_temp
 */
void weather_card_set_data(lv_obj_t * weather_card, int32_t code, int32_t min_temp, int32_t max_temp);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*WEATHER_CARD_GEN_H*/