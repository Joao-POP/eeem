/* EEEm  Copyright (C) 2026  João Pedro Alves Pinto
 * This program comes with ABSOLUTELY NO WARRANTY. This is
 * free software, and you are welcome to redistribute it
 * under certain conditions; for details, see LICENSE file.
 */

#ifndef MATCH_H
#define MATCH_H

#include "8080.h"

struct Hook {
  void (*nop)(struct State *state);
  void (*rlc)(struct State *state);
  void (*rrc)(struct State *state);
  void (*ral)(struct State *state);
  void (*rar)(struct State *state);
  void (*shld)(struct State *state, uint8_t *ram, uint8_t addr_lo,
               uint8_t addr_hi);
  void (*daa)(struct State *state);
  void (*lhld)(struct State *state, uint8_t *ram, uint8_t addr_lo,
               uint8_t addr_hi);
  void (*cma)(struct State *state);
  void (*sta)(struct State *state, uint8_t *ram, uint8_t addr_lo,
              uint8_t addr_hi);
  void (*stc)(struct State *state);
  void (*lda)(struct State *state, uint8_t *ram, uint8_t addr_lo,
              uint8_t addr_hi);
  void (*cmc)(struct State *state);
  void (*hlt)(struct State *state);
  void (*jmp)(struct State *state, uint8_t addr_lo, uint8_t addr_hi);
  void (*ret)(struct State *state, uint8_t *ram);
  void (*call)(struct State *state, uint8_t *ram, uint8_t addr_lo,
               uint8_t addr_hi);
  void (*in)(struct State *state, uint8_t port);
  void (*out)(struct State *state, uint8_t port);
  void (*xthl)(struct State *state, uint8_t *ram);
  void (*pchl)(struct State *state);
  void (*xchg)(struct State *state);
  void (*di)(struct State *state);
  void (*sphl)(struct State *state);
  void (*ei)(struct State *state);
  void (*lxi)(struct State *state, uint8_t rp, uint8_t data_lo,
              uint8_t data_hi);
  void (*stax)(struct State *state, uint8_t *ram, uint8_t rp);
  void (*inx)(struct State *state, uint8_t rp);
  void (*dcx)(struct State *state, uint8_t rp);
  void (*dad)(struct State *state, uint8_t rp);
  void (*ldax)(struct State *state, uint8_t *ram, uint8_t rp);
  void (*inr)(struct State *state, uint8_t dest);
  void (*dcr)(struct State *state, uint8_t dest);
  void (*mvi)(struct State *state, uint8_t dest, uint8_t data);
  void (*mov)(struct State *state, uint8_t dest, uint8_t src);
  void (*add)(struct State *state, uint8_t src);
  void (*adc)(struct State *state, uint8_t src);
  void (*sub)(struct State *state, uint8_t src);
  void (*sbb)(struct State *state, uint8_t src);
  void (*ana)(struct State *state, uint8_t src);
  void (*xra)(struct State *state, uint8_t src);
  void (*ora)(struct State *state, uint8_t src);
  void (*cmp)(struct State *state, uint8_t src);
  void (*r)(struct State *state, uint8_t *ram, uint8_t cond);
  void (*pop)(struct State *state, uint8_t *ram, uint8_t rp);
  void (*j)(struct State *state, uint8_t cond, uint8_t addr_lo,
            uint8_t addr_hi);
  void (*c)(struct State *state, uint8_t *ram, uint8_t cond, uint8_t addr_lo,
            uint8_t addr_hi);
  void (*push)(struct State *state, uint8_t *ram, uint8_t rp);
  void (*rst)(struct State *state, uint8_t *ram, uint8_t number);
  void (*adi)(struct State *state, uint8_t data);
  void (*aci)(struct State *state, uint8_t data);
  void (*sui)(struct State *state, uint8_t data);
  void (*sbi)(struct State *state, uint8_t data);
  void (*ani)(struct State *state, uint8_t data);
  void (*xri)(struct State *state, uint8_t data);
  void (*ori)(struct State *state, uint8_t data);
  void (*cpi)(struct State *state, uint8_t data);
};

void match(struct State *state, struct Hook *hook, uint8_t *ram);

#endif // MATCH_H
