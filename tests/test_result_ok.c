// EEEm  Copyright (C) 2026  João Pedro Alves Pinto
// This program comes with ABSOLUTELY NO WARRANTY. This is
// free software, and you are welcome to redistribute it
// under certain conditions; for details, see LICENSE file.
//
// ----------------------------------------------------------------------------
// File: test_result_ok.c
// ----------------------------------------------------------------------------
//
// This test case asserts the `EEEm_Result_ok()` function actually returns a
// usable value in its `v` field.

#include "result.h"
#include "test_tools.h"

int test_result_ok()
{
    uint32_t const val = 123456;
    union EEEm_ResultType r = { .u32 = val };
    struct EEEm_Result result = EEEm_Result_ok(r);

    EXPECT_EQUAL(result.v.u32, val, "%d");
    return 0;
}
