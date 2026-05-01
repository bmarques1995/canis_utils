set(TARGET_NAME cnotes)

process_resources(${CMAKE_CURRENT_SOURCE_DIR} "assets/*.qrc")
#process_translations(${CMAKE_CURRENT_SOURCE_DIR} "resources/*.ts.xml")

file(GLOB_RECURSE CNOTES_SRCS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} "src/*.cpp")
file(GLOB_RECURSE CNOTES_HDRS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} "src/*.hpp")
file(GLOB_RECURSE CNOTES_UIS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} "ui/*.ui")
file(GLOB_RECURSE CNOTES_RSCS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} "assets/*.cpp")


add_executable(${TARGET_NAME} ${CNOTES_SRCS} ${CNOTES_HDRS} ${CNOTES_UIS} ${CNOTES_RSCS})
redirect_ui_dir(${TARGET_NAME} ${CMAKE_CURRENT_SOURCE_DIR}/ui)

if(WIN32)
    target_compile_definitions(${TARGET_NAME} PUBLIC WIN32_LEAN_AND_MEAN)
    set_target_properties(${TARGET_NAME} PROPERTIES WIN32_EXECUTABLE TRUE)
    win_set_default_main(${TARGET_NAME})
endif()

target_include_directories(${TARGET_NAME} PUBLIC  $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/${TARGET_NAME}${QT_AUTOGEN_SUFFIX}>
												  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>)

target_link_libraries(${TARGET_NAME} PUBLIC Qt6::Core Qt6::Widgets)

set_cxx_project_standards(${TARGET_NAME} 20 FALSE)
#set_lang_resources_copier(${TARGET_NAME})