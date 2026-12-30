// EEEm  Copyright (C) 2026  João Pedro Alves Pinto
// This program comes with ABSOLUTELY NO WARRANTY. This is
// free software, and you are welcome to redistribute it
// under certain conditions; for details, see LICENSE file.
//
// ----------------------------------------------------------------------------
// File: arrays.h
// ----------------------------------------------------------------------------
//
// Macros and specific functions for manipulating arrays.

#ifndef _EEEM_ARRAYS_H_
#define _EEEM_ARRAYS_H_

#include "types.h"

// EEEm_Array_get()
//
// A `_Generic` macro that  accesses the given index of the array with bounds
// checking. It returns a result of the same type of the array elements.
//
// Example:
//
//      ...
//      struct EEEm_ResultArrayU8 result = EEEm_Array_get(customer_ids, 5);
//      if (result.e == EEEm_Success) {
//          // can proceed
//      } else {
//          // deal with error
//      }
#define EEEm_Array_get(a, index)                                               \
    _Generic((a.elements),                                                     \
        uint8_t: EEEm_ArrayU8_get,                                             \
        default: EEEm_ArrayI32_get)(a, index)

// EEEm_Array_create_init()
//
// Creates an initialized block of memory set to some `initial_value`. This
// initial value determines the type of the array.
#define EEEm_Array_create_init(initial_value, size)                            \
    _Generic((initial_value),                                                  \
        uint8_t: EEEm_ArrayU8_create_init,                                     \
        default: EEEm_ArrayI32_create_init)(initial_value, size)

uint8_t* EEEm_ArrayU8_get(struct EEEm_ArrayU8 a, size_t index);

struct EEEm_Result EEEm_ArrayU8_create(size_t size);

struct EEEm_Result EEEm_ArrayU8_create_init(uint8_t initial_value, size_t size);

int32_t* EEEm_ArrayI32_get(struct EEEm_ArrayI32 a, size_t index);

struct EEEm_Result EEEm_ArrayI32_create(size_t size);

struct EEEm_Result EEEm_ArrayI32_create_init(int32_t initial_value, size_t size);

#endif // _EEEM_ARRAYS_H_
