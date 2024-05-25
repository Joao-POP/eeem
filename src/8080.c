#include "8080.h"

static const int rp[4] = {0b00, 0b10, 0b100, 0b110};
static bool (*cond[])(struct State *state) = {
    is_not_zero,   is_zero,   is_not_carry, is_carry,
    is_not_parity, is_parity, is_not_sign,  is_sign};

void execute(struct State *const state, uint8_t *mem_buf) {
  uint8_t opcode = mem_buf[state->pc];
  uint16_t tmp = 0;

  switch (opcode) {
  case NOP:
    break;
  case RLC:
    state->status &= ~(1 << _C) | (state->reg[A] >> 7 & 1);
    state->reg[A] = (state->reg[A] >> 7 & 1) | state->reg[A] << 1;

    break;
  case RRC:
    state->status &= ~(1 << _C) | (state->reg[A] & 1);
    state->reg[A] = (state->reg[A] & 1) << 7 | state->reg[A] >> 1;

    break;
  case RAL:
    state->status &= ~(1 << _C) | (state->reg[A] >> 7 & 1);
    state->reg[A] = (state->status >> _C & 1) | state->reg[A] << 1;

    break;
  case RAR:
    state->status &= ~(1 << _C) | (state->reg[A] & 1);
    state->reg[A] = (state->status >> _C & 1) | state->reg[A] >> 1;

    break;
  case SHLD:
    tmp = (uint16_t)mem_buf[state->pc + 2] << 8 |
          (uint16_t)mem_buf[state->pc + 1];
    mem_buf[tmp] = state->reg[L];
    mem_buf[tmp + 1] = state->reg[H];
    state->pc += 2;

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
    tmp = (uint16_t)mem_buf[state->pc + 2] << 8 |
          (uint16_t)mem_buf[state->pc + 1];
    state->reg[L] = mem_buf[tmp];
    state->reg[H] = mem_buf[tmp + 1];
    state->pc += 2;

    break;
  case CMA:
    state->reg[A] = ~state->reg[A];

    break;
  case STA:
    tmp = (uint16_t)mem_buf[state->pc + 2] << 8 |
          (uint16_t)mem_buf[state->pc + 1];
    mem_buf[tmp] = state->reg[A];
    state->pc += 2;

    break;
  case STC:
    state->status |= 1 << _C;

    break;
  case LDA:
    tmp = (uint16_t)mem_buf[state->pc + 2] << 8 |
          (uint16_t)mem_buf[state->pc + 1];
    state->reg[A] = mem_buf[tmp];
    state->pc += 2;

    break;
  case CMC:
    state->status &= ~(1 << _C);

    break;
  case HLT:
    break;
  case JMP:
    tmp = (uint16_t)mem_buf[state->pc + 2] << 8 |
          (uint16_t)mem_buf[state->pc + 1];
    state->pc = tmp - 1;

    break;
  case RET:
    state->pc =
        ((uint16_t)mem_buf[state->sp + 1] << 8 | (uint16_t)mem_buf[state->sp]) &
        0b0011111111111111;
    state->sp += 2;

    break;
  case CALL:
    tmp = (uint16_t)mem_buf[state->pc + 2] << 8 |
          (uint16_t)mem_buf[state->pc + 1];
    mem_buf[state->sp - 1] = (uint8_t)state->pc >> 8;
    mem_buf[state->sp - 2] = (uint8_t)state->pc;
    state->sp -= 2;
    state->pc = tmp - 1;

    break;
  case OUT: /* Unimplemented */
  case IN:
    state->pc += 1;

    break;
  case XTHL:
    /* HL <-> (SP) */
    tmp = (uint16_t)mem_buf[state->sp] << 8 | (uint16_t)mem_buf[state->sp + 1];
    state->sp = (uint16_t)state->reg[L] << 8 | (uint16_t)state->reg[H];
    state->reg[L] = (uint8_t)tmp >> 8;
    state->reg[H] = (uint8_t)tmp;

    break;
  case PCHL:
    state->pc = (uint16_t)state->reg[H] << 8 | (uint16_t)state->reg[L];

    break;
  case XCHG:
    tmp = (uint16_t)state->reg[H] << 8 | (uint16_t)state->reg[L];
    state->reg[D] = (uint8_t)tmp >> 8;
    state->reg[L] = (uint8_t)tmp;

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
    switch (opcode >> 6 & 0b11) {
    case 0b00:
      switch (opcode & 0b1111) {
      case LXI:
        tmp = rp[unwrap_rp(opcode)];
        state->reg[tmp] = mem_buf[state->pc + 1];
        state->reg[tmp + 1] = mem_buf[state->pc + 2];
        state->pc += 2;

        break;
      case STAX:
        tmp = rp[unwrap_rp(opcode)];
        mem_buf[state->reg[tmp + 1] << 8 | state->reg[tmp]] = state->reg[A];

        break;
      case INX:
      case DCX:
        tmp = rp[unwrap_rp(opcode)];
        *(uint16_t *)&state->reg[rp[tmp]] =
            (state->reg[rp[tmp]] << 8 | state->reg[rp[tmp]]) +
                    (opcode >> 3 & 0b1)
                ? -1
                : 1;

        break;
      case DAD:
        tmp = rp[unwrap_rp(opcode)];
        *(uint16_t *)&state->reg[L] =
            (state->reg[H] << 8 | state->reg[L]) +
            (state->reg[rp[tmp]] << 8 | state->reg[rp[tmp]]);

        state->pc += 2;
        break;
      case LDAX:
        tmp = rp[unwrap_rp(opcode)];
        state->reg[A] = mem_buf[state->reg[tmp] << 8 | state->reg[tmp + 1]];

        break;
      default:
        switch (opcode & 0b111) {
        case INR:
        case DCR:
          state->reg[unwrap_dest(opcode)] += (opcode & 0b1) ? -1 : 1;

          break;
        case MVI:
          state->reg[unwrap_dest(opcode)] = mem_buf[state->pc + 1];
          state->pc += 1;

          break;
        }

        break;
      }

      break;
    }

    break;
  case 0b01: /* MOV */
    state->reg[unwrap_dest(opcode)] = state->reg[unwrap_source(opcode)];

    break;
  case 0b10:
    tmp = state->reg[unwrap_source(opcode)];

    switch (opcode >> 3 & 0b111) {
    case AD:
      state->reg[A] += state->reg[tmp];

      break;
    case AC:
      state->reg[A] =
          state->reg[A] + state->reg[tmp] + (state->status >> _C & 1);

      break;
    case SU:
      state->reg[A] -= state->reg[tmp];

      break;
    case SB:
      state->reg[A] =
          state->reg[A] - state->reg[tmp] - (state->status >> _C & 1);

      break;
    case AN:
      state->reg[A] &= state->reg[tmp];

      break;
    case XR:
      state->reg[A] ^= state->reg[tmp];

      break;
    case OR:
      state->reg[A] |= state->reg[tmp];

      break;
    case CM:
      tmp = state->reg[A] - state->reg[tmp];
      state->status &= ~(1 << _Z) | (tmp < 0 ? 1 : 0) << _Z;

      break;
    }

    break;
  case 0b11:
    switch (opcode & 0b111) {
    case R:
      if (cond[unwrap_cond(opcode)](state)) {
        state->pc = mem_buf[state->sp];
        state->sp += 2;
      }

      break;
    case POP:
      tmp = rp[unwrap_rp(opcode)];
      *(uint16_t *)&state->reg[rp[tmp]] = mem_buf[state->sp];
      state->sp += 2;

      break;
    case J:
      if (cond[unwrap_cond(opcode)](state))
        state->pc = (mem_buf[state->pc + 2] << 8 | mem_buf[state->pc + 1]) - 1;

      break;
    case __C:
      if (cond[unwrap_cond(opcode)](state)) {
        state->sp -= 2;
        mem_buf[state->sp] = (uint8_t)state->pc >> 8;
        mem_buf[state->sp + 1] = (uint8_t)state->pc;
        state->pc = (mem_buf[state->pc + 2] << 8 | mem_buf[state->pc + 1]) - 1;
      }

      break;
    case PUSH:
      state->sp -= 2;
      tmp = rp[unwrap_rp(opcode)];
      *(uint16_t *)&mem_buf[state->sp] =
          state->reg[tmp + 1] << 8 | state->reg[tmp];

      break;
    case RST:
      state->sp -= 2;
      mem_buf[state->sp] = (uint8_t)state->pc >> 8;
      mem_buf[state->sp + 1] = (uint8_t)state->pc;
      state->pc = (opcode >> 3 & 0b111) * 8 - 1;

      break;
    default:
      switch (opcode >> 3 & 0b111) {
      case AD:
        state->reg[A] += mem_buf[state->pc + 1];

        break;
      case AC:
        state->reg[A] =
            state->reg[A] + mem_buf[state->pc + 1] + (state->status >> _C & 1);

        break;
      case SU:
        state->reg[A] -= mem_buf[state->pc + 1];

        break;
      case SB:
        state->reg[A] =
            state->reg[A] - mem_buf[state->pc + 1] - (state->status >> _C & 1);

        break;
      case AN:
        state->reg[A] &= mem_buf[state->pc + 1];

        break;
      case XR:
        state->reg[A] ^= mem_buf[state->pc + 1];

        break;
      case OR:
        state->reg[A] |= mem_buf[state->pc + 1];

        break;
      case CM:
        tmp = state->reg[A] - mem_buf[state->pc + 1];
        state->status &= ~(1 << _Z) | (tmp < 0 ? 1 : 0) << _Z;

        break;
      }

      state->pc += 1;

      break;
    }

    break;
  }

  state->pc += 1;
}

bool is_zero(struct State *state) { return state->status >> _Z & 1; }
bool is_not_zero(struct State *state) { return !is_zero(state); }
bool is_carry(struct State *state) { return state->status >> _C & 1; }
bool is_not_carry(struct State *state) { return !is_carry(state); }
bool is_parity(struct State *state) { return state->status >> _P; }
bool is_not_parity(struct State *state) { return !is_parity(state); }
bool is_sign(struct State *state) { return state->status >> _S & 1; }
bool is_not_sign(struct State *state) { return !is_sign(state); }
