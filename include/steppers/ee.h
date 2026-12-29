// EEEm  Copyright (C) 2026  João Pedro Alves Pinto
// This program comes with ABSOLUTELY NO WARRANTY. This is
// free software, and you are welcome to redistribute it
// under certain conditions; for details, see LICENSE file.
//
// ----------------------------------------------------------------------------
// File: ee.h
// ----------------------------------------------------------------------------
//
// This header has the stepper and config function declaration for the i8080.

#ifndef _EEEM_STEPPER_EE_
#define _EEEM_STEPPER_EE_

#include "../eeem.h"
#include "../errors.h"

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
