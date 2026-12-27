/* EEEm  Copyright (C) 2026  João Pedro Alves Pinto
 * This program comes with ABSOLUTELY NO WARRANTY. This is
 * free software, and you are welcome to redistribute it
 * under certain conditions; for details, see LICENSE file.
 */

#include "eeem.h"
#include "8080.h"

#define DEBUG 1
#define INJECT_INSTRUCTION_FETCH_COMMAND_SEQUENCE(cmd_seq)                                                                     \
    cmd_seq[0] |= 1 << EEEm_SetTStateT1 | 1 << EEEm_OutputPC | 1 << EEEm_OutputStatus | 1 << EEEm_SetStatusToInstructionFetch; \
    cmd_seq[1] |= 1 << EEEm_SetTStateT2 | 1 << EEEm_IncrementPC;                                                               \
    cmd_seq[2] |= 1 << EEEm_SetTStateT3 | 1 << EEEm_ReadByteToTMP;

enum EEEm_Error populate_command_sequence(
    uint32_t instruction,
    uint64_t command_sequence[EEEM_TCOMMAND_SEQUENCE_MAX_LEN])
{
    // clang-format off
  switch (instruction) {
  case MVI_A:
    command_sequence[3] = 1 << EEEm_SetTStateT4 | 1 << EEEm_WaitForInternals;
    command_sequence[4] = 1 << EEEm_SetTStateT1 | 1 << EEEm_OutputPC         | 1 << EEEm_OutputStatus | 1 << EEEm_SetStatusToMemoryRead;
    command_sequence[5] = 1 << EEEm_SetTStateT2 | 1 << EEEm_IncrementPC      | 1 << EEEm_StoreByte;
    command_sequence[6] = 1 << EEEm_SetTStateT3 | 1 << EEEm_LoadAWithByte    | 1 << EEEm_ShiftHead;
    break;
  case ADI:
    command_sequence[3] = 1 << EEEm_SetTStateT4 | 1 << EEEm_StoreAInACT;
    command_sequence[4] = 1 << EEEm_SetTStateT1 | 1 << EEEm_OutputPC         | 1 << EEEm_OutputStatus | 1 << EEEm_SetStatusToMemoryRead;
    command_sequence[5] = 1 << EEEm_SetTStateT2 | 1 << EEEm_IncrementPC      | 1 << EEEm_StoreByte;
    command_sequence[6] = 1 << EEEm_SetTStateT3 | 1 << EEEm_LoadTMPWithByte  | 1 << EEEm_ShiftHead;
    //command_sequence[7] ignored
    command_sequence[8] = 1 << EEEm_SetTStateT2 | 1 << EEEm_SumACTWithTMPAndWriteToA;
    break;
  case NOP:
    command_sequence[3] = 1 << EEEm_SetTStateT4 | 1 << EEEm_ShiftHead;
    break;
  default:
    return EEEm_UnknownInstruction;
  }
    // clang-format on

    return EEEm_Success;
}

// Allocate RAM and resources at runtime.
enum EEEm_Error EEEm_setup(struct EEEm_Config config,
    struct EEEm_State* state)
{
    {
        uint8_t* ram_block = malloc(sizeof(uint8_t[config.ram_size]));

        if (ram_block == NULL) {
            return EEEm_FailedToAllocRamBlock;
        }

        state->ram_block = ram_block;
    }

    {
        struct EEEm_RegisterFile regs = { 0 };

        state->regs = regs;
    }

    {
        struct EEEm_PinLevel pins = {
            .READY = true,
            .HOLD = false,
            .INT = false,
            .RESET = false,
            .data_bus = 0,
            .nWR = true,
            .address_bus = 0,
        };

        state->pins = pins;
    }

    state->current_clock_pulse = 0;
    state->status_word = EEEm_InstructionFetch;
    for (int i = 0; i < EEEM_TCOMMAND_SEQUENCE_MAX_LEN; i += 1) {
        state->command_sequence[i] = 0;
    }
#if DEBUG
    fprintf(stderr, "Ini command list: ");
    for (int i = 0; i < EEEM_TCOMMAND_SEQUENCE_MAX_LEN; i += 1) {
        fprintf(stderr, "%.16lx ", state->command_sequence[i]);
    }
    fprintf(stderr, "\n");
#endif
    INJECT_INSTRUCTION_FETCH_COMMAND_SEQUENCE(state->command_sequence);
    state->command_index = 0;

    return EEEm_Success;
}

/* This function acts as a command sequencer and reader, executing state
 * changes and creating new commands when requested.
 */
enum EEEm_Error EEEm_step(struct EEEm_State* state)
{
    /* Summary of T state actions:
     * - T1: Sets address bus with memory address and sends status info through
     * data bus.
     * - T2: Sample READY and HOLD.
     * - Tw: Optionally wait until READY is high or keeps waiting if HALTed.
     * - T3: Reads from or writes to data bus.
     * - T4 and T5: May be skipped. Needed for specific instructions. */

    enum EEEm_TCommand cmd = state->command_sequence[state->command_index];
    state->command_index += 1;

    if (cmd & 1 << EEEm_SetTStateT1) {
        state->t_state = EEEm_T1;
    } else if (cmd & 1 << EEEm_SetTStateT2) {
        state->t_state = EEEm_T2;
    } else if (cmd & 1 << EEEm_SetTStateT3) {
        state->t_state = EEEm_T3;
    } else if (cmd & 1 << EEEm_SetTStateT4) {
        state->t_state = EEEm_T4;
    } else if (cmd & 1 << EEEm_SetTStateT5) {
        state->t_state = EEEm_T5;
    }

    if (cmd & 1 << EEEm_SetStatusToInstructionFetch) {
        state->status_word = EEEm_InstructionFetch;
    } else if (cmd & 1 << EEEm_SetStatusToMemoryRead) {
        state->status_word = EEEm_MemoryRead;
    } else if (cmd & 1 << EEEm_SetStatusToMemoryWrite) {
        state->status_word = EEEm_MemoryWrite;
    } else if (cmd & 1 << EEEm_SetStatusToStackRead) {
        state->status_word = EEEm_StackRead;
    } else if (cmd & 1 << EEEm_SetStatusToStackWrite) {
        state->status_word = EEEm_StackWrite;
    } else if (cmd & 1 << EEEm_SetStatusToInputRead) {
        state->status_word = EEEm_InputRead;
    } else if (cmd & (uint64_t)1 << EEEm_SetStatusToOutputWrite) {
        state->status_word = EEEm_OutputWrite;
    } else if (cmd & (uint64_t)1 << EEEm_SetStatusToInterruptAcknowledge) {
        state->status_word = EEEm_InterruptAcknowledge;
    } else if (cmd & (uint64_t)1 << EEEm_SetStatusToHaltAcknowledge) {
        state->status_word = EEEm_HaltAcknowledge;
    } else if (cmd & (uint64_t)1 << EEEm_SetStatusToInterruptAcknowledgeWhileHalt) {
        state->status_word = EEEm_InterruptAcknowledgeWhileHalt;
    }

    if (cmd & 1 << EEEm_WaitForInternals) {
#if DEBUG
        fprintf(stderr, "Wait for internals.\n");
#endif
        return EEEm_Success;
    }

    if (cmd & 1 << EEEm_OutputPC) {
        state->pins.address_bus = state->regs.PC;
    }

    if (cmd & 1 << EEEm_IncrementPC) {
        state->regs.PC += 1;
    }

    // This is where instructions are interpreted.
    if (cmd & 1 << EEEm_ReadByteToTMP) {
        state->regs.TMP = state->ram_block[state->pins.address_bus];
        uint64_t command_sequence[EEEM_TCOMMAND_SEQUENCE_MAX_LEN] = { 0 };

        {
            enum EEEm_Error status = populate_command_sequence(state->regs.TMP, command_sequence);

            if (status != EEEm_Success) {
                return status;
            }
        }

        for (int i = 0; i < EEEM_TCOMMAND_SEQUENCE_MAX_LEN; ++i) {
            state->command_sequence[i] |= command_sequence[i];
        }

#if DEBUG
        fprintf(stderr, "Pop command list: ");
        for (int i = 0; i < EEEM_TCOMMAND_SEQUENCE_MAX_LEN; i += 1) {
            fprintf(stderr, "%.16lx ", state->command_sequence[i]);
        }
        fprintf(stderr, "\n");
#endif
    }

    if (cmd & 1 << EEEm_StoreByte) {
        state->pins.data_bus = state->ram_block[state->pins.address_bus];
        state->that_one_byte = state->pins.data_bus;
    }

    if (cmd & 1 << EEEm_LoadTMPWithByte) {
        state->regs.TMP = state->that_one_byte;
    } else if (cmd & 1 << EEEm_LoadBWithByte) {
        state->regs.B = state->that_one_byte;
    } else if (cmd & 1 << EEEm_LoadCWithByte) {
        state->regs.C = state->that_one_byte;
    } else if (cmd & 1 << EEEm_LoadDWithByte) {
        state->regs.D = state->that_one_byte;
    } else if (cmd & 1 << EEEm_LoadEWithByte) {
        state->regs.E = state->that_one_byte;
    } else if (cmd & 1 << EEEm_LoadHWithByte) {
        state->regs.H = state->that_one_byte;
    } else if (cmd & 1 << EEEm_LoadLWithByte) {
        state->regs.L = state->that_one_byte;
    } else if (cmd & 1 << EEEm_LoadWWithByte) {
        state->regs.W = state->that_one_byte;
    } else if (cmd & 1 << EEEm_LoadZWithByte) {
        state->regs.Z = state->that_one_byte;
    } else if (cmd & 1 << EEEm_LoadAWithByte) {
        state->regs.A = state->that_one_byte;
    }

    if (cmd & 1 << EEEm_SumACTWithTMPAndWriteToA) {
        state->regs.A = state->regs.TMP + state->regs.ACT;
    }

    if (cmd & 1 << EEEm_OutputStatus) {
        state->pins.data_bus = state->status_word;
    }

    if (cmd & 1 << EEEm_StoreAInACT) {
        state->regs.ACT = state->regs.A;
    }

    if (cmd & 1 << EEEm_ShiftHead) {
#if DEBUG
        fprintf(stderr, "Shifting head.\nOld command list: ");
        for (int i = 0; i < EEEM_TCOMMAND_SEQUENCE_MAX_LEN; i += 1) {
            fprintf(stderr, "%.16lx ", state->command_sequence[i]);
        }
        fprintf(stderr, "\n");
#endif
        // Copy all command words to the start of the list.
        int j = 0;
        for (int i = state->command_index;
            i < EEEM_TCOMMAND_SEQUENCE_MAX_LEN - state->command_index; ++i) {
            state->command_sequence[j] = state->command_sequence[i];
            j += 1;
        }
        INJECT_INSTRUCTION_FETCH_COMMAND_SEQUENCE(state->command_sequence);
        state->command_index = 0;
#if DEBUG
        fprintf(stderr, "New command list: ");
        for (int i = 0; i < EEEM_TCOMMAND_SEQUENCE_MAX_LEN; i += 1) {
            fprintf(stderr, "%.16lx ", state->command_sequence[i]);
        }
        fprintf(stderr, "\n");
#endif
    }

    return EEEm_Success;
}

enum EEEm_Error EEEm_mstep(struct EEEm_State* state) { return EEEm_Success; }

enum EEEm_Error EEEm_istep(struct EEEm_State* state) { return EEEm_Success; }

enum EEEm_Error EEEm_next_event(struct EEEm_State* state)
{
    return EEEm_Success;
}
