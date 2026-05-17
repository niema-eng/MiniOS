#include "monitor.h"
#include "../core/portio.h"

namespace Monitor {
    constexpr uint16_t WIDTH = 80;
    constexpr uint16_t HEIGHT = 25;
    constexpr uint8_t COLOR = 0x0F;
    volatile uint16_t* const VGA = reinterpret_cast<volatile uint16_t*>(0xB8000);

    static uint16_t row = 0;
    static uint16_t col = 0;

    static uint16_t entry(char c) {
        return (static_cast<uint16_t>(COLOR) << 8) | static_cast<uint8_t>(c);
    }

    static void move_cursor() {
        uint16_t pos = row * WIDTH + col;
        PortIO::outb(0x3D4, 0x0F);
        PortIO::outb(0x3D5, static_cast<uint8_t>(pos & 0xFF));
        PortIO::outb(0x3D4, 0x0E);
        PortIO::outb(0x3D5, static_cast<uint8_t>((pos >> 8) & 0xFF));
    }

    static void scroll() {
        if (row < HEIGHT) {
            return;
        }

        for (uint16_t y = 1; y < HEIGHT; ++y) {
            for (uint16_t x = 0; x < WIDTH; ++x) {
                VGA[(y - 1) * WIDTH + x] = VGA[y * WIDTH + x];
            }
        }

        for (uint16_t x = 0; x < WIDTH; ++x) {
            VGA[(HEIGHT - 1) * WIDTH + x] = entry(' ');
        }

        row = HEIGHT - 1;
    }

    void clear() {
        for (uint16_t y = 0; y < HEIGHT; ++y) {
            for (uint16_t x = 0; x < WIDTH; ++x) {
                VGA[y * WIDTH + x] = entry(' ');
            }
        }
        row = 0;
        col = 0;
        move_cursor();
    }

    void put_char(char c) {
        if (c == '\n') {
            col = 0;
            ++row;
        } else if (c == '\r') {
            col = 0;
        } else if (c == '\b') {
            if (col > 0) {
                --col;
                VGA[row * WIDTH + col] = entry(' ');
            }
        } else {
            VGA[row * WIDTH + col] = entry(c);
            if (++col >= WIDTH) {
                col = 0;
                ++row;
            }
        }

        scroll();
        move_cursor();
    }

    void write(const char* text) {
        while (*text) {
            put_char(*text++);
        }
    }

    void write_dec(uint32_t value) {
        char buf[11];
        int i = 0;

        if (value == 0) {
            put_char('0');
            return;
        }

        while (value > 0 && i < 10) {
            buf[i++] = static_cast<char>('0' + (value % 10));
            value /= 10;
        }

        while (i > 0) {
            put_char(buf[--i]);
        }
    }
}
