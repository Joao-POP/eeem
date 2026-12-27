/* EEEm  Copyright (C) 2026  João Pedro Alves Pinto
 * This program comes with ABSOLUTELY NO WARRANTY. This is
 * free software, and you are welcome to redistribute it
 * under certain conditions; for details, see LICENSE file.
 */

#ifndef EEEM_8080_H
#define EEEM_8080_H

enum EEEm_8080_Instruction {
    MVI_A = 0x3e,
    ADI = 0xc6,
    NOP = 0x00,
    RLC = 0x07,
    RRC = 0x0f,
    RAL = 0x17,
    RAR = 0x1f,
    SHLD = 0x22,
    DAA = 0x27,
    LHLD = 0x2a,
    CMA = 0x2f,
    STA = 0x32,
    STC = 0x37,
    LDA = 0x3a,
    CMC = 0x3f,
    HLT = 0x76,
    JMP = 0xc3,
    RET = 0xc9,
    CALL = 0xcd,
    OUT = 0xd3,
    IN = 0xdb,
    XTHL = 0xe3,
    PCHL = 0xe9,
    XCHG = 0xeb,
    DI = 0xf3,
    SPHL = 0xf9,
    EI = 0xfb,
    LXI = 0x01,
    STAX = 0x02,
    INX = 0x03,
    INR = 0x04,
    DCR = 0x05,
    MVI = 0x06,
    DAD = 0x09,
    LDAX = 0x0a,
    DCX = 0x0b,
    R = 0x00,
    POP = 0x01,
    J = 0x02,
    __C = 0x04,
    PUSH = 0x05,
    RST = 0x07,
};

#endif // EEEM_8080_H
