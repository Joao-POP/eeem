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

enum EEEm_Error EEEm_step(struct EEEm_State *state) {
  /* Summary of T state actions:
   * - T1: Sets address bus with memory address and sends status info through
   * data bus.
   * - T2: Sample READY and HOLD.
   * - Tw: Optionally wait until READY is high or keeps waiting if HALTed.
   * - T3: Reads from or writes to data bus.
   * - T4 and T5: May be skipped. Needed for specific instructions. */
  switch (state->t_state) {
  case EEEm_Tw:
    if (!state->pins.READY) {
      break;
    }

    // TODO: Handle HOLD.
    state->t_state = EEEm_T3;
    break;
  case EEEm_T1:
    // Technically happens on Phi2 rising edge.
    state->pins.data_bus = state->status_word;

    switch (state->status_word) {
    case EEEm_InstructionFetch:
      state->pins.address_bus = state->regs.PC; // Phi2.
      break;
    case EEEm_MemoryRead:
      state->pins.address_bus = state->regs.PC;
      break;
    default:
      return EEEm_UnknownMachineCycle;
    }

    state->t_state = EEEm_T2;
    break;
  case EEEm_T2:
    state->pins.address_bus = state->regs.PC;

    if (!state->pins.READY) {
      state->pins.WAIT = true;
      state->t_state = EEEm_Tw;
      break;
    }

    switch (state->status_word) {
    case EEEm_InstructionFetch:
      state->regs.PC += 1;
      break;
    case EEEm_MemoryRead:
      state->pins.data_bus = state->ram_block[state->pins.address_bus];
      break;
    default:
      return EEEm_UnknownMachineCycle;
    }

    // TODO: Handle HOLD.
    state->t_state = EEEm_T3;
    break;
  case EEEm_T3:
    state->pins.WAIT = false;
    state->pins.data_bus = state->ram_block[state->pins.address_bus];

    switch (state->status_word) {
    case EEEm_InstructionFetch:
      state->regs.TMP = state->pins.data_bus;
      state->t_state = EEEm_T4;

      break;
    case EEEm_MemoryRead:
      // FUCK THIS SHIT.
      switch (state->regs.TMP) {
      case MVI_A:
        state->regs.A = state->pins.data_bus;
        state->status_word = EEEm_InstructionFetch;
        state->t_state = EEEm_T1;
        break;
      }
    default:
      return EEEm_UnknownMachineCycle;
    }

    break;
  case EEEm_T4:
    switch (state->status_word) {
    case EEEm_InstructionFetch:
      // Fuck this SHIT.
      switch (state->regs.TMP) {
      case MVI_A:
        state->status_word = EEEm_MemoryRead;
        state->t_state = EEEm_T1;
        break;
      }

      break;
    default:
      return EEEm_UnknownMachineCycle;
    }
    break;
  case EEEm_T5:
    switch (state->status_word) {
    case EEEm_InstructionFetch:
      state->pins.address_bus = state->regs.PC;
      break;
    default:
      return EEEm_UnknownMachineCycle;
    }
    break;
  default:
    return EEEm_UnknownTState;
  }

  return EEEm_Success;
}

enum EEEm_Error EEEm_mstep(struct EEEm_State *state) { return EEEm_Success; }

enum EEEm_Error EEEm_istep(struct EEEm_State *state) { return EEEm_Success; }
