set(test_to_run
    test_result_ok.c
    test_result_error.c
    test_array_u8_create_init.c
    test_array_i32_create_init.c
    test_array_get_success.c
    test_array_get_failure.c
    test_array_set_len_valid.c
    test_array_set_len_out_of_bounds.c
    test_array_set_success.c
    test_create_ee_config.c
    test_create_state.c
    test_ee_step_loads_address_bus.c
)

create_test_sourcelist(tests tests.c ${test_to_run})

add_executable(testeeem
    ${tests}

    # For test_tools header.
    test_tools.c
)
target_link_libraries(testeeem EEEm)

foreach(test ${test_to_run})
    get_filename_component(test_name ${test} NAME_WE)
    add_test(NAME ${test_name} COMMAND testeeem ${test_name})
endforeach()
