// EEEm  Copyright (C) 2026  João Pedro Alves Pinto
// This program comes with ABSOLUTELY NO WARRANTY. This is
// free software, and you are welcome to redistribute it
// under certain conditions; for details, see LICENSE file.
//
// ----------------------------------------------------------------------------
// File: test_result_error.c
// ----------------------------------------------------------------------------
//
// This test case asserts the `EEEm_Result_error()` function actually returns
// an error to be diagnosed.

#include "errors.h"
#include "result.h"
#include "test_tools.h"

int test_result_error()
{
    struct EEEm_Result result = EEEm_Result_error(EEEm_FailedAllocation);

    EXPECT_EQUAL(result.e, EEEm_FailedAllocation, "%d");
    return 0;
}
