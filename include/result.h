// EEEm  Copyright (C) 2026  João Pedro Alves Pinto
// This program comes with ABSOLUTELY NO WARRANTY. This is
// free software, and you are welcome to redistribute it
// under certain conditions; for details, see LICENSE file.
//
// ----------------------------------------------------------------------------
// File: result.h
// ----------------------------------------------------------------------------
//
// This header contains definitions for the `EEEm_Result` struct, intended to
// be the return value of fallible operations.

#ifndef _EEEM_RESULT_H_
#define _EEEM_RESULT_H_

#include "errors.h"
#include "types.h"

// EEEm_Result
//
// A struct that is intended for storing the result of a fallible operation. It
// has the fields `e` and `v`, for __error code__ and __value__ respectively.
// Use this whenever a function may fail and you need to return why.
struct EEEm_Result {
    enum EEEm_Error e;
    union EEEm_ResultType v;
};

// EEEm_Result_ok
//
// A function for returning that an operation succeeded unconditionally.
struct EEEm_Result EEEm_Result_ok(union EEEm_ResultType v);

// EEEm_Result_error
//
// A function that returns an error and leaves its value field empty.
struct EEEm_Result EEEm_Result_error(enum EEEm_Error e);

#endif // _EEEM_RESULT_H_
