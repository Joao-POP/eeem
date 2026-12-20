/* EEEm  Copyright (C) 2026  João Pedro Alves Pinto
 * This program comes with ABSOLUTELY NO WARRANTY. This is
 * free software, and you are welcome to redistribute it
 * under certain conditions; for details, see LICENSE file.
 */

#include "../src/eeem.h"

// Program source:
// mvi A, 40
// adi 24
uint8_t const test_rom[] = {
    0x3e,
    0x28,
    0xc6,
    0x18,
};

int adds_two() {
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
  memcpy(state.ram_block, test_rom, 4);

  // Set processor to load byte mode.
  EEEm_step(&state);

  assert(state.PC == 1);
  assert(state.stage == EEEm_LoadingByte1);
  assert(state.commands == EEEm_LoadImmA);

  // Should have loaded byte.
  EEEm_step(&state);

  assert(state.PC == 2);
  assert(state.stage == EEEm_InstructionDecode);
  assert(state.A == 0x28);

  // Set load byte mode.
  EEEm_step(&state);

  assert(state.PC == 3);
  assert(state.stage == EEEm_LoadingByte1);
  assert(state.commands == EEEm_AddImmA);

  // Sum A with 24 then store in A.
  EEEm_step(&state);

  assert(state.PC == 4);
  assert(state.stage == EEEm_InstructionDecode);
  assert(state.A == 0x40);

  return 0;
}
