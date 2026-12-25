/* EEEm  Copyright (C) 2026  João Pedro Alves Pinto
 * This program comes with ABSOLUTELY NO WARRANTY. This is
 * free software, and you are welcome to redistribute it
 * under certain conditions; for details, see LICENSE file.
 */

#include "eeem.h"
#include "8080.h"

enum EEEm_Error populate_command_sequence(uint32_t instruction, uint32_t command_sequence[COMMAND_SEQUENCE_MAX_LEN]) {
  // clang-format off
  switch (instruction) {
  case MVI_A:
    command_sequence[3] = 1 << EEEm_T4 | 1 << EEEm_WaitForInternals;
    command_sequence[4] = 1 << EEEm_T1 | 1 << EEEm_OutputPC         | 1 << EEEm_OutputStatus;
    command_sequence[5] = 1 << EEEm_T2 | 1 << EEEm_IncrementPC      | 1 << EEEm_StoreByte;
    command_sequence[6] = 1 << EEEm_T3 | 1 << EEEm_LoadDestWithByte | 1 << EEEm_ShiftHead;
    break;
  case ADI:
    command_sequence[3] = 1 << EEEm_T4 | 1 << EEEm_StoreAInACT;
    command_sequence[4] = 1 << EEEm_T1 | 1 << EEEm_OutputPC        | 1 << EEEm_OutputStatus;
    command_sequence[5] = 1 << EEEm_T2 | 1 << EEEm_IncrementPC     | 1 << EEEm_StoreByte;
    command_sequence[6] = 1 << EEEm_T3 | 1 << EEEm_LoadTMPWithByte | 1 << EEEm_ShiftHead;
    //command_sequence[7] ignored
    command_sequence[8] = 1 << EEEm_T1 | 1 << EEEm_SumACTWithTMPAndWriteToA;
    break;
  default:
    return EEEm_UnknownInstruction;
  }
  // clang-format on

  return EEEm_Success;
}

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
  memset(state->command_sequence, 0, COMMAND_SEQUENCE_MAX_LEN * sizeof (enum EEEm_TCommand));
  state->command_sequence[0] = 1 << EEEm_T1 | 1 << EEEm_OutputPC | 1 << EEEm_OutputStatus;
  state->command_sequence[1] = 1 << EEEm_T2 | 1 << EEEm_IncrementPC;
  state->command_index = 0;

  return EEEm_Success;
}

/* This function acts as a command sequencer and reader, executing state
 * changes and creating new commands when requested.
 */
enum EEEm_Error EEEm_step(struct EEEm_State *state) {
  /* Summary of T state actions:
   * - T1: Sets address bus with memory address and sends status info through
   * data bus.
   * - T2: Sample READY and HOLD.
   * - Tw: Optionally wait until READY is high or keeps waiting if HALTed.
   * - T3: Reads from or writes to data bus.
   * - T4 and T5: May be skipped. Needed for specific instructions. */

  enum EEEm_TCommand cmd = state->command_sequence[state->command_index];
  state->command_index += 1;

  if (cmd & 1 << EEEm_T1) {
    state->t_state = EEEm_T1;
  } else if (cmd & 1 << EEEm_T2) {
    state->t_state = EEEm_T2;
  } else if (cmd & 1 << EEEm_T3) {
    state->t_state = EEEm_T3;
  } else if (cmd & 1 << EEEm_T4) {
    state->t_state = EEEm_T4;
  } else if (cmd & 1 << EEEm_T5) {
    state->t_state = EEEm_T5;
  }

  if (cmd & 1 << EEEm_WaitForInternals) {
    return EEEm_Success;
  }

  if (cmd & 1 << EEEm_OutputPC) {
    state->pins.address_bus = state->regs.PC;
  }

  if (cmd & 1 << EEEm_IncrementPC) {
    state->regs.PC += 1;
  }

  // This is where instructions are interpreted.
  if (cmd & 1 << EEEm_ReadByteToTMP) {
    state->regs.TMP = state->ram_block[state->pins.address_bus];
    uint32_t command_sequence[COMMAND_SEQUENCE_MAX_LEN] = {0};

    {
      enum EEEm_Error status = populate_command_sequence(state->regs.TMP, command_sequence);

      if (status != EEEm_Success) {
        return status;
      }
    }

    for (int i = 0; i < COMMAND_SEQUENCE_MAX_LEN; ++i) {
      state->command_sequence[i] |= command_sequence[i];
    }
  }

  if (cmd & 1 << EEEm_StoreByte) {
    state->that_one_byte = state->ram_block[state->pins.address_bus];
  }

  if (cmd & 1 << EEEm_LoadTMPWithByte) {
    state->regs.TMP = state->that_one_byte;
  }

  if (cmd & 1 << EEEm_LoadDestWithByte) {
    state->regs.TMP = state->that_one_byte;
  }

  if (cmd & 1 << EEEm_SumACTWithTMPAndWriteToA) {
    state->regs.A = state->regs.TMP + state->regs.ACT;
  }

  if (cmd & 1 << EEEm_OutputStatus) {
    state->pins.data_bus = state->status_word;
  }

  if (cmd & 1 << EEEm_StoreAInACT) {
    state->regs.ACT = state->regs.A;
  }

  if (cmd & 1 << EEEm_ShiftHead) {
    enum EEEm_TCommand tmp_command_sequence[COMMAND_SEQUENCE_MAX_LEN] = {0};

    memcpy(tmp_command_sequence,
           state->command_sequence + state->command_index,
           COMMAND_SEQUENCE_MAX_LEN - state->command_index);
    memcpy(state->command_sequence, tmp_command_sequence, COMMAND_SEQUENCE_MAX_LEN);

    state->command_sequence[0] |= EEEm_OutputPC & EEEm_OutputStatus;
    state->command_sequence[1] |= EEEm_IncrementPC;
    state->command_index = 0;
  }

  return EEEm_Success;
}

enum EEEm_Error EEEm_mstep(struct EEEm_State *state) { return EEEm_Success; }

enum EEEm_Error EEEm_istep(struct EEEm_State *state) { return EEEm_Success; }
