#include "eeem.h"
#include "disassembler.h"
#include "emulator.h"

const size_t INSTRUCTION_BUFFER_INITIAL_SIZE = 512;
const size_t INSTRUCTION_BUFFER_REALLOC_SIZE = 512;

// Returns a list of instructions present on the binary.
struct Instruction *eeem_dis(uint8_t *bin, size_t bin_size) {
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
    struct Instruction instruction = {{"foo\n"}, {None}, {None}};/*instruction_table[bin[i]];*/

    if (instruction_index == instruction_count) {
      instruction_count += INSTRUCTION_BUFFER_REALLOC_SIZE;
      instructions = reallocarray(
          instructions, instruction_count,
          sizeof(struct Instruction));

      if (!instructions) {
        perror("realloc");
        return NULL;
      }
    }

    i += !!instruction.operand_a.type + !!instruction.operand_b.type + 1;
    instruction_index += 1;

    instructions[instruction_index] = instruction;
  }

  return instructions;
}

void eeem_emu(uint8_t *bin) { bin[0] = 5; }
