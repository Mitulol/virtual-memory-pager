#include <cstring>
#include <iostream>
#include "vm_app.h"

int main() {
    char* a = static_cast<char*>(vm_map(nullptr, 0));
    for (unsigned i = VM_PAGESIZE - 8; i < VM_PAGESIZE; i++) {
        a[i] = 'z';
    }
    void* r1 = vm_map(a + VM_PAGESIZE - 8, 0);
    std::cout << (r1 == nullptr ? "null" : "mapped") << std::endl;
    void* r2 = vm_map(a + VM_PAGESIZE + 4, 0);
    std::cout << (r2 == nullptr ? "null" : "mapped") << std::endl;
    std::strcpy(a, "papers.txt");
    char* f = static_cast<char*>(vm_map(a, 0));
    std::cout << (f == nullptr ? "null" : "mapped") << std::endl;
    std::cout << f[0] << std::endl;
}