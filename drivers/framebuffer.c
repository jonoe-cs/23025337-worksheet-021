#include "framebuffer.h"
#include "io.h"

#define FB_ADDRESS   0x000B8000
#define FB_COLS      80
#define FB_ROWS      25
#define FB_CMD_PORT  0x3D4
#define FB_DATA_PORT 0x3D5
#define FB_HIGH_BYTE 14
#define FB_LOW_BYTE  15

static u8int *const fb = (u8int *)FB_ADDRESS;
static u16int cursor_pos = 0; /* 0 .. 2000 */
static u8int  fb_attr = (VGA_BLACK << 4) | VGA_LIGHT_GREY;

static void fb_move_hw_cursor(void) {
    outb(FB_CMD_PORT, FB_HIGH_BYTE);
    outb(FB_DATA_PORT, (u8int)((cursor_pos >> 8) & 0xFF));
    outb(FB_CMD_PORT, FB_LOW_BYTE);
    outb(FB_DATA_PORT, (u8int)(cursor_pos & 0xFF));
}

static void fb_scroll_if_needed(void) {
    if (cursor_pos < FB_COLS * FB_ROWS) {
        fb_move_hw_cursor();
        return;
    }

    u32int row_bytes = FB_COLS * 2;
    for (u32int r = 1; r < FB_ROWS; r++) {
        for (u32int c = 0; c < row_bytes; c++) {
            fb[(r - 1) * row_bytes + c] = fb[r * row_bytes + c];
        }
    }

    u32int last_row_start = (FB_ROWS - 1) * row_bytes;
    for (u32int col = 0; col < FB_COLS; col++) {
        fb[last_row_start + col * 2] = ' ';
        fb[last_row_start + col * 2 + 1] = fb_attr;
    }

    cursor_pos = FB_COLS * (FB_ROWS - 1);
    fb_move_hw_cursor();
}

void fb_clear(void) {
    for (u32int i = 0; i < FB_COLS * FB_ROWS; i++) {
        fb[i * 2] = ' ';
        fb[i * 2 + 1] = fb_attr;
    }
    cursor_pos = 0;
    fb_move_hw_cursor();
}

void fb_putc(char c) {
    if (c == '\n') {
        cursor_pos = ((cursor_pos / FB_COLS) + 1) * FB_COLS;
        fb_scroll_if_needed();
        return;
    }
    if (c == '\r') {
        cursor_pos = (cursor_pos / FB_COLS) * FB_COLS;
        fb_move_hw_cursor();
        return;
    }
    if (c == '\t') {
        u16int spaces = 4 - (cursor_pos % 4);
        for (u16int i = 0; i < spaces; i++) {
            fb_putc(' ');
        }
        return;
    }

    fb[cursor_pos * 2] = (u8int)c;
    fb[cursor_pos * 2 + 1] = fb_attr;
    cursor_pos++;
    fb_scroll_if_needed();
}

void fb_write(const char *str) {
    for (u32int i = 0; str[i] != '\0'; i++) {
        fb_putc(str[i]);
    }
}

void fb_backspace(void) {
    if (cursor_pos == 0) {
        return;
    }
    cursor_pos--;
    fb[cursor_pos * 2] = ' ';
    fb[cursor_pos * 2 + 1] = fb_attr;
    fb_move_hw_cursor();
}