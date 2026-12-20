create_test_sourcelist(tests tests.c
    adds_two.c
)

add_executable(testeeem ${tests})

foreach(test ${tests})
    get_filename_component(test_name ${test} NAME_WE)
    add_test(NAME ${test_name} COMMAND testeeem ${test_name})
endforeach()
