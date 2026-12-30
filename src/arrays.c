// EEEm  Copyright (C) 2026  João Pedro Alves Pinto
// This program comes with ABSOLUTELY NO WARRANTY. This is
// free software, and you are welcome to redistribute it
// under certain conditions; for details, see LICENSE file.
//
// ----------------------------------------------------------------------------
// File: arrays.c
// ----------------------------------------------------------------------------

#define __STDC_WANT_LIB_EXT1__ 1

#include <stdlib.h>
#include <string.h>

#include "arrays.h"
#include "result.h"

#define CHECK_BOUNDS(len, index, ret)                                          \
    if (index < 0 || index > len) {                                            \
        return ret;                                                            \
    }

struct EEEm_Result EEEm_ArrayU8_get(struct EEEm_ArrayU8 a, size_t index)
{
    CHECK_BOUNDS(a.len, index, EEEm_Result_error(EEEm_IndexOutOfBounds));

    union EEEm_ResultType r = { .u8 = a.elements[index] };
    return EEEm_Result_ok(r);
}

enum EEEm_Error EEEm_ArrayU8_set(
    struct EEEm_ArrayU8* a, size_t index, uint8_t value)
{
    CHECK_BOUNDS(a->size, index, EEEm_IndexOutOfBounds);

    if (index > a->len) {
        a->len = index + 1;
    }

    a->elements[index] = value;
    return EEEm_Success;
}

struct EEEm_Result EEEm_ArrayU8_create(size_t size)
{
    uint8_t* elements = (uint8_t*)malloc(size);

    if (elements == NULL) {
        return EEEm_Result_error(EEEm_FailedAllocation);
    }

    struct EEEm_ArrayU8 a = {
        .elements = elements,
        .len = 0,
        .size = size,
    };

    union EEEm_ResultType r = { .ArrayU8 = a };

    return EEEm_Result_ok(r);
}

struct EEEm_Result EEEm_ArrayU8_create_init(uint8_t initial_value, size_t size)
{
    struct EEEm_Result a = EEEm_ArrayU8_create(size);

    if (!(a.e == EEEm_Success)) {
        return a;
    }

#ifdef __STDC_LIB_EXT1__
    set_constraint_handler_s(abort_handler_s);
    memset_s(a.v.ArrayU8.elements, size, initial_value, size);
#else
    memset(a.v.ArrayU8.elements, initial_value, size);
#endif
    return a;
}

struct EEEm_Result EEEm_ArrayI32_get(struct EEEm_ArrayI32 a, size_t index)
{
    CHECK_BOUNDS(a.len, index, EEEm_Result_error(EEEm_IndexOutOfBounds));

    union EEEm_ResultType r = { .i32 = a.elements[index] };
    return EEEm_Result_ok(r);
}

enum EEEm_Error EEEm_ArrayI32_set(
    struct EEEm_ArrayI32 *a, size_t index, int32_t value)
{
    CHECK_BOUNDS(a->size, index, EEEm_IndexOutOfBounds);

    if (index > a->len) {
        a->len = index + 1;
    }

    a->elements[index] = value;
    return EEEm_Success;
}

struct EEEm_Result EEEm_ArrayI32_create(size_t size)
{
    int32_t* elements = (int32_t*)malloc(size);

    if (elements == NULL) {
        return EEEm_Result_error(EEEm_FailedAllocation);
    }

    struct EEEm_ArrayI32 a = {
        .elements = elements,
        .len = 0,
        .size = size,
    };

    union EEEm_ResultType r = { .ArrayI32 = a };
    return EEEm_Result_ok(r);
}

struct EEEm_Result EEEm_ArrayI32_create_init(int32_t initial_value, size_t size)
{
    struct EEEm_Result result = EEEm_ArrayU8_create(size);

    if (!(result.e == EEEm_Success)) {
        return result;
    }

    struct EEEm_ArrayI32 a = result.v.ArrayI32;

    for (int i = 0; i < size; i++) {
        a.elements[i] = initial_value;
    }

    union EEEm_ResultType r = { .ArrayI32 = a};
    return EEEm_Result_ok(r);
}
