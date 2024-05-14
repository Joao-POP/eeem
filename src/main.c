#include "8080.h"
#include "disassembler.h"

#define OPTSTR "dh"
#define USAGE "Usage: eeem [-d] <rom>\n"

int main(int argc, char *argv[]) {
  int opt;
  bool do_disassembly = 0;

  while ((opt = getopt(argc, argv, OPTSTR)) != -1) {
    switch (opt) {
    case 'd':
      do_disassembly = true;
      break;
    case 'h':
      fputs(USAGE, stderr);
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

  FILE *rom = NULL;
  size_t rom_size = 0;

  uint8_t *rom_buf = NULL;
  size_t rom_buf_size = 0;

  int i;

  for (i = optind; i < argc; i++) {
    rom = fopen(argv[i], "r");

    if (!rom) {
      fprintf(stderr, "Could not load ROM `%s'. Skipping.\n", argv[i]);
      continue;
    }

    fseek(rom, 0L, SEEK_END);
    rom_size = ftell(rom);
    rewind(rom);

    if (rom_size > rom_buf_size) {
      rom_buf = realloc(rom_buf, rom_size);
      rom_buf_size = rom_size;
    }

    if (!rom_buf) {
      perror("Allocation failed");
      return 1;
    }

    fread(rom_buf, rom_size, sizeof(unsigned char), rom);
    fclose(rom);

    if (do_disassembly) {
      struct Format fmt = {log(rom_size) / log(16) + 1};

      while (fmt.location < rom_size) {
        disassemble(&fmt, rom_buf);
        format(&fmt, rom_buf);
      }
    } else {
      struct State state = {0};
      while (state.pc < rom_size) {
        execute(&state, rom_buf);
      }
    }
  }

  free(rom_buf);
  return 0;
}
