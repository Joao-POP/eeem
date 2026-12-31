// EEEm  Copyright (C) 2026  João Pedro Alves Pinto
// This program comes with ABSOLUTELY NO WARRANTY. This is
// free software, and you are welcome to redistribute it
// under certain conditions; for details, see LICENSE file.
//
// ----------------------------------------------------------------------------
// File: test_create_ee_config.c
// ----------------------------------------------------------------------------
//
// This is mostly a sanity check to be sure the VM passed to `EEEm_create_state`
// is the correct one.

#include "steppers/ee.h"
#include "test_tools.h"

int test_create_ee_config()
{
    struct EEEm_Config config = EEEm_create_ee_config();

    size_t expected_register_file_size = 16;
    size_t expected_system_memory_size = 16384;
    size_t expected_vm_memory_size = 64;

    struct EEEm_Config expected = {
        .register_file_size = expected_register_file_size,
        .system_memory_size = expected_system_memory_size = 16384,
        .vm_memory_size = expected_vm_memory_size,
    };

    // Many checks for one struct comparison.
    EXPECT_EQUAL(config.register_file_size, expected.register_file_size, "%zu");
    EXPECT_EQUAL(config.system_memory_size, expected.system_memory_size, "%zu");
    EXPECT_EQUAL(config.vm_memory_size, expected.vm_memory_size, "%zu");

    return 0;
}
