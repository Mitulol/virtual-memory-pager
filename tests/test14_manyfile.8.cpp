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
    char* name = swap_page();
    std::strcpy(name, "data3.bin");
    char* f[16];
    for (int i = 0; i < 16; i++) {
        f[i] = static_cast<char*>(vm_map(name, i));
    }
    for (int i = 0; i < 16; i++) {
        f[i][i] = 'A' + i;
    }
    for (int i = 15; i >= 0; i--) {
        cout << f[i][i];
    }
    cout << endl;
    char* s = swap_page();
    s[0] = 'z';
    cout << f[0][0] << f[7][7] << f[15][15] << s[0] << endl;
}