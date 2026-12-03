#include "pic.h"
#include "io.h"

void pic_remap(s32int offset1, s32int offset2) {
    u8int mask1 = inb(PIC1_DATA);
    u8int mask2 = inb(PIC2_DATA);

    /* Start initialization sequence in cascade mode */
    outb(PIC1_COMMAND, ICW1_INIT | ICW1_ICW4);
    outb(PIC2_COMMAND, ICW1_INIT | ICW1_ICW4);

    /* Set vector offsets (32..39 for master, 40..47 for slave) */
    outb(PIC1_DATA, (u8int)offset1);
    outb(PIC2_DATA, (u8int)offset2);

    /* Tell Master PIC there is a slave at IRQ2 (0x04), and Slave cascade ID is 2 */
    outb(PIC1_DATA, 0x04);
    outb(PIC2_DATA, 0x02);

    /* Set 8086/88 mode */
    outb(PIC1_DATA, ICW4_8086);
    outb(PIC2_DATA, ICW4_8086);

    /* Restore saved masks, then unmask IRQ1 (keyboard) on PIC1 */
    outb(PIC1_DATA, mask1);
    outb(PIC2_DATA, mask2);
    outb(PIC1_DATA, (inb(PIC1_DATA) & ~(1 << 1)) | (1 << 0));
}

void pic_acknowledge(u32int interrupt) {
    if (interrupt < PIC1_OFFSET || interrupt >= PIC2_OFFSET + 8) {
        return;
    }

    u32int irq = interrupt - PIC1_OFFSET;
    if (irq >= 8) {
        outb(PIC2_COMMAND, PIC_EOI);
    }
    outb(PIC1_COMMAND, PIC_EOI);
}