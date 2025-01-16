#include "eeem.h"

int main(int argc, char *argv[]) {
  bool is_disassembly = false;

  {
    int opt;

    while ((opt = getopt(argc, argv, "dh")) != -1) {
      switch (opt) {
      case 'd':
        is_disassembly = true;
        break;
      case 'h':
        fputs("Usage: eeem [-d] <ROM> [<other ROMs>]\n", stderr);
        return 0;
      case '?':
        if (isprint(optopt))
          fprintf(stderr, "Unknown option -%c.\n", optopt);
        else
          fprintf(stderr, "Unknown option `-\\x%x'.\n", optopt);
        return 1;
      default:
        abort();
      }
    }
  }

  uint8_t *buffer = NULL;
  size_t buffer_size = 0;

  for (int i = optind; i < argc; i++) {
    FILE *rom = fopen(argv[i], "r");
    size_t rom_size = 0;

    if (!rom) {
      perror("fopen");
      continue;
    }

    fseek(rom, 0L, SEEK_END);
    rom_size = ftell(rom);
    rewind(rom);

    if (rom_size == 0) {
      fprintf(stderr,
              "ROMs cannot be empty. Consider using an actual binary.\n");
      return 1;
    }

    if (rom_size > buffer_size) {
      buffer = realloc(buffer, rom_size);

      if (!buffer) {
        perror("realloc");
        return 1;
      }
    }

    fread(buffer, sizeof(uint8_t), rom_size, rom);

    if (is_disassembly) {
      struct Instruction *instructions = eeem_dis(buffer, rom_size);
      size_t current_address = 0, i = 0;

      while (current_address < rom_size) {
        struct Instruction instr = instructions[i];
        printf("%s %d %d\n", instr.mnemonic, instr.operand_a.type, instr.operand_b.type);

        current_address += !!instr.operand_a.type + !!instr.operand_b.type + 1;
        i++;
      }

      free(instructions);
    } else {
      eeem_emu(buffer);
    }

    fclose(rom);
  }

  free(buffer);

  return 0;
}
