#include <iostream>
#include "vm_app.h"

int main() {

    char* a = static_cast<char*> (vm_map(nullptr, 0));
    char* b = static_cast<char*> (vm_map(nullptr, 0));

    std::cout << static_cast<int>(a[0]) << static_cast<int>(a[100])
              << static_cast<int>(b[VM_PAGESIZE - 1]) << std::endl;

    a[1] = 'x';
    std::cout << a[1] << static_cast<int>(a[0]) << static_cast<int>(b[0]) << std::endl;

    b[0] = 'y';
    std::cout << a[1] <<b[0] << std::endl;
}