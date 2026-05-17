#include "syscall.h"
#include "../drivers/monitor.h"
#include "../proc/process.h"

namespace Syscall {
    int fork() {
        Process::pcb* parent = Process::current();
        Process::pcb* child = Process::create(parent->entry);
        if (!child) {
            return -1;
        }
        return static_cast<int>(child->pid);
    }

    int write(const char* text) {
        int count = 0;
        while (text && text[count]) {
            Monitor::put_char(text[count]);
            ++count;
        }
        return count;
    }

    int getpid() {
        return static_cast<int>(Process::current_pid());
    }
}
