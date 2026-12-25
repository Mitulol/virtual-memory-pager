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
    pid_t p2 = (p1 != 0) ? fork() : 1;
    char* name = swap_page();
    std::strcpy(name, "data4.bin");
    char* f = static_cast<char*>(vm_map(name, 6));
    if (p1 == 0) {
        f[0] = 'X';
        cout << "First wrote " << f[0] << endl;
        return 0;
    }
    if (p2 == 0) {
        cout << "Second reads " << f[0] << endl;
        char* s[4];
        for (int i = 0; i < 4; i++) {
            s[i] = swap_page();
            s[i][0] = 'a' + i;
        }
        cout << "Second done" << endl;
        return 0;
    }
    vm_yield();
    cout << "Parent reads " << f[0] << endl;
}