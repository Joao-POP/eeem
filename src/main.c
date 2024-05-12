#include <ctype.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define OPTSTR "dh"
#define USAGE "Usage: eeem [-d] <rom>\n"

#define HAS_SOURCE 0
#define HAS_DEST 1
#define HAS_ADDR 2
#define HAS_REG_PAIR 3
#define HAS_IMM_8 4
#define HAS_IMM_16 5
#define HAS_COND 6
#define HAS_PORT 7

#define SET_BIT(shift) (1 << shift)
#define GET_BIT(number, shift) ((number >> shift) & 1)

#define GET_DEST(opcode) (opcode >> 3 & 0b111)
#define GET_SOURCE(opcode) (opcode & 0b111)
#define GET_REG_PAIR(opcode) (opcode >> 4 & 0b11)
#define GET_COND(opcode) (GET_DEST(opcode))

static const char reg_names[][2] = {"B", "C", "D", "E", "H", "L", "M", "A"};
static const char reg_pairs[][3] = {"BC", "DE", "HL", "SP"};
static const char mnemonics[][5] = {
    "ACI ", "ADC ", "ADD ", "ADI ", "ANA ", "ANI ", "C",    "CALL",
    "CMA ", "CMC ", "CMP ", "CPI ", "DAA ", "DAD ", "DCR ", "DCX ",
    "DI  ", "EI  ", "HLT ", "IN  ", "INR ", "INX ", "J",    "JMP ",
    "LDA ", "LDAX", "LHLD", "LXI ", "MOV ", "MVI ", "NOP ", "ORA ",
    "ORI ", "OUT ", "PCHL", "POP ", "PUSH", "R",    "RAL ", "RAR ",
    "RET ", "RLC ", "RRC ", "RST ", "SBB ", "SBI ", "SHLD", "SPHL",
    "STA ", "STAX", "STC ", "SUB ", "SUI ", "XCHG", "XRA ", "XTHL"};
static const char conditions[][3] = {"NZ", "Z ", "NC", "C ",
                                     "PO", "PE", "P ", "M "};

enum Mnemonic {
  ACI = 0,
  ADC,
  ADD,
  ADI,
  ANA,
  ANI,
  C,
  CALL,
  CMA,
  CMC,
  CMP,
  CPI,
  DAA,
  DAD,
  DCR,
  DCX,
  DI,
  EI,
  HLT,
  IN,
  INR,
  INX,
  J,
  JMP,
  LDA,
  LDAX,
  LHLD,
  LXI,
  MOV,
  MVI,
  NOP,
  ORA,
  ORI,
  OUT,
  PCHL,
  POP,
  PUSH,
  R,
  RAL,
  RAR,
  RET,
  RLC,
  RRC,
  RST,
  SBB,
  SBI,
  SHLD,
  SPHL,
  STA,
  STAX,
  STC,
  SUB,
  SUI,
  XCHG,
  XRA,
  XRI,
  XTHL,
};

size_t disassemble(int field_width, unsigned char *ins_buf, size_t ins_ptr);

int main(int argc, char *argv[]) {
  int opt;
  int do_disassembly = 0;

  while ((opt = getopt(argc, argv, OPTSTR)) != -1) {
    switch (opt) {
    case 'd':
      do_disassembly = 1;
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

  int index;
  FILE *rom = NULL;
  size_t rom_size = 0;
  unsigned char *rom_buf = NULL;
  size_t rom_buf_size = 0;

  for (index = optind; index < argc; index++) {
    rom = fopen(argv[index], "r");

    if (!rom) {
      fprintf(stderr, "Could not load ROM `%s'.\n", argv[index]);
      continue;
    }

    // Gets exact size of ROM for buffer allocation
    fseek(rom, 0L, SEEK_END);
    rom_size = ftell(rom);
    rewind(rom);

    if (rom_size > rom_buf_size) {
      rom_buf = realloc(rom_buf, rom_size);
      rom_buf_size = rom_size;
    }

    if (!rom_buf) {
      perror("Allocation failed");
      fclose(rom);
      break;
    }

    fread(rom_buf, rom_size, sizeof(unsigned char), rom);
    fclose(rom);

    if (do_disassembly) {
      size_t ins_ptr = 0;
      int field_width = log(rom_size)/log(16) + 1;

      while (ins_ptr < rom_size) {
        ins_ptr += disassemble(field_width, rom_buf, ins_ptr);
      }

      continue;
    }
  }

  free(rom_buf);
  return 0;
}

size_t disassemble(int field_width, unsigned char *const ins_buf,
                   size_t const ins_ptr) {
  const unsigned char ins = ins_buf[ins_ptr];
  unsigned char flags = 0;
  unsigned char ins_size = 1;
  unsigned char mnemonic = 0;

  // Mask the top 2 bits
  switch ((ins >> 6) & 0b11) {
  case 0b00:
    // The lower 3
    switch (ins & 0b111) {
    case 0b000:
      mnemonic = NOP;

      break;
    case 0b001:
      if ((ins >> 3) & 1) {
        mnemonic = DAD;
      } else {
        mnemonic = LXI;
        flags |= SET_BIT(HAS_IMM_16);
        ins_size = 3;
      }

      flags |= SET_BIT(HAS_REG_PAIR);

      break;
    case 0b010:
      switch ((ins >> 3) & 0b111) {
      case 0b111:
        mnemonic = LDA;
        flags |= SET_BIT(HAS_ADDR);
        ins_size = 3;

        break;
      case 0b110:
        mnemonic = STA;
        flags |= SET_BIT(HAS_ADDR);
        ins_size = 3;

        break;
      case 0b101:
        mnemonic = LHLD;
        flags |= SET_BIT(HAS_ADDR);
        ins_size = 3;

        break;
      case 0b100:
        mnemonic = SHLD;
        flags |= SET_BIT(HAS_ADDR);
        ins_size = 3;

        break;
      default:
        if (ins & (1 << 3))
          mnemonic = LDAX;
        else
          mnemonic = STAX;
        flags |= SET_BIT(HAS_REG_PAIR);

        break;
      }

      break;
    case 0b011:
      if (ins & (1 << 3))
        mnemonic = DCX;
      else
        mnemonic = INX;
      flags |= SET_BIT(HAS_REG_PAIR);

      break;
    case 0b100:
      mnemonic = INR;
      flags |= SET_BIT(HAS_DEST);

      break;
    case 0b101:
      mnemonic = DCR;
      flags |= SET_BIT(HAS_DEST);

      break;
    case 0b110:
      mnemonic = MVI;
      flags |= SET_BIT(HAS_DEST) | SET_BIT(HAS_IMM_8);
      ins_size = 2;

      break;
    case 0b111:
      switch ((ins >> 3) & 0b111) {
      case 0b000:
        mnemonic = RLC;

        break;
      case 0b001:
        mnemonic = RRC;

        break;
      case 0b010:
        mnemonic = RAL;

        break;
      case 0b011:
        mnemonic = RAR;

        break;
      case 0b100:
        mnemonic = DAA;

        break;
      case 0b101:
        mnemonic = CMA;

        break;
      case 0b110:
        mnemonic = STC;

        break;
      case 0b111:
        mnemonic = CMC;

        break;
      }

      break;
    }

    break;
  case 0b01:
    if (ins == 0b01110110) {
      mnemonic = HLT;
    } else {
      mnemonic = MOV;
      flags |= SET_BIT(HAS_SOURCE) | SET_BIT(HAS_DEST);
    }

    break;
  case 0b10:
    switch ((ins >> 3) & 0b111) {
    case 0b000:
      mnemonic = ADD;

      break;
    case 0b001:
      mnemonic = ADC;

      break;
    case 0b010:
      mnemonic = SUB;

      break;
    case 0b011:
      mnemonic = SBB;

      break;
    case 0b100:
      mnemonic = ANA;

      break;
    case 0b101:
      mnemonic = XRA;

      break;
    case 0b110:
      mnemonic = ORA;

      break;
    case 0b111:
      mnemonic = CMP;

      break;
    }

    flags |= SET_BIT(HAS_SOURCE);

    break;
  case 0b11:
    switch (ins & 0b111) {
    case 0b000:
      mnemonic = R;
      flags |= SET_BIT(HAS_COND);

      break;
    case 0b001:
      if (ins == 0b11001001)
        mnemonic = RET;
      else if (ins == 0b11101001)
        mnemonic = PCHL;
      else if (ins == 0b11111001)
        mnemonic = SPHL;
      else {
        mnemonic = POP;
        flags |= SET_BIT(HAS_REG_PAIR);
      }

      break;
    case 0b010:
      mnemonic = J;
      flags |= SET_BIT(HAS_ADDR) | SET_BIT(HAS_COND);
      ins_size = 3;

      break;
    case 0b011:
      switch ((ins >> 3) & 0b111) {
      case 0b000:
        mnemonic = JMP;
        flags |= SET_BIT(HAS_ADDR);
        ins_size = 3;

        break;
      case 0b001:
        break;
      case 0b010:
        mnemonic = OUT;
        flags |= SET_BIT(HAS_PORT);
        ins_size = 2;

        break;
      case 0b011:
        mnemonic = IN;
        flags |= SET_BIT(HAS_PORT);
        ins_size = 2;

        break;
      case 0b100:
        mnemonic = XTHL;

        break;
      case 0b101:
        mnemonic = XCHG;

        break;
      case 0b110:
        mnemonic = DI;

        break;
      case 0b111:
        mnemonic = EI;

        break;
      }

      break;
    case 0b100:
      mnemonic = C;
      flags |= SET_BIT(HAS_ADDR) | SET_BIT(HAS_COND);
      ins_size = 3;

      break;
    case 0b101:
      if (ins == 0b11001101) {
        mnemonic = CALL;
        flags |= SET_BIT(HAS_ADDR);
        ins_size = 3;
      } else {
        mnemonic = PUSH;
        flags |= SET_BIT(HAS_REG_PAIR);
      }

      break;
    case 0b110:
      switch ((ins >> 3) & 0b111) {
      case 0b000:
        mnemonic = ADI;

        break;
      case 0b001:
        mnemonic = ACI;

        break;
      case 0b010:
        mnemonic = SUI;

        break;
      case 0b011:
        mnemonic = SBI;

        break;
      case 0b100:
        mnemonic = ANI;

        break;
      case 0b101:
        mnemonic = XRI;

        break;
      case 0b110:
        mnemonic = ORI;

        break;
      case 0b111:
        mnemonic = CPI;

        break;
      }

      flags |= SET_BIT(HAS_IMM_8);
      ins_size = 2;

      break;
    case 0b111:
      mnemonic = RST;

      break;
    }

    break;
  default:
    printf("Unknown opcode `%04x'. Skipping.\n", ins);
    return 1;
  }

  printf(" [%*zx] %02x %s", field_width, ins_ptr, ins, mnemonics[mnemonic]);
  GET_BIT(flags, HAS_COND) ? printf("%s ", conditions[GET_COND(ins)]) : 0;

  putchar(' ');

  // DEST SRC
  GET_BIT(flags, HAS_DEST) ? printf("%s ", reg_names[GET_DEST(ins)]) : 0;
  GET_BIT(flags, HAS_SOURCE) ? printf("%s ", reg_names[GET_SOURCE(ins)]) : 0;

  // REG PAIR
  GET_BIT(flags, HAS_REG_PAIR) ? printf("%s ", reg_pairs[GET_REG_PAIR(ins)])
                               : 0;

  // ADDR
  GET_BIT(flags, HAS_ADDR)
  ? printf("%08x ", ins_buf[ins_ptr + 2] + ins_buf[ins_ptr + 1]) : 0;

  // IMMEDIATE values
  GET_BIT(flags, HAS_IMM_8) ? printf("%02x ", ins_buf[ins_ptr + 1]) : 0;
  GET_BIT(flags, HAS_IMM_16)
  ? printf("%04x ", ins_buf[ins_ptr + 2] + ins_buf[ins_ptr + 1]) : 0;

  // PORT
  GET_BIT(flags, HAS_PORT) ? printf("%02x", ins_buf[ins_ptr + 1]) : 0;

  putchar('\n');

  return ins_size;
}
