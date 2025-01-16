#ifndef _EEEM_H_
#define _EEEM_H_

#include "pch.h"

enum OperandType {
  None,
  Data,
  Address,
  Port,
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

// Disassembles a given binary.
struct Instruction *eeem_dis(uint8_t *bin, size_t bin_size);

// Runs a given binary.
void eeem_emu(uint8_t *bin);

#endif
