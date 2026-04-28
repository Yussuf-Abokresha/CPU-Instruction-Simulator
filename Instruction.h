
#ifndef TASK_3_INSTRUCTION_H
#define TASK_3_INSTRUCTION_H


#include "Machine.h"
#include <vector>

using namespace std;

class Instruction : protected Machine  {
public:

    int program_counter = 0x00;

    void fetch(Machine &m, Instruction &current);

    void address_splitter(Instruction &Instruct, int curr);

    void _1RXY(Instruction &Instruct, int current_instruction);

    void _2RXY(Instruction &Instruct, int current_instruction);

    void _3RXY(Instruction &Instruct, int current_instruction);

    void _3R00(Instruction &Instruct, int current_instruction);

    void _40XY(Instruction &Instruct);

    void _5RXY(Instruction &Instruct, int current_instruction);

    void BRXY(Instruction &Instruct, int current_instruction);

    void print_registers(Instruction &current);

    void print_memory(Instruction &current);

    void current_step(Instruction &Instruct);

    void decode(Instruction &Instruct);

};


#endif //TASK_3_INSTRUCTION_H
