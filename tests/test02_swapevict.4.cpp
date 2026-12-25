#include <iostream>
#include "vm_app.h"

int main() {

    const int N = 7;
    char* p[N];

    for (int i = 0; i < N; i++) {
        p[i] = static_cast<char*>(vm_map(nullptr, 0));

    }

    for (int i = 0; i < N; i++) {
        p[i][0] = 'a' + i;
        p[i][VM_PAGESIZE - 1] = 'A' + i;
    }

    for (int i = 0; i < N; i++) {
        std::cout << p[i][0] << p[i][VM_PAGESIZE - 1] << ' ';
    }

    std::cout << std::endl;

    for (int i = N - 1; i >= 0; i--) {
        std::cout << p[i][0] << " ";
    }

    std::cout << std::endl;
    p[2][5]= '!';
    for (int i = 0; i < N; i++) {
        std::cout << p[i][0];
    }
    std::cout << p[2][5] << std::endl;
}