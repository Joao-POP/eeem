add_executable(adds_two)
target_sources(adds_two
  PRIVATE
    adds_two.c
    ../src/eeem.c
    ../src/disassembler.c
    ../src/emulator.c
    ../src/match.c
)
target_link_libraries(adds_two m)
add_test(NAME AddsTwo COMMAND adds_two)
