#include <cstring>
#include <iostream>
#include <unistd.h>
#include "vm_app.h"
using std::cout; using std::endl;
static char* swap_page() { return static_cast<char*>(vm_map(nullptr, 0)); }

// Fork with a non-empty arena: the child sees the parent's swap pages.
int main() {
    char* name = swap_page();
    std::strcpy(name, "data3.bin");
    char* f = static_cast<char*> (vm_map(name, 1));
    f[0] = 'P';
    pid_t pid = fork();
    if (pid == 0) {
        cout << "Child sees " << f[0] << endl;
        f[0] = 'C';
        return 0;
    }
    vm_yield();
    cout << "Parent sees " << f[0] << endl;
}
