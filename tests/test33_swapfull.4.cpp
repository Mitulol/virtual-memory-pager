#include <iostream>
#include <cstring>
#include <unistd.h>
#include "vm_app.h"

using std::cout;
using std::endl;

static char* swap_page() {
    return static_cast<char*>(vm_map(nullptr, 0));
}

int main() {
    pid_t p1 = fork();
    pid_t p2 = fork();
    bool leader = (p1 != 0 && p2 != 0);
    char* base = nullptr;
    for (int i = 0; i < 64; i++) {
        char* p = swap_page();
        if (base == nullptr) {
            base = p;
        }
    }
    for (int k = 0; k < 4; k++) {
        vm_yield();
    }
    char* extra = swap_page();
    cout << "Extra map: " << (extra == nullptr ? "null" : "mapped") << endl;
    for (int k = 0; k < 4; k++) {
        vm_yield();
    }
    if (!leader) {
        return 0;
    }
    for (int k = 0; k < 4; k++) {
        vm_yield();
    }
    char* again = swap_page();
    cout << "After exit: " << (again == nullptr ? "null" : "mapped") << endl;
    if (again != nullptr) {
        cout << "Page index " << (again - base) / VM_PAGESIZE <<endl;
    }
}
