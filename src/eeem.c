#include "eeem.h"
#include "emulator.h"

void run(struct Config cfg, uint8_t *ram) {
  struct Hook hook;
  struct State state = {false, {0}, 0, 65534, 0};

  switch (cfg.mode) {
  case Disassemble:
    break;
  case Emulate:
    attach_emulator_hook(&hook);

    while (state.pc < cfg.rom_size) {
      match(&state, &hook, ram);
    }

    break;
  default:
    printf("Ignoring...\n");
    break;
  }
}
