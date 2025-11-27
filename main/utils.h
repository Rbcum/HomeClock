
#ifndef UTILS_H
#define UTILS_H

#include "lvgl.h" // Must include LVGL to define lv_obj_t*

/**
 * @brief Recursively searches the LVGL object tree for a child object by name.
 * * @param parent The object to start the search from.
 * @param name The name string to search for.
 * @return lv_obj_t* Pointer to the first object found with the given name, or NULL.
 */
lv_obj_t* lv_obj_get_child_by_name_recursive(lv_obj_t *parent, const char *name);

#endif // UTILS_H