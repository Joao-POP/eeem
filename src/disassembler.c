#include "disassembler.h"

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

uint8_t unwrap_dest(uint8_t const opcode) { return opcode >> 3 & 0b111; }
uint8_t unwrap_source(uint8_t const opcode) { return opcode & 0b111; }
uint8_t unwrap_rp(uint8_t const opcode) { return opcode >> 4 & 0b11; }
uint8_t unwrap_cond(uint8_t const opcode) { return unwrap_dest(opcode); }

void disassemble(struct Format *fmt, uint8_t *const ins_buf) {
  const uint8_t ins = ins_buf[fmt->location];
  uint8_t flags = 0;
  uint8_t ins_size = 1;
  uint8_t mnemonic = 0;

  // Mask the top 2 bits
  switch ((ins >> 6) & 0b11) {
  case 0b00:
    // The lower 3
    switch (ins & 0b111) {
    case 0b000:
      mnemonic = D_NOP;

      break;
    case 0b001:
      if ((ins >> 3) & 1) {
        mnemonic = D_DAD;
      } else {
        mnemonic = D_LXI;
        flags |= 1 << HasImm16;
        ins_size = 3;
      }

      flags |= 1 << HasRegPair;

      break;
    case 0b010:
      switch ((ins >> 3) & 0b111) {
      case 0b111:
        mnemonic = D_LDA;
        flags |= 1 << HasAddr;
        ins_size = 3;

        break;
      case 0b110:
        mnemonic = D_STA;
        flags |= 1 << HasAddr;
        ins_size = 3;

        break;
      case 0b101:
        mnemonic = D_LHLD;
        flags |= 1 << HasAddr;
        ins_size = 3;

        break;
      case 0b100:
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
    case 0b011:
      if (ins & (1 << 3))
        mnemonic = D_DCX;
      else
        mnemonic = D_INX;
      flags |= 1 << HasRegPair;

      break;
    case 0b100:
      mnemonic = D_INR;
      flags |= 1 << HasDest;

      break;
    case 0b101:
      mnemonic = D_DCR;
      flags |= 1 << HasDest;

      break;
    case 0b110:
      mnemonic = D_MVI;
      flags |= 1 << HasDest | 1 << HasImm8;
      ins_size = 2;

      break;
    case 0b111:
      switch ((ins >> 3) & 0b111) {
      case 0b000:
        mnemonic = D_RLC;

        break;
      case 0b001:
        mnemonic = D_RRC;

        break;
      case 0b010:
        mnemonic = D_RAL;

        break;
      case 0b011:
        mnemonic = D_RAR;

        break;
      case 0b100:
        mnemonic = D_DAA;

        break;
      case 0b101:
        mnemonic = D_CMA;

        break;
      case 0b110:
        mnemonic = D_STC;

        break;
      case 0b111:
        mnemonic = D_CMC;

        break;
      }

      break;
    }

    break;
  case 0b01:
    if (ins == 0b01110110) {
      mnemonic = D_HLT;
    } else {
      mnemonic = D_MOV;
      flags |= 1 << HasSource | 1 << HasDest;
    }

    break;
  case 0b10:
    switch ((ins >> 3) & 0b111) {
    case 0b000:
      mnemonic = D_ADD;

      break;
    case 0b001:
      mnemonic = D_ADC;

      break;
    case 0b010:
      mnemonic = D_SUB;

      break;
    case 0b011:
      mnemonic = D_SBB;

      break;
    case 0b100:
      mnemonic = D_ANA;

      break;
    case 0b101:
      mnemonic = D_XRA;

      break;
    case 0b110:
      mnemonic = D_ORA;

      break;
    case 0b111:
      mnemonic = D_CMP;

      break;
    }

    flags |= 1 << HasSource;

    break;
  case 0b11:
    switch (ins & 0b111) {
    case 0b000:
      mnemonic = D_R;
      flags |= 1 << HasCond;

      break;
    case 0b001:
      if (ins == 0b11001001)
        mnemonic = D_RET;
      else if (ins == 0b11101001)
        mnemonic = D_PCHL;
      else if (ins == 0b11111001)
        mnemonic = D_SPHL;
      else {
        mnemonic = D_POP;
        flags |= 1 << HasRegPair;
      }

      break;
    case 0b010:
      mnemonic = D_J;
      flags |= 1 << HasAddr | 1 << HasCond;
      ins_size = 3;

      break;
    case 0b011:
      switch ((ins >> 3) & 0b111) {
      case 0b000:
        mnemonic = D_JMP;
        flags |= 1 << HasAddr;
        ins_size = 3;

        break;
      case 0b001:
        break;
      case 0b010:
        mnemonic = D_OUT;
        flags |= 1 << HasPort;
        ins_size = 2;

        break;
      case 0b011:
        mnemonic = D_IN;
        flags |= 1 << HasPort;
        ins_size = 2;

        break;
      case 0b100:
        mnemonic = D_XTHL;

        break;
      case 0b101:
        mnemonic = D_XCHG;

        break;
      case 0b110:
        mnemonic = D_DI;

        break;
      case 0b111:
        mnemonic = D_EI;

        break;
      }

      break;
    case 0b100:
      mnemonic = D_C;
      flags |= 1 << HasCond | 1 << HasAddr;
      ins_size = 3;

      break;
    case 0b101:
      if (ins == 0b11001101) {
        mnemonic = D_CALL;
        flags |= 1 << HasAddr;
        ins_size = 3;
      } else {
        mnemonic = D_PUSH;
        flags |= 1 << HasRegPair;
      }

      break;
    case 0b110:
      switch ((ins >> 3) & 0b111) {
      case 0b000:
        mnemonic = D_ADI;

        break;
      case 0b001:
        mnemonic = D_ACI;

        break;
      case 0b010:
        mnemonic = D_SUI;

        break;
      case 0b011:
        mnemonic = D_SBI;

        break;
      case 0b100:
        mnemonic = D_ANI;

        break;
      case 0b101:
        mnemonic = D_XRI;

        break;
      case 0b110:
        mnemonic = D_ORI;

        break;
      case 0b111:
        mnemonic = D_CPI;

        break;
      }

      flags |= 1 << HasImm8;
      ins_size = 2;

      break;
    case 0b111:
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
