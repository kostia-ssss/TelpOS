section .text
global efi_main

efi_main:
    push rbx
    push rdi
    sub rsp, 40
    mov rax, rdx
    mov rbx, [rax + 0x40]
    mov rdi, [rbx + 8]
    mov rcx, rbx
    lea rdx, [rel message]
    call rdi
    jmp $
    add rsp, 40
    pop rdi
    pop rbx
    mov rax, 0
    ret

section .data
message: dw 'W', 'e', 'l', 'c', 'o', 'm', 'e', ' ', 't', 'o', ' ', 'T', 'e', 'l', 'p', 'O', 'S', 0