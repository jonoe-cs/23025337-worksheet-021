#ifndef INCLUDE_INTERRUPTS_H
#define INCLUDE_INTERRUPTS_H

#include "type.h"

#define IDT_NUM_ENTRIES 256
#define KERNEL_CODE_SEG 0x08
#define IDT_INTERRUPT_GATE 0x8E
#define KEYBOARD_INTERRUPT_VEC 33

struct idt_entry {
    u16int offset_low;
    u16int selector;
    u8int  zero;
    u8int  type_attr;
    u16int offset_high;
} __attribute__((packed));

struct idt_ptr {
    u16int limit;
    u32int base;
} __attribute__((packed));

void interrupts_init(void);
void interrupt_handler(u32int interrupt);
char getc(void);
u32int readline(char *buf, u32int max_len);

#endif