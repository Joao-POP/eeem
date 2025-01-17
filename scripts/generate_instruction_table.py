from pprint import pprint
from enum import Enum

class OperandType(Enum):
    DATA = 0
    ADDRESS = 1
    PORT = 2

def convert_to_c(operand_type):
    if operand_type == OperandType.DATA: return "Data"
    elif operand_type == OperandType.ADDRESS: return "Address"
    elif operand_type == OperandType.DATA: return "Port"

def permute(mnemonic, bit_pattern, masks, instruction_map, op1=None, op2=None):
    for mask in masks:
        instruction = bit_pattern + mask

        # Allow only HLT encoding
        if not instruction in instruction_map or instruction == 0b01110110:
            instruction_map[instruction] = (mnemonic, op1, op2)
        else:
            print(f"Warning: collision detected: instruction_map[instruction] = {instruction_map[instruction]}")
            print("Skipping...")

    return

def main():
    instruction_map = {}
    register_pairs = [
        0b00000000, # BC
        0b00010000, # DE
        0b00100000, # HL
        0b00110000, # SP
    ]
    destination_registers = [
        0b00111000, # A
        0b00000000, # B
        0b00001000, # C
        0b00010000, # D
        0b00011000, # E
        0b00100000, # H
        0b00101000, # L
        0b00110000, # M
    ]
    source_registers = [(dr >> 3) for dr in destination_registers]
    any_number = destination_registers
    condition = any_number

    # Move register to register
    for dr in destination_registers:
        permute("mov", 0b01000000, [sr + dr for sr in source_registers], instruction_map)

    # Move immediate to register
    permute("mvi", 0b00000110, destination_registers, instruction_map, op1=OperandType.DATA)
    
    # Load register pair immediate
    permute("lxi", 0b00000001, register_pairs, instruction_map, op1=OperandType.ADDRESS, op2=OperandType.ADDRESS)
    
    # Load/stora A from memory
    permute("lda", 0b00111010, [0], instruction_map, op1=OperandType.ADDRESS, op2=OperandType.ADDRESS)
    permute("sta", 0b00110010, [0], instruction_map, op1=OperandType.ADDRESS, op2=OperandType.ADDRESS)
    
    # Load/store HL from memory
    permute("lhld", 0b00101010, [0], instruction_map, op1=OperandType.ADDRESS, op2=OperandType.ADDRESS)
    permute("shld", 0b00100010, [0], instruction_map, op1=OperandType.ADDRESS, op2=OperandType.ADDRESS)
    
    # Load/store indirect through BE or DE only
    permute("ldax", 0b00001010, [register_pairs[0], register_pairs[1]], instruction_map, op1=OperandType.ADDRESS, op2=OperandType.ADDRESS)
    permute("stax", 0b00000010, [register_pairs[0], register_pairs[1]], instruction_map, op1=OperandType.ADDRESS, op2=OperandType.ADDRESS)
    
    # Swap DE and HL
    permute("xchg", 0b11101011, [0], instruction_map)
    
    # Arithmetic and flags
    permute("add", 0b10000000, source_registers, instruction_map)
    permute("adi", 0b11000110, [0], instruction_map, op1=OperandType.DATA)
    permute("adc", 0b10001000, source_registers, instruction_map)
    permute("aci", 0b11001110, [0], instruction_map, op1=OperandType.DATA)
    permute("sub", 0b10010000, source_registers, instruction_map)
    permute("sui", 0b11010110, [0], instruction_map, op1=OperandType.DATA)
    permute("sbb", 0b10011000, source_registers, instruction_map)
    permute("sbi", 0b11011110, [0], instruction_map, op1=OperandType.DATA)
    permute("inr", 0b00000100, destination_registers, instruction_map)
    permute("dcr", 0b00000101, destination_registers, instruction_map)
    permute("inx", 0b00000011, register_pairs, instruction_map)
    permute("dcx", 0b00001011, register_pairs, instruction_map)
    permute("dad", 0b00001001, register_pairs, instruction_map)
    permute("daa", 0b00100111, [0], instruction_map)
    permute("ana", 0b10100000, source_registers, instruction_map)
    permute("ani", 0b11100110, [0], instruction_map, op1=OperandType.DATA)
    permute("ora", 0b10110000, source_registers, instruction_map)
    permute("ori", 0b11110110, [0], instruction_map)
    permute("xra", 0b10101000, source_registers, instruction_map)
    permute("xri", 0b11101110, [0], instruction_map, op1=OperandType.DATA)
    permute("cmp", 0b10111000, source_registers, instruction_map)
    permute("cpi", 0b11111110, [0], instruction_map)
    permute("rlc", 0b00000111, [0], instruction_map)
    permute("rrc", 0b00001111, [0], instruction_map)
    permute("ral", 0b00010111, [0], instruction_map)
    permute("rar", 0b00011111, [0], instruction_map)
    permute("cma", 0b00101111, [0], instruction_map)
    permute("cmc", 0b00111111, [0], instruction_map)
    permute("stc", 0b00110111, [0], instruction_map)
    
    # Unconditional jump
    permute("jmp", 0b11000011, [0], instruction_map, op1=OperandType.ADDRESS, op2=OperandType.ADDRESS)
    
    # Conditional jump
    permute("jnz", 0b11000010, [0], instruction_map, op1=OperandType.ADDRESS, op2=OperandType.ADDRESS)
    permute("jz",  0b11001010, [0], instruction_map, op1=OperandType.ADDRESS, op2=OperandType.ADDRESS)
    permute("jnc", 0b11010010, [0], instruction_map, op1=OperandType.ADDRESS, op2=OperandType.ADDRESS)
    permute("jc",  0b11011010, [0], instruction_map, op1=OperandType.ADDRESS, op2=OperandType.ADDRESS)
    permute("jpo", 0b11100010, [0], instruction_map, op1=OperandType.ADDRESS, op2=OperandType.ADDRESS)
    permute("jpe", 0b11101010, [0], instruction_map, op1=OperandType.ADDRESS, op2=OperandType.ADDRESS)
    permute("jp",  0b11110010, [0], instruction_map, op1=OperandType.ADDRESS, op2=OperandType.ADDRESS)
    permute("jm",  0b11111010, [0], instruction_map, op1=OperandType.ADDRESS, op2=OperandType.ADDRESS)
    
    # Unconditional subroutine call
    permute("call", 0b11001101, [0], instruction_map, op1=OperandType.ADDRESS, op2=OperandType.ADDRESS)
    
    # Conditional subroutine call
    permute("cnz", 0b11000100, [0], instruction_map, op1=OperandType.ADDRESS, op2=OperandType.ADDRESS)
    permute("cz",  0b11001100, [0], instruction_map, op1=OperandType.ADDRESS, op2=OperandType.ADDRESS)
    permute("cnc", 0b11010100, [0], instruction_map, op1=OperandType.ADDRESS, op2=OperandType.ADDRESS)
    permute("cc",  0b11011100, [0], instruction_map, op1=OperandType.ADDRESS, op2=OperandType.ADDRESS)
    permute("cpo", 0b11100100, [0], instruction_map, op1=OperandType.ADDRESS, op2=OperandType.ADDRESS)
    permute("cpe", 0b11101100, [0], instruction_map, op1=OperandType.ADDRESS, op2=OperandType.ADDRESS)
    permute("cp",  0b11110100, [0], instruction_map, op1=OperandType.ADDRESS, op2=OperandType.ADDRESS)
    permute("cm",  0b11111100, [0], instruction_map, op1=OperandType.ADDRESS, op2=OperandType.ADDRESS)
    
    # Unconditional return from subroutine
    permute("ret", 0b11001001, [0], instruction_map)

    # Conditional return from subroutine
    permute("rst", 0b11000111, any_number, instruction_map)
    
    # Jump to address in HL
    permute("pchl", 0b11101001, [0], instruction_map)
    
    # Push/pop register pair to/from stack
    permute("push", 0b11000101, register_pairs, instruction_map)
    permute("pop",  0b11000001, register_pairs, instruction_map)
    
    # Swap HL with stack top
    permute("xhtl", 0b11100011, [0], instruction_map)
    
    # Set stack pointer to point to whatever is in HL
    permute("sphl", 0b11111001, [0], instruction_map)
    
    # Read/write input por into A
    permute("in", 0b11011011, [0], instruction_map, op1=OperandType.PORT)
    permute("out", 0b11010011, [0], instruction_map, op1=OperandType.PORT)

    # Enable/disable interrups
    permute("ei", 0b11111011, [0], instruction_map)
    permute("di", 0b11110011, [0], instruction_map)

    # Halt execution
    permute("hlt", 0b01110110, [0], instruction_map)

    current_instruction = 0
    previous_instruction = 0

    for instruction in sorted(instruction_map):
        current_instruction = instruction
        metadata = instruction_map[instruction]
        if (current_instruction - previous_instruction) > 1:
            print("{{\"nop\\0\"}, {None}, {None}},\n" * (current_instruction - previous_instruction - 1), end='')
        print(f"{{{{\"{metadata[0]}\\0\"}}, {{{convert_to_c(metadata[1])}}}, {{{convert_to_c(metadata[2])}}}}},")
        previous_instruction = current_instruction

    return

if __name__ == '__main__':
    main()
