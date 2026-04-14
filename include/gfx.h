#ifndef GFX_H
#define GFX_H

#include "types.h"

typedef struct {
    uint32_t addr;
    uint32_t pitch;
    uint32_t width;
    uint32_t height;
    uint8_t bpp;
} framebuffer_t;

int gfx_init(uint32_t magic, uint32_t mb2_addr);
void gfx_clear(uint32_t color);
void gfx_putpixel(int x, int y, uint32_t color);
void gfx_fill_rect(int x, int y, int w, int h, uint32_t color);
void gfx_draw_rect(int x, int y, int w, int h, uint32_t color);
void gfx_draw_text(int x, int y, const char* s, uint32_t fg, uint32_t bg);
framebuffer_t* gfx_fb(void);

#endif
