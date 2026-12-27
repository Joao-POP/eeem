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
      .ram_size = 0xFF,
  };

  struct EEEm_State state;

  {
    enum EEEm_Error status = EEEm_setup(config, &state);

    if (status != EEEm_Success) {
      fprintf(stderr, "Failed to initialize processor (%x).\n", status);
      return 1;
    }
  }

  // Copy test ROM to RAM.
  memcpy(state.ram_block, test_program, 3);

  // Setup.
  state.regs.L = 0xFF;
  state.regs.H = 0x00;
  state.regs.A = 0x33;

  assert(EEEm_istep(&state) == EEEm_Success);

  assert(state.ram_block[state.regs.H << 8 | state.regs.L] == state.regs.A);

  assert(EEEm_istep(&state) == EEEm_Success);

  assert(state.regs.B == state.regs.A);
  assert(state.regs.B == state.ram_block[state.regs.H << 8 | state.regs.L]);

  assert(EEEm_istep(&state) == EEEm_Success);

  assert(state.regs.C == state.regs.B);
  assert(state.regs.C == state.ram_block[state.regs.H << 8 | state.regs.L]);
  assert(state.regs.C == state.regs.A);

  return 1;
}
