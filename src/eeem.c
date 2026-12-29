/* EEEm  Copyright (C) 2026  João Pedro Alves Pinto
 * This program comes with ABSOLUTELY NO WARRANTY. This is
 * free software, and you are welcome to redistribute it
 * under certain conditions; for details, see LICENSE file.
 */

#include "eeem.h"
#include "8080.h"
#include "logs.h"
#include "t_commands.h"

#define DEBUG 1
#define INJECT_INSTRUCTION_FETCH_COMMAND_SEQUENCE(cmd_seq)                                                                     \
    cmd_seq[0] |= 1 << SetTStateT1 | 1 << OutputPC | 1 << OutputStatus | 1 << SetStatusToInstructionFetch; \
    cmd_seq[1] |= 1 << SetTStateT2 | 1 << IncrementPC;                                                               \
    cmd_seq[2] |= 1 << SetTStateT3 | 1 << ReadByteToTMP;

enum EEEm_Error populate_command_sequence(
    uint32_t instruction,
    uint64_t command_sequence[EEEM_TCOMMAND_SEQUENCE_MAX_LEN])
{
    switch (instruction) {
    case MVI_A:
        command_sequence[3] = 1 << SetTStateT4 | 1 << WaitForInternals;
        command_sequence[4] = 1 << SetTStateT1 | 1 << OutputPC | 1 << OutputStatus | 1 << SetStatusToMemoryRead;
        command_sequence[5] = 1 << SetTStateT2 | 1 << IncrementPC | 1 << StoreByte;
        command_sequence[6] = 1 << SetTStateT3 | 1 << LoadAWithByte | 1 << ShiftHead;
        break;
    case ADI:
        command_sequence[3] = 1 << SetTStateT4 | 1 << StoreAInACT;
        command_sequence[4] = 1 << SetTStateT1 | 1 << OutputPC | 1 << OutputStatus | 1 << SetStatusToMemoryRead;
        command_sequence[5] = 1 << SetTStateT2 | 1 << IncrementPC | 1 << StoreByte;
        command_sequence[6] = 1 << SetTStateT3 | 1 << LoadTMPWithByte | 1 << ShiftHead;
        // command_sequence[7] ignored
        command_sequence[8] = 1 << SetTStateT2 | 1 << SumACTWithTMPAndWriteToA;
        break;
    case NOP:
        command_sequence[3] = 1 << SetTStateT4 | 1 << ShiftHead;
        break;
    default:
        return EEEm_UnknownInstruction;
    }

    return EEEm_Success;
}

void configure_base_T_states(struct CommandSequence cs) {
    // Init T1 operations.
    {
        uint8_t* T1 = cs.stacks[0];
        T1[0] = OutputPC;
        T1[1] = SetStatusToInstructionFetch;
        T1[2] = OutputStatus;
        T1[3] = SetTStateT1;
    }

    // Init T2.
    {
        uint8_t* T2 = cs.stacks[1];
        T2[0] = IncrementPC;
        T2[1] = SetTStateT2;
    }

    // Init T3.
    {
        uint8_t* T3 = cs.stacks[2];
        T3[0] = ReadByteToTMP;
        T3[1] = SetTStateT3;
    }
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

    // Initialize command sequence stacks to all zeroes.
    for (int i = 0; i < state->cs.count; i++) {
        for (int j = 0; j < state->cs.stack_length; j++) {
            state->cs.stacks[i][j] = 0;
        }
    }

    state->cs.index = 0;
    configure_base_T_states(state->cs);

    return EEEm_Success;
}

// Transports all instructions from the current index onwards to the start of
// the command sequence.
void shift_head(struct CommandSequence cs) {
    configure_base_T_states(cs);

    for (int i = 0; i < cs.count - cs.index; i++) {
        uint8_t command;

        while ((command = pop(cs.stacks[cs.index + i])))
            push(cs.stacks[i], command);
    }
}

enum EEEm_Error EEEm_step(struct EEEm_State* state)
{
    enum TCommand cmd = state->command_sequence[state->command_index];
    state->command_index += 1;

    if (cmd & 1 << SetTStateT1) {
        state->t_state = EEEm_T1;
    } else if (cmd & 1 << SetTStateT2) {
        state->t_state = EEEm_T2;
    } else if (cmd & 1 << SetTStateT3) {
        state->t_state = EEEm_T3;
    } else if (cmd & 1 << SetTStateT4) {
        state->t_state = EEEm_T4;
    } else if (cmd & 1 << SetTStateT5) {
        state->t_state = EEEm_T5;
    }

    if (cmd & 1 << SetStatusToInstructionFetch) {
        state->status_word = EEEm_InstructionFetch;
    } else if (cmd & 1 << SetStatusToMemoryRead) {
        state->status_word = EEEm_MemoryRead;
    } else if (cmd & 1 << SetStatusToMemoryWrite) {
        state->status_word = EEEm_MemoryWrite;
    } else if (cmd & 1 << SetStatusToStackRead) {
        state->status_word = EEEm_StackRead;
    } else if (cmd & 1 << SetStatusToStackWrite) {
        state->status_word = EEEm_StackWrite;
    } else if (cmd & 1 << SetStatusToInputRead) {
        state->status_word = EEEm_InputRead;
    } else if (cmd & (uint64_t)1 << SetStatusToOutputWrite) {
        state->status_word = EEEm_OutputWrite;
    } else if (cmd & (uint64_t)1 << SetStatusToInterruptAcknowledge) {
        state->status_word = EEEm_InterruptAcknowledge;
    } else if (cmd & (uint64_t)1 << SetStatusToHaltAcknowledge) {
        state->status_word = EEEm_HaltAcknowledge;
    } else if (cmd & (uint64_t)1 << SetStatusToInterruptAcknowledgeWhileHalt) {
        state->status_word = EEEm_InterruptAcknowledgeWhileHalt;
    }

    if (cmd & 1 << WaitForInternals) {
        log_message("Wait for internals.", Info);
        return EEEm_Success;
    }

    if (cmd & 1 << OutputPC) {
        state->pins.address_bus = state->regs.PC;
    }

    if (cmd & 1 << IncrementPC) {
        state->regs.PC += 1;
    }

    // This is where instructions are interpreted.
    if (cmd & 1 << ReadByteToTMP) {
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

        log_message("Populated command list:", Info);
        dump_array(state->command_sequence, 18);
    }

    if (cmd & 1 << StoreByte) {
        state->pins.data_bus = state->ram_block[state->pins.address_bus];
        state->that_one_byte = state->pins.data_bus;
    }

    if (cmd & 1 << LoadTMPWithByte) {
        state->regs.TMP = state->that_one_byte;
    } else if (cmd & 1 << LoadBWithByte) {
        state->regs.B = state->that_one_byte;
    } else if (cmd & 1 << LoadCWithByte) {
        state->regs.C = state->that_one_byte;
    } else if (cmd & 1 << LoadDWithByte) {
        state->regs.D = state->that_one_byte;
    } else if (cmd & 1 << LoadEWithByte) {
        state->regs.E = state->that_one_byte;
    } else if (cmd & 1 << LoadHWithByte) {
        state->regs.H = state->that_one_byte;
    } else if (cmd & 1 << LoadLWithByte) {
        state->regs.L = state->that_one_byte;
    } else if (cmd & 1 << LoadWWithByte) {
        state->regs.W = state->that_one_byte;
    } else if (cmd & 1 << LoadZWithByte) {
        state->regs.Z = state->that_one_byte;
    } else if (cmd & 1 << LoadAWithByte) {
        state->regs.A = state->that_one_byte;
    }

    if (cmd & 1 << SumACTWithTMPAndWriteToA) {
        state->regs.A = state->regs.TMP + state->regs.ACT;
    }

    if (cmd & 1 << OutputStatus) {
        state->pins.data_bus = state->status_word;
    }

    if (cmd & 1 << StoreAInACT) {
        state->regs.ACT = state->regs.A;
    }

    if (cmd & 1 << ShiftHead) {
        log_message("Shifting head.", Info);

        shift_head(state->cs);
    }

    return EEEm_Success;
}

enum EEEm_Error EEEm_mstep(struct EEEm_State* state) { return EEEm_Success; }

enum EEEm_Error EEEm_istep(struct EEEm_State* state) { return EEEm_Success; }
