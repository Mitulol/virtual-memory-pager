#include <iostream>
#include <unistd.h>
#include "vm_app.h"

static int map_until_null() {
    int count = 0;
    while (vm_map(nullptr, 0) != nullptr) {
        count ++;
    }
    return count;
}

int main() {

    pid_t pid = fork();
    if (pid != 0) {
        for (int i = 0; i < 150; i++) {
            vm_map(nullptr, 0);
        }
        vm_yield();
        std::cout << "Parent mapped more: " <<map_until_null() << std::endl;
    }
    else {
        std::cout << "Child mapped: " << map_until_null() << std::endl;
    }
}