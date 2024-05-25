#ifndef _EEEM_H_
#define _EEEM_H_

#include "pch.h"

enum Mode {
  Disassemble,
  Assemble,
  Emulate,
};

struct Config {
  enum Mode mode;
  size_t rom_size;
  uint8_t *rom;
};

void run(struct Config cfg);

#endif
