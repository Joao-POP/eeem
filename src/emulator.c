/* EEEm  Copyright (C) 2026  João Pedro Alves Pinto
 * This program comes with ABSOLUTELY NO WARRANTY. This is
 * free software, and you are welcome to redistribute it
 * under certain conditions; for details, see LICENSE file.
 */

#include "emulator.h"

static const int rp_table[4] = {0, 2, 4, 6};
static bool (*cond_table[])(struct State *state) = {
    is_not_zero,   is_zero,   is_not_carry, is_carry,
    is_not_parity, is_parity, is_not_sign,  is_sign};

void nop(struct State *state) { state->pc++; }

void rlc(struct State *state) {
  state->status &= ~(1 << _C) | (state->reg[A] >> 7 & 1);
  state->reg[A] = (state->reg[A] >> 7 & 1) | state->reg[A] << 1;
  state->pc++;
}

void rrc(struct State *state) {
  state->status &= ~(1 << _C) | (state->reg[A] & 1);
  state->reg[A] = (state->reg[A] & 1) << 7 | state->reg[A] >> 1;
}

void ral(struct State *state) {
  state->status &= ~(1 << _C) | (state->reg[A] >> 7 & 1);
  state->reg[A] = (state->status >> _C & 1) | state->reg[A] << 1;
  state->pc++;
}

void rar(struct State *state) {
  state->status &= ~(1 << _C) | (state->reg[A] & 1);
  state->reg[A] = (state->status >> _C & 1) | state->reg[A] >> 1;
  state->pc++;
}

void shld(struct State *state, uint8_t *ram, uint8_t addr_lo, uint8_t addr_hi) {
  ram[addr_hi << 8 | addr_lo] = state->reg[H] << 8 | state->reg[L];
  state->pc += 3;
}

void daa(struct State *state) {
  if ((state->reg[A] & 15) > 9 || state->status >> _AC & 1) {
    state->reg[A] += 6;

    if ((state->reg[A] >> 4 & 15) > 9 || state->status >> _C & 1) {
      state->reg[A] += 0x60;
    }
  }

  state->pc++;
}

void lhld(struct State *state, uint8_t *ram, uint8_t addr_lo, uint8_t addr_hi) {
  state->reg[H] = ram[addr_hi << 8 | addr_lo] >> 8;
  state->reg[L] = ram[addr_hi << 8 | addr_lo];
  state->pc += 3;
}

void cma(struct State *state) {
  state->reg[A] = ~state->reg[A];
  state->pc++;
}

void sta(struct State *state, uint8_t *ram, uint8_t addr_lo, uint8_t addr_hi) {
  ram[addr_hi << 8 | addr_lo] = state->reg[A];
  state->pc += 3;
}

void stc(struct State *state) {
  state->status |= 1 << _C;
  state->pc++;
}

void lda(struct State *state, uint8_t *ram, uint8_t addr_lo, uint8_t addr_hi) {
  state->reg[A] = ram[addr_hi << 8 | addr_lo];
  state->pc += 3;
}

void cmc(struct State *state) {
  state->status &= ~(1 << _C);
  state->pc++;
}

void hlt(struct State *state) { state->pc++; }

void jmp(struct State *state, uint8_t addr_lo, uint8_t addr_hi) {
  state->pc = addr_lo | addr_hi << 8;
}

void ret(struct State *state, uint8_t *ram) {
  state->pc = ram[state->sp] | ram[state->sp + 1] << 8;
  state->sp += 2;
}

void call(struct State *state, uint8_t *ram, uint8_t addr_lo, uint8_t addr_hi) {
  state->sp -= 2;
  state->pc += 3;
  ram[state->sp] = (uint8_t)state->pc;
  ram[state->sp + 1] = (uint8_t)state->pc >> 8;
  state->pc = addr_lo | addr_hi << 8;
}

void in(struct State *state, uint8_t port) {
  printf("Receiving input from pin %d\n", port);
  state->pc++;
}

void out(struct State *state, uint8_t port) {
  printf("Outputting to pin %d\n", port);
  state->pc++;
}

void xthl(struct State *state, uint8_t *ram) {
  uint8_t h = state->reg[H], l = state->reg[L];
  state->reg[L] = ram[state->sp];
  state->reg[H] = ram[state->sp + 1];
  ram[state->sp] = l;
  ram[state->sp + 1] = h;
  state->pc++;
}

void pchl(struct State *state) {
  state->pc = state->reg[L] | state->reg[H] << 8;
  state->pc++;
}

void xchg(struct State *state) {
  uint8_t h = state->reg[H], l = state->reg[L];
  state->reg[H] = state->reg[D];
  state->reg[L] = state->reg[E];
  state->reg[D] = h;
  state->reg[E] = l;
  state->pc++;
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

void lxi(struct State *state, uint8_t rp, uint8_t data_lo, uint8_t data_hi) {
  state->reg[rp_table[rp]] = data_lo;
  state->reg[rp_table[rp] + 1] = data_hi;
  state->pc += 3;
}

void stax(struct State *state, uint8_t *ram, uint8_t rp) {
  ram[state->reg[rp_table[rp]] | state->reg[rp_table[rp] + 1] << 8] =
      state->reg[A];
  state->pc++;
}

void inx(struct State *state, uint8_t rp) {
  uint16_t result =
      (state->reg[rp_table[rp]] | state->reg[rp_table[rp] + 1] << 8) + 1;
  state->reg[rp_table[rp]] = result;
  state->reg[rp_table[rp] + 1] = result >> 8;
  state->pc++;
}

void dcx(struct State *state, uint8_t rp) {
  uint16_t result =
      (state->reg[rp_table[rp]] | state->reg[rp_table[rp] + 1] << 8) - 1;
  state->reg[rp_table[rp]] = result;
  state->reg[rp_table[rp] + 1] = result >> 8;
  state->pc++;
}

void dad(struct State *state, uint8_t rp) {
  uint16_t result = (state->reg[H] << 8 | state->reg[L]) +
                    (state->reg[rp_table[rp]] << 8 | state->reg[rp_table[rp]]);
  state->reg[L] = result;
  state->reg[H] = result >> 8;
  state->pc++;
}

void ldax(struct State *state, uint8_t *ram, uint8_t rp) {
  state->reg[A] =
      ram[state->reg[rp_table[rp]] | state->reg[rp_table[rp] + 1] << 8];
  state->pc++;
}

void inr(struct State *state, uint8_t dest) {
  state->reg[dest]++;
  state->pc++;
}

void dcr(struct State *state, uint8_t dest) {
  state->reg[dest]--;
  state->pc++;
}

void mvi(struct State *state, uint8_t dest, uint8_t data) {
  state->reg[dest] = data;
  state->pc += 2;
}

void mov(struct State *state, uint8_t dest, uint8_t src) {
  state->reg[dest] = state->reg[src];
  state->pc++;
}

void add(struct State *state, uint8_t src) {
  state->reg[A] += state->reg[src];
  state->pc++;
}

void adc(struct State *state, uint8_t src) {
  state->reg[A] = state->reg[A] + state->reg[src] + (state->status >> _C & 1);
  state->pc++;
}

void sub(struct State *state, uint8_t src) {
  state->reg[A] -= state->reg[src];
  state->pc++;
}

void sbb(struct State *state, uint8_t src) {
  state->reg[A] = state->reg[A] - state->reg[src] - (state->status >> _C & 1);
  state->pc++;
}

void ana(struct State *state, uint8_t src) {
  state->reg[A] &= state->reg[src];
  state->pc++;
}

void xra(struct State *state, uint8_t src) {
  state->reg[A] ^= state->reg[src];
  state->pc++;
}

void ora(struct State *state, uint8_t src) {
  state->reg[A] |= state->reg[src];
  state->pc++;
}

void cmp(struct State *state, uint8_t src) {
  uint8_t tmp = state->reg[A] - state->reg[src];
  state->status &= ~(1 << _Z) | (tmp < 0 ? 1 : 0) << _Z;
  state->pc++;
}

void r(struct State *state, uint8_t *ram, uint8_t cond) {
  if (cond_table[cond](state)) {
    state->pc = ram[state->sp] | ram[state->sp + 1] << 8;
    state->sp += 2;
  }

  state->pc++;
}

void pop(struct State *state, uint8_t *ram, uint8_t rp) {
  state->reg[rp_table[rp]] = ram[state->sp];
  state->reg[rp_table[rp] + 1] = ram[state->sp + 1];
  state->sp += 2;
  state->pc++;
}

void j(struct State *state, uint8_t cond, uint8_t addr_lo, uint8_t addr_hi) {
  if (cond_table[cond](state)) {
    state->pc = addr_lo | addr_hi << 8;
  }
}

void c(struct State *state, uint8_t *ram, uint8_t cond, uint8_t addr_lo,
       uint8_t addr_hi) {
  if (cond_table[cond](state)) {
    state->sp -= 2;
    state->pc += 3;
    ram[state->sp] = (uint8_t)state->pc;
    ram[state->sp + 1] = (uint8_t)state->pc >> 8;
    state->pc = addr_lo | addr_hi << 8;
  }
}

void push(struct State *state, uint8_t *ram, uint8_t rp) {
  state->sp -= 2;
  ram[state->sp] = state->reg[rp_table[rp]];
  ram[state->sp + 1] = state->reg[rp_table[rp] + 1];
  state->pc++;
}

void rst(struct State *state, uint8_t *ram, uint8_t number) {
  state->sp -= 2;
  ram[state->sp] = state->pc;
  ram[state->sp + 1] = state->pc >> 8;
  state->pc = number * 8;
}

void adi(struct State *state, uint8_t data) {
  state->reg[A] += data;
  state->pc++;
}

void aci(struct State *state, uint8_t data) {
  state->reg[A] = state->reg[A] + data + (state->status >> _C & 1);
  state->pc++;
}

void sui(struct State *state, uint8_t data) {
  state->reg[A] -= data;
  state->pc++;
}

void sbi(struct State *state, uint8_t data) {
  state->reg[A] = state->reg[A] - data - (state->status >> _C & 1);
  state->pc++;
}

void ani(struct State *state, uint8_t data) {
  state->reg[A] &= data;
  state->pc++;
}

void xri(struct State *state, uint8_t data) {
  state->reg[A] ^= data;
  state->pc++;
}

void ori(struct State *state, uint8_t data) {
  state->reg[A] |= data;
  state->pc++;
}

void cpi(struct State *state, uint8_t data) {
  uint8_t tmp = state->reg[A] - data;
  state->status &= ~(1 << _Z) | (tmp < 0 ? 1 : 0) << _Z;
  state->pc++;
}

void attach_emulator_hook(struct Hook *hook) {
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
  hook->lxi = lxi;
  hook->stax = stax;
  hook->inx = inx;
  hook->dcx = dcx;
  hook->dad = dad;
  hook->ldax = ldax;
  hook->inr = inr;
  hook->dcr = dcr;
  hook->mvi = mvi;
  hook->mov = mov;
  hook->add = add;
  hook->adc = adc;
  hook->sub = sub;
  hook->sbb = sbb;
  hook->ana = ana;
  hook->xra = xra;
  hook->ora = ora;
  hook->cmp = cmp;
  hook->r = r;
  hook->pop = pop;
  hook->j = j;
  hook->c = c;
  hook->push = push;
  hook->rst = rst;
  hook->adi = adi;
  hook->aci = aci;
  hook->sui = sui;
  hook->sbi = sbi;
  hook->ani = ani;
  hook->xri = xri;
  hook->ori = ori;
  hook->cpi = cpi;
}

bool is_zero(struct State *state) { return state->status >> _Z & 1; }
bool is_not_zero(struct State *state) { return !is_zero(state); }
bool is_carry(struct State *state) { return state->status >> _C & 1; }
bool is_not_carry(struct State *state) { return !is_carry(state); }
bool is_parity(struct State *state) { return state->status >> _P; }
bool is_not_parity(struct State *state) { return !is_parity(state); }
bool is_sign(struct State *state) { return state->status >> _S & 1; }
bool is_not_sign(struct State *state) { return !is_sign(state); }
