/* EEEm  Copyright (C) 2026  João Pedro Alves Pinto
 * This program comes with ABSOLUTELY NO WARRANTY. This is
 * free software, and you are welcome to redistribute it
 * under certain conditions; for details, see LICENSE file.
 */

#include "../src/eeem.h"

int mov(void) {
  uint8_t const test_program[] = {
    0b01110111, // mov M,A
    0b01000110, // mov B,M
    0b01001000, // mov C,B
  };

  struct EEEm_Config config = {
    .ram_size = 16384,
  };

  struct EEEm_State state;

  {
    enum EEEm_Error status = EEEm_setup(config, &state);

    if (status != EEEm_Success) {
      fprintf(stderr, "Failed to setup VM state (%x).\n", status);
      return 1;
    }
  }

  // Copy test ROM to RAM.
  memcpy(state.ram_block, test_program, 3);

  // Setup.
  state.L = 0xFF;
  state.H = 0x00;
  state.A = 0x33;

  EEEm_step(&state);

  assert(state.ram_block[state.H << 8 & state.L] == state.A);

  EEEm_step(&state);

  assert(state.B == state.A);
  assert(state.B == state.ram_block[state.H << 8 & state.L]);

  EEEm_step(&state);

  assert(state.C == state.B);
  assert(state.C == state.ram_block[state.H << 8 & state.L]);
  assert(state.C == state.A);

  return 1;
}
