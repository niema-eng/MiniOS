#include "process.h"

namespace Process {
    static pcb table[MAX_PROCESSES];
    static uint32_t next_pid = 1;
    static uint32_t current_index = 0;

    void init() {
        for (uint32_t i = 0; i < MAX_PROCESSES; ++i) {
            table[i].pid = 0;
            table[i].status = EMPTY;
            table[i].ticks = 0;
            table[i].entry = 0;
        }

        table[0].pid = next_pid++;
        table[0].status = RUNNING;
        table[0].ticks = 0;
        table[0].entry = 0;
        current_index = 0;
    }

    pcb* create(void (*entry)()) {
        for (uint32_t i = 0; i < MAX_PROCESSES; ++i) {
            if (table[i].status == EMPTY || table[i].status == EXITED) {
                table[i].pid = next_pid++;
                table[i].status = READY;
                table[i].ticks = 0;
                table[i].entry = entry;
                return &table[i];
            }
        }
        return 0;
    }

    pcb* current() {
        return &table[current_index];
    }

    pcb* by_index(uint32_t index) {
        if (index >= MAX_PROCESSES) {
            return 0;
        }
        return &table[index];
    }

    uint32_t current_pid() {
        return table[current_index].pid;
    }

    void set_current_index(uint32_t index) {
        if (index < MAX_PROCESSES) {
            current_index = index;
        }
    }
}
