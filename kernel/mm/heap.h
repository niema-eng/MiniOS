#pragma once
#include "../core/ktypes.h"

namespace Heap {
    void init();
    void* malloc(uint32_t size);
    void free(void* ptr);
    uint32_t used_bytes();
}
