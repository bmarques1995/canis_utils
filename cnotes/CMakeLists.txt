set(TARGET_NAME cnotes)

file(GLOB_RECURSE CNOTES_SRCS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} "src/*.cpp")
file(GLOB_RECURSE CNOTES_HDRS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} "src/*.hpp")

add_executable(${TARGET_NAME} ${CNOTES_SRCS} ${CNOTES_HDRS})

if(WIN32)
    target_compile_definitions(${TARGET_NAME} PUBLIC WIN32_LEAN_AND_MEAN)
    #set_target_properties(${TARGET_NAME} PROPERTIES WIN32_EXECUTABLE TRUE)
    win_set_default_main(${TARGET_NAME})
endif()

target_include_directories(${TARGET_NAME} PUBLIC  
												  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>)

set_cxx_project_standards(${TARGET_NAME} 20 FALSE)