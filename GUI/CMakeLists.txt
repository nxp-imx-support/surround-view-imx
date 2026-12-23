# Copyright 2026 NXP
# SPDX-License-Identifier: BSD-3-Clause

cmake_minimum_required(VERSION 3.13)

project(UI)

if(${WINDOWING_SYSTEM} STREQUAL "Android")
    add_subdirectory("Android")
endif()
add_subdirectory("UI")
