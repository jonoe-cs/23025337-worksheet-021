#include "../drivers/framebuffer.h"

int sum_of_three(int a, int b, int c)
{
    return a + b + c;
}

int multiply(int a, int b)
{
    return a * b;
}

int subtract(int a, int b)
{
    return a - b;
}

int kmain(void)
{
    int s = sum_of_three(10, 20, 30);
    int m = multiply(s, 2);
    int res = subtract(m, 15);

    fb_clear();
    fb_move(0, 0);
    fb_write_str("Worksheet 02 Part 1 - Tiny OS Booted!\n", FB_LIGHT_GREEN, FB_BLACK);
    
    fb_move(0, 2);
    fb_write_str("sum_of_three(10, 20, 30) = ", FB_WHITE, FB_BLACK);
    fb_write_int(s, FB_LIGHT_CYAN, FB_BLACK);

    fb_move(0, 3);
    fb_write_str("multiply(60, 2)          = ", FB_WHITE, FB_BLACK);
    fb_write_int(m, FB_LIGHT_CYAN, FB_BLACK);

    fb_move(0, 4);
    fb_write_str("subtract(120, 15)        = ", FB_WHITE, FB_BLACK);
    fb_write_int(res, FB_LIGHT_CYAN, FB_BLACK);

    return 0xCAFEBABE;
}
