#include <cstring>
#include <iostream>
#include <unistd.h>
#include "vm_app.h"
using std::cout; using std::endl;
static char* swap_page() { return static_cast<char*>(vm_map(nullptr, 0)); }

// Fork with a non-empty arena: the child sees the parent's swap pages.
int main() {
    pid_t pid = fork();
    char* name = swap_page();
    std::strcpy(name, "data4.bin");
    char* f = static_cast<char*>(vm_map(name, 2));
    if (pid == 0) {
        f[0] = 'C';
        cout << "Child wrote" << endl;
        vm_yield();
        return 0;
    }
    f[1] = 'P';
    vm_yield();
    cout << "Parent " << f[0] << f[1] << endl;
    vm_yield();
    char* s[4];
    for (int i = 0; i < 4; i++) {
        s[i] = swap_page();
        s[i][0] = 'a' + i;
    }
    cout << "Parent again " << f[0] << f[1] << endl;
}
