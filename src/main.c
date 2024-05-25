#include "eeem.h"

int main(int argc, char *argv[]) {
  int opt;
  struct Config cfg = {Emulate, 0};

  while ((opt = getopt(argc, argv, "dh")) != -1) {
    switch (opt) {
    case 'd': // disassemble
      cfg.mode = Disassemble;
      break;
    case 'h': // help
      fputs("Usage: eeem [-d] <rom>\n", stderr);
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

  for (int i = optind; i < argc; i++) {
    FILE *rom_file = fopen(argv[i], "r");
    size_t rom_file_size = 0;

    if (!rom_file) {
      perror("fopen");
      continue;
    }

    fseek(rom_file, 0L, SEEK_END);
    rom_file_size = ftell(rom_file);
    rewind(rom_file);
    fread(cfg.rom, sizeof(uint8_t), rom_file_size, rom_file);
    cfg.rom_size = rom_file_size;

    run(cfg);

    fclose(rom_file);
    free(cfg.rom);
  }

  return 0;
}
