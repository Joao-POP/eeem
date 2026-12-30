// EEEm  Copyright (C) 2026  João Pedro Alves Pinto
// This program comes with ABSOLUTELY NO WARRANTY. This is
// free software, and you are welcome to redistribute it
// under certain conditions; for details, see LICENSE file.
//
// ----------------------------------------------------------------------------
// File: test_tools.h
// ----------------------------------------------------------------------------
//
// This header defines commonly used macros for testing, of which none crash
// the testing program and provide some useful output while at it.

#ifndef _TEST_TOOLS_H_
#define _TEST_TOOLS_H_

#include <stdio.h>

#define EXPECT_EQUAL(lhs, rhs, fmt)                                            \
    if (lhs != rhs) {                                                          \
        fprintf(stderr,                                                        \
            "Expected `" #lhs "' == `" #rhs "', but got `" fmt "' == `" fmt "'.\n",    \
            lhs, rhs);                                                         \
        return 1;                                                              \
    }

#endif // _TEST_TOOLS_H_
