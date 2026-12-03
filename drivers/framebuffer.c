#include "framebuffer.h"
#include "io.h"

#define FB_COMMAND_PORT 0x3D4
#define FB_DATA_PORT    0x3D5
#define FB_HIGH_BYTE_COMMAND 14
#define FB_LOW_BYTE_COMMAND  15

static char *fb = (char *) 0x000B8000;
static unsigned short cursor_x = 0;
static unsigned short cursor_y = 0;

void fb_move(unsigned short x, unsigned short y)
{
    cursor_x = x;
    cursor_y = y;
    unsigned short pos = y * 80 + x;

    outb(FB_COMMAND_PORT, FB_HIGH_BYTE_COMMAND);
    outb(FB_DATA_PORT, (pos >> 8) & 0x00FF);
    outb(FB_COMMAND_PORT, FB_LOW_BYTE_COMMAND);
    outb(FB_DATA_PORT, pos & 0x00FF);
}

void fb_write_cell(unsigned short x, unsigned short y, char c, unsigned char fg, unsigned char bg)
{
    unsigned int index = (y * 80 + x) * 2;
    fb[index] = c;
    fb[index + 1] = ((bg & 0x0F) << 4) | (fg & 0x0F);
}

void fb_write_str(const char *str, unsigned char fg, unsigned char bg)
{
    while (*str) {
        if (*str == '\n') {
            cursor_x = 0;
            cursor_y++;
        } else {
            fb_write_cell(cursor_x, cursor_y, *str, fg, bg);
            cursor_x++;
            if (cursor_x >= 80) {
                cursor_x = 0;
                cursor_y++;
            }
        }
        str++;
    }
    fb_move(cursor_x, cursor_y);
}

void fb_write_int(int num, unsigned char fg, unsigned char bg)
{
    char buffer[16];
    int i = 0;

    if (num == 0) {
        fb_write_str("0", fg, bg);
        return;
    }

    if (num < 0) {
        fb_write_str("-", fg, bg);
        num = -num;
    }

    while (num > 0) {
        buffer[i++] = (num % 10) + '0';
        num /= 10;
    }

    while (i > 0) {
        char c[2] = { buffer[--i], '\0' };
        fb_write_str(c, fg, bg);
    }
}

void fb_clear(void)
{
    for (unsigned short y = 0; y < 25; y++) {
        for (unsigned short x = 0; x < 80; x++) {
            fb_write_cell(x, y, ' ', FB_WHITE, FB_BLACK);
        }
    }
    fb_move(0, 0);
}
