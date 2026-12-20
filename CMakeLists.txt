cmake_minimum_required(VERSION 3.10)
project(EEEm LANGUAGES C)

option(BUILD_TESTING "Enable testing and build tests" ON)

include(CTest)

# TODO: Link EEEm as a library.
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

# TODO: Separate this file into two, one top level and one test folder.
enable_testing()
add_executable(adds_two)
target_sources(adds_two
  PRIVATE
    tests/adds_two.c
    src/eeem.c
    src/disassembler.c
    src/emulator.c
    src/match.c
)
target_link_libraries(adds_two m)
add_test(NAME AddsTwo COMMAND adds_two)
