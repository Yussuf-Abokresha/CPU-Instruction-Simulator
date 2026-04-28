#include "Instruction.h"
#include <iostream>
#include <iomanip>

using namespace std;


void Instruction::decode(Instruction &Instruct) {
    for (int i = Instruct.step; i < Instruct.instructions.size(); i += 0x1) {
        Instruct.program_counter = i * 2;
        int op_code = (Instruct.instructions[i] >> 12);
        int mem = (Instruct.instructions[i] & 0xFF);
        if (op_code == 0x1) {
            Instruct.address_splitter(Instruct, Instruct.instructions[i]);
            _1RXY(Instruct, Instruct.instructions[i]);
        } else if (op_code == 0x2) {
            _2RXY(Instruct, Instruct.instructions[i]);
        } else if (op_code == 0x3 && (mem == 0)) {
            _3R00(Instruct, Instruct.instructions[i]);
        } else if (op_code == 0x3) {
            Instruct.address_splitter(Instruct, Instruct.instructions[i]);
            _3RXY(Instruct, Instruct.instructions[i]);
        } else if (op_code == 0x4) {
            Instruct.address_splitter(Instruct, Instruct.instructions[i]);
            _40XY(Instruct);
        } else if (op_code == 0x5) {
            Instruct.address_splitter(Instruct, Instruct.instructions[i]);
            _5RXY(Instruct, Instruct.instructions[i]);
        } else if (op_code == 0xB) {
            Instruct.jump_index = i;
            BRXY(Instruct, Instruct.instructions[i]);
            i = Instruct.jump_index;
        } else if (op_code == 0xC) {
            cout << "The current program has ended.\n";
            return;
        }
    }
}

void Instruction::current_step(Instruction &Instruct) {
    int op_code = (Instruct.instructions[Instruct.step] >> 12);
    int mem = (Instruct.instructions[Instruct.step] & 0xFF);
    if (op_code == 0x1) {
        Instruct.address_splitter(Instruct, Instruct.instructions[Instruct.step]);
        _1RXY(Instruct, Instruct.instructions[Instruct.step]);
    } else if (op_code == 0x2) {
        _2RXY(Instruct, Instruct.instructions[Instruct.step]);
    } else if (op_code == 0x3 && (mem == 0)) {
        _3R00(Instruct, Instruct.instructions[Instruct.step]);
    } else if (op_code == 0x3) {
        Instruct.address_splitter(Instruct, Instruct.instructions[Instruct.step]);
        _3RXY(Instruct, Instruct.instructions[Instruct.step]);
    } else if (op_code == 0x4) {
        Instruct.address_splitter(Instruct, Instruct.instructions[Instruct.step]);
        _40XY(Instruct);
    } else if (op_code == 0x5) {
        Instruct.address_splitter(Instruct, Instruct.instructions[Instruct.step]);
        _5RXY(Instruct, Instruct.instructions[Instruct.step]);
    } else if (op_code == 0xB) {
        Instruct.jump_index = Instruct.step;
        BRXY(Instruct, Instruct.instructions[Instruct.step]);
        Instruct.step = Instruct.jump_index;
    } else if (op_code == 0xC) {
        cout << "The program has ended.\n";
        return;
    }
    Instruct.step = Instruct.step + 1;
    Instruct.program_counter = Instruct.step * 2;
}

void Instruction::print_registers(Instruction &current) {
    for(int i = 0; i < 16; i++){
        cout << hex << uppercase << i << "    " << hex << uppercase <<  current.registers[i] << '\n';
    }
}

void Instruction::print_memory(Instruction &current){
    cout << setw(3);
    for(int i = 0; i < 16; i++){
        cout << hex << uppercase << i << " ";
    }
    cout << '\n';
    for(int i = 0 ; i < 16; i++){
        cout << hex << uppercase << i;
        for(int j = 0; j < 16; j++){
            cout << setfill(' ') << setw(2)  << hex << current.memory[i][j];
        }
        cout << '\n';
    }
}

void Instruction::address_splitter(Instruction &Instruct, int curr) {
    Instruct.first4 = (curr & 0xF);
    Instruct.second4 = (curr >> 4) & 0xF;
}

void Instruction::_1RXY(Instruction &Instruct, int current_instruction) {
    int current_register = (current_instruction >> 8) & 0xF;
    Instruct.registers[current_register] = Instruct.memory[Instruct.second4][Instruct.first4];
}

void Instruction::_2RXY(Instruction &Instruct, int current_instruction) {
    int current_register = (current_instruction >> 8) & 0xF;
    Instruct.registers[current_register] = (current_instruction & 0xFF);
}

void Instruction::_3RXY(Instruction &Instruct, int current_instruction) {
    int current_register = (current_instruction >> 8) & 0xF;
    Instruct.memory[Instruct.second4][Instruct.first4] = Instruct.registers[current_register];
}

void Instruction::_3R00(Instruction &Instruct, int current_instruction) {
    int current_register = (current_instruction >> 8) & 0xF;
    Instruct.memory[0][0] = Instruct.registers[current_register];
    cout << hex << std::uppercase << Instruct.memory[0][0] << '\n';
}

void Instruction::_40XY(Instruction &Instruct) {
    Instruct.registers[Instruct.first4] = Instruct.registers[Instruct.second4];
}

void Instruction::_5RXY(Instruction &Instruct, int current_instruction) {
    int current_register = (current_instruction >> 8) & 0xF;
    Instruct.registers[current_register] = (
            (Instruct.registers[Instruct.first4] + Instruct.registers[Instruct.second4]) & 0xFF);
}

void Instruction::BRXY(Instruction &Instruct, int current_instruction) {
    if (Instruct.registers[(current_instruction >> 8) & 0xF] == Instruct.registers[0]) {
        Instruct.jump_index = ((current_instruction & 0xFF) / 2) - 1;
        if (Instruct.jump_index < 0) {
            Instruct.jump_index++;
        }
    }
}