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
    EEEm_Success,
    EEEm_UnknownInstruction,
    EEEm_UnknownTState,
    EEEm_UnknownMachineCycle,
    EEEm_FailedToAllocRamBlock,
    EEEm_FailedAllocation,
};

#endif // _EEEM_ERRORS_H_
