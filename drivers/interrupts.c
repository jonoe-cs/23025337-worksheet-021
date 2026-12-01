#include "interrupts.h"
#include "pic.h"
#include "keyboard.h"
#include "hardware_interrupt_enabler.h"
#include "framebuffer.h"

#define INPUT_BUF_SIZE 256

extern void load_idt(u32int idtr_address);
extern void interrupt_handler_33(void);

static struct idt_entry idt[IDT_NUM_ENTRIES];
static struct idt_ptr   idtr;

/* Circular ring buffer for decoded ASCII characters */
static volatile char key_buffer[INPUT_BUF_SIZE];
static volatile u32int write_idx = 0;
static volatile u32int read_idx  = 0;

static void buffer_push(char c) {
    u32int next_write = (write_idx + 1) % INPUT_BUF_SIZE;
    if (next_write != read_idx) { /* Drop if full */
        key_buffer[write_idx] = c;
        write_idx = next_write;
    }
}

static s32int buffer_pop(char *out) {
    if (read_idx == write_idx) {
        return 0; /* Empty */
    }
    *out = key_buffer[read_idx];
    read_idx = (read_idx + 1) % INPUT_BUF_SIZE;
    return 1;
}

static void idt_set_gate(u8int num, u32int base, u16int sel, u8int flags) {
    idt[num].offset_low  = (u16int)(base & 0xFFFF);
    idt[num].selector    = sel;
    idt[num].zero        = 0;
    idt[num].type_attr   = flags;
    idt[num].offset_high = (u16int)((base >> 16) & 0xFFFF);
}

void interrupts_init(void) {
    for (u32int i = 0; i < IDT_NUM_ENTRIES; i++) {
        idt_set_gate((u8int)i, 0, KERNEL_CODE_SEG, IDT_INTERRUPT_GATE);
    }

    /* Remap PIC so IRQ0..7 -> 32..39 and IRQ8..15 -> 40..47 */
    pic_remap(PIC1_OFFSET, PIC2_OFFSET);

    /* Register IRQ1 (keyboard) at interrupt vector 33 */
    idt_set_gate(KEYBOARD_INTERRUPT_VEC, (u32int)interrupt_handler_33,
                 KERNEL_CODE_SEG, IDT_INTERRUPT_GATE);

    idtr.limit = (u16int)(sizeof(struct idt_entry) * IDT_NUM_ENTRIES - 1);
    idtr.base  = (u32int)&idt;

    load_idt((u32int)&idtr);
    enable_hardware_interrupts();
}

void interrupt_handler(u32int interrupt) {
    if (interrupt == KEYBOARD_INTERRUPT_VEC) {
        u8int scancode = keyboard_read_scancode();
        char c = scancode_to_ascii(scancode);
        if (c != 0) {
            buffer_push(c);
        }
    }
    pic_acknowledge(interrupt);
}

char getc(void) {
    char c = 0;
    while (!buffer_pop(&c)) {
        __asm__ volatile ("hlt");
    }
    return c;
}

u32int readline(char *buf, u32int max_len) {
    if (max_len == 0) {
        return 0;
    }

    u32int idx = 0;
    while (idx < max_len - 1) {
        char c = getc();

        if (c == '\n' || c == '\r') {
            fb_putc('\n');
            break;
        } else if (c == '\b') {
            if (idx > 0) {
                idx--;
                fb_backspace();
            }
        } else {
            buf[idx++] = c;
            fb_putc(c);
        }
    }

    buf[idx] = '\0';
    return idx;
}