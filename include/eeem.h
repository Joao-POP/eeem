/* EEEm  Copyright (C) 2026  João Pedro Alves Pinto
 * This program comes with ABSOLUTELY NO WARRANTY. This is
 * free software, and you are welcome to redistribute it
 * under certain conditions; for details, see LICENSE file.
 */

#ifndef _EEEM_H_
#define _EEEM_H_

#include "pch.h"

#define EEEM_TCOMMAND_SEQUENCE_MAX_LEN 18
#define EEEM_TCOMMAND_WORD_SIZE 8

enum EEEm_Error {
    EEEm_Success = 0,
    EEEm_UnknownInstruction,
    EEEm_UnknownTState,
    EEEm_UnknownMachineCycle,
    EEEm_FailedToAllocRamBlock = 127,
};

enum EEEm_MachineCycleStateOutput {
  EEEm_InstructionFetch              = 0b10100010,
  EEEm_MemoryRead                    = 0b10000010,
  EEEm_MemoryWrite                   = 0b00000000,
  EEEm_StackRead                     = 0b10000110,
  EEEm_StackWrite                    = 0b00000100,
  EEEm_InputRead                     = 0b01000010,
  EEEm_OutputWrite                   = 0b00010000,
  EEEm_InterruptAcknowledge          = 0b00100011,
  EEEm_HaltAcknowledge               = 0b10001010,
  EEEm_InterruptAcknowledgeWhileHalt = 0b00101011,
};

enum EEEm_StatusSymbolBitPosition {
  EEEm_INTA  = 0,
  EEEm_nWO   = 1,
  EEEm_STACK = 2,
  EEEm_HLTA  = 3,
  EEEm_OUT   = 4,
  EEEm_M1    = 5,
  EEEm_INP   = 6,
  EEEm_MEMR  = 7,
};

enum EEEm_TState {
  EEEm_T1,
  EEEm_T2,
  EEEm_T3,
  EEEm_T4,
  EEEm_T5,
};

enum EEEm_TCommand {
    // Some conventions:
    // 1. Stick to verb + object.
    // 2. Reads are immediate and its results used on the same cycle.
    // 3. Stores are used across cycles.
    EEEm_OutputPC = 0,
    EEEm_IncrementPC,
    EEEm_ReadByteToTMP,
    EEEm_WaitForInternals, // Essentially NOP.
    EEEm_StoreByte,
    EEEm_LoadTMPWithByte,
    EEEm_LoadBWithByte,
    EEEm_LoadCWithByte,
    EEEm_LoadDWithByte,
    EEEm_LoadEWithByte,
    EEEm_LoadHWithByte,
    EEEm_LoadLWithByte,
    EEEm_LoadWWithByte,
    EEEm_LoadZWithByte,
    EEEm_LoadAWithByte,
    EEEm_LoadACTWithByte,
    EEEm_SumACTWithTMPAndWriteToA,
    EEEm_OutputStatus,
    EEEm_StoreAInACT,
    EEEm_ShiftHead, // Denotes start of another instruction.

    // Informational T state bits.
    EEEm_SetTStateT1,
    EEEm_SetTStateT2,
    EEEm_SetTStateT3,
    EEEm_SetTStateT4,
    EEEm_SetTStateT5,
    // EEEm_Tw  fake state

    // Set status.
    EEEm_SetStatusToInstructionFetch,
    EEEm_SetStatusToMemoryRead,
    EEEm_SetStatusToMemoryWrite,
    EEEm_SetStatusToStackRead,
    EEEm_SetStatusToStackWrite,
    EEEm_SetStatusToInputRead,
    EEEm_SetStatusToOutputWrite,
    EEEm_SetStatusToInterruptAcknowledge,
    EEEm_SetStatusToHaltAcknowledge,
    EEEm_SetStatusToInterruptAcknowledgeWhileHalt,
};

// Emulator's configuration. RAM size is defined here.
struct EEEm_Config {
    size_t ram_size;
    size_t clock_frequency;
};

// Holds register information.
struct EEEm_RegisterFile {
    // General purpose register pairs.
    uint8_t B, C, D, E, H, L;

    // Non programmer accessible but used for internal operations.
    uint8_t W, Z;

    // ALU-related registers.
    uint8_t A, ACT, flag_register, TMP;

    // Program counter and stack pointer.
    uint16_t PC, SP;
};

// Pin and I/O related information.
struct EEEm_PinLevel {
    // Input signals.
    bool READY; // Used by memory devices to wait some amount of time.
    bool HOLD; // No idea what this does yet.
    bool INT; // Async interrupt request.
    bool RESET; // Self explanatory ffs.
    uint8_t data_bus;

    // Output signals.
    bool nWR; // Write: Lo, Read: Hi.
    bool WAIT;
    uint16_t address_bus;
};

// Processor state.
// Stepping a state is equivalent to a Phi1 lo-hi transition.
struct EEEm_State {
    uint8_t that_one_byte;
    uint8_t status_word;
    enum EEEm_TState t_state;
    uint64_t command_sequence[EEEM_TCOMMAND_SEQUENCE_MAX_LEN];
    uint8_t command_index;
    struct EEEm_RegisterFile regs;
    struct EEEm_PinLevel pins;
    size_t current_clock_pulse;
    uint8_t* ram_block;
};

// Formatting specifiers for the disassembler.
struct EEEm_FmtConfig {
    bool is_address_visible;
    bool is_uppercase;
    bool is_address_decimal;
};

// Creates a new VM with the wanted configuration.
enum EEEm_Error EEEm_setup(struct EEEm_Config config, struct EEEm_State* state);

// Advances the simulation exactly 1 Phi1 transition, or 1 T state.
enum EEEm_Error EEEm_step(struct EEEm_State* state);

// Advances one M cycle (machine cycle), spans 3 to 5 T states.
enum EEEm_Error EEEm_mstep(struct EEEm_State* state);

// Advances one full instruction, spans 1 to 5 M cycles.
enum EEEm_Error EEEm_istep(struct EEEm_State* state);

#endif
