#include "eeem.h"

void run(struct Config cfg) {
  switch (cfg.mode) {
  case Disassemble:
    printf("Disassembling...\n");
    break;
  case Emulate:
    printf("Emulating...\n");
    break;
  default:
    printf("Ignoring...\n");
    break;
  }
}
