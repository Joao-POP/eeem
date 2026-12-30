
// EEEm  Copyright (C) 2026  João Pedro Alves Pinto
// This program comes with ABSOLUTELY NO WARRANTY. This is
// free software, and you are welcome to redistribute it
// under certain conditions; for details, see LICENSE file.
//
// ----------------------------------------------------------------------------
// File: test_array_u8_create_init.c
// ----------------------------------------------------------------------------
//
// This test case checks the macro definition (and by extension the
// implementation of) the `EEEm_Array_create_init()` function for u8 integers.

#include "arrays.h"
#include "result.h"
#include "test_tools.h"

int test_array_u8_create_init()
{
    uint8_t const pattern = 0xaa;
    size_t const size = 4096;
    struct EEEm_Result result = EEEm_Array_create_init(pattern, size);

    for (int i = 0; i < size; ++i) {
        EXPECT_EQUAL(result.v.ArrayU8.elements[i], pattern, "%x");
    }

    return 0;
}
