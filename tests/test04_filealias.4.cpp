#include <iostream>
#include <cstring>
#include "vm_app.h"

int main() {

    char* name = static_cast<char*>(vm_map(nullptr, 0));
    std::strcpy(name, "data1.bin");
    char* a = static_cast<char*>(vm_map(name, 0));
    char* b = static_cast<char*>(vm_map(name, 0));
    char* c = static_cast<char*>(vm_map(name, 1));

    a[0] = 'X';
    std::cout << b[0] << std::endl;
    b[1] = 'Y';
    std::cout << a[1] << std::endl;
    c[0] = 'Z';

    char* s[4];
    for (int i = 0; i < 4; i++){
        s[i] = static_cast<char*>(vm_map(nullptr, 0));
        s[i][0] = '0' + i;
    }

    std::cout << a[0] << b[1] << c[0] << std::endl;
    b[0] = 'W';
    std::cout << a[0] << c[0] << std::endl;
}