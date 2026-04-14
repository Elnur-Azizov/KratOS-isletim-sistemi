#include "../include/desktop.h"
#include "../include/gfx.h"
#include "../include/keyboard.h"

#define COL_BG        0x001018
#define COL_TOP       0x111111
#define COL_TASK      0x0B0B0B
#define COL_PANEL     0x16202A
#define COL_BORDER    0xA00020
#define COL_TEXT      0xFFFFFF
#define COL_DIM       0xC8D0D8
#define COL_ACCENT    0xC00020
#define COL_ICON      0x243447
#define COL_SELECT    0x00A0FF

enum {
    WIN_NONE = 0,
    WIN_TERMINAL,
    WIN_FILES,
    WIN_ABOUT
};

static int selected_icon = 0;
static int active_window = WIN_TERMINAL;

static const char* icon_names[3] = {
    "Terminal",
    "Files",
    "About"
};

static void draw_top_bar(framebuffer_t* fb) {
    gfx_fill_rect(0, 0, fb->width, 28, COL_TOP);
    gfx_draw_text(12, 10, "KratOS Desktop Stage 2", COL_TEXT, COL_TOP);
    gfx_draw_text((int)fb->width - 130, 10, "31 Mar 23:59", COL_TEXT, COL_TOP);
}

static void draw_taskbar(framebuffer_t* fb) {
    gfx_fill_rect(0, (int)fb->height - 36, fb->width, 36, COL_TASK);
    gfx_fill_rect(10, (int)fb->height - 28, 92, 20, COL_ACCENT);
    gfx_draw_text(24, (int)fb->height - 24, "K Menu", COL_TEXT, COL_ACCENT);

    gfx_draw_text(130, (int)fb->height - 24, "Arrows move", COL_TEXT, COL_TASK);
    gfx_draw_text(270, (int)fb->height - 24, "Enter open", COL_TEXT, COL_TASK);
    gfx_draw_text(400, (int)fb->height - 24, "Esc close", COL_TEXT, COL_TASK);

    if (active_window == WIN_NONE) {
        gfx_draw_text((int)fb->width - 120, (int)fb->height - 24, "desktop", COL_TEXT, COL_TASK);
    } else if (active_window == WIN_TERMINAL) {
        gfx_draw_text((int)fb->width - 140, (int)fb->height - 24, "Terminal", COL_TEXT, COL_TASK);
    } else if (active_window == WIN_FILES) {
        gfx_draw_text((int)fb->width - 120, (int)fb->height - 24, "Files", COL_TEXT, COL_TASK);
    } else if (active_window == WIN_ABOUT) {
        gfx_draw_text((int)fb->width - 120, (int)fb->height - 24, "About", COL_TEXT, COL_TASK);
    }
}

static void draw_icons(void) {
    int base_x = 40;
    int base_y = 80;
    int step_y = 130;

    for (int i = 0; i < 3; i++) {
        int y = base_y + i * step_y;
        uint32_t border = (i == selected_icon && active_window == WIN_NONE) ? COL_SELECT : COL_BORDER;

        gfx_fill_rect(base_x, y, 72, 72, COL_ICON);
        gfx_draw_rect(base_x, y, 72, 72, border);
        gfx_draw_text(base_x + 6, y + 84, icon_names[i], COL_TEXT, COL_BG);
    }
}

static void draw_window_frame(const char* title) {
    int x = 220, y = 120, w = 520, h = 320;

    gfx_fill_rect(x, y, w, h, COL_PANEL);
    gfx_draw_rect(x, y, w, h, COL_BORDER);

    gfx_fill_rect(x, y, w, 26, COL_TOP);
    gfx_draw_text(x + 10, y + 9, title, COL_TEXT, COL_TOP);

    gfx_fill_rect(x + w - 36, y + 5, 20, 16, COL_ACCENT);
}

static void draw_terminal_window(void) {
    draw_window_frame("KratOS Terminal");

    gfx_draw_text(240, 170, "Boot ok.", COL_TEXT, COL_PANEL);
    gfx_draw_text(240, 194, "Use Arrows and Enter.", COL_DIM, COL_PANEL);
    gfx_draw_text(240, 218, "Esc closes the window.", COL_DIM, COL_PANEL);
}

static void draw_files_window(void) {
    draw_window_frame("KratOS Files");

    gfx_draw_text(240, 170, "/ramfs", COL_TEXT, COL_PANEL);
    gfx_draw_text(240, 194, "notes.txt", COL_DIM, COL_PANEL);
    gfx_draw_text(240, 218, "readme.txt", COL_DIM, COL_PANEL);
    gfx_draw_text(240, 242, "system.log", COL_DIM, COL_PANEL);
}

static void draw_about_window(void) {
    draw_window_frame("About KratOS");

    gfx_draw_text(240, 170, "KratOS Stage 2", COL_TEXT, COL_PANEL);
    gfx_draw_text(240, 194, "Bootable framebuffer desktop.", COL_DIM, COL_PANEL);
    gfx_draw_text(240, 218, "Keyboard navigation active.", COL_DIM, COL_PANEL);
    gfx_draw_text(240, 242, "Mouse is next stage.", COL_DIM, COL_PANEL);
}

void desktop_init(void) {
    selected_icon = 0;
    active_window = WIN_TERMINAL;
}

void desktop_render(void) {
    framebuffer_t* fb = gfx_fb();

    gfx_clear(COL_BG);
    draw_top_bar(fb);
    draw_taskbar(fb);
    draw_icons();

    if (active_window == WIN_TERMINAL) {
        draw_terminal_window();
    } else if (active_window == WIN_FILES) {
        draw_files_window();
    } else if (active_window == WIN_ABOUT) {
        draw_about_window();
    }
}

int desktop_handle_key(int key) {
    if (key == KEY_NONE) return 0;

    if (active_window != WIN_NONE) {
        if (key == KEY_ESC) {
            active_window = WIN_NONE;
            return 1;
        }
        return 0;
    }

    if (key == KEY_UP || key == KEY_LEFT) {
        if (selected_icon > 0) {
            selected_icon--;
            return 1;
        }
        return 0;
    }

    if (key == KEY_DOWN || key == KEY_RIGHT) {
        if (selected_icon < 2) {
            selected_icon++;
            return 1;
        }
        return 0;
    }

    if (key == KEY_ENTER) {
        if (selected_icon == 0) active_window = WIN_TERMINAL;
        if (selected_icon == 1) active_window = WIN_FILES;
        if (selected_icon == 2) active_window = WIN_ABOUT;
        return 1;
    }

    return 0;
}
