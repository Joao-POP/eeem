/* EEEm  Copyright (C) 2026  João Pedro Alves Pinto
 * This program comes with ABSOLUTELY NO WARRANTY. This is
 * free software, and you are welcome to redistribute it
 * under certain conditions; for details, see LICENSE file.
 */

#include "eeem.h"
#include "8080.h"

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

  state->t_state = EEEm_T1;

  {
    struct EEEm_RegisterFile regs = {0};

    state->regs = regs;
  }

  {
    struct EEEm_PinLevel pins = {
        .READY = true,
        .HOLD = false,
        .INT = false,
        .RESET = false,
        .data_bus = 0,
        .nWR = true,
        .address_bus = 0,
    };

    state->pins = pins;
  }

  state->current_clock_pulse = 0;
  state->status_word = EEEm_InstructionFetch;

  return EEEm_Success;
}

enum EEEm_Error EEEm_step(struct EEEm_State *state) { return EEEm_Success; }

enum EEEm_Error EEEm_mstep(struct EEEm_State *state) { return EEEm_Success; }

enum EEEm_Error EEEm_istep(struct EEEm_State *state) { return EEEm_Success; }
