section .text
global efi_main
extern init_framebuffer
extern kernel_main

efi_main:
    push rbx
    push rdi
    push r12
    push r13
    push r14
    push r15

    sub rsp, 40
    mov [rsp+32], rcx
    mov rax, rdx
    mov r12, rdx

    mov rbx, [rax + 0x40] ; ConOut
    mov r13, [rax + 0x40] ; ConOut
    mov rdi, [rbx + 8]
    mov rcx, rbx
    lea rdx, [rel message]
    call rdi

    mov rbx, [r12 + 0x60] ; Boot Services
    mov rdi, [rbx + 0x140]
    lea rcx, [rel gop_guid]
    xor edx, edx
    lea r8, [rel gop_interface]
    call rdi
    test rax, rax
    jz success
    jmp failure

    success:
        mov rdi, [r13 + 8]
        mov rcx, r13
        lea rdx, [rel success_message]
        call rdi
        mov rax, [rel gop_interface]
        mov rbx, [rax + 0x18]

        mov r14, [rbx + 0x08] ; mode info
        mov rax, [rbx + 0x18] ; fb adress 
        mov ecx, [r14 + 0x04] ; width
        mov edx, [r14 + 0x08] ; height
        mov r9d, [r14 + 0x20] ; pixels per scan line

        mov r15, rax    ; saving framebuffer
        mov r10, rcx    ; saving width
        mov r11, rdx    ; saving height

        mov rcx, r15    ; argument 1: framebuffer
        mov edx, r10d   ; argument 2: width
        mov r8d, r11d   ; argument 3: height
        call init_framebuffer
        
        mov rcx, r12
        mov rdx, [rsp+32]
        call kernel_main
        jmp $

    failure:
        mov rdi, [r13 + 8]
        mov rcx, r13
        lea rdx, [rel failure_message]
        call rdi
        jmp $
    ; add rsp, 40
    
    ; pop r15
    ; pop r14
    ; pop r13
    ; pop r12
    ; pop rdi
    ; pop rbx

    ; mov rax, 0
    ; ret

section .data
message: dw 'W', 'e', 'l', 'c', 'o', 'm', 'e', ' ', 't', 'o', ' ', 'T', 'e', 'l', 'p', 'O', 'S', 0
success_message: dw 'G', 'O', 'P', ' ', 'F', 'O', 'U', 'N', 'D', '!', 0
failure_message: dw 'G', 'O', 'P', ' ', 'E', 'R', 'R', 'O', 'R', '!', 0
gop_guid:
    dd 0x9042A9DE
    dw 0x23DC
    dw 0x4A38
    db 0x96, 0xFB, 0x7A, 0xDE, 0xD0, 0x80, 0x51, 0x6A
gop_interface: dq 0