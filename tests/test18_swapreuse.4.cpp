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
    pid_t pid = fork();
    if (pid == 0){
        char* s[6];
        for (int i = 0; i < 6; i++) {
            s[i] = swap_page();
            std::memset(s[i], 'x', 200);
        }
        cout << "child filled" << endl;
        return 0;
    }
    vm_yield();
    char* t[6];
    for (int i = 0; i < 6; i++) {
        t[i] = swap_page();
    }
    for (int i = 0; i < 6; i++) {
        cout << static_cast<int>(t[i][3]);
    }
    cout << endl;
    for (int i = 0; i < 6; i++) {
        t[i][0] = 'a' + i;
    }
    for (int i = 0; i < 6; i++) {
        cout << t[i][0] << static_cast<int>(t[i][100]);
    }
    cout << endl;
}