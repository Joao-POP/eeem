// EEEm  Copyright (C) 2026  João Pedro Alves Pinto
// This program comes with ABSOLUTELY NO WARRANTY. This is
// free software, and you are welcome to redistribute it
// under certain conditions; for details, see LICENSE file.
//
// ----------------------------------------------------------------------------
// File: ee.c
// ----------------------------------------------------------------------------

#include "steppers/ee.h"
#include "arrays.h"
#include "errors.h"
#include "result.h"
#include "types.h"

struct EEEm_Config EEEm_create_ee_config()
{
    struct EEEm_Config ee_config = {
        .register_file_size = 16,
        .system_memory_size = 16384,
        .vm_memory_size = 64,
    };

    return ee_config;
}

enum EEEm_Error EEEm_step_ee(struct EEEm_State state)
{
    struct EEEm_Result result = EEEm_Array_get(state.registers, PCl);
    uint8_t contents_PCl = result.v.u8;

    EEEm_Array_set(&state.vm_memory, AddrBusLow, contents_PCl);

    return EEEm_Success;
}
