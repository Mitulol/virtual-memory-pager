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
    char* f[12];
    char* s[12];
    for (int i = 0; i < 12; i++) {
        f[i] = static_cast < char*>(vm_map(name, i));
    }
    for (int i = 0; i < 12; i++) {
        s[i] = swap_page();
    }
    for (int i = 0; i < 12; i++) {
        f[i][1] = 'a' + i;
        s[i][1] = 'A' + i;
    }
    for (int i = 0; i < 12; i++) {
        cout << f[i][1] << s[i][1];
    }
    cout << endl;
    for (int i = 11; i >= 0; i -= 3) {
        s[i][2] = '#';
        cout << s[i][2] << f[i][1];
    }
    cout << endl;
}