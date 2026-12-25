#include <cstring>
#include <iostream>
#include <unistd.h>
#include "vm_app.h"
using std::cout; using std::endl;
static char* swap_page() { return static_cast<char*>(vm_map(nullptr, 0)); }

// Fork with a non-empty arena: the child sees the parent's swap pages.
int main() {
    pid_t pid = fork();
    if (pid == 0) {
        char* name = swap_page();
        std::strcpy(name, "data1.bin");
        char* ok = static_cast<char*>(vm_map(name, 15));
        char* bad = static_cast<char*>(vm_map(name, 16));
        ok[0] = 'k';
        cout << "OK " << ok[0] << endl;
        cout << "About to touch block 16" << endl;
        bad[0] = 'x';
        cout << "Unreachable" << endl;
        return 0; 
    }
    vm_yield();
    cout << "Parent alive" << endl;
}
