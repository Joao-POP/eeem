// EEEm  Copyright (C) 2026  João Pedro Alves Pinto
// This program comes with ABSOLUTELY NO WARRANTY. This is
// free software, and you are welcome to redistribute it
// under certain conditions; for details, see LICENSE file.
//
// ----------------------------------------------------------------------------
// File: test_array_get_failure.c
// ----------------------------------------------------------------------------
//
// This test case tests whether the `EEEm_Array_get()` function fails on
// retrieving a missing value. By missing value this means index out of bounds.

#include "arrays.h"
#include "result.h"
#include "test_tools.h"

int test_array_get_failure()
{
    int32_t const debug_pattern = 0x7FABCDEF;
    int32_t const value = 0xaa;
    size_t const size = 20;
    size_t const index = 20;

    struct EEEm_Result result = EEEm_Array_create_init(debug_pattern, size);
    struct EEEm_ArrayI32 a = result.v.ArrayI32;
    EEEm_Array_set(&a, size - 1, value);
    struct EEEm_Result got = EEEm_Array_get(a, index);

    EXPECT_EQUAL(got.e, EEEm_IndexOutOfBounds, "%d");
    return 0;
}
