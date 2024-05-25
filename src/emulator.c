#include "emulator.h"

void nop(struct State *state) { state->pc++; }
void rlc(struct State *state) {
  state->status &= ~(1 << _C) | (state->reg[A] >> 7 & 1);
  state->reg[A] = (state->reg[A] >> 7 & 1) | state->reg[A] << 1;
}

void emulator_hook(struct Hook *hook) { hook->nop = nop; }
