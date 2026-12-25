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
    char* a = swap_page();
    char* b = swap_page();
    char* c = swap_page();
    cout << static_cast<int>(a[0]) << static_cast<int>(a[100])
         << static_cast<int>(b[VM_PAGESIZE - 1]) << endl;
    a[0] = 'x';
    cout << a[0] << static_cast<int>(b[0]) << static_cast<int>(c[0]) << endl;
    b[1] = 'y';
    cout << static_cast<int>(a[1]) << b[1] << static_cast<int>(c[1]) << endl;
    char* d = swap_page();
    cout << static_cast<int> (d[0]) << static_cast<int>(d[1])
         << static_cast<int> (d[VM_PAGESIZE - 1]) << endl;
}