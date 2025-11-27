#!/bin/bash

# --- Configuration ---
# Target directory where the .c and .h files reside.
# This is set to "." as the CMakeLists.txt passes the correct component directory.
TARGET_DIR="."

# --- Script Start ---

echo "Starting source file formatting in directory: $TARGET_DIR"

# Find all .c and .h files and loop through them
find "$TARGET_DIR" -type f \( -name "*.c" -o -name "*.h" \) | while read file; do

    # Use 'sed -i' to perform in-place modification
    # 1. Replacement for #include "lvgl/... -> removes "lvgl/"
    # 2. Add 'const ' to uint8_t Roboto_Medium_ttf_data...
    sed -i -E '
        s/^#include "lvgl\//#include "lvgl__lvgl\//g
        s/^uint8_t Roboto_Medium_ttf_data/const uint8_t Roboto_Medium_ttf_data/g
    ' "$file"

    if [ $? -ne 0 ]; then
        echo "Error processing $file with sed." >&2
    fi
done

echo "Formatting complete."