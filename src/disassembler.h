/* EEEm  Copyright (C) 2026  João Pedro Alves Pinto
 * This program comes with ABSOLUTELY NO WARRANTY. This is
 * free software, and you are welcome to redistribute it
 * under certain conditions; for details, see LICENSE file.
 */

#ifndef DISASSEMBLER_H
#define DISASSEMBLER_H 1

#include "8080.h"
#include "eeem.h"
#include "pch.h"

extern const struct Instruction instruction_table[];

enum {
  HasSource,
  HasDest,
  HasAddr,
  HasRegPair,
  HasImm8,
  HasImm16,
  HasCond,
  HasPort,
};

// Automatically maps to the mnemonic's text
enum Mnemonic {
  D_ACI = 0,
  D_ADC,
  D_ADD,
  D_ADI,
  D_ANA,
  D_ANI,
  D_C,
  D_CALL,
  D_CMA,
  D_CMC,
  D_CMP,
  D_CPI,
  D_DAA,
  D_DAD,
  D_DCR,
  D_DCX,
  D_DI,
  D_EI,
  D_HLT,
  D_IN,
  D_INR,
  D_INX,
  D_J,
  D_JMP,
  D_LDA,
  D_LDAX,
  D_LHLD,
  D_LXI,
  D_MOV,
  D_MVI,
  D_NOP,
  D_ORA,
  D_ORI,
  D_OUT,
  D_PCHL,
  D_POP,
  D_PUSH,
  D_R,
  D_RAL,
  D_RAR,
  D_RET,
  D_RLC,
  D_RRC,
  D_RST,
  D_SBB,
  D_SBI,
  D_SHLD,
  D_SPHL,
  D_STA,
  D_STAX,
  D_STC,
  D_SUB,
  D_SUI,
  D_XCHG,
  D_XRA,
  D_XRI,
  D_XTHL,
};

struct Format {
  uint32_t location_width;
  uint8_t flags, mnemonic, ins_size;
  size_t location;
};

void disassemble(struct Format *fmt, uint8_t *const ins_buf);
void format(struct Format *const fmt, uint8_t *const ins_buf);

#endif // DISASSEMBLER_H
