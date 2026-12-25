#include <cstring>
#include <iostream>
#include "vm_app.h"

int main() {

    char* name = static_cast<char*>(vm_map(nullptr, 0));
    std::strcpy(name, "papers.txt");
    char* f[3];
    for (int i = 0; i < 3; i++) {
        f[i] = static_cast<char*>(vm_map(name, i));
    }
    for (int round = 0; round < 2; round++) {
        for (int i = 0; i < 3; i++) {
            std::cout << f[i][0] << f[i][1] << std::endl;
        }
        std::cout << std::endl;
    }

    char* g = static_cast<char*>(vm_map(name, 0));
    std::cout << g[0] << g[1] << std::endl;
}