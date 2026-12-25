#include <iostream>
#include <cstring>
#include <unistd.h>
#include "vm_app.h"

int main() {
    pid_t pid = fork();
    char* name = static_cast<char*>(vm_map(nullptr, 0));
    if (pid == 0) {
        std::strcpy(name, "data2.bin");
        char* f = static_cast<char*>(vm_map(name, 0));
        f[7] = 'C';
        std::cout << "child wrote" << f[7] << std::endl;
        return 0;
    }

    vm_yield();
    std::strcpy(name, "data2.bin");
    char* f = static_cast<char*>(vm_map(name, 0));
    std:: cout << "parent read " << f[7] << std::endl;
}