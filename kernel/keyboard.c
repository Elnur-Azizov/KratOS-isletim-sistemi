#include "../include/types.h"
#include "../include/keyboard.h"

static inline uint8_t inb(uint16_t port) {
    uint8_t ret;
    __asm__ __volatile__("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

int keyboard_poll_key(void) {
    static int e0 = 0;

    if (!(inb(0x64) & 1)) {
        return KEY_NONE;
    }

    uint8_t sc = inb(0x60);

    if (sc == 0xE0) {
        e0 = 1;
        return KEY_NONE;
    }

    if (sc & 0x80) {
        return KEY_NONE;
    }

    if (e0) {
        e0 = 0;
        switch (sc) {
            case 0x48: return KEY_UP;
            case 0x50: return KEY_DOWN;
            case 0x4B: return KEY_LEFT;
            case 0x4D: return KEY_RIGHT;
            default: return KEY_NONE;
        }
    }

    switch (sc) {
        case 0x1C: return KEY_ENTER;
        case 0x01: return KEY_ESC;
        default: return KEY_NONE;
    }
}
