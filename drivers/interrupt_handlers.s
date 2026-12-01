global load_idt

; load_idt(u32int idtr_address)
load_idt:
    mov eax, [esp + 4]
    lidt [eax]
    ret