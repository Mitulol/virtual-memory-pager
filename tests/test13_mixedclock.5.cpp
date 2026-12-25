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
    std::strcpy(name, "data2.bin");
    char* f0 = static_cast<char*> (vm_map(name, 0));
    char* f1 = static_cast<char*> (vm_map(name, 1));
    char* s0 = swap_page();
    char* s1 = swap_page();
    char* s2 = swap_page();

    f0[0] = 'A';
    f1[0] = 'B';
    s0[0] = 'c';
    s1[0] = 'd';
    cout << f0[0] << f1[0] << s0[0] << s1[0] << endl;
    s2[0] = 'e';
    cout << f1[0] << endl;
    s0[1] = 'f';
    cout << f0[0] << f1[0] << s0[0] << s0[1] << s1[0] << s2[0] << endl;
}