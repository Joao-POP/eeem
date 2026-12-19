/* EEEm  Copyright (C) 2026  João Pedro Alves Pinto
 * This program comes with ABSOLUTELY NO WARRANTY. This is
 * free software, and you are welcome to redistribute it
 * under certain conditions; for details, see LICENSE file.
 *
 * This is the main CLI tool for EEEm. Access to its different
 * functionalities is done through flags. Configuration is made
 * passing a JSON file as input.
 */
#include "eeem.h"

int main(int argc, char *argv[]) {
  bool is_disassembly = false;
  struct FormatOptions fmt = { false };

  {
    int opt;

    while ((opt = getopt(argc, argv, "duhaD")) != -1) {
      switch (opt) {
      case 'd':
        is_disassembly = true;
        break;
      case 'u':
        fmt.is_uppercase = true;
        break;
      case 'h':
        fputs("Usage: eeem [-d] <ROM> [<other ROMs>]\n", stderr);
        return 0;
      case 'D':
        fmt.is_address_decimal = true;
      case 'a':
        fmt.is_address_visible = true;
        break;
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
      eeem_dis(buffer, rom_size, fmt);
    } else {
      eeem_emu(buffer);
    }

    fclose(rom);
  }

  free(buffer);

  return 0;
}
