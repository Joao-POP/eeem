/* EEEm  Copyright (C) 2026  João Pedro Alves Pinto
 * This program comes with ABSOLUTELY NO WARRANTY. This is
 * free software, and you are welcome to redistribute it
 * under certain conditions; for details, see LICENSE file.
 */

#include "eeem.h"
#include "disassembler.h"
#include "emulator.h"

const size_t INSTRUCTION_BUFFER_INITIAL_SIZE = 512;
const size_t INSTRUCTION_BUFFER_REALLOC_SIZE = 512;
const char *OPERAND_TYPE_STRING[] = {FOREACH_OPERAND_TYPE(GENERATE_STRING)};

uint32_t const EEEM_PROCESSING_STAGE_MASK = 0x00000011;

enum InstructionTable {
  MVI_A = 0x3e,
  ADI = 0xc6,
};

// Prints the binary's contents to stdout.
void eeem_dis(uint8_t *bin, size_t bin_size, struct EEEm_FmtConfig fmt) {
  int mnemonic_width = 4,
      // op1_field_width = 7,
      // op2_field_width = 7,
      address_width = 0;

  if (fmt.is_address_visible) {
    if (fmt.is_address_decimal) {
      address_width = floor(log(bin_size) / log(10)) + 1;
    } else {
      address_width = floor(log(bin_size) / log(16)) + 1;
    }
  }

  struct Instruction *instructions = gen_instruction_metadata(bin, bin_size);
  size_t current_address = 0, i = 0;

  while (current_address < bin_size) {
    struct Instruction instr = instructions[i];

    if (fmt.is_uppercase) {
      for (int i = 0; instr.mnemonic[i] != '\0'; ++i) {
        char c = instr.mnemonic[i];
        instr.mnemonic[i] = toupper(c);
      }
    }

    if (fmt.is_address_visible) {
      if (fmt.is_address_decimal)
        printf("%*zu %*s %s %s\n", address_width, current_address,
               mnemonic_width, instr.mnemonic,
               OPERAND_TYPE_STRING[instr.operand_a.type],
               OPERAND_TYPE_STRING[instr.operand_b.type]);
      else
        printf("%*x %*s %s %s\n", address_width, (unsigned int)current_address,
               mnemonic_width, instr.mnemonic,
               OPERAND_TYPE_STRING[instr.operand_a.type],
               OPERAND_TYPE_STRING[instr.operand_b.type]);
    }

    current_address += !!instr.operand_a.type + !!instr.operand_b.type + 1;
    i++;
  }

  free(instructions);
}

// Returns a list of instructions present on the binary.
struct Instruction *gen_instruction_metadata(uint8_t *bin, size_t bin_size) {
  assert(bin != NULL);
  assert(bin_size > 0);

  struct Instruction *instructions =
      malloc(sizeof(struct Instruction) * INSTRUCTION_BUFFER_INITIAL_SIZE);

  if (!instructions) {
    perror("malloc");
    return NULL;
  }

  size_t instruction_count = INSTRUCTION_BUFFER_INITIAL_SIZE,
         instruction_index = 0, i = 0;

  while (i < bin_size) {
    struct Instruction instruction = instruction_table[bin[i]];

    if (instruction_index == instruction_count) {
      abort();
    }

    instructions[instruction_index] = instruction;

    i += !!instruction.operand_a.type + !!instruction.operand_b.type + 1;
    instruction_index += 1;
  }

  return instructions;
}

void eeem_emu(uint8_t *bin) { bin[0] = 5; }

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

  return EEEm_Success;
}

void EEEm_step(struct EEEm_State *state) {
  state->current_clock_pulse += 1;
  uint8_t current_byte = state->ram_block[state->PC];
}

void EEEm_istep(struct EEEm_State *state) {}
