#ifndef DISASSEMBLER_H
#define DISASSEMBLER_H 1

#include "pch.h"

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

static const char reg_names[][2] = {"B", "C", "D", "E", "H", "L", "M", "A"};
static const char reg_pairs[][3] = {"BC", "DE", "HL", "SP"};
static const char mnemonics[][5] = {
    "ACI ", "ADC ", "ADD ", "ADI ", "ANA ", "ANI ", "C",    "CALL",
    "CMA ", "CMC ", "CMP ", "CPI ", "DAA ", "DAD ", "DCR ", "DCX ",
    "DI  ", "EI  ", "HLT ", "IN  ", "INR ", "INX ", "J",    "JMP ",
    "LDA ", "LDAX", "LHLD", "LXI ", "MOV ", "MVI ", "NOP ", "ORA ",
    "ORI ", "OUT ", "PCHL", "POP ", "PUSH", "R",    "RAL ", "RAR ",
    "RET ", "RLC ", "RRC ", "RST ", "SBB ", "SBI ", "SHLD", "SPHL",
    "STA ", "STAX", "STC ", "SUB ", "SUI ", "XCHG", "XRA ", "XTHL"};
static const char conditions[][3] = {"NZ", "Z ", "NC", "C ",
                                     "PO", "PE", "P ", "M "};

uint8_t unwrap_dest(uint8_t const opcode);
uint8_t unwrap_source(uint8_t const opcode);
uint8_t unwrap_reg_pair(uint8_t const opcode);
uint8_t unwrap_cond(uint8_t const opcode);
void disassemble(struct Format *fmt, uint8_t *const ins_buf);
void format(struct Format *const fmt, uint8_t *const ins_buf);

#endif // DISASSEMBLER_H
