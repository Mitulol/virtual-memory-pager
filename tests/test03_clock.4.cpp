#include <iostream>
#include "vm_app.h"

int main() {
    
    char* p[5];
    for (int i = 0; i < 5; i++) {
        p[i] = static_cast<char*> (vm_map(nullptr, 0));
    }
    p[0][0] = 'a';
    p[1][0] = 'b';
    p[2][0] = 'c';
    p[3][0] = 'd';

    std::cout << p[1][0] << std::endl;
    p[4][0] = 'e';
    std::cout << p[0][0] << p[1][0] << p[2][0] << p[3][0] << p[4][0] << std::endl;
    std::cout << p[2][0] << p[0][0] << std::endl;
}