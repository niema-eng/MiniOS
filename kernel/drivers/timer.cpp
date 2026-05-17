#include "timer.h"
#include "../core/interrupts.h"
#include "../core/pic.h"
#include "../core/portio.h"
#include "../proc/scheduler.h"

namespace Timer {
    constexpr uint8_t IRQ_NUMBER = 0;
    constexpr uint8_t IDT_VECTOR = PIC::PIC1_OFFSET + IRQ_NUMBER;
    constexpr uint32_t PIT_BASE_FREQUENCY = 1193180;

    static volatile uint32_t tick_count = 0;
    static interruption intr_def;

    void handler() {
        ++tick_count;
        Scheduler::on_tick();
        PIC::acknowledge(IRQ_NUMBER);
    }

    void init(uint32_t frequency_hz) {
        if (frequency_hz == 0) {
            frequency_hz = 100;
        }

        uint32_t divisor32 = PIT_BASE_FREQUENCY / frequency_hz;
        if (divisor32 == 0) {
            divisor32 = 1;
        }
        if (divisor32 > 65535) {
            divisor32 = 65535;
        }

        uint16_t divisor = static_cast<uint16_t>(divisor32);
        PortIO::outb(0x43, 0x36);
        PortIO::outb(0x40, static_cast<uint8_t>(divisor & 0xFF));
        PortIO::outb(0x40, static_cast<uint8_t>((divisor >> 8) & 0xFF));

        intr_def.code = IDT_VECTOR;
        intr_def.callback = reinterpret_cast<uint32_t>(&handler);
        InterruptManager::add_interrupt(&intr_def);
        PIC::enable_irq(IRQ_NUMBER);
    }

    uint32_t ticks() {
        return tick_count;
    }

    void sleep(uint32_t wait_ticks) {
        uint32_t end = tick_count + wait_ticks;
        while (tick_count < end) {
            __asm__ volatile("hlt");
        }
    }
}
