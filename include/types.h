// EEEm  Copyright (C) 2026  João Pedro Alves Pinto
// This program comes with ABSOLUTELY NO WARRANTY. This is
// free software, and you are welcome to redistribute it
// under certain conditions; for details, see LICENSE file.
//
// ----------------------------------------------------------------------------
// File: types.h
// ----------------------------------------------------------------------------
//
// This header defines commonly used data structures and functions for
// operating on them.

#ifndef _EEEM_TYPES_H_
#define _EEEM_TYPES_H_

#include <stdint.h>
#include <stddef.h>

#define EEEm_Array_get(a, index) _Generic((a.elements), \
    uint8_t: EEEm_ArrayU8_get)(a, index)

struct EEEm_ArrayU8 {
    uint8_t* elements;
    size_t len;
    size_t size;
};

uint8_t* EEEm_ArrayU8_get(struct EEEm_ArrayU8 a, size_t index)
{
    if (index < 0 || index > a.len) {
        return NULL;
    }

    return &a.elements[index];
}

#endif // _EEEM_TYPES_H_
