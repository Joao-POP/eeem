/* EEEm  Copyright (C) 2026  João Pedro Alves Pinto
 * This program comes with ABSOLUTELY NO WARRANTY. This is
 * free software, and you are welcome to redistribute it
 * under certain conditions; for details, see LICENSE file.
 */

#include "match.h"

void match(struct State *const state, struct Hook *const hook, uint8_t *ram) {
  uint8_t opcode = ram[state->pc];

  switch (opcode) {
  case NOP:
    hook->nop(state);
    break;
  case RLC:
    hook->rlc(state);
    break;
  case RRC:
    hook->rrc(state);
    break;
  case RAL:
    hook->ral(state);
    break;
  case RAR:
    hook->rar(state);
    break;
  case SHLD:
    hook->shld(state, ram, ram[state->pc + 1], ram[state->pc + 2]);
    break;
  case DAA:
    hook->daa(state);
    break;
  case LHLD:
    hook->lhld(state, ram, ram[state->pc + 1], ram[state->pc + 2]);
    break;
  case CMA:
    hook->cma(state);
    break;
  case STA:
    hook->sta(state, ram, ram[state->pc + 1], ram[state->pc + 2]);
    break;
  case STC:
    hook->stc(state);
    break;
  case LDA:
    hook->lda(state, ram, ram[state->pc + 1], ram[state->pc + 2]);
    break;
  case CMC:
    hook->cmc(state);
    break;
  case HLT:
    hook->hlt(state);
    break;
  case JMP:
    hook->jmp(state, ram[state->pc + 1], ram[state->pc + 2]);
    break;
  case RET:
    hook->ret(state, ram);
    break;
  case CALL:
    hook->call(state, ram, ram[state->pc + 1], ram[state->pc + 2]);
    break;
  case OUT:
    hook->out(state, ram[state->pc + 1]);
    break;
  case IN:
    hook->in(state, ram[state->pc + 1]);
    break;
  case XTHL:
    hook->xthl(state, ram);
    break;
  case PCHL:
    hook->pchl(state);
    break;
  case XCHG:
    hook->xchg(state);
    break;
  case DI:
    hook->di(state);
    break;
  case SPHL:
    hook->sphl(state);
    break;
  case EI:
    hook->ei(state);
    break;
  default:
    switch (opcode >> 6 & 2) {
    case 0:
      switch (opcode & 15) {
      case LXI:
        hook->lxi(state, unwrap_rp(opcode), ram[state->pc + 1],
                  ram[state->pc + 2]);
        break;
      case STAX:
        hook->stax(state, ram, unwrap_rp(opcode));
        break;
      case INX:
        hook->inx(state, unwrap_rp(opcode));
        break;
      case DCX:
        hook->dcx(state, unwrap_rp(opcode));
        break;
      case DAD:
        hook->dad(state, unwrap_rp(opcode));
        break;
      case LDAX:
        hook->ldax(state, ram, unwrap_rp(opcode));
        break;
      default:
        switch (opcode & 7) {
        case INR:
          hook->inr(state, unwrap_dest(opcode));
          break;
        case DCR:
          hook->dcr(state, unwrap_dest(opcode));
          break;
        case MVI:
          hook->mvi(state, unwrap_dest(opcode), ram[state->pc + 1]);
          break;
        }
      }
    }

    break;
  case 1:
    hook->mov(state, unwrap_dest(opcode), unwrap_source(opcode));
    break;
  case 2:
    switch (opcode >> 3 & 7) {
    case AD:
      hook->add(state, unwrap_source(opcode));
      break;
    case AC:
      hook->adc(state, unwrap_source(opcode));
      break;
    case SU:
      hook->sub(state, unwrap_source(opcode));
      break;
    case SB:
      hook->sbb(state, unwrap_source(opcode));
      break;
    case AN:
      hook->ana(state, unwrap_source(opcode));
      break;
    case XR:
      hook->xra(state, unwrap_source(opcode));
      break;
    case OR:
      hook->ora(state, unwrap_source(opcode));
      break;
    case CM:
      hook->cmp(state, unwrap_source(opcode));
      break;
    }

    break;
  case 3:
    switch (opcode & 7) {
    case R:
      hook->r(state, ram, unwrap_cond(opcode));
      break;
    case POP:
      hook->pop(state, ram, unwrap_rp(opcode));
      break;
    case J:
      hook->j(state, unwrap_cond(opcode), ram[state->pc + 1],
              ram[state->pc + 2]);
      break;
    case __C:
      hook->c(state, ram, unwrap_cond(opcode), ram[state->pc + 1],
              ram[state->pc + 2]);
      break;
    case PUSH:
      hook->push(state, ram, unwrap_rp(opcode));
      break;
    case RST:
      hook->rst(state, ram, ram[state->pc + 1]);
      break;
    default:
      switch (opcode >> 3 & 7) {
      case AD:
        hook->adi(state, ram[state->pc + 1]);
        break;
      case AC:
        hook->aci(state, ram[state->pc + 1]);
        break;
      case SU:
        hook->sui(state, ram[state->pc + 1]);
        break;
      case SB:
        hook->sbi(state, ram[state->pc + 1]);
        break;
      case AN:
        hook->ani(state, ram[state->pc + 1]);
        break;
      case XR:
        hook->xri(state, ram[state->pc + 1]);
        break;
      case OR:
        hook->ori(state, ram[state->pc + 1]);
        break;
      case CM:
        hook->cpi(state, ram[state->pc + 1]);
        break;
      }
    }
  }
}
