/**
 * @file milk_time_row_gen.h
 *
 */

#ifndef MILK_TIME_ROW_GEN_H
#define MILK_TIME_ROW_GEN_H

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
 * Create a milk_time_row object
 * @param parent pointer to an object, it will be the parent of the new milk_time_row
 * @return pointer to the created milk_time_row
 */
lv_obj_t * milk_time_row_create(lv_obj_t * parent);
/**
 * milk_time_row time
 * @param obj   pointer to a milk_time_row
 * @param time  time
 */
void milk_time_row_set_time(lv_obj_t * milk_time_row, void * time);

/**
 * milk_time_row highlight
 * @param obj   pointer to a milk_time_row
 * @param highlight  highlight
 */
void milk_time_row_set_highlight(lv_obj_t * milk_time_row, bool highlight);

/**
 * milk_time_row blink
 * @param obj   pointer to a milk_time_row
 * @param blink  blink
 */
void milk_time_row_set_blink(lv_obj_t * milk_time_row, bool blink);

/**
 * milk_time_row blink_state
 * @param obj   pointer to a milk_time_row

 */
bool milk_time_row_get_blink_state(lv_obj_t * milk_time_row);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*MILK_TIME_ROW_GEN_H*/