// EEEm  Copyright (C) 2026  João Pedro Alves Pinto
// This program comes with ABSOLUTELY NO WARRANTY. This is
// free software, and you are welcome to redistribute it
// under certain conditions; for details, see LICENSE file.
//
// ----------------------------------------------------------------------------
// File: eeem.h
// ----------------------------------------------------------------------------
//
// This header defines the API used to create emulator states, as well as the
// VM contents itself.

#ifndef _EEEM_H_
#define _EEEM_H_

#include "types.h"

// EEEm_create_state()
//
// Constructs an EEEm state with the desired configuration for emulating some
// target system. It should be used in conjunction with the target system's
// configuration builder, although you can build the config yourself.
//
// Example:
//
//      struct EEEm_Config config = EEEm_create_ee_config();
//      struct EEEm_Result result = EEEm_create_state(config);
struct EEEm_Result EEEm_create_state(struct EEEm_Config config);

#endif // _EEEM_H_
