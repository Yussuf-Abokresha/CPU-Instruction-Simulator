#include <iostream>
#include "Machine.h"
#include "Instruction.h"


int main() {
    Instruction x;
    while (true) {
        int choice;
        cout << "1) Load a new program\n";
        cout << "2) Run program\n";
        cout << "3) Execute current instruction\n";
        cout << "4) Print Registers\n";
        cout << "5) Print Memory\n";
        cout << "6) Print program counter\n";
        cout << "7) exit\n";
        cin >> choice;
        if (choice == 1) {
            Machine A;
            x.fetch(A, x);
        } else if (choice == 2) {
            x.decode(x);
        } else if (choice == 3) {
            x.current_step(x);
        } else if (choice == 4) {
            x.print_registers(x);
        } else if (choice == 5) {
            x.print_memory(x);
        } else if (choice == 6) {
            cout << hex << x.program_counter << '\n';
        } else if (choice == 7) {
            break;
        }
    }
    return 0;
}