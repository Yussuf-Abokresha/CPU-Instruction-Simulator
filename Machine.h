
#ifndef TASK_3_MACHINE_H
#define TASK_3_MACHINE_H

#include <vector>



class Machine {
protected:
    int memory[16][16];
    int first4 = 0;
    int second4 = 0;
    int jump_index = 0;
    int step = 0;
    int registers[16];
public:
    std::vector<int> instructions;

    Machine();



};



#endif //TASK_3_MACHINE_H
