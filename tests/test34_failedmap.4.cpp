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
    for (unsigned i = VM_PAGESIZE - 8; i < VM_PAGESIZE; i++) {
        a[i] = 'z';
    }
    void* r1 = vm_map(a + VM_PAGESIZE - 8, 0);
    char* b = swap_page();
    cout << (r1 == nullptr ? "null" : "mapped") << " " << (b - a) / VM_PAGESIZE << endl;
    void* r2 = vm_map(b + VM_PAGESIZE, 0);
    char* c = swap_page();
    cout << (r2 == nullptr ? "null" : "mapped") << " " << (c - a) / VM_PAGESIZE << endl;
    const char* low = reinterpret_cast<const char*>(0x1000);
    void* r3 = vm_map(low, 0);
    char* d = swap_page();
    cout << (r3 == nullptr ? "null" : "mapped") << " " << (d - a) / VM_PAGESIZE << endl;
}