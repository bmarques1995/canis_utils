cmake_minimum_required(VERSION 3.28)

project(canis-utils VERSION 0.0.1)

macro(win_set_default_main TARGET_NAME)
    target_link_options(${TARGET_NAME} PRIVATE "/ENTRY:mainCRTStartup")
endmacro(win_set_default_main)


set(CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${PROJECT_SOURCE_DIR}/cmake_helpers")

include(dep_tracer)
include(target_destination)

add_subdirectory("cnotes")