#ifndef KEYBOARD_H
#define KEYBOARD_H

enum {
    KEY_NONE = 0,
    KEY_UP,
    KEY_DOWN,
    KEY_LEFT,
    KEY_RIGHT,
    KEY_ENTER,
    KEY_ESC
};

int keyboard_poll_key(void);

#endif
