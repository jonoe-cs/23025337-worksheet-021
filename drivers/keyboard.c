#include "keyboard.h"
#include "io.h"

/* US QWERTY Scan Code Set 1 (make codes 0x00 - 0x3A) */
static const char scancode_ascii_table[128] = {
    0,    27,  '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0,    'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
    0,    '\\','z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,
    '*',  0,   ' ', 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, /* F1-F10 */
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

u8int keyboard_read_scancode(void) {
    return inb(KEYBOARD_DATA_PORT);
}

char scancode_to_ascii(u8int scancode) {
    /* Bit 7 (0x80) set indicates a key release (break code) */
    if (scancode & 0x80) {
        return 0;
    }
    return scancode_ascii_table[scancode];
}