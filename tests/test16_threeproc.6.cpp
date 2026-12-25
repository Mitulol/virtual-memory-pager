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
    int me = (p1 == 0) ? 1 : (p2 == 0 ? 2 : 0);
    char* name = swap_page();
    std::strcpy(name, "data2.bin");
    char* f = static_cast<char*>(vm_map(name, 4));
    if (me == 0) {
        f[0] = f[1] = f[2] = '-';
    }
    for (int round = 0; round  < 3; round++) {
        f[me] = '0' + round * 3 + me;
        cout << "proc " << me << " round " << round << ": " << f[0] << f[1] << f[2] << endl;
        vm_yield();
    }
}