#include <cstring>
#include <iostream>
#include <unistd.h>
#include "vm_app.h"
using std::cout; using std::endl;
static char* swap_page() { return static_cast<char*>(vm_map(nullptr, 0)); }

// Fork with a non-empty arena: the child sees the parent's swap pages.
int main() {
    char* name = swap_page();
    std::strcpy(name, "data1.bin");
    char* f = static_cast<char*>(vm_map(name, 9));
    volatile char x = f[0];
    (void)x;
    char* s[4];
    for (int i = 0; i < 4; i++) {
        s[i] = swap_page(); 
        s[i][0] = 'a' + i;
    }
    volatile char y = f[0];
    (void)y;
    f[0] = 'W';
    for (int i = 0; i < 4; i++) {
        s[i][1] = 'A' + i;
    }
    cout << f[0] << endl;
}
