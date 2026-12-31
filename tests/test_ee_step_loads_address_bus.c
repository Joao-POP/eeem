// EEEm  Copyright (C) 2026  João Pedro Alves Pinto
// This program comes with ABSOLUTELY NO WARRANTY. This is
// free software, and you are welcome to redistribute it
// under certain conditions; for details, see LICENSE file.
//
// ----------------------------------------------------------------------------
// File: test_ee_step_loads_address_bus.c
// ----------------------------------------------------------------------------
//
// This test ensures the T1 CPU state correctly outputs the PC register to the
// address bus.

#include "arrays.h"
#include "eeem.h"
#include "result.h"
#include "steppers/ee.h"
#include "test_tools.h"

int test_ee_step_loads_address_bus()
{
    struct EEEm_Config config = EEEm_create_ee_config();
    struct EEEm_State state = EEEm_create_state(config).v.State;

    EEEm_Array_set(&state.registers, PCl, 0xFF);
    EEEm_Array_set(&state.registers, PCh, 0x00);

    uint16_t const expected_address_bus_value = 0x00FF;

    EEEm_step_ee(state);

    EXPECT_EQUAL((state.vm_memory.elements[AddrBusHigh] << 8
                     | state.vm_memory.elements[AddrBusLow]),
        expected_address_bus_value, "%x");

    return 0;
}
