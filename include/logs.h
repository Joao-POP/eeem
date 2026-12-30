// EEEm  Copyright (C) 2026  João Pedro Alves Pinto
// This program comes with ABSOLUTELY NO WARRANTY. This is
// free software, and you are welcome to redistribute it
// under certain conditions; for details, see LICENSE file.
//
// ----------------------------------------------------------------------------
// File: logs.h
// ----------------------------------------------------------------------------
//
// This file has some logging utilities. It has functions for emitting messages
// with different warning levels.

#ifndef _EEEM_LOGS_H_
#define _EEEM_LOGS_H_

#include <stdint.h>
#include <stdio.h>

enum LogLevel {
    Info,
    Warn,
    Error,
    Fatal
};

// log_message()
//
// This procedure can print a `message` to `stderr`, with a prefixed warning
// level enumerated in `LogLevel`.
void log_message(char const* const message, enum LogLevel level)
{
    switch (level) {
    case Info:
        fprintf(stderr, "[INFO] %s.\n", message);
        break;
    case Warn:
        fprintf(stderr, "[WARN] %s.\n", message);
        break;
    case Error:
        fprintf(stderr, "[ERROR] %s.\n", message);
        break;
    case Fatal:
        fprintf(stderr, "[FATAL] %s.\n", message);
        break;
    default:
        fprintf(stderr, "[FATAL] Unknown log level. Yeet yourself from a bridge.\n");
        log_message(message, Info);
    }
}

// dump_array()
//
// This procedure dumps a uint64_t array to `stderr` as a hex dump.
//
// TODO: Convert this to use EEEm_Array.
void dump_array(uint64_t* array, size_t array_length)
{
    for (int i = 0; i < array_length; i++) {
        fprintf(stderr, "\t%.16lx\n", array[i]);
    }
}

#endif // _EEEM_LOGS_H_
