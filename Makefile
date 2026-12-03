CC = gcc
CFLAGS = -m32 -nostdlib -fno-builtin -fno-stack-protector -nostartfiles -nodefaultlibs -Wall -Wextra -Idrivers
AS = nasm
ASFLAGS = -f elf32
LD = ld
LDFLAGS = -m elf_i386 -T link.ld --no-warn-rwx-segments

OBJECTS = source/loader.o source/kmain.o drivers/io.o drivers/framebuffer.o

all: os.iso

os.iso: kernel.elf
	cp kernel.elf iso/boot/kernel.elf
	genisoimage -R \
		-b boot/grub/stage2_eltorito \
		-no-emul-boot \
		-boot-load-size 4 \
		-A os \
		-input-charset utf8 \
		-quiet \
		-boot-info-table \
		-o os.iso \
		iso

kernel.elf: $(OBJECTS)
	$(LD) $(LDFLAGS) $(OBJECTS) -o kernel.elf

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.s
	$(AS) $(ASFLAGS) $< -o $@

run: os.iso
	qemu-system-i386 -cdrom os.iso -m 32 -display curses -d cpu -D logQ.txt

clean:
	rm -f source/*.o drivers/*.o kernel.elf os.iso iso/boot/kernel.elf logQ.txt

.PHONY: all run clean