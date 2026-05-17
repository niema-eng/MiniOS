#pragma once
#include "../core/ktypes.h"

namespace Process {
    constexpr uint32_t MAX_PROCESSES = 8;

    enum state {
        EMPTY,
        READY,
        RUNNING,
        BLOCKED,
        EXITED
    };

    struct pcb {
        uint32_t pid;
        state status;
        uint32_t ticks;
        void (*entry)();
    };

    void init();
    pcb* create(void (*entry)());
    pcb* current();
    pcb* by_index(uint32_t index);
    uint32_t current_pid();
}
