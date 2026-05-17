#pragma once
#include "../core/ktypes.h"

namespace Monitor {
    void clear();
    void put_char(char c);
    void write(const char* text);
    void write_dec(uint32_t value);
}
