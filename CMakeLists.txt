cmake_minimum_required(VERSION 3.16)
project(group_project_new LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(group_project_new STATIC card.cpp card.h)
target_include_directories(group_project_new PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
