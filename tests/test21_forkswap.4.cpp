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
    char* a = swap_page();
    char* b = swap_page();
    a[0] = 'P';
    pid_t pid = fork();
    if (pid == 0) {
        cout << "Child sees " << a[0] << static_cast<int>(b[0]) << endl;
        a[0] = 'C';
        cout << "Child now " << a[0] << endl;
        return 0;
    }
    vm_yield();
    cout << "Parent sees " << a[0] << endl;
}