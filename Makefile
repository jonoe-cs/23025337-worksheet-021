CC = gcc
CFLAGS = -m32 -nostdlib -fno-builtin -fno-stack-protector -nostartfiles -nodefaultlibs -Wall -Wextra -Idrivers
AS = nasm
ASFLAGS = -f elf32
LD = ld
LDFLAGS = -m elf_i386 -T link.ld --no-warn-rwx-segments

C_SOURCES = $(wildcard source/*.c drivers/*.c)
S_SOURCES = $(wildcard source/*.s drivers/*.s)
OBJECTS = $(S_SOURCES:.s=.o) $(C_SOURCES:.c=.o)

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
	qemu-system-i386 -cdrom os.iso -m 32 -display curses -device isa-debug-exit,iobase=0xf4,iosize=0x04

clean:
	rm -f source/*.o drivers/*.o kernel.elf os.iso iso/boot/kernel.elf logQ.txt