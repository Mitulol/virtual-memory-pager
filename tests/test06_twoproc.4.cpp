#include <cstring>
#include <iostream>
#include <unistd.h>
#include "vm_app.h"

int main() {
    pid_t pid = fork();
    char* name = static_cast<char*>(vm_map(nullptr, 0));
    std::strcpy(name, "data3.bin");
    char* f = static_cast<char*>(vm_map(name, 0));

    if(pid != 0) {
        f[0] = 'P';
        std::cout << "Parent wrote " << f[0] << std::endl;
        vm_yield();
        std::cout << "parent sees " << f[0] << std::endl;
    }
    else {
        std::cout << "Child sees " << f[0] << std::endl;
        f[0] = 'C';
        vm_yield();
        std::cout << "Child done" << std::endl;
    }
}