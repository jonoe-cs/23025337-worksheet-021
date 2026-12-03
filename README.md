Operating Systems - Worksheet 2.1
Jonathan Elves - 23025337

Introduction

This worksheet involved creating a basic operating system kernel. A kernel is the main part of an operating system. It helps the computer run programs and communicate with its hardware. I used Assembly and C to create a kernel that can start, perform calculations and display text.

Collaboration

This project is an individual submission, all code, testing and documentation were completed by me.

Development environment

- Languages: C and Assembly
- Assembler: NASM
- Compiler: GCC
- Emulator: QEMU
- Bootloader: GRUB
- Build tool: Make

Project files

- source/loader.s: Starts the kernel.
- source/kmain.c: Contains the main kernel code.
- link.ld: Controls where the kernel is placed in memory.
- drivers/framebuffer.c: Displays text on the screen.
- drivers/framebuffer.h: Contains framebuffer declarations.
- drivers/io.s and drivers/io.h: Handle low-level input and output.
- Makefile: Builds and runs the project.
- screenshots/: Contains project evidence.

Tasks

Task 1 – Bootloader

The bootloader starts the kernel when the virtual machine turns on. It prepares the system and then starts the main C function.

Task 2 – Linker script

The linker script decides where the kernel is stored in memory. I set the kernel to start at the 1MB memory address.

Task 3 – C functions

I created three functions to perform calculations:

- Addition
- Multiplication
- Subtraction

These show that the kernel can run C code.

Task 4 – EAX register

EAX is a register inside the CPU. I used it to return the value 0xCAFEBABE. This helps show that the kernel has reached the expected point in its execution.

Task 5 – Framebuffer

The framebuffer allows the kernel to display text on the screen. I created functions to display characters and messages and to clear the screen.

Building and running

Build the project - make
Run it using QEMU - make run
Clean the project - make clean

Testing

Building the kernel             - Pass
Starting the kernel             - Pass
Running the C calculations      - Pass
Checking the EAX value          - Pass
Displaying the text on screen   - Pass

Evidence

Framebuffer output  : ![Framebuffer Output](screenshots/framebuffer_output.png)
EAX register        : ![EAX Log](screenshots/eax_log.png)
OS & Calculations   : ![OS & Calc](screenshots/w21output.png)

What I learned

This worksheet helped me understand how a basic operating system starts. I learned how Assembly and C work together, how the kernel is loaded into memory, how CPU registers work and how the framebuffer can be used to display information on the screen.