// EEEm  Copyright (C) 2026  João Pedro Alves Pinto
// This program comes with ABSOLUTELY NO WARRANTY. This is
// free software, and you are welcome to redistribute it
// under certain conditions; for details, see LICENSE file.
//
// ----------------------------------------------------------------------------
// File: ee.h
// ----------------------------------------------------------------------------
//
// This header has the stepper and config function definition for the i8080, as
// well as the memory layout for its registers and VM.

#ifndef _EEEM_STEPPER_EE_
#define _EEEM_STEPPER_EE_

#include "../types.h"

// enum RegisterIndex
//
// Specifies where each register is in the register file.
// clang-format off
enum RegisterIndex {
    B, C, D, E, H, L, // General purpose.
    A,                // Accumulator.
    W, Z, TMP,        // Internal use only.
    PCl, PCh,         // Program counter 'low' and 'high' bytes.
};
// clang-format on

// enum VMMap
//
// Lays out where the command list and emulation specific memory sit.
enum VMMap {
    PSW, // Program Status Word.
    AddrBusLow,
    AddrBusHigh // Address bus lines.
};

// EEEm_create_ee_config()
//
// Builds a default configuration for a generic 8080 machine.
struct EEEm_Config EEEm_create_ee_config();

// EEEm_step_ee()
//
// The stepper function for the i8080 microprocessor. Expects the emulator
// state as input and may fail in one of the EEEm_Error failure modes.
enum EEEm_Error EEEm_step_ee(struct EEEm_State state);

#endif // _EEEM_STEPPER_EE_
