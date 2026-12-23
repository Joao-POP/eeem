/* EEEm  Copyright (C) 2026  João Pedro Alves Pinto
 * This program comes with ABSOLUTELY NO WARRANTY. This is
 * free software, and you are welcome to redistribute it
 * under certain conditions; for details, see LICENSE file.
 */

#include "../src/8080.h"
#include "../src/eeem.h"

int adds_two() {
  uint8_t const test_program[] = {
      0x3e, // mvi A
      0x28, // 40
      0xc6, // adi
      0x18, // 24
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

  memcpy(state.ram_block, test_program, 4);

  // At Phi1 transition, should output machine cycle type and set address bus.
  EEEm_step(&state);

  assert(state.t_state == EEEm_T1);
  assert(state.regs.PC == 0x00);
  assert(state.pins.data_bus == EEEm_InstructionFetch);
  assert(state.pins.address_bus == 0x00);

  // Should enter T2.
  EEEm_step(&state);

  assert(state.t_state == EEEm_T2);
  assert(state.regs.PC == 0x01);

  // Populate temporary/instruction register.
  EEEm_step(&state);

  assert(state.t_state == EEEm_T3);
  assert(state.regs.TMP == MVI_A);

  // Internal use, instruction decoding.
  EEEm_step(&state);

  assert(state.t_state == EEEm_T4);

  // Second machine cycle, initiates a memory read.
  EEEm_step(&state);

  assert(state.t_state == EEEm_T1);
  assert(state.regs.PC == 0x01);
  assert(state.pins.data_bus == EEEm_MemoryRead);
  assert(state.pins.address_bus == 0x01);

  // T2 has a B2 thing?? Assuming write to data bus.
  EEEm_step(&state);

  assert(state.t_state == EEEm_T2);
  assert(state.pins.data_bus == test_program[1]);

  // T3 writes to destination (A).
  EEEm_step(&state);

  assert(state.t_state == EEEm_T3);
  assert(state.regs.A == test_program[1]);

  return 0;
}
