// EEEm  Copyright (C) 2026  João Pedro Alves Pinto
// This program comes with ABSOLUTELY NO WARRANTY. This is
// free software, and you are welcome to redistribute it
// under certain conditions; for details, see LICENSE file.
//
// ----------------------------------------------------------------------------
// File: result.c
// ----------------------------------------------------------------------------

#include "result.h"

struct EEEm_Result EEEm_Result_ok(union EEEm_ResultType v)
{
    struct EEEm_Result result = {
        .e = EEEm_Success,
        .v = v,
    };

    return result;
}

struct EEEm_Result EEEm_Result_error(enum EEEm_Error e)
{
    struct EEEm_Result result = {
        .e = e,
        .v = {},
    };

    return result;
}
