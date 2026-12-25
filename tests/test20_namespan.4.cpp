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
    const char* text = "papers.txt";
    size_t len = std::strlen(text) + 1;
    char* start = a + VM_PAGESIZE - 4;
    for (size_t i = 0; i < len; i++) {
        start[i] = text[i];
    }
    char* s[4];
    for (int i = 0; i < 4; i++) {
        s[i] = swap_page();
        s[i][0] = '0' + i;
    }
    char* f = static_cast<char*>(vm_map(start, 0));
    cout << (f == nullptr ? "null" : "mapped") << endl;
    cout << f[0] << f[1] << b[0] << b[1] << endl;
}