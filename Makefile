OBJECTS =src/loader.o src/kmain.o
CC = gcc
CFLAGS = -m32 -nostdlib -fno-builtin -fno-stack-protector -nostartfiles -nodefaultlibs -Wall -Wextra
LDFLAGS = -m elf_i386 -T link.ld
AS = nasm
ASFLAGS = -f elf32

all: kernel.elf

kernel.elf: $(OBJECTS)			
		ld $(LDFLAGS) $(OBJECTS) -o kernel.elf

src/loader.o: src/loader.s
		$(AS) $(ASFLAGS) src/loader.s -o src/loader.o

src/kmain.o: src/kmain.c
		$(CC) $(CFLAGS) -c src/kmain.c -o src/kmain.o

clean:
		rm -f src/*.o kernel.elf

run: kernel.elf
		qemu-system-i386 -nographic -kernel kernel.elf