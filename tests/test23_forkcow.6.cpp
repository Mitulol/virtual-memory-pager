#include <cstring>
#include <iostream>
#include <unistd.h>
#include "vm_app.h"
using std::cout; using std::endl;
static char* swap_page() { return static_cast<char*>(vm_map(nullptr, 0)); }

// Fork with a non-empty arena: the child sees the parent's swap pages.
int main() {
    char* p[4];
    for (int i = 0; i < 4; i++) {
        p[i] = swap_page();
        p[i][0] = 'a' + i;
    }
    pid_t pid = fork();
    if (pid == 0) {
        for (int i = 0; i < 4; i++) {
            p[i][0] = 'A' + i;
        }
        for (int i = 0; i < 4; i++) {
            cout << p[i][0];
        }
        cout << endl;
        return 0;
    }
    vm_yield();
    for (int i = 0; i < 4; i++) {
        cout << p[i][0];
    }
    cout << endl;
}
