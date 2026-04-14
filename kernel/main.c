#include "../include/gfx.h"
#include "../include/desktop.h"
#include "../include/keyboard.h"

static void fallback_text(void) {
    volatile unsigned short* vga = (volatile unsigned short*)0xB8000;
    const char* msg = "FRAMEBUFFER INIT FAILED";
    for (int i = 0; msg[i] != '\0'; i++) {
        vga[i] = (0x0F << 8) | msg[i];
    }
    for (;;) {
        __asm__ __volatile__("hlt");
    }
}

void kernel_main(unsigned int magic, unsigned int mb2_addr) {
    if (!gfx_init(magic, mb2_addr)) {
        fallback_text();
    }

    desktop_init();
    desktop_render();

    for (;;) {
        int key = keyboard_poll_key();
        if (desktop_handle_key(key)) {
            desktop_render();
        }
    }
}
