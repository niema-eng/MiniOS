#pragma once
#include "../core/ktypes.h"

namespace Syscall {
    int fork();
    int write(const char* text);
    int getpid();
}
