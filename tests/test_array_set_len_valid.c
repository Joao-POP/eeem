// EEEm  Copyright (C) 2026  João Pedro Alves Pinto
// This program comes with ABSOLUTELY NO WARRANTY. This is
// free software, and you are welcome to redistribute it
// under certain conditions; for details, see LICENSE file.
//
// ----------------------------------------------------------------------------
// File: test_array_set_len_valid.c
// ----------------------------------------------------------------------------
//
// This test case tests whether the `EEEm_Array_set()` holds its `len`
// guarantees correctly.

#include "arrays.h"
#include "result.h"
#include "test_tools.h"

int test_array_set_len_valid()
{
    int32_t const value = 123456;
    size_t const size = 64;
    size_t const index = 35;

    struct EEEm_Result result = EEEm_Array_create_init(i32_debug_pattern, size);
    struct EEEm_ArrayI32 a = result.v.ArrayI32;
    EEEm_Array_set(&a, index, value);

    EXPECT_EQUAL((uint32_t)a.len, 36, "%x");
    return 0;
}
