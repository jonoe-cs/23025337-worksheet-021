#ifndef INCLUDE_KEYBOARD_H
#define INCLUDE_KEYBOARD_H

#include "type.h"

#define KEYBOARD_DATA_PORT 0x60

u8int keyboard_read_scancode(void);
char  scancode_to_ascii(u8int scancode);

#endif