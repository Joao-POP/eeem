cmake_minimum_required(VERSION 3.25)
project(EEEm LANGUAGES C)

option(BUILD_TESTING "Enable testing and build tests" ON)

include(CTest)

include_directories(./include)

add_library(EEEm
    src/eeem.c
    src/arrays.c
    src/result.c
    src/steppers/ee.c
)
target_compile_features(EEEm PUBLIC c_std_11)

add_executable(eeemmo)
target_sources(eeemmo
  PRIVATE
    src/main.c
)
target_link_libraries(eeemmo EEEm)
target_compile_features(eeemmo PUBLIC c_std_11)

if(BUILD_TESTING)
    enable_testing()
    add_subdirectory(tests)
endif()

# Enable warnings.
if(
    (CMAKE_C_COMPILER_ID STREQUAL "MSVC") OR
    (CMAKE_C_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
)
    target_compile_options(eeemmo PRIVATE /W4)
elseif(
    (CMAKE_C_COMPILER_ID STREQUAL "GNU") OR
    (CMAKE_C_COMPILER_ID MATCHES "Clang")
)
    target_compile_options(eeemmo PRIVATE -Wall -Wextra)
endif()
