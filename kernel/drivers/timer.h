#pragma once
#include "../core/ktypes.h"

namespace Timer {
    void init(uint32_t frequency_hz);
    uint32_t ticks();
    void sleep(uint32_t wait_ticks);
}
