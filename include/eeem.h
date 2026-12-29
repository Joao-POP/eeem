// EEEm  Copyright (C) 2026  João Pedro Alves Pinto
// This program comes with ABSOLUTELY NO WARRANTY. This is
// free software, and you are welcome to redistribute it
// under certain conditions; for details, see LICENSE file.
//
// ----------------------------------------------------------------------------
// File: eeem.h
// ----------------------------------------------------------------------------
//
// This header defines the API used to create emulator states, as well as the
// VM contents itself.

#ifndef _EEEM_H_
#define _EEEM_H_

#include "types.h"

// EEEm_Config
//
// Defines startup values for `EEEm_State`. These can be set by hand but should
// be built using a configuration function for the target system.
struct EEEm_Config {
    size_t memory_size;
};

// EEEm_State
//
// A VM with registers and memory. This struct should be used to define the
// state of the CPU itself. A custom stepper function will then use this state
// to emulate the behavior of a specific system.
struct EEEm_State {
    // Data store to be used in any way desirable by the stepper function. It
    // may or may not contain actual hardware representations of registers.
    struct EEEm_ArrayU8 registers;

    // Machine specific memory state. This should be treated like RAM on a real
    // system.
    struct EEEm_ArrayU8 system_memory;

    // Space reserved for storing and executing VM operations. The stepper
    // function may use this space for scheduling operations do be done in the
    // next clock cycles.
    struct EEEm_ArrayU8 vm_memory;
};

// EEEm_create_state()
//
// Constructs an EEEm state with the desired configuration for emulating some
// target system. It should be used in conjunction with the target system's
// configuration builder, although you can build the config yourself.
//
// Example:
//
//      struct EEEm_Config config = EEEm_create_ee_config();
//      struct EEEm_State state = EEEm_create_state(config);
struct EEEm_State EEEm_create_state(struct EEEm_Config config);

#endif // _EEEM_H_
