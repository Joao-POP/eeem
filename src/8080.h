/* EEEm  Copyright (C) 2026  João Pedro Alves Pinto
 * This program comes with ABSOLUTELY NO WARRANTY. This is
 * free software, and you are welcome to redistribute it
 * under certain conditions; for details, see LICENSE file.
 */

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

enum _00Opcode {
  LXI = 0x01,
  STAX = 0x02,
  INX = 0x03,
  INR = 0x04,
  DCR = 0x05,
  MVI = 0x06,
  DAD = 0x09,
  LDAX = 0x0a,
  DCX = 0x0b,
};

enum _11Opcode {
  R = 0x00,
  POP = 0x01,
  J = 0x02,
  __C = 0x04,
  PUSH = 0x05,
  RST = 0x07,
};

enum ALU_Opcode {
  AD = 0x00,
  AC = 0x01,
  SU = 0x02,
  SB = 0x03,
  AN = 0x04,
  XR = 0x05,
  OR = 0x06,
  CM = 0x07
};

enum Register {
  B = 0,
  C = 1,
  D = 2,
  E = 3,
  H = 4,
  L = 5,
  M = 6,
  A = 7,
};

/*
enum RegisterPair {
  BC = 0b00,
  DE = 0b01,
  HL = 0b10,
  SP = 0b11,
};
*/

enum Status {
  _S,
  _Z,
  _P,
  _C,
  _AC,
};

struct State {
  bool interrupt_enable;
  uint8_t reg[8], status;
  uint16_t sp, pc;
};

void execute(struct State *state, uint8_t *mem_buf);
uint8_t unwrap_dest(uint8_t const opcode);
uint8_t unwrap_source(uint8_t const opcode);
uint8_t unwrap_rp(uint8_t const opcode);
uint8_t unwrap_cond(uint8_t const opcode);
bool is_zero(struct State *state);
bool is_not_zero(struct State *state);
bool is_carry(struct State *state);
bool is_not_carry(struct State *state);
bool is_parity(struct State *state);
bool is_not_parity(struct State *state);
bool is_sign(struct State *state);
bool is_not_sign(struct State *state);

#endif // _8080_H
