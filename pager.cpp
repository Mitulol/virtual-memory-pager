// Code for pager
#include "vm_pager.h"

#include <cassert>
#include <cstring>
#include <list>
#include <map>
#include <vector>
#include <string>
#include <utility>

#include <unistd.h>

static constexpr unsigned ARENA_PAGES = VM_ARENA_SIZE / VM_PAGESIZE;
static constexpr unsigned ZERO_PPage = 0;

struct Page{

    bool file_backed = false;
    std::string filename;
    unsigned block = 0;
    int swap_block = -1;
    int ppage = -1;
    bool dirty = false;
    bool referenced = false;
    std::vector<page_table_entry_t*> mappers;
    std::list<Page*>::iterator clock_pos;
};

struct VPage{

    Page* page = nullptr;
    bool file_backed = false;
};

struct Process {

    page_table_entry_t ptable[ARENA_PAGES];
    VPage vpages[ARENA_PAGES];
    unsigned num_valid = 0;
};

using FileKey = std::pair<std::string, unsigned>;

static std::map<pid_t, Process*> procs;
static Process* cur = nullptr;
static std::map<FileKey, Page*> file_pages;
static std::list<Page*> clock_queue;
static std::vector<unsigned> free_phys;
static std::vector<unsigned> free_swap;
static unsigned swap_total = 0;
static unsigned swap_reserved = 0;

static char* physem(unsigned ppage) {

    return static_cast<char*>(vm_physmem) + static_cast<size_t>(ppage) * VM_PAGESIZE;
}

static void write_back(Page* p) {

    if (p -> file_backed) {
        file_write(p ->filename.c_str(), p ->block, physem(p -> ppage));
    }
    else {
        file_write(nullptr, p -> swap_block, physem(p -> ppage));
    }
}

static void map_pte(page_table_entry_t* pte, Page* p) {
    pte -> ppage = p -> ppage;
    pte -> read_enable = 1;
    pte -> write_enable = 1;
    pte -> dirty = 0;
    pte -> referenced = 0;
}

static void drop_file_page (Page* p) {

    file_pages.erase(FileKey(p -> filename, p -> block));
    delete p;
}

static void enqueue(Page* p) {

    clock_queue.push_back(p);
    p -> clock_pos = std:: prev(clock_queue.end());
}

static unsigned evict() {

    while (true){
        Page* p = clock_queue.front();
        clock_queue.pop_front();
        bool referenced = p -> referenced;
        for (auto* pte : p -> mappers) {
            referenced = referenced || pte -> referenced;
            pte -> referenced = 0;
        }
        p -> referenced = false;
        if (referenced) {
            enqueue(p);
            continue;
        }
        bool dirty = p -> dirty;
        for (auto* pte : p -> mappers) {
            dirty = dirty || pte -> dirty;
            pte -> dirty = 0;
            pte -> read_enable = 0;
            pte -> write_enable = 0;
        }
        if (dirty) {
            write_back(p);
        }
        p -> dirty = false;
        unsigned ppage = p -> ppage;
        p -> ppage = -1;
        if (p -> file_backed && p -> mappers.empty()) {
            drop_file_page(p);
        }
        return ppage;

    }
}

static unsigned get_free_ppage() {

    if (!free_phys.empty()) {
        unsigned ppage = free_phys.back();
        free_phys.pop_back();
        return ppage;
    }
    return evict();
}

static bool read_arena_string(const char* addr, std::string& out) {

    out.clear();
    if (addr < static_cast<const char*>(VM_ARENA_BASEADDR)) {
        return false;
    }
    size_t offset = addr - static_cast<const char*>(VM_ARENA_BASEADDR);
    while (offset < static_cast<size_t>(cur -> num_valid) * VM_PAGESIZE) {
        unsigned idx = offset / VM_PAGESIZE;
        page_table_entry_t& pte = cur -> ptable[idx];
        if (!pte.read_enable) {
            const char* a = static_cast<const char*>(VM_ARENA_BASEADDR) + offset;
            if (vm_fault(a, false) != 0) {
                return false;
            }
        }
        pte.referenced = 1;
        char c = physem(pte.ppage)[offset % VM_PAGESIZE];
        if (c == '\0') {
            return true;
        }
        out.push_back(c);
        offset++;
    }
    return false;
}


void vm_init(unsigned int memory_pages, unsigned int swap_blocks) {

    memset(physem(ZERO_PPage), 0, VM_PAGESIZE);
    for (unsigned int i = memory_pages - 1; i >= 1; i--){
        free_phys.push_back(i);
    }
    for (unsigned int i = swap_blocks; i > 0; i--) {
        free_swap.push_back(i - 1);     
    }
    swap_total = swap_blocks;
}

int vm_create(pid_t parent_pid, pid_t child_pid) {
    
    procs[child_pid] = new Process();
    return 0;
}

void vm_switch(pid_t pid) {

    cur = procs[pid];
    page_table_base_register = cur -> ptable;
}

void* vm_map(const char* filename, unsigned int block) {
    
    if (cur -> num_valid == ARENA_PAGES) {
        return nullptr;
    }

    unsigned idx = cur -> num_valid;
    page_table_entry_t& pte = cur ->ptable[idx];
    VPage& vp = cur -> vpages[idx];

    if (filename == nullptr) {
        if (swap_reserved == swap_total) {
            return nullptr;
        }
        swap_reserved ++;
        pte.ppage = ZERO_PPage;
        pte.read_enable = 1;
        pte.write_enable = 0;
    }
    else {
        std::string name;
        if (!read_arena_string(filename, name)) {
            return nullptr;
        }

        FileKey key(name, block);
        auto it = file_pages.find(key);
        Page* p;
        if (it == file_pages.end()) {
            p = new Page();
            p -> file_backed = true;
            p -> filename = name;
            p -> block = block;
            file_pages[key] = p;
        }
        else {
            p = it -> second;
        }
        p -> mappers.push_back(&pte);
        vp.page = p;
        vp.file_backed = true;
        pte.read_enable = 0;
        pte.write_enable = 0;

        if (p -> ppage != -1) {
            map_pte(&pte, p);
        }

    }
    pte.dirty = 0;
    pte.referenced = 0;
    cur -> num_valid ++;

    return static_cast<char*>(VM_ARENA_BASEADDR) + static_cast<size_t>(idx) * VM_PAGESIZE;
}

int vm_fault(const void* addr, bool write_flag) {

    if (addr < VM_ARENA_BASEADDR) {
        return -1;
    }

    uintptr_t offset = static_cast<const char*> (addr) - static_cast<const char*>(VM_ARENA_BASEADDR);
    if (offset >= VM_ARENA_SIZE) {
        return -1;
    }

    unsigned idx = offset / VM_PAGESIZE;
    if (idx >= cur -> num_valid) {
        return -1;
    }

    VPage& vp = cur -> vpages[idx];
    page_table_entry_t& pte = cur -> ptable[idx];

    if (vp.page == nullptr) {
        assert(write_flag);
        unsigned ppage = get_free_ppage();
        memset(physem(ppage), 0 , VM_PAGESIZE);
        Page* p = new Page();
        p -> swap_block = free_swap.back();
        free_swap.pop_back();
        p -> ppage = ppage;
        p -> dirty = true;
        p -> mappers.push_back(&pte);
        vp.page = p;
        enqueue(p);
    }
    else if (vp.page -> ppage == -1) {
        Page* p = vp.page;
        unsigned ppage = get_free_ppage();
        int result;
        if (p -> file_backed) {
            result = file_read(p -> filename.c_str(), p -> block, physem(ppage));
        }
        else {
            result = file_read(nullptr,  p -> swap_block, physem(ppage));
        }
        if (result != 0) {
            free_phys.push_back(ppage);
            return -1;
        }
        p -> ppage = ppage;
        p -> dirty = false;
        enqueue(p);
    }

    for (auto* m : vp.page -> mappers) {
        map_pte(m, vp.page);
    }
    return 0;
}

void vm_destroy() {

    for (unsigned int i = 0; i < cur -> num_valid; i++) {
        Page* p = cur -> vpages[i].page;
        page_table_entry_t* pte = &cur -> ptable[i];
        if (!cur -> vpages[i].file_backed) {
            swap_reserved--;
            if (p == nullptr) {
                continue;
            }
            if (p -> ppage != -1) {
                free_phys.push_back(p -> ppage);
                clock_queue.erase(p -> clock_pos);
            }
            free_swap.push_back(p -> swap_block);
            delete p;
            continue;
        }

        if (pte -> read_enable) {
            p -> dirty = p -> dirty || pte -> dirty;
            p -> referenced = p -> referenced || pte -> referenced;

        }
        for (auto it = p -> mappers.begin(); it != p -> mappers.end(); ++it) {
            if (*it == pte) {
                p -> mappers.erase(it);
                break;
            }
        }
        if (p -> mappers.empty() && p -> ppage == -1) {
            drop_file_page(p);
        }
    }
    for (auto it = procs.begin(); it != procs.end(); ++it) {
        if (it -> second == cur) {
            procs.erase(it);
            break;
        }
    }
    delete cur;
    cur = nullptr;
}
