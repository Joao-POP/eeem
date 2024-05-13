#ifndef _8080_H
#define _8080_H

#include "pch.h"

enum Opcode {
  NOP = 0x00,
  RLC = 0x07,
  RRC = 0x0f,
  RAL = 0x17,
  RAR = 0x1f,
  SHLD = 0x22,
  DAA = 0x27,
  LHLD = 0x2a,
  CMA = 0x2f,
  STA = 0x32,
  STC = 0x37,
  LDA = 0x3a,
  CMC = 0x3f,
  HLT = 0x76,
  JMP = 0xc3,
  RET = 0xc9,
  CALL = 0xcd,
  OUT = 0xd3,
  IN = 0xdb,
  XTHL = 0xe3,
  PCHL = 0xe9,
  XCHG = 0xeb,
  DI = 0xf3,
  SPHL = 0xf9,
  EI = 0xfb,
};

enum Register {
  B = 0b000,
  C = 0b001,
  D = 0b010,
  E = 0b011,
  H = 0b100,
  L = 0b101,
  M = 0b110,
  A = 0b111,
};

enum RegisterPair {
  BC = 0b00,
  DE = 0b01,
  HL = 0b10,
  SP = 0b11,
};

enum Status {
  _S,
  _Z,
  _P,
  _C,
  _AC,
};

struct State {
  bool int_enable;
  uint8_t reg[8], status;
  uint16_t sp, pc, *rp;
};

static const uint8_t reg_pair_map[4] = {0b000, 0b010, 0b100, 0b110};

void execute(struct State *state, uint8_t *mem_buf);

#endif // _8080_H
