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
      0x00, // nop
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

  memcpy(state.ram_block, test_program, 5);

  assert(state.regs.PC == 0x00);

  // At Phi1 transition, should output machine cycle type and set address bus.
  assert(EEEm_step(&state) == EEEm_Success);

  assert(state.t_state == EEEm_T1);
  assert(state.pins.address_bus == 0x00);
  assert(state.pins.data_bus == EEEm_InstructionFetch);

  // T2 should increment PC;
  assert(EEEm_step(&state) == EEEm_Success);

  assert(state.t_state == EEEm_T2);
  assert(state.regs.PC == 0x01);

  // T3 should read instruction to TMP.
  assert(EEEm_step(&state) == EEEm_Success);

  assert(state.t_state == EEEm_T3);
  assert(state.regs.TMP == MVI_A);

  // Internal use, instruction decoding.
  assert(EEEm_step(&state) == EEEm_Success);

  assert(state.t_state == EEEm_T4);

  // M2.
  assert(EEEm_step(&state) == EEEm_Success);

  assert(state.t_state == EEEm_T1);
  assert(state.pins.address_bus == 0x01);
  assert(state.pins.data_bus == EEEm_MemoryRead);

  assert(EEEm_step(&state) == EEEm_Success);

  assert(state.t_state == EEEm_T2);
  assert(state.regs.PC == 0x02);
  assert(state.pins.data_bus == test_program[1]);

  // T3 writes to destination (A).
  assert(EEEm_step(&state) == EEEm_Success);

  assert(state.t_state == EEEm_T3);
  assert(state.regs.A == test_program[1]);

  // Process `adi'.
  assert(EEEm_step(&state) == EEEm_Success);

  assert(state.t_state == EEEm_T1);
  assert(state.pins.address_bus = 0x02);
  assert(state.status_word == EEEm_InstructionFetch);

  // T2.
  assert(EEEm_step(&state) == EEEm_Success);

  assert(state.t_state == EEEm_T2);
  assert(state.regs.PC == 0x03);

  // Populate temporary/instruction register.
  assert(EEEm_step(&state) == EEEm_Success);

  assert(state.t_state == EEEm_T3);
  assert(state.regs.TMP == ADI);

  // Transfer to temporary accumulator (ACT) and memory read.
  assert(EEEm_step(&state) == EEEm_Success);

  assert(state.t_state == EEEm_T4);
  assert(state.regs.ACT == state.regs.A);

  // M2 for adi.
  assert(EEEm_step(&state) == EEEm_Success);

  assert(state.t_state == EEEm_T1);
  assert(state.pins.address_bus == 0x03);
  assert(state.pins.data_bus == EEEm_MemoryRead);

  assert(EEEm_step(&state) == EEEm_Success);

  // Write to data bus and PC increment. Executing T2.
  assert(state.t_state == EEEm_T2);
  assert(state.regs.PC == 0x04);
  assert(state.pins.data_bus == test_program[3]);

  assert(EEEm_step(&state) == EEEm_Success);

  assert(state.t_state == EEEm_T3);
  assert(state.regs.TMP == test_program[3]);

  // Next two steps are just because of instruction timing.
  assert(EEEm_step(&state) == EEEm_Success);

  assert(state.t_state == EEEm_T1);
  assert(state.status_word == EEEm_InstructionFetch);

  // Here be sums.
  assert(EEEm_step(&state) == EEEm_Success);

  assert(state.t_state == EEEm_T2);
  assert(state.regs.A == 0x40);

  return 0;
}
