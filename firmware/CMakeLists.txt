set(FIRMWARE_SOURCES
    core/system_init.c
)

add_library(bms_core STATIC ${FIRMWARE_SOURCES})

add_library(bms_interfaces INTERFACE)

set(FIRMWARE_PUBLIC_INCLUDE_DIRS
    ${CMAKE_CURRENT_SOURCE_DIR}/core
    ${CMAKE_CURRENT_SOURCE_DIR}/bsp
    ${CMAKE_CURRENT_SOURCE_DIR}/interfaces
    ${CMAKE_CURRENT_SOURCE_DIR}/middleware
    ${CMAKE_CURRENT_SOURCE_DIR}/drivers
    ${CMAKE_CURRENT_SOURCE_DIR}/app
)

target_include_directories(bms_core PUBLIC ${FIRMWARE_PUBLIC_INCLUDE_DIRS})

target_include_directories(bms_interfaces INTERFACE ${FIRMWARE_PUBLIC_INCLUDE_DIRS})

target_link_libraries(bms_core PUBLIC bms_interfaces)
