#include <cstring>
#include <iostream>
#include <unistd.h>
#include "vm_app.h"
using std::cout; using std::endl;
static char* swap_page() { return static_cast<char*>(vm_map(nullptr, 0)); }

// Fork with a non-empty arena: the child sees the parent's swap pages.
int main() {
    int me = 0;
    for (int i = 1; i < 4; i++) {
        pid_t pid = fork();
        if (pid == 0) {
            me = i;
            break;
        }
    }
    char* name = swap_page();
    std::strcpy(name, "data3.bin");
    char* f = static_cast<char*>(vm_map(name, 7));
    char* s[3];
    for (int i = 0; i < 3; i++) {
        s[i] = swap_page();
    }
    for (int round = 0; round < 2; round++) {
        for (int i = 0; i < 3; i++) {
            s[i][0] = '0' + me * 3 + i;
        }
        f[me] = 'a' + me + round * 4;
        vm_yield();
        cout << "proc " << me << ": " << s[0][0] << s[1][0] << s[2][0] << " " << f[0] << f[1] << f[2] << f[3] << endl;
        vm_yield();
    }    
}

