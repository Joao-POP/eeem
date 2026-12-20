/* EEEm  Copyright (C) 2026  João Pedro Alves Pinto
 * This program comes with ABSOLUTELY NO WARRANTY. This is
 * free software, and you are welcome to redistribute it
 * under certain conditions; for details, see LICENSE file.
 */

#include "../src/eeem.h"

// Program source:
// nop
uint8_t const nop_test_rom[] = {
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
};

int nop() {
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
  memcpy(state.ram_block, nop_test_rom, 10);

  // Set processor to load byte mode.
  for (int i = 0; i < 10; ++i) {
    EEEm_step(&state);

    assert(state.PC == i + 1);
    assert(state.stage == EEEm_InstructionDecode);
    assert(state.commands == EEEm_Nop);
  }

  return 0;
}
