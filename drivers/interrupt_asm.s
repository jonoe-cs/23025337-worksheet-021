global interrupt_handler_33
extern interrupt_handler

interrupt_handler_33:
    push eax
    push ebx
    push ecx
    push edx
    push esi
    push edi
    push ebp

    push dword 33
    call interrupt_handler
    add esp, 4

    pop ebp
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop eax

    iret