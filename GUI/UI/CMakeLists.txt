# Copyright 2026 NXP
# SPDX-License-Identifier: BSD-3-Clause

cmake_minimum_required(VERSION 3.13)

project(UI)

# Include
target_include_directories(
    SV3D
    PUBLIC
    ./include
)

# Sources
set(SRC ./source)
target_sources(
    SV3D
    PRIVATE
    ${SRC}/Button.cpp
    ${SRC}/Image.cpp
    ${SRC}/Item2D.cpp
    ${SRC}/Menu.cpp
    ${SRC}/ProgressBar.cpp
    ${SRC}/UI.cpp
)
