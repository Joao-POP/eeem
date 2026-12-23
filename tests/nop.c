/* EEEm  Copyright (C) 2026  João Pedro Alves Pinto
 * This program comes with ABSOLUTELY NO WARRANTY. This is
 * free software, and you are welcome to redistribute it
 * under certain conditions; for details, see LICENSE file.
 */

#include "../src/eeem.h"

int nop() {
  uint8_t const nop_test_rom[] = {
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  };

  struct EEEm_Config config = {
      .ram_size = 16,
  };

  struct EEEm_State state;

  {
    enum EEEm_Error status = EEEm_setup(config, &state);

    if (status != EEEm_Success) {
      fprintf(stderr, "Failed to initialize processor (%x).\n", status);
      return 1;
    }
  }

  memcpy(state.ram_block, nop_test_rom, 10);

  // Step to oblivion.
  for (int i = 0; i < 10; ++i) {
    // T1 shenanigans.
    EEEm_step(&state);

    assert(state.t_state == EEEm_T1);
    assert(state.regs.PC == i);
    assert(state.pins.data_bus == EEEm_InstructionFetch);
    assert(state.pins.address_bus == i);

    // T2 is PC increment, basically.
    EEEm_step(&state);

    assert(state.t_state == EEEm_T2);
    assert(state.regs.PC == i + 1);

    // T3 should be TMP register store.
    EEEm_step(&state);

    assert(state.t_state == EEEm_T3);
    assert(state.regs.TMP == 0x00); // NOP.

    // T4 debug state.
    EEEm_step(&state);

    assert(state.t_state == EEEm_T4);
  }

  return 0;
}
