/* EEEm  Copyright (C) 2026  João Pedro Alves Pinto
 * This program comes with ABSOLUTELY NO WARRANTY. This is
 * free software, and you are welcome to redistribute it
 * under certain conditions; for details, see LICENSE file.
 */

#include "../src/eeem.h"

uint8_t const test_rom[] = {
    0x3e,
    0x28, // mvi A, 40
    0xc6,
    0x18, // adi 24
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

  // Load A with 40.
  EEEm_step(&state);

  assert(state.A == 0x28);

  // Sum A with 24 then store in A.
  EEEm_step(&state);

  assert(state.A == 0x40);

  return 0;
}

int main() {
  return adds_two();
}
