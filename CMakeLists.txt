cmake_minimum_required(VERSION 3.20.0)

set(BOARD nucleo_l432kc)

find_package(Zephyr)
project(projectir_screeon_driver)

target_sources(app PRIVATE src/main.c)
