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
struct FormatOptions {
  bool is_address_visible;
  bool is_uppercase;
  bool is_address_decimal;
};

// Prints the binary.
void eeem_dis(uint8_t *bin, size_t bin_size, struct FormatOptions fmt);

// Disassembles a given binary.
struct Instruction *gen_instruction_metadata(uint8_t *bin, size_t bin_size);

// Runs a given binary.
void eeem_emu(uint8_t *bin);

#endif
