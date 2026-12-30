// EEEm  Copyright (C) 2026  João Pedro Alves Pinto
// This program comes with ABSOLUTELY NO WARRANTY. This is
// free software, and you are welcome to redistribute it
// under certain conditions; for details, see LICENSE file.
//
// ----------------------------------------------------------------------------
// File: eeem.c
// ----------------------------------------------------------------------------

#include <assert.h>

#include "eeem.h"
#include "result.h"
#include "arrays.h"

struct EEEm_Result EEEm_create_state(struct EEEm_Config config)
{
    assert(config.register_file_size > 0);
    assert(config.system_memory_size > 0);
    assert(config.vm_memory_size > 0);

    struct EEEm_Result registers = EEEm_Array_create_init((uint8_t)0, config.register_file_size);

    if (!(registers.e == EEEm_Success)) {
        return registers;
    }

    struct EEEm_Result system_memory = EEEm_Array_create_init((uint8_t)0, config.register_file_size);

    if (!(system_memory.e == EEEm_Success)) {
        return registers;
    }

    struct EEEm_Result vm_memory = EEEm_Array_create_init((uint8_t)0, config.register_file_size);

    if (!(vm_memory.e == EEEm_Success)) {
        return registers;
    }

    struct EEEm_State state = {
        .registers = registers.v.ArrayU8,
        .system_memory = system_memory.v.ArrayU8,
        .vm_memory = vm_memory.v.ArrayU8,
    };

    union EEEm_ResultType r = { .State = state };

    return EEEm_Result_ok(r);
}
