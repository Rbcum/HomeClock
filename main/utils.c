#include "utils.h"
#include <string.h> // Required for strcmp

// Implementation of the recursive search function
lv_obj_t* lv_obj_get_child_by_name_recursive(lv_obj_t *parent, const char *name) {
    if (!parent || !name || !*name) {
        return NULL;
    }

    // 1. Check if the parent object itself matches the name (optional)
    const char *parent_name = lv_obj_get_name(parent);
    if (parent_name != NULL && strcmp(parent_name, name) == 0) {
        return parent;
    }

    // 2. Iterate through all direct children
    uint32_t child_count = lv_obj_get_child_count(parent);
    for (uint32_t i = 0; i < child_count; i++) {
        lv_obj_t *child = lv_obj_get_child(parent, i);
        
        // 3. Check the current child's name
        const char *child_name = lv_obj_get_name(child);
        if (child_name != NULL && strcmp(child_name, name) == 0) {
            return child; // Found! Return immediately.
        }

        // 4. Recursive Step: Search the child's children
        if (lv_obj_get_child_count(child) > 0) {
            lv_obj_t *found_obj = lv_obj_get_child_by_name_recursive(child, name);
            if (found_obj != NULL) {
                return found_obj; // Object found deep in the tree.
            }
        }
    }

    return NULL;
}