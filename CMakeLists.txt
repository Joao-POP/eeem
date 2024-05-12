cmake_minimum_required(VERSION 3.10)
project(EEMM LANGUAGES C)
add_executable(eeem src/main.c)
target_link_libraries(eeem m)
