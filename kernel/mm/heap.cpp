#include "heap.h"

namespace Heap {
    constexpr uint32_t HEAP_SIZE = 64 * 1024;
    constexpr uint32_t ALIGNMENT = 8;

    struct block_header {
        uint32_t size;
        bool free;
        block_header* next;
    };

    static uint8_t heap_area[HEAP_SIZE];
    static block_header* head = 0;

    static uint32_t align(uint32_t size) {
        return (size + (ALIGNMENT - 1)) & ~(ALIGNMENT - 1);
    }

    void init() {
        head = reinterpret_cast<block_header*>(heap_area);
        head->size = HEAP_SIZE - sizeof(block_header);
        head->free = true;
        head->next = 0;
    }

    void* malloc(uint32_t size) {
        if (!head) {
            init();
        }

        size = align(size);
        block_header* current = head;

        while (current) {
            if (current->free && current->size >= size) {
                uint32_t remaining = current->size - size;
                if (remaining > sizeof(block_header) + ALIGNMENT) {
                    uint8_t* split_addr = reinterpret_cast<uint8_t*>(current) + sizeof(block_header) + size;
                    block_header* split = reinterpret_cast<block_header*>(split_addr);
                    split->size = remaining - sizeof(block_header);
                    split->free = true;
                    split->next = current->next;

                    current->size = size;
                    current->next = split;
                }

                current->free = false;
                return reinterpret_cast<uint8_t*>(current) + sizeof(block_header);
            }

            current = current->next;
        }

        return 0;
    }

    void free(void* ptr) {
        if (!ptr) {
            return;
        }

        block_header* block = reinterpret_cast<block_header*>(
            reinterpret_cast<uint8_t*>(ptr) - sizeof(block_header));
        block->free = true;

        block_header* current = head;
        while (current && current->next) {
            if (current->free && current->next->free) {
                current->size += sizeof(block_header) + current->next->size;
                current->next = current->next->next;
            } else {
                current = current->next;
            }
        }
    }

    uint32_t used_bytes() {
        uint32_t used = 0;
        block_header* current = head;
        while (current) {
            if (!current->free) {
                used += current->size;
            }
            current = current->next;
        }
        return used;
    }
}
