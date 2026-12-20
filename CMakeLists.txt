cmake_minimum_required(VERSION 3.10)
project(EEEm LANGUAGES C)

option(BUILD_TESTING "Enable testing and build tests" ON)

include(CTest)

add_library(EEEm
    src/eeem.c
    src/disassembler.c
    src/emulator.c
    src/match.c
)
target_link_libraries(EEEm m)

add_executable(eeem)
target_sources(eeem
  PRIVATE
    src/main.c
)
target_link_libraries(eeem EEEm)
target_precompile_headers(eeem PUBLIC src/pch.h)

if(BUILD_TESTING)
    enable_testing()
    add_subdirectory(tests)
endif()
