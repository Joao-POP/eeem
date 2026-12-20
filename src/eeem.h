/* EEEm  Copyright (C) 2026  João Pedro Alves Pinto
 * This program comes with ABSOLUTELY NO WARRANTY. This is
 * free software, and you are welcome to redistribute it
 * under certain conditions; for details, see LICENSE file.
 */

#ifndef _EEEM_H_
#define _EEEM_H_

#include "pch.h"

enum EEEm_Error {
  EEEm_Success = 0,
  EEEm_FailedToAllocRamBlock = 127,
};

// Emulator's configuration. RAM size is defined here.
struct EEEm_Config {
  size_t ram_size;
  size_t clock_frequency;
};

// Emulator state. Current clock pulse, memory state, and all
// variables that change from step to step are stored here.
struct EEEm_State {
  uint8_t A, B, C, D, E, H, L;
  uint16_t PC;
  size_t current_clock_pulse;
  uint8_t *ram_block;
};

// Formatting specifiers for the disassembler.
struct EEEm_FmtConfig {
  bool is_address_visible;
  bool is_uppercase;
  bool is_address_decimal;
};

// Creates a new VM with the wanted configuration.
enum EEEm_Error EEEm_setup(struct EEEm_Config config, struct EEEm_State *state);

// Advances the simulation exactly 1 clock pulse.
void EEEm_step(struct EEEm_State *state);

// Advances one full instruction (may be multiple clock pulses).
void EEEm_istep(struct EEEm_State *state);

#endif
