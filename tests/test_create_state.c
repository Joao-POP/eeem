// EEEm  Copyright (C) 2026  João Pedro Alves Pinto
// This program comes with ABSOLUTELY NO WARRANTY. This is
// free software, and you are welcome to redistribute it
// under certain conditions; for details, see LICENSE file.
//
// ----------------------------------------------------------------------------
// File: test_create_state.c
// ----------------------------------------------------------------------------
//
// This test case checks whether the VM created corresponds to the one passed
// in the configs.

#include "steppers/ee.h"
#include "eeem.h"
#include "result.h"
#include "test_tools.h"

int test_create_state()
{
    struct EEEm_Config config = EEEm_create_ee_config();
    struct EEEm_State state = EEEm_create_state(config).v.State;

    size_t expected_register_file_size = 16;
    size_t expected_system_memory_size = 16384;
    size_t expected_vm_memory_size = 64;

    EXPECT_EQUAL(state.registers.size, expected_register_file_size, "%zu");
    EXPECT_EQUAL(state.system_memory.size, expected_system_memory_size, "%zu");
    EXPECT_EQUAL(state.vm_memory.size, expected_vm_memory_size, "%zu");

    return 0;
}
