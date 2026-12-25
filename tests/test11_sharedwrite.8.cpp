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
    char* a = static_cast<char*> (vm_map(name, 2));
    char* b = static_cast<char*> (vm_map(name, 2));
    char* c = static_cast<char*> (vm_map(name, 2));

    a[0] = '1';
    cout << b[0] << c[0] << endl;
    char* s[10];
    for (int i = 0; i < 10; i ++) {
        s[i] = swap_page();
        s[i][0] = 'a' + i;
    }
    b[1] = '2';
    cout << a[0] << a[1] << c[0] << c[1] << endl;
    for (int i = 0; i < 10; i++) {
        cout << s[i][0];
    }
    cout << endl;
    c[2] = '3';
    cout << a[2] << b[2] << endl;
}