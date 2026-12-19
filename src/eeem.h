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

// Emulator's configuration. RAM size is defined here.
struct EE_Config {
  size_t ram_size;
  size_t clock_frequency;
};

// Emulator state. Current clock pulse, memory state, and all
// variables that change from step to step are stored here.
struct EE_State {
  size_t current_clock_pulse;
  uint8_t* ram_buffer;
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
struct EE_FmtConfig {
  bool is_address_visible;
  bool is_uppercase;
  bool is_address_decimal;
};

// Prints the binary.
void eeem_dis(uint8_t *bin, size_t bin_size, struct EE_FmtConfig fmt);

// Disassembles a given binary.
struct Instruction *gen_instruction_metadata(uint8_t *bin, size_t bin_size);

// Runs a given binary.
void eeem_emu(uint8_t *bin);

// Creates a new VM with the wanted configuration.
struct EE_State EE_setup(struct EE_Config config);

// Advances the simulation exactly 1 clock pulse.
void EE_step(struct EE_State state);

#endif
