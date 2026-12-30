# TODO: Update this.
set(test_to_run
    adds_two.c
    nop.c
    mov.c
)

create_test_sourcelist(tests tests.c ${test_to_run})

add_executable(testeeem ${tests})
target_link_libraries(testeeem EEEm)

foreach(test ${test_to_run})
    get_filename_component(test_name ${test} NAME_WE)
    add_test(NAME ${test_name} COMMAND testeeem ${test_name})
endforeach()
