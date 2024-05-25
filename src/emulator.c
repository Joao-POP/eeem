#include "emulator.h"

void nop(struct State *state) { state->pc++; }

void rlc(struct State *state) {
  state->status &= ~(1 << _C) | (state->reg[A] >> 7 & 1);
  state->reg[A] = (state->reg[A] >> 7 & 1) | state->reg[A] << 1;
}

void rrc(struct State *state) {
  state->status &= ~(1 << _C) | (state->reg[A] & 1);
  state->reg[A] = (state->reg[A] & 1) << 7 | state->reg[A] >> 1;
}

void ral(struct State *state) {
  state->status &= ~(1 << _C) | (state->reg[A] >> 7 & 1);
  state->reg[A] = (state->status >> _C & 1) | state->reg[A] << 1;
}

void rar(struct State *state) {
  state->status &= ~(1 << _C) | (state->reg[A] & 1);
  state->reg[A] = (state->status >> _C & 1) | state->reg[A] >> 1;
}

void shld(struct State *state, uint8_t *ram, uint8_t addr_lo, uint8_t addr_hi) {
  ram[addr_hi << 8 | addr_lo] = state->reg[H] << 8 | state->reg[L];
  state->pc += 3;
}

void daa(struct State *state) {
  if ((state->reg[A] & 0b1111) > 9 || state->status >> _AC & 1) {
    state->reg[A] += 6;

    if ((state->reg[A] >> 4 & 0b1111) > 9 || state->status >> _C & 1) {
      state->reg[A] += 0x60;
    }
  }
}

void lhld(struct State *state, uint8_t *ram, uint8_t addr_lo, uint8_t addr_hi) {
  state->reg[H] = ram[addr_hi << 8 | addr_lo] >> 8;
  state->reg[L] = ram[addr_hi << 8 | addr_lo];
}

void cma(struct State *state) { state->reg[A] = ~state->reg[A]; }

void sta(struct State *state, uint8_t *ram, uint8_t addr_lo, uint8_t addr_hi) {
  ram[addr_hi << 8 | addr_lo] = state->reg[A];
  state->pc += 3;
}

void stc(struct State *state) { state->status |= 1 << _C; }

void lda(struct State *state, uint8_t *ram, uint8_t addr_lo, uint8_t addr_hi) {
  state->reg[A] = ram[addr_hi << 8 | addr_lo];
}

void cmc(struct State *state) { state->status &= ~(1 << _C); }

void hlt(struct State *state) { state->pc++; }

void jmp(struct State *state, uint8_t addr_lo, uint8_t addr_hi) {
  state->pc = addr_hi << 8 | addr_lo;
}

void ret(struct State *state, uint8_t *ram) {
  state->pc = ram[state->sp];
  state->sp += 2;
}

void call(struct State *state, uint8_t *ram, uint8_t addr_lo, uint8_t addr_hi) {
  state->sp -= 2;
  ram[state->sp] = state->pc >> 8;
  ram[state->sp + 1] = state->pc;
  state->pc = addr_hi << 8 | addr_lo;
}

void in(struct State *state, uint8_t port) { state->pc++; }

void out(struct State *state, uint8_t port) { state->pc++; }

void xthl(struct State *state, uint8_t *ram) {
  uint8_t h = state->reg[H], l = state->reg[L];
  state->reg[H] = ram[state->sp] >> 8;
  state->reg[L] = ram[state->sp + 1];
  ram[state->sp] = h;
  ram[state->sp + 1] = l;
}

void pchl(struct State *state) {
  state->pc = state->reg[H] << 8 | state->reg[L];
}

void xchg(struct State *state) {
  uint8_t h = state->reg[H], l = state->reg[L];
  state->reg[H] = state->reg[D];
  state->reg[L] = state->reg[E];
  state->reg[D] = h;
  state->reg[E] = l;
}

void di(struct State *state) {
  state->interrupt_enable = 1;
  state->pc++;
}

void sphl(struct State *state) {
  state->sp = state->reg[H] << 8 | state->reg[L];
  state->pc++;
}

void ei(struct State *state) {
  state->interrupt_enable = 1;
  state->pc++;
}

void emulator_hook(struct Hook *hook) {
  hook->nop = nop;
  hook->rlc = rlc;
  hook->rrc = rrc;
  hook->ral = ral;
  hook->rar = rar;
  hook->shld = shld;
  hook->daa = daa;
  hook->lhld = lhld;
  hook->cma = cma;
  hook->sta = sta;
  hook->stc = stc;
  hook->lda = lda;
  hook->cmc = cmc;
  hook->hlt = hlt;
  hook->jmp = jmp;
  hook->ret = ret;
  hook->call = call;
  hook->in = in;
  hook->out = out;
  hook->xthl = xthl;
  hook->pchl = pchl;
  hook->xchg = xchg;
  hook->di = di;
  hook->sphl = sphl;
  hook->ei = ei;
  hook->nop = nop;
  hook->nop = nop;
  hook->nop = nop;
}
