#include "dispatcher.h"
#include "process.h"
#include "scheduler.h"

namespace Dispatcher {
    void run_ready_tasks_once() {
        for (uint32_t i = 0; i < Process::MAX_PROCESSES; ++i) {
            Process::pcb* proc = Process::by_index(i);
            if (proc && proc->status == Process::READY && proc->entry) {
                Scheduler::yield();
                proc->entry();
            }
        }
    }
}
