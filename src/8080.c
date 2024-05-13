#include "8080.h"

void execute(struct State *const state, uint8_t *mem_buf) {
  uint8_t opcode = mem_buf[state->pc];
  uint16_t addr = 0, word = 0;

  switch (opcode) {
  case NOP:
    break;
  case RLC:
    state->status &= ~(1 << _C) | state->reg[A] >> 7 & 1;
    state->reg[A] = state->reg[A] >> 7 & 1 | state->reg[A] << 1;

    break;
  case RRC:
    state->status &= ~(1 << _C) | state->reg[A] & 1;
    state->reg[A] = (state->reg[A] & 1) << 7 | state->reg[A] >> 1;

    break;
  case RAL:
    state->status &= ~(1 << _C) | state->reg[A] >> 7 & 1;
    state->reg[A] = state->status >> _C & 1 | state->reg[A] << 1;

    break;
  case RAR:
    state->status &= ~(1 << _C) | state->reg[A] & 1;
    state->reg[A] = state->status >> _C & 1 | state->reg[A] >> 1;

    break;
  case SHLD:
    addr = (uint16_t)mem_buf[state->pc + 2] << 8 |
           (uint16_t)mem_buf[state->pc + 1];
    mem_buf[addr] = state->reg[L];
    mem_buf[addr + 1] = state->reg[H];

    break;
  case DAA:
    if ((state->reg[A] & 0b1111) > 9 || state->status >> _AC & 1) {
      state->reg[A] += 6;

      if ((state->reg[A] >> 4 & 0b1111) > 9 || state->status >> _C & 1) {
        state->reg[A] += 0x60;
      }
    }

    break;
  case LHLD:
    addr = (uint16_t)mem_buf[state->pc + 2] << 8 |
           (uint16_t)mem_buf[state->pc + 1];
    state->reg[L] = mem_buf[addr];
    state->reg[H] = mem_buf[addr + 1];

    break;
  case CMA:
    state->reg[A] = ~state->reg[A];

    break;
  case STA:
    addr = (uint16_t)mem_buf[state->pc + 2] << 8 |
           (uint16_t)mem_buf[state->pc + 1];
    mem_buf[addr] = state->reg[A];

    break;
  case STC:
    state->status |= 1 << _C;

    break;
  case LDA:
    addr = (uint16_t)mem_buf[state->pc + 2] << 8 |
           (uint16_t)mem_buf[state->pc + 1];
    state->reg[A] = mem_buf[addr];

    break;
  case CMC:
    state->status &= ~(1 << _C);

    break;
  case HLT:
    break;
  case JMP:
    addr = (uint16_t)mem_buf[state->pc + 2] << 8 |
           (uint16_t)mem_buf[state->pc + 1];
    state->pc = addr;

    break;
  case RET:
    state->pc =
        (uint16_t)mem_buf[state->sp + 1] << 8 | (uint16_t)mem_buf[state->sp];
    state->sp += 2;

    break;
  case CALL:
    addr = (uint16_t)mem_buf[state->pc + 2] << 8 |
           (uint16_t)mem_buf[state->pc + 1];
    mem_buf[addr] = state->reg[A];
    mem_buf[state->sp - 1] = (uint8_t)state->pc >> 8;
    mem_buf[state->sp - 2] = (uint8_t)state->pc;
    state->sp -= 2;
    state->pc = addr;

    break;
  case OUT: /* Unimplemented */
  case IN:
    break;
  case XTHL:
    /* HL <-> (SP) */
    word = (uint16_t)mem_buf[state->sp] << 8 | (uint16_t)mem_buf[state->sp + 1];
    state->sp = (uint16_t)state->reg[L] << 8 | (uint16_t)state->reg[H];
    state->reg[L] = (uint8_t)word >> 8;
    state->reg[H] = (uint8_t)word;

    break;
  case PCHL:
    state->pc = (uint16_t)state->reg[H] << 8 | (uint16_t)state->reg[L];

    break;
  case XCHG:
    word = (uint16_t)state->reg[H] << 8 | (uint16_t)state->reg[L];
    state->reg[D] = (uint8_t)word >> 8;
    state->reg[L] = (uint8_t)word;

    break;
  case DI:
    state->int_enable = 0;

    break;
  case SPHL:
    state->sp = (uint16_t)state->reg[H] << 8 | (uint16_t)state->reg[L];

    break;
  case EI:
    state->int_enable = 1;

    break;
  default:
    if (opcode >> 6 & 0b00) {
      if (opcode & 0b0001) { /* LXI */
        state->reg[reg_pair_map[opcode >> 4 & 0b11]] = mem_buf[state->pc + 2];
        state->reg[reg_pair_map[opcode >> 4 & 0b11] + 1] =
            mem_buf[state->pc + 1];
      } else if (opcode & 0b0010) { /* STAX */
        mem_buf[reg_pair_map[opcode >> 4 & 0b11]] = state->reg[A];
      } else if (opcode & 0b0011) { /* INX */
        word = (state->reg[reg_pair_map[opcode >> 4 & 0b11]] << 8 |
                state->reg[reg_pair_map[opcode >> 4 & 0b11] + 1]) +
               1;
        state->reg[reg_pair_map[opcode >> 4 & 0b11]] = word >> 8;
        state->reg[reg_pair_map[opcode >> 4 & 0b11] + 1] = word;
      } else if (opcode & 0b100) { /* INR */
        state->reg[opcode >> 3 & 0b111] += 1;
      } else if (opcode & 0b101) { /* DCR */
        state->reg[opcode >> 3 & 0b111] -= 1;
      } else if (opcode & 0b110) { /* MVI */
        state->reg[opcode >> 3 & 0b111] = mem_buf[state->pc + 1];
      } else if (opcode & 0b1001) { /* DAD */
        word = state->reg[reg_pair_map[opcode >> 4 & 0b11]] << 8 |
               state->reg[reg_pair_map[opcode >> 4 & 0b11] + 1];
        word += state->reg[H] << 8 | state->reg[L];
        state->reg[H] = word >> 8;
        state->reg[L] = word;
      } else if (opcode & 0b1010) { /* LDAX */
        state->reg[A] =
            mem_buf[state->reg[reg_pair_map[opcode >> 4 & 0b11]] << 8 |
                    state->reg[reg_pair_map[opcode >> 4 & 0b11] + 1]];
      }
    }
    break;
  }
}
