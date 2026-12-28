#ifndef _EEEM_T_COMMAND_H_
#define _EEEM_T_COMMAND_H_

enum TCommand {
    // Some conventions:
    // 1. Stick to verb + object.
    // 2. Reads are immediate and its results used on the same cycle.
    // 3. Stores are used across cycles.
    OutputPC = 1,
    IncrementPC,
    ReadByteToTMP,
    WaitForInternals, // Essentially NOP.
    StoreByte,
    LoadTMPWithByte,
    LoadBWithByte,
    LoadCWithByte,
    LoadDWithByte,
    LoadEWithByte,
    LoadHWithByte,
    LoadLWithByte,
    LoadWWithByte,
    LoadZWithByte,
    LoadAWithByte,
    LoadACTWithByte,
    SumACTWithTMPAndWriteToA,
    OutputStatus,
    StoreAInACT,
    ShiftHead, // Denotes start of another instruction.

    // Informational T state bits.
    SetTStateT1,
    SetTStateT2,
    SetTStateT3,
    SetTStateT4,
    SetTStateT5,
    // Tw  fake state

    // Set status.
    SetStatusToInstructionFetch,
    SetStatusToMemoryRead,
    SetStatusToMemoryWrite,
    SetStatusToStackRead,
    SetStatusToStackWrite,
    SetStatusToInputRead,
    SetStatusToOutputWrite,
    SetStatusToInterruptAcknowledge,
    SetStatusToHaltAcknowledge,
    SetStatusToInterruptAcknowledgeWhileHalt,
};

#endif // _EEEM_T_COMMAND_H_
