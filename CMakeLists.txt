cmake_minimum_required(VERSION 3.20.0)

set(BOARD_FLASH_RUNNER stm32cubeprogrammer)
set(BOARD_DEBUG_RUNNER stm32cubeprogrammer)
#list(APPEND ZEPHYR_EXTRA_MODULES ${CMAKE_CURRENT_SOURCE_DIR}/modules/max31856)

find_package(Zephyr)
project(my_zephyr_app)

FILE(GLOB app_sources src/*.cpp)
target_sources(app PRIVATE ${app_sources})