/* EEEm  Copyright (C) 2026  João Pedro Alves Pinto
 * This program comes with ABSOLUTELY NO WARRANTY. This is
 * free software, and you are welcome to redistribute it
 * under certain conditions; for details, see LICENSE file.
 */

#include "eeem.h"
#include "8080.h"

enum EEEm_Error setup_commands(struct EEEm_State *state, uint8_t instruction) {
  switch (instruction) {
  case MVI_A:
    state->stage = EEEm_LoadingByte1;
    state->commands = EEEm_LoadImmA;
    break;
  case ADI:
    state->stage = EEEm_LoadingByte1;
    state->commands = EEEm_AddImmA;
    break;
  case NOP:
    state->stage = EEEm_InstructionDecode;
    state->commands = EEEm_Nop;
    break;
  default:
    return EEEm_UnknownInstruction;
  }

  return EEEm_Success;
}

enum EEEm_Error execute_commands(struct EEEm_State *state, uint8_t data) {
  switch (state->commands) {
  case EEEm_AddImmA:
    state->A += data;
    break;
  case EEEm_LoadImmA:
    state->A = data;
    break;
  default:
    return EEEm_InvalidCommand;
  }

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

  state->current_clock_pulse = 0;
  state->stage = EEEm_InstructionDecode;
  state->PC = 0;

  return EEEm_Success;
}

enum EEEm_Error EEEm_step(struct EEEm_State *state) {
  state->current_clock_pulse += 1;
  uint8_t current_byte = state->ram_block[state->PC];
  state->PC += 1;

  switch (state->stage) {
  case EEEm_InstructionDecode:
    enum EEEm_Error result = setup_commands(state, current_byte);
    if (result == EEEm_UnknownInstruction) {
      fprintf(stderr, "Unknown instruction hit (%x). Maybe executing data?\n", current_byte);
      return result;
    }

    break;
  case EEEm_LoadingByte2:
    execute_commands(state, current_byte);
    state->stage = EEEm_LoadingByte1;
    break;
  case EEEm_LoadingByte1:
    execute_commands(state, current_byte);
    state->stage = EEEm_InstructionDecode;
    break;
  default:
    fprintf(stderr, "Invalid processor stage. Leaving.\n");
    return EEEm_InvalidStage;
  }

  return EEEm_Success;
}

void EEEm_istep(struct EEEm_State *state) {}
