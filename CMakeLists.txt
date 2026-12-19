cmake_minimum_required(VERSION 3.10)
project(EEEm LANGUAGES C)
add_executable(ee)
target_sources(ee
  PRIVATE
    src/main.c
    src/eeem.c
    src/disassembler.c
    src/emulator.c
    src/match.c
)
target_link_libraries(ee m)
target_precompile_headers(ee PUBLIC src/pch.h)
