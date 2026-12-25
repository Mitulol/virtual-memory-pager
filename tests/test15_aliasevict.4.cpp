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
    std::strcpy(name, "data1.bin");
    char* a = static_cast<char*> (vm_map(name, 5));
    char* b = static_cast<char*> (vm_map(name, 5));
    a[10] = 'Q';
    char* s[4];
    for (int i = 0; i < 4; i++) {
        s[i] = swap_page();
        s[i][0] = '0' + i;
    }
    cout << b[10] << endl;
    b[11] = 'R';
    for (int i = 0; i < 4; i++) {
        s[i][1] = '5' + i;
    }
    cout << a[10] << a[11] << endl;
}