#include "core/ktypes.h"
#include "core/portio.h"
#include "core/interrupts.h" // Needed to init IDT
#include "core/pic.h"        // Needed to init PIC

#include "drivers/keyboard.h"
#include "drivers/monitor.h"
#include "drivers/timer.h"
#include "mm/heap.h"
#include "mm/paging.h"
#include "proc/process.h"
#include "proc/scheduler.h"
#include "sys/syscall.h"

using namespace PortIO;

extern "C" int kmain() 
{
    InterruptManager::init();
    PIC::remap(32, 40);

    Monitor::clear();
    Heap::init();
    Paging::init();
    Process::init();
    Scheduler::init();
    Timer::init(100);
    Keyboard::init();

    enable_interrupts();

    Syscall::write("MiniOS kernel ready\n");
    Syscall::write("pid=");
    Monitor::write_dec(Syscall::getpid());
    Syscall::write(" paging=");
    Syscall::write(Paging::enabled() ? "on" : "off");
    Syscall::write("\nType keys to echo them on screen.\n");
    Syscall::write("Testing heap allocation...\n");
    void* a = Heap::malloc(32);
    void* b = Heap::malloc(64);

    if (a && b) {
        Syscall::write("Heap allocation OK\n");
    } else {
        Syscall::write("Heap allocation FAILED\n");
    }

    Heap::free(a);
    Heap::free(b);
    Syscall::write("Heap free OK\n");

    Syscall::write("Testing timer sleep...\n");
    Timer::sleep(100);
    Syscall::write("Timer sleep OK\n");

    Syscall::write("Testing fork syscall...\n");
    int child_pid = Syscall::fork();
    if (child_pid > 0) {
        Syscall::write("Fork syscall OK, child pid=");
        Monitor::write_dec(child_pid);
        Syscall::write("\n");
    } else {
        Syscall::write("Fork syscall FAILED\n");
    }

    while(1)

    while(1) 
    {
        char c = Keyboard::get_char();
        Monitor::put_char(c);
    }
    return 0;
}
