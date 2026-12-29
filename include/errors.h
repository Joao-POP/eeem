#ifndef _EEEM_ERROR_H_
#define _EEEM_ERROR_H_

enum EEEm_Error {
    EEEm_Success = 0,
    EEEm_UnknownInstruction,
    EEEm_UnknownTState,
    EEEm_UnknownMachineCycle,
    EEEm_FailedToAllocRamBlock = 127,
};

#endif // _EEEM_ERROR_H_
