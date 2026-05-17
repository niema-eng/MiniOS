#pragma once
#include "../core/ktypes.h"

namespace Scheduler {
    void init();
    void on_tick();
    void yield();
    uint32_t current_pid();
}
