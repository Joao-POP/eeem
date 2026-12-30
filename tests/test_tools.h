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

#include <stdint.h>
#include <stdio.h>

#define EXPECT_EQUAL(lhs, rhs, fmt)                                            \
    if (lhs != rhs) {                                                          \
        fprintf(stderr,                                                        \
            "Expected `" #lhs "' == `" #rhs "', but got `" fmt "' == `" fmt    \
            "'.\n",                                                            \
            lhs, rhs);                                                         \
        return 1;                                                              \
    }

// Debug patterns for examining memory errors.
//
// clang-format off
  int8_t const i8_debug_pattern  = 0x7A;
 int16_t const i16_debug_pattern = 0x7FBC;
 int32_t const i32_debug_pattern = 0x7FABCDEF;
 int64_t const i64_debug_pattern = 0x7FABCDEFCFABCDEF;
 uint8_t const u8_debug_pattern  = 0xFE;
uint16_t const u16_debug_pattern = 0xCDFE;
uint32_t const u32_debug_pattern = 0xFFABCDEF;
uint64_t const u64_debug_pattern = 0xEFABCDEFCFABCDEF;
// clang-format on

#endif // _TEST_TOOLS_H_
