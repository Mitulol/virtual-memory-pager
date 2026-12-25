# Virtual Memory Pager (C++20, Linux)

A kernel-style pager that manages the virtual address spaces of multiple processes.

## What it does
- Demand paging over swap-backed and file-backed pages
- Clock (second-chance) eviction using dirty and reference bits, with deferred disk writes
- Shared physical pages for processes that map the same file block
- A shared zero page to defer allocation

## Build and test
```sh
cmake -B build && cmake --build build
cd tests && cp ../build/pager ../libvm_app.o . && cp ../vm_*.h . && ./runtests.sh
```

## Layout
`pager.cpp` is the implementation and `tests/` holds 35 test programs (the number after the last dot in a name is the memory page count). The `vm_*.h` headers and `libvm_*.o` libraries are provided support files that I did not write.

## Author
Mitul Goel | [GitHub](https://github.com/Mitulol) | [LinkedIn](https://www.linkedin.com/in/mitul-goel)  
B.S.E. Computer Science, University of Michigan

Private repository: please do not redistribute.
