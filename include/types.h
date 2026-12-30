// EEEm  Copyright (C) 2026  João Pedro Alves Pinto
// This program comes with ABSOLUTELY NO WARRANTY. This is
// free software, and you are welcome to redistribute it
// under certain conditions; for details, see LICENSE file.
//
// ----------------------------------------------------------------------------
// File: types.h
// ----------------------------------------------------------------------------
//
// This header defines all the data structures used in the code. It is done
// this way because the `EEEm_ResultType` union requires visibility over all
// types it uses, and the functions implementing some specific behavior need to
// see the union because of `EEEm_Result`, which is kind of problematic.

#ifndef _EEEM_TYPES_H_
#define _EEEM_TYPES_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// EEEm_ArrayU8
//
// A struct storing a length, size and elements of a `uint8_t` array. Use this
// for bounds checked access.
struct EEEm_ArrayU8 {
    uint8_t* elements;
    size_t len;
    size_t size;
};

// EEEm_ArrayI32
//
// An `int32_t` bounds checked array.
struct EEEm_ArrayI32 {
    int32_t* elements;
    size_t len;
    size_t size;
};

// EEEm_Config
//
// Defines startup values for `EEEm_State`. These can be set by hand but should
// be built using a configuration function for the target system.
struct EEEm_Config {
    size_t register_file_size;
    size_t system_memory_size;
    size_t vm_memory_size;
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

// EEEm_ResultType
//
// A union of all types that can be returned by the `EEEm_Result` struct.
union EEEm_ResultType {
    uint8_t u8;
    uint16_t u16;
    uint32_t u32;
    uint64_t u64;
    uint8_t i8;
    uint16_t i16;
    uint32_t i32;
    uint64_t i64;
    struct EEEm_ArrayU8 ArrayU8;
    struct EEEm_ArrayI32 ArrayI32;
    struct EEEm_State State;
};

#endif // _EEEM_TYPES_H_
