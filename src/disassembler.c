#include "disassembler.h"

const struct Instruction instruction_table[256] = {
  {{"nop\0"}, {None}, {None}},
  {0}
};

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

uint8_t unwrap_dest(uint8_t const opcode) { return opcode >> 3 & 7; }
uint8_t unwrap_source(uint8_t const opcode) { return opcode & 7; }
uint8_t unwrap_rp(uint8_t const opcode) { return opcode >> 4 & 2; }
uint8_t unwrap_cond(uint8_t const opcode) { return unwrap_dest(opcode); }

void disassemble(struct Format *fmt, uint8_t *const ins_buf) {
  const uint8_t ins = ins_buf[fmt->location];
  uint8_t flags = 0;
  uint8_t ins_size = 1;
  uint8_t mnemonic = 0;

  // Mask the top 2 bits
  switch ((ins >> 6) & 2) {
  case 0:
    // The lower 3
    switch (ins & 7) {
    case 0:
      mnemonic = D_NOP;

      break;
    case 1:
      if ((ins >> 3) & 1) {
        mnemonic = D_DAD;
      } else {
        mnemonic = D_LXI;
        flags |= 1 << HasImm16;
        ins_size = 3;
      }

      flags |= 1 << HasRegPair;

      break;
    case 2:
      switch ((ins >> 3) & 7) {
      case 7:
        mnemonic = D_LDA;
        flags |= 1 << HasAddr;
        ins_size = 3;

        break;
      case 6:
        mnemonic = D_STA;
        flags |= 1 << HasAddr;
        ins_size = 3;

        break;
      case 5:
        mnemonic = D_LHLD;
        flags |= 1 << HasAddr;
        ins_size = 3;

        break;
      case 4:
        mnemonic = D_SHLD;
        flags |= 1 << HasAddr;
        ins_size = 3;

        break;
      default:
        if (ins & (1 << 3))
          mnemonic = D_LDAX;
        else
          mnemonic = D_STAX;
        flags |= 1 << HasRegPair;

        break;
      }

      break;
    case 3:
      if (ins & (1 << 3))
        mnemonic = D_DCX;
      else
        mnemonic = D_INX;
      flags |= 1 << HasRegPair;

      break;
    case 4:
      mnemonic = D_INR;
      flags |= 1 << HasDest;

      break;
    case 5:
      mnemonic = D_DCR;
      flags |= 1 << HasDest;

      break;
    case 6:
      mnemonic = D_MVI;
      flags |= 1 << HasDest | 1 << HasImm8;
      ins_size = 2;

      break;
    case 7:
      switch ((ins >> 3) & 7) {
      case 0:
        mnemonic = D_RLC;

        break;
      case 1:
        mnemonic = D_RRC;

        break;
      case 2:
        mnemonic = D_RAL;

        break;
      case 3:
        mnemonic = D_RAR;

        break;
      case 4:
        mnemonic = D_DAA;

        break;
      case 5:
        mnemonic = D_CMA;

        break;
      case 6:
        mnemonic = D_STC;

        break;
      case 7:
        mnemonic = D_CMC;

        break;
      }

      break;
    }

    break;
  case 1:
    if (ins == 118) {
      mnemonic = D_HLT;
    } else {
      mnemonic = D_MOV;
      flags |= 1 << HasSource | 1 << HasDest;
    }

    break;
  case 2:
    switch ((ins >> 3) & 7) {
    case 0:
      mnemonic = D_ADD;

      break;
    case 1:
      mnemonic = D_ADC;

      break;
    case 2:
      mnemonic = D_SUB;

      break;
    case 3:
      mnemonic = D_SBB;

      break;
    case 4:
      mnemonic = D_ANA;

      break;
    case 5:
      mnemonic = D_XRA;

      break;
    case 6:
      mnemonic = D_ORA;

      break;
    case 7:
      mnemonic = D_CMP;

      break;
    }

    flags |= 1 << HasSource;

    break;
  case 3:
    switch (ins & 7) {
    case 0:
      mnemonic = D_R;
      flags |= 1 << HasCond;

      break;
    case 1:
      if (ins == 201)
        mnemonic = D_RET;
      else if (ins == 233)
        mnemonic = D_PCHL;
      else if (ins == 249)
        mnemonic = D_SPHL;
      else {
        mnemonic = D_POP;
        flags |= 1 << HasRegPair;
      }

      break;
    case 2:
      mnemonic = D_J;
      flags |= 1 << HasAddr | 1 << HasCond;
      ins_size = 3;

      break;
    case 3:
      switch ((ins >> 3) & 7) {
      case 0:
        mnemonic = D_JMP;
        flags |= 1 << HasAddr;
        ins_size = 3;

        break;
      case 1:
        break;
      case 2:
        mnemonic = D_OUT;
        flags |= 1 << HasPort;
        ins_size = 2;

        break;
      case 3:
        mnemonic = D_IN;
        flags |= 1 << HasPort;
        ins_size = 2;

        break;
      case 4:
        mnemonic = D_XTHL;

        break;
      case 5:
        mnemonic = D_XCHG;

        break;
      case 6:
        mnemonic = D_DI;

        break;
      case 7:
        mnemonic = D_EI;

        break;
      }

      break;
    case 4:
      mnemonic = D_C;
      flags |= 1 << HasCond | 1 << HasAddr;
      ins_size = 3;

      break;
    case 5:
      if (ins == 205) {
        mnemonic = D_CALL;
        flags |= 1 << HasAddr;
        ins_size = 3;
      } else {
        mnemonic = D_PUSH;
        flags |= 1 << HasRegPair;
      }

      break;
    case 6:
      switch ((ins >> 3) & 7) {
      case 0:
        mnemonic = D_ADI;

        break;
      case 1:
        mnemonic = D_ACI;

        break;
      case 2:
        mnemonic = D_SUI;

        break;
      case 3:
        mnemonic = D_SBI;

        break;
      case 4:
        mnemonic = D_ANI;

        break;
      case 5:
        mnemonic = D_XRI;

        break;
      case 6:
        mnemonic = D_ORI;

        break;
      case 7:
        mnemonic = D_CPI;

        break;
      }

      flags |= 1 << HasImm8;
      ins_size = 2;

      break;
    case 7:
      mnemonic = D_RST;

      break;
    }

    break;
  }

  fmt->ins_size = ins_size;
  fmt->location += ins_size;
  fmt->flags = flags;
  fmt->mnemonic = mnemonic;
}

void format(struct Format *const fmt, uint8_t *const ins_buf) {
  uint8_t const opcode = ins_buf[fmt->location - fmt->ins_size];

  printf("[%0*zx] \x1B[2m%02x\x1B[0m %s", fmt->location_width,
         fmt->location - fmt->ins_size, opcode, mnemonics[fmt->mnemonic]);

  if (fmt->flags >> HasCond & 1)
    printf("\x1B[1;33m%s\x1B[0m ", conditions[unwrap_cond(opcode)]);

  putchar(' ');

  if (fmt->flags >> HasDest & 1)
    printf("%s ", reg_names[unwrap_dest(opcode)]);

  if (fmt->flags >> HasSource & 1)
    printf("%s ", reg_names[unwrap_source(opcode)]);

  if (fmt->flags >> HasRegPair & 1)
    printf("%s ", reg_pairs[unwrap_rp(opcode)]);

  if (fmt->flags >> HasAddr & 1)
    printf("$%02x%02x ", ins_buf[(fmt->location - fmt->ins_size) + 2],
           ins_buf[(fmt->location - fmt->ins_size) + 1]);

  if (fmt->flags >> HasImm8 & 1)
    printf("#$%02x ", ins_buf[(fmt->location - fmt->ins_size) + 1]);

  if (fmt->flags >> HasImm16 & 1)
    printf("#$%02x%02x ", ins_buf[(fmt->location - fmt->ins_size) + 2],
           ins_buf[fmt->location - fmt->ins_size + 1]);

  if (fmt->flags >> HasPort & 1)
    printf("$%02x", ins_buf[(fmt->location - fmt->ins_size) + 1]);

  putchar('\n');
}
