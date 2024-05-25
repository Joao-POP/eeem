#include "eeem.h"
#include "emulator.h"

void run(struct Config cfg) {
  struct Hook hook;
  struct State state = {0};
  uint8_t *ram = NULL;

  switch (cfg.mode) {
  case Disassemble:
    break;
  case Emulate:
    attach_emulator_hook(&hook);
    ram = malloc(sizeof(uint8_t) * 100000);

    if (!ram) {
      perror("malloc");
      return;
    }

    while (state.pc < cfg.rom_size) {
      match(&state, &hook, cfg.rom, ram);
    }

    break;
  default:
    printf("Ignoring...\n");
    break;
  }

  free(ram);
}
