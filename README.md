Operating Systems
Worksheet 0, 1, 2.1, 2.2
Jonathan Elves
23025337

The goal of this project was to create a basic shell of a local operating system

Collaboration

This project is an individual submission, all code, testing and documentation were completed by me.

Overview and Architecture

Worksheet 2 Part 2 extends the bare-metal x86 kernel ('os.iso') with hardware interrupt support, PS/2 keyboard input, and an interactive 'myos>' shell built in x86 assembly and C on 'csctcloud.uwe.ac.uk'

Port-Mapped I/O ('drivers/io.s', 'drivers/io.h'): Provides 'inb', 'outb', 'outw', and 'outl' routines so C code can read and write x86 I/O ports ('0x20'/'0x21', '0xA0'/'0xA1', '0x60', and '0x604')

PIC Remapping and EOI ('drivers/pic.c', 'drivers/pic.h'): Remaps IRQ0–IRQ7 to interrupt vectors '0x20'-'0x27' and IRQ8–IRQ15 to '0x28'-'0x2F' so hardware interrupts do not overlap CPU exceptions


