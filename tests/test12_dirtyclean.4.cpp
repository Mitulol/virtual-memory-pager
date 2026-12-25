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
    char* name = swap_page();
    std::strcpy(name, "papers.txt");
    char* name2 = swap_page();
    std::strcpy(name2, "data4.bin");
    char* clean = static_cast<char*> (vm_map(name, 1));
    char* dirty = static_cast<char*> (vm_map(name2, 0));
    char* other = static_cast<char*> (vm_map(name2, 1));

    cout << clean[0] << clean[1] << endl;
    dirty[0] = 'D';

    volatile char x = other[0];
    (void)x;
    char* s[5];
    for (int i = 0; i < 5; i++) {
        s[i] = swap_page();
        s[i][0] = 'a' + i;
    }
    cout << clean[0] << dirty[0] << endl;

    for(int i = 0; i  < 5; i ++) {
        cout << s[i][0];
    }
    cout << endl << dirty[0] << endl;
}