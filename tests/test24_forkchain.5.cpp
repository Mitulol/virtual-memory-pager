#include <cstring>
#include <iostream>
#include <unistd.h>
#include "vm_app.h"
using std::cout; using std::endl;
static char* swap_page() { return static_cast<char*>(vm_map(nullptr, 0)); }

// Fork with a non-empty arena: the child sees the parent's swap pages.
int main() {
    char* a = swap_page();
    a[0] = '1';
    pid_t c = fork();
    if (c == 0) {
        a[0] = '2';
        pid_t g = fork();
        if (g == 0) {
            cout << "Grandchild " << a[0] << endl;
            a[0] = '3';
            return 0;
        }
        vm_yield();
        cout << "child " << a[0] << endl;
        return 0;
    }
    vm_yield();
    cout << "parent " << a[0] << endl;
}
