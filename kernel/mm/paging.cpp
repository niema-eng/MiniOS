#include "paging.h"

namespace Paging {
    constexpr uint32_t PAGE_PRESENT = 0x1;
    constexpr uint32_t PAGE_WRITE = 0x2;
    constexpr uint32_t PAGE_SIZE = 4096;

    __attribute__((aligned(PAGE_SIZE))) static uint32_t page_directory[1024];
    __attribute__((aligned(PAGE_SIZE))) static uint32_t first_page_table[1024];
    static bool paging_enabled = false;

    void init() {
        for (uint32_t i = 0; i < 1024; ++i) {
            page_directory[i] = PAGE_WRITE;
            first_page_table[i] = (i * PAGE_SIZE) | PAGE_PRESENT | PAGE_WRITE;
        }

        page_directory[0] = reinterpret_cast<uint32_t>(first_page_table) | PAGE_PRESENT | PAGE_WRITE;

        __asm__ volatile("mov %0, %%cr3" : : "r"(page_directory));

        uint32_t cr0;
        __asm__ volatile("mov %%cr0, %0" : "=r"(cr0));
        cr0 |= 0x80000000;
        __asm__ volatile("mov %0, %%cr0" : : "r"(cr0));

        paging_enabled = true;
    }

    bool enabled() {
        return paging_enabled;
    }
}
