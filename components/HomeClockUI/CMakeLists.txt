# This basic file is used to compile the runtime for the Editor preview.
# It is also intended for you to customize it for your own target/project.

# You may use this check to add configuration when compiling for the Editor preview,
# or for your target.
if (LV_EDITOR_PREVIEW)
    # Only set project if this is the top-level CMakeLists.txt
    if (CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
      cmake_minimum_required(VERSION 3.10)
      # can be customized
      project(LVGLProject)
    endif()

    # Define IS_LV_EDITOR_PREVIEW=1 for C code
    add_compile_definitions(LV_EDITOR_PREVIEW=1)

    # This includes the generated list of .c files
    include(${CMAKE_CURRENT_LIST_DIR}/file_list_gen.cmake)

    # Create the UI sources as a library
    add_library(lib-ui ${PROJECT_SOURCES})

    # Add the root project folder as include folder
    target_include_directories(lib-ui PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

    set(FIX_SRC_SCRIPT ${CMAKE_CURRENT_LIST_DIR}/fix_sources.sh)
    add_custom_command(
        TARGET lib-ui
        POST_BUILD
        COMMAND ${FIX_SRC_SCRIPT}
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        COMMENT "=== Fixing exported source files ==="
    )
else ()
    message("UI ${CMAKE_CURRENT_SOURCE_DIR}")
    
    include(${CMAKE_CURRENT_LIST_DIR}/file_list_gen.cmake)

    idf_component_register(
      SRCS ${PROJECT_SOURCES}
      INCLUDE_DIRS "."
      PRIV_REQUIRES esp_lvgl_port esp_timer
    )
    idf_build_set_property(COMPILE_OPTIONS "-DLV_LVGL_H_INCLUDE_SIMPLE" APPEND)
endif ()
