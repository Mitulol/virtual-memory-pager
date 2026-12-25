# Virtual Memory Pager (C++20, Linux)

The memory management part of a kernel: it handles page faults and system calls for multiple processes, over simulated hardware (MMU, physical memory, swap space and files).

## Features
- Swap-backed pages (private, zero-filled) and file-backed pages (shared by every mapping of the same file block, within or across processes)
- Clock (second-chance) eviction using reference and dirty bits
- Arguments from user space, such as filenames, are read through the page table and validated

## Design
A virtual page moves between these states:

```
 swap page:  mapped to zero page --first write--> resident <--evict / fault--> in swap
 file page:  not resident ---------first access-> resident <--evict / fault--> in file
```
Each physical copy is one `Page` object that lists every page table entry mapping it, so evicting a shared file page revokes all of them together, and the clock queue holds it once.

The main goal is to avoid expensive work, disk I/O above all:

| Decision | Work avoided |
|---|---|
| New swap pages map a pinned, read-only zero page | No allocation or zero-fill until the first write |
| A swap block is only reserved at `vm_map`, and picked at first write | Running out is reported up front, never during eviction |
| Only dirty pages are written back | Writes for unchanged pages |
| File pages stay resident after their last mapper exits | A read, if the block is mapped again before eviction |
| Exiting processes drop swap pages without writing them | Writes of data nobody can read again |

**Scope:** `fork` is supported only for a process with an empty arena. Copy-on-write duplication of a parent's pages is not implemented.

## Build and test
```sh
cmake -B build && cmake --build build
cd tests && cp ../build/pager ../libvm_app*.o ../vm_*.h . && ./runtests.sh
```

## Tests
35 programs in `tests/` (the number after the last dot is the physical page count, kept small to force eviction). They cover zero pages, swap eviction and reload, clock order, file aliasing across processes, clean versus dirty writeback, swap exhaustion, bad filenames and invalid accesses, and reuse after exit. The fork tests that expect a child to inherit data exercise the copy-on-write behavior this version does not have.

## Layout
`pager.cpp` is the implementation. The `vm_*.h` headers and `libvm_*.o` libraries are provided course files that I did not write.

## Author
Mitul Goel | [GitHub](https://github.com/Mitulol) | [LinkedIn](https://www.linkedin.com/in/mitul-goel)  
B.S.E. Computer Science, University of Michigan

Private repository: please do not redistribute.
