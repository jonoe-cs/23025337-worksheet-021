global inb
global outb
global outw

; inb(unsigned short port) -> returns byte in AL
inb:
    mov dx, [esp + 4]
    xor eax, eax
    in al, dx
    ret

; outb(unsigned short port, unsigned char data)
outb:
    mov dx, [esp + 4]
    mov al, [esp + 8]
    out dx, al
    ret

; outw(unsigned short port, unsigned short data)
outw:
    mov dx, [esp + 4]
    mov ax, [esp + 6]
    out dx, ax
    ret