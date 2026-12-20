/* EEEm  Copyright (C) 2026  João Pedro Alves Pinto
 * This program comes with ABSOLUTELY NO WARRANTY. This is
 * free software, and you are welcome to redistribute it
 * under certain conditions; for details, see LICENSE file.
 */

#ifndef _EEEM_H_
#define _EEEM_H_

#include "pch.h"

#define FOREACH_OPERAND_TYPE(OPERAND_TYPE)                                     \
  OPERAND_TYPE(None)                                                           \
  OPERAND_TYPE(Data)                                                           \
  OPERAND_TYPE(Address)                                                        \
  OPERAND_TYPE(Port)
#define GENERATE_ENUM(ENUM) ENUM,
#define GENERATE_STRING(STRING) #STRING,

extern const char *OPERAND_TYPE_STRING[];

enum OperandType { FOREACH_OPERAND_TYPE(GENERATE_ENUM) };

enum EEEm_Error {
  EEEm_Success = 0,
  EEEm_FailedToAllocRamBlock = 127,
};

enum EEEm_ProcessingFlags {
  // Execution state
  EEEm_LoadByte1         = 0b010,
  EEEm_LoadByte2         = 0b100,
  // Instruction behavior
  EEEm_LoadA             = 0b001000,
  EEEm_AddImm            = 0b010000,
};

// Emulator's configuration. RAM size is defined here.
struct EEEm_Config {
  size_t ram_size;
  size_t clock_frequency;
};

// Emulator state. Current clock pulse, memory state, and all
// variables that change from step to step are stored here.
struct EEEm_State {
  uint8_t A, B, C, D, E, H, L;
  bool is_decoding_instruction;
  uint16_t PC;
  uint32_t processing_flags;
  size_t current_clock_pulse;
  uint8_t *ram_block;
};

// Operand
struct Operand {
  enum OperandType type;
};

// Contains metadata about a given instruction.
struct Instruction {
  char mnemonic[5];
  struct Operand operand_a;
  struct Operand operand_b;
};

// Formatting specifiers for the disassembler.
struct EEEm_FmtConfig {
  bool is_address_visible;
  bool is_uppercase;
  bool is_address_decimal;
};

// Prints the binary.
void eeem_dis(uint8_t *bin, size_t bin_size, struct EEEm_FmtConfig fmt);

// Disassembles a given binary.
struct Instruction *gen_instruction_metadata(uint8_t *bin, size_t bin_size);

// Runs a given binary.
void eeem_emu(uint8_t *bin);

// Creates a new VM with the wanted configuration.
enum EEEm_Error EEEm_setup(struct EEEm_Config config, struct EEEm_State *state);

// Advances the simulation exactly 1 clock pulse.
void EEEm_step(struct EEEm_State *state);

// Advances one full instruction (may be multiple clock pulses).
void EEEm_istep(struct EEEm_State *state);

#endif
