#include <iostream>
#include <cstring>
#include <unistd.h>
#include "vm_app.h"

using std::cout;
using std::endl;

static char* swap_page() {
    return static_cast<char*>(vm_map(nullptr, 0));
}

int main() {
    char* p[5];
    for (int i = 0; i < 5; i++) {
        p[i] = swap_page();
    }
    for (int i = 0; i < 5; i++) {
        p[i][0] = 'a' + i;
    }
    for (int i = 0; i < 5; i++) {
        cout << p[i][0];
    }
    cout << endl;
    p[1][1] = 'X';
    for (int i : {4, 3, 2, 0}) {
        cout << p[i][0];
    }
    cout << endl;
    cout << p[1][0] << p[1][1] << endl;
    char* q = swap_page();
    volatile char z = q[0];
    (void)z;
    q[0] = 'q';
    for (int i = 0; i < 5; i++) {
        cout << p[i][0];
    }
    cout << q[0] << endl;
}