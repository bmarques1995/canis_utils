cmake_minimum_required(VERSION 3.28)

project(canis-utils VERSION 0.0.1)

macro(win_set_default_main TARGET_NAME)
    target_link_options(${TARGET_NAME} PRIVATE "/ENTRY:mainCRTStartup")
endmacro()

macro(set_lang_resources_copier TARGET_NAME)
    get_target_property(exec_location ${TARGET_NAME} RUNTIME_OUTPUT_DIRECTORY)
    add_custom_target(${TARGET_NAME}_copy_lang_assets ALL
                COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${CMAKE_CURRENT_SOURCE_DIR}/resources/translations"
                ${exec_location}/${TARGET_NAME}/translations
                COMMENT "Copying translations into binary directory")
    add_dependencies(${TARGET_NAME} ${TARGET_NAME}_copy_lang_assets)
endmacro()

macro(redirect_ui_dir TARGET_NAME DIRECTORY)

    set_target_properties(${TARGET_NAME} PROPERTIES
        AUTOUIC_SEARCH_PATHS
            "${DIRECTORY}"
    )
endmacro()

function(process_resources TARGET_DIRECTORY FILE_PATTERN)

    file(GLOB_RECURSE TARGET_RSCS RELATIVE ${TARGET_DIRECTORY} ${FILE_PATTERN})
    foreach(RSC_FILE ${TARGET_RSCS})
        message(STATUS "Processing ${RSC_FILE}")
        execute_process(
            COMMAND ${QT_RCC} ${CMAKE_CURRENT_SOURCE_DIR}/${RSC_FILE} -g cpp -o ${CMAKE_CURRENT_SOURCE_DIR}/${RSC_FILE}.cpp
            COMMAND_ERROR_IS_FATAL ANY
        )
    endforeach()

endfunction()

function(process_translations DIRECTORY FILE_PATTERN)
    file(GLOB_RECURSE TARGET_LNGS RELATIVE ${DIRECTORY} ${FILE_PATTERN})

    foreach(LNG_FILE ${TARGET_LNGS})
        get_filename_component(LNG_NAME "${LNG_FILE}" NAME_WE)        
        get_filename_component(LNG_DIR  "${LNG_FILE}" DIRECTORY) 
        message(STATUS "Processing ${LNG_FILE}")
        execute_process(
            COMMAND ${QT_LRELEASE} ${CMAKE_CURRENT_SOURCE_DIR}/${LNG_FILE} -qm ${CMAKE_CURRENT_SOURCE_DIR}/${LNG_DIR}/${LNG_NAME}.qm
            COMMAND_ERROR_IS_FATAL ANY
        )
    endforeach()

endfunction()

set(CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${PROJECT_SOURCE_DIR}/cmake_helpers")

include(dep_tracer)
include(target_destination)

trace_dependency(NAME Qt6 COMPONENTS Core Widgets INSTALL_SCRIPT "${PROJECT_SOURCE_DIR}/installers/qtbase.cmake.json")
trace_dependency(NAME Qt6 COMPONENTS LinguistTools INSTALL_SCRIPT "${PROJECT_SOURCE_DIR}/installers/qttools.cmake.json")
trace_dependency(NAME Qt6 COMPONENTS Svg INSTALL_SCRIPT "${PROJECT_SOURCE_DIR}/installers/qtsvg.cmake.json")
if((CMAKE_SYSTEM_NAME STREQUAL "Linux") OR (CMAKE_SYSTEM_NAME STREQUAL "FreeBSD"))
	trace_dependency(NAME Qt6 COMPONENTS WaylandClient INSTALL_SCRIPT "${PROJECT_SOURCE_DIR}/installers/qtwayland.cmake.json")
    list(APPEND CMAKE_PROGRAM_PATH "${CMAKE_PREFIX_PATH}/libexec")
endif()

find_program(QT_LRELEASE lrelease REQUIRED)
find_program(QT_RCC rcc REQUIRED)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(QT_AUTOGEN_SUFFIX "_autogen")

add_subdirectory("cnotes")