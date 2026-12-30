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
// Creates an initialized block of memory set to some `initial_value`, but with
// zero length. This initial value determines the type of the array.
#define EEEm_Array_create_init(initial_value, size)                            \
    _Generic((initial_value),                                                  \
        uint8_t: EEEm_ArrayU8_create_init,                                     \
        default: EEEm_ArrayI32_create_init)(initial_value, size)

// EEEm_Array_set()
//
// Sets the element specificed by the `index` to some `value` on the array. Can
// fail if the index is out of bounds. Setting an element also changes the
// array's `len` to the farthest out element that was set.
#define EEEm_Array_set(a, index, value)                                        \
    _Generic((a.elements),                                                     \
        uint8_t: EEEm_ArrayU8_set,                                             \
        default: EEEm_ArrayI32_set)(a, index, value)

struct EEEm_Result EEEm_ArrayU8_get(struct EEEm_ArrayU8 a, size_t index);

enum EEEm_Error EEEm_ArrayU8_set(
    struct EEEm_ArrayU8* a, size_t index, uint8_t value);

struct EEEm_Result EEEm_ArrayU8_create(size_t size);

struct EEEm_Result EEEm_ArrayU8_create_init(uint8_t initial_value, size_t size);

struct EEEm_Result EEEm_ArrayI32_get(struct EEEm_ArrayI32 a, size_t index);

enum EEEm_Error EEEm_ArrayI32_set(
    struct EEEm_ArrayI32* a, size_t index, int32_t value);

struct EEEm_Result EEEm_ArrayI32_create(size_t size);

struct EEEm_Result EEEm_ArrayI32_create_init(int32_t initial_value, size_t size);

#endif // _EEEM_ARRAYS_H_
