#include <cstring>
#include <iostream>
#include <unistd.h>
#include "vm_app.h"
using std::cout; using std::endl;
static char* swap_page() { return static_cast<char*>(vm_map(nullptr, 0)); }

// Fork with a non-empty arena: the child sees the parent's swap pages.
int main() {
    char* name = swap_page();
    std::strcpy(name, "data2.bin");
    int count = 1;
    char* last = nullptr;
    while (true) {
        char* p = static_cast<char*>(count % 2 ? vm_map(name, count % 16) : vm_map(nullptr, 0));
        if (p == nullptr) {
            break;
        }
        last = p;
        count ++;
    }
    cout << "mapped " << count << endl;
    last[0] = 'L';
    name[1] = 'N';
    cout << last[0] << name[1] << endl;
}
