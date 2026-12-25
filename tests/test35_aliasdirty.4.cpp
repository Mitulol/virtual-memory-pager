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
    pid_t pid = fork();
    char* name = swap_page();
    std::strcpy(name, "data3.bin");
    char* f = static_cast<char*>(vm_map(name, 3));
    char* g = static_cast<char*>(vm_map(name, 4));
    char* g2 = static_cast<char*>(vm_map(name, 4));
    volatile char x = g[0];
    (void)x;
    g2[5] = 'B';
    if (pid == 0) {
        f[1] = 'C';
        vm_yield();
        return 0;
    }
    vm_yield();
    char* s[4];
    for (int i = 0; i < 4; i++) {
        s[i] = swap_page(); 
        s[i][0] = 'a' + i;
    }
    cout << f[1] << g[5] << g2[5] << endl;

}