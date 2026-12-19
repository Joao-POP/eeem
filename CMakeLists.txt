cmake_minimum_required(VERSION 3.10)
project(EEEm LANGUAGES C)
add_executable(eeem)
target_sources(eeem
  PRIVATE
    src/main.c
    src/eeem.c
    src/disassembler.c
    src/emulator.c
    src/match.c
)
target_link_libraries(eeem m)
target_precompile_headers(eeem PUBLIC src/pch.h)
