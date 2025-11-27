/**
 * @file milk_time_row_private_gen.h
 *
 */

#ifndef MILK_TIME_ROW_PRIVATE_H
#define MILK_TIME_ROW_PRIVATE_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#include "lvgl_private.h"
#include "milk_time_row.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/
typedef struct {
    lv_obj_t obj;  /* Base widget to extend */
    void * time;
    bool highlight;
    bool blink;
    lv_obj_t * image_icon;
    lv_obj_t * label_milk_time;
} milk_time_row_t;

extern const lv_obj_class_t milk_time_row_class;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

#if LV_USE_XML
    void milk_time_row_register(void);
#endif

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*MILK_TIME_ROW_PRIVATE_H*/