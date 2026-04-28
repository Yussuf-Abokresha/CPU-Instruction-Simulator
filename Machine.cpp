#include "Machine.h"
#include "Instruction.h"
#include <iostream>
#include <fstream>


using namespace std;


Machine::Machine() {
    for (int i = 0; i < 16; i++) {
        registers[i] = 0x0;
        for (int j = 0; j < 16; j++) {
            memory[i][j] = 0x0;
        }
    }
}

void Instruction::fetch(Machine &m, Instruction &current) {
    cout << "Type the file name you want to load without the extension:";
    string name;
    cin >> name;
    name += ".txt";
    ifstream input(name.c_str());
    int operand, reg, value;
    while (input >> hex >> operand >> reg >> value) {
        current.instructions.push_back((operand << 12) + (reg << 8) + (value));
    }
    input.close();
}