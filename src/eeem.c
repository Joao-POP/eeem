/* EEEm  Copyright (C) 2026  João Pedro Alves Pinto
 * This program comes with ABSOLUTELY NO WARRANTY. This is
 * free software, and you are welcome to redistribute it
 * under certain conditions; for details, see LICENSE file.
 */

#include "eeem.h"

uint32_t const EEEM_PROCESSING_STAGE_MASK = 0x00000011;

enum InstructionTable {
  MVI_A = 0x3e,
  ADI = 0xc6,
};

// Allocate RAM and resources at runtime.
enum EEEm_Error EEEm_setup(struct EEEm_Config config,
                           struct EEEm_State *state) {
  {
    uint8_t *ram_block = malloc(sizeof(uint8_t[config.ram_size]));

    if (ram_block == NULL) {
      return EEEm_FailedToAllocRamBlock;
    }

    state->ram_block = ram_block;
  }

  state->current_clock_pulse = 0;

  return EEEm_Success;
}

void EEEm_step(struct EEEm_State *state) {
  state->current_clock_pulse += 1;
  uint8_t current_byte = state->ram_block[state->PC];
}

void EEEm_istep(struct EEEm_State *state) {}
