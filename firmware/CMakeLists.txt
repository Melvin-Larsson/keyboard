cmake_minimum_required(VERSION 3.24)

set(ENV{ZEPHYR_BASE}
    "${CMAKE_CURRENT_SOURCE_DIR}/lib/zephyr"
)

list(APPEND BOARD_ROOT
    ${CMAKE_CURRENT_SOURCE_DIR}
)

list(APPEND ZEPHYR_MODULES
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/hal_nordic
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/cmsis_6
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/mcuboot
    ${CMAKE_CURRENT_SOURCE_DIR}/drivers
)

set(DTC_OVERLAY_FILE "${CMAKE_CURRENT_SOURCE_DIR}/app.overlay")

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

# Must be placed after find_package(Zephyr) otherwise the toolcahin will not be properly identified
project(keyboard-firmware LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

add_subdirectory(src)
