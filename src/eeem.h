#include "pch.h"

enum Mode {
  Disassemble,
  Assemble,
  Emulate,
};

struct Config {
  enum Mode mode;
  uint8_t *rom;
};

void run(struct Config cfg);
