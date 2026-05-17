#include "scheduler.h"
#include "process.h"

namespace Process {
    void set_current_index(uint32_t index);
}

namespace Scheduler {
    constexpr uint32_t TIME_SLICE_TICKS = 5;
    static uint32_t slice_ticks = 0;

    static void choose_next() {
        Process::pcb* cur = Process::current();
        uint32_t start_pid = cur->pid;
        uint32_t start_index = 0;

        for (uint32_t i = 0; i < Process::MAX_PROCESSES; ++i) {
            Process::pcb* candidate = Process::by_index(i);
            if (candidate && candidate->pid == start_pid) {
                start_index = i;
                break;
            }
        }

        for (uint32_t offset = 1; offset <= Process::MAX_PROCESSES; ++offset) {
            uint32_t index = (start_index + offset) % Process::MAX_PROCESSES;
            Process::pcb* next = Process::by_index(index);
            if (next && next->status == Process::READY) {
                if (cur->status == Process::RUNNING) {
                    cur->status = Process::READY;
                }
                next->status = Process::RUNNING;
                Process::set_current_index(index);
                return;
            }
        }
    }

    void init() {
        slice_ticks = 0;
    }

    void on_tick() {
        Process::pcb* cur = Process::current();
        ++cur->ticks;
        ++slice_ticks;

        if (slice_ticks >= TIME_SLICE_TICKS) {
            slice_ticks = 0;
            choose_next();
        }
    }

    void yield() {
        slice_ticks = 0;
        choose_next();
    }

    uint32_t current_pid() {
        return Process::current_pid();
    }
}
