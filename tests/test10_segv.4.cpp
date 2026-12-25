#include <cstring>
#include <iostream>
#include <unistd.h>
#include "vm_app.h"

int main() {
    pid_t pid1 = fork();
    if (pid1 == 0) {
        char* a = static_cast<char*>(vm_map(nullptr, 0));
        a[0] = 'a';
        std::cout << "Child 1 touching invalid page" << std::endl;
        a[VM_PAGESIZE] = 'b';
        std::cout << "Child 1 survived" << std::endl;
        return 0;
    }
    pid_t pid2 = fork();
    if (pid2 == 0) {
        char* name = static_cast<char*>(vm_map(nullptr, 0));
        std::strcpy(name, "nosuchfile.txt");
        char* f = static_cast<char*>(vm_map(name, 0));
        std::cout << "Child 2 touching issing file" << std::endl;
        std::cout << f[0] << std::endl;
        std::cout << "Child 2 survived" << std::endl;
        return 0;
    }

    vm_yield();
        char* a = static_cast<char*>(vm_map(nullptr, 0));
        a[0] = 'p';
        std::cout << "Parent alive" << a[0] << std::endl;
}