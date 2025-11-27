/**
 * @file weather_card_private_gen.h
 *
 */

#ifndef WEATHER_CARD_PRIVATE_H
#define WEATHER_CARD_PRIVATE_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#include "lvgl_private.h"
#include "weather_card.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/
typedef struct {
    lv_obj_t obj;  /* Base widget to extend */
    int32_t code;
    int32_t min_temp;
    int32_t max_temp;
    lv_obj_t * image_weather_icon;
    lv_obj_t * label_max_temp;
    lv_obj_t * label_min_temp;
} weather_card_t;

extern const lv_obj_class_t weather_card_class;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

#if LV_USE_XML
    void weather_card_register(void);
#endif

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*WEATHER_CARD_PRIVATE_H*/