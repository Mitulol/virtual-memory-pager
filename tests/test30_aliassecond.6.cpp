#include <cstring>
#include <iostream>
#include <unistd.h>
#include "vm_app.h"
using std::cout; using std::endl;
static char* swap_page() { return static_cast<char*>(vm_map(nullptr, 0)); }

// Fork with a non-empty arena: the child sees the parent's swap pages.
int main() {
    char* name = swap_page();
    std::strcpy(name, "data2.bin");
    char* a = static_cast<char*>(vm_map(name, 8));
    char* b = static_cast<char*>(vm_map(name, 8));
    char* s0 = swap_page();
    char* s1 = swap_page();
    char* s2 = swap_page();
    a[0] = 'A';
    s0[0] = 'x';
    s1[0] = 'y';
    s2[0] = 'z';
    char* s3 = swap_page();
    s3[0] = 'w';
    cout << b[0] << endl;
    char* s4 = swap_page();
    s4[0] = 'v';
    cout << a[0] << b[0] << s0[0] << s1[0] << s2[0] << s3[0] << s4[0] << endl; 
}
