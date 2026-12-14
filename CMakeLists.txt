# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(hello_world)

option(UNIT_TESTING "Enable unit testing" OFF)

target_sources(app PRIVATE src/devices.c)

if(UNIT_TESTING)

    target_include_directories(app PRIVATE test/unity)
    target_include_directories(app PRIVATE src)
    target_sources(app PRIVATE test/test_devices.c)
    target_sources(app PRIVATE test/unity/unity.c)
    

else()

    target_sources(app PRIVATE src/main.c)
    target_sources(app PRIVATE src/tlights_controller.c)
    
endif()

