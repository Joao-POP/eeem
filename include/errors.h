// EEEm  Copyright (C) 2026  João Pedro Alves Pinto
// This program comes with ABSOLUTELY NO WARRANTY. This is
// free software, and you are welcome to redistribute it
// under certain conditions; for details, see LICENSE file.
//
// ----------------------------------------------------------------------------
// File: errors.h
// ----------------------------------------------------------------------------
//
// This header lists all errors that all functions can emit, either in VM state
// or normal state.

#ifndef _EEEM_ERRORS_H_
#define _EEEM_ERRORS_H_

enum EEEm_Error {
    EEEm_Success = 0,
    EEEm_UnknownInstruction = 10,
    EEEm_UnknownTState = 20,
    EEEm_UnknownMachineCycle = 30,
    EEEm_FailedToAllocRamBlock = 40,
    EEEm_FailedAllocation = 50,
    EEEm_IndexOutOfBounds = 60,
};

#endif // _EEEM_ERRORS_H_
