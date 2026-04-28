# CPU Instruction Simulator

A C++ implementation of a simple virtual CPU machine that can load, decode, and execute custom instruction sets. This project demonstrates fundamental computer architecture concepts including instruction decoding, register management, and memory operations.

## Features

- **Virtual CPU Architecture**: 16 registers and 16×16 byte memory space
- **Instruction Decoding**: Support for multiple instruction types (load, store, register operations, branching)
- **Interactive Debugger**: Step-through execution with real-time register and memory inspection
- **File-based Program Loading**: Load compiled instruction sets from text files
- **Hexadecimal Output**: Native hex representation for memory and register values

## Project Structure

```
├── Machine.h/cpp          # Core machine state (memory, registers)
├── Instruction.h/cpp      # Instruction decoding and execution logic
├── Main.cpp               # Interactive menu-driven interface
├── CMakeLists.txt         # Build configuration
└── README.md              # This file
```

## Building

### Prerequisites
- C++14 or later
- CMake 3.27+


### Interactive Menu

Once running, you'll see the following menu options:

```
1) Load a new program      - Load compiled instructions from a .txt file
2) Run program             - Execute the entire loaded program
3) Execute current step    - Execute one instruction at a time
4) Print Registers         - Display all 16 registers (hex)
5) Print Memory            - Display 16×16 memory grid
6) Print program counter   - Show current instruction address
7) Exit                    - Quit the simulator
```

## Instruction Set

The CPU supports the following instruction types:

| Opcode | Format | Operation | Description |
|--------|--------|-----------|-------------|
| 0x1 | `1RXY` | Load from Memory | Load memory[Y][X] into register R |
| 0x2 | `2RXY` | Load Immediate | Load value XY into register R |
| 0x3 | `3RXY` | Store to Memory | Store register R to memory[Y][X] |
| 0x3 | `3R00` | Store & Output | Store register R to memory[0][0] and output |
| 0x4 | `40XY` | Register Copy | Copy register Y to register X |
| 0x5 | `5RXY` | Add Registers | Add registers X and Y, store in R |
| 0xB | `BRXY` | Branch on Equal | Jump to address XY if register R == register 0 |
| 0xC | `CXXX` | Halt | End program execution |

### Instruction Format

Each instruction is a 16-bit value with the following structure:

```
Bits 15-12: Opcode
Bits 11-8:  Register (R)
Bits 7-4:   Address High (Y)
Bits 3-0:   Address Low (X)
```

### Program File Format

Program files should contain instructions in the following text format (space-separated hex values):

```
OPCODE REGISTER ADDRESS_HIGH ADDRESS_LOW
...
```

**Example:**
```
2 0 0 5
1 0 0 0
C 0 0 0
```

This loads 0x05 into register 0, loads from memory[0][0] into register 0, then halts.

## Machine Architecture

### Memory
- 16×16 array of bytes (256 bytes total)
- Addressed as `memory[Y][X]` where Y is row, X is column
- All locations initialized to 0x00

### Registers
- 16 general-purpose registers (0x0 - 0xF)
- Each register holds one byte of data
- All registers initialized to 0x00

### Program Counter
- Automatically incremented after each instruction
- Calculated as `instruction_index × 2`
- Can be modified by branch instructions

## Example Usage

1. **Load a program**: Choose menu option 1, enter filename (without .txt extension)
2. **Inspect state**: Use options 4 and 5 to view registers and memory
3. **Execute**: Use option 2 to run fully, or option 3 to step through
4. **Debug**: Check program counter with option 6 after each step

## Technical Details

- **Language**: C++14
- **Build System**: CMake
- **Memory Layout**: Column-major addressing
- **Address Space**: 8-bit addresses (0x00 - 0xFF)

## Notes

- Register 0 is used as a condition flag for branch operations
- The `3R00` instruction stores to memory[0][0] and also outputs the value
- Branch operations convert addresses: `jump_index = (address / 2) - 1`
- All arithmetic is masked to 8-bit values (0xFF)

