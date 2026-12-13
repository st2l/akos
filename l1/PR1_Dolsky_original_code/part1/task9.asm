    global _start

section .data
    input_word   dw 0x01
    result       db 0

section .bss align=8
    out_buf      resb 20

section .text

print_result:
    lea rsi, [rel out_buf + 19]
    mov byte [rsi], 10
    movzx eax, byte [rel result]
    test eax, eax
    jnz .convert
    dec rsi
    mov byte [rsi], '0'
    jmp .write

.convert:
    mov ecx, 10

.digit:
    xor edx, edx
    div ecx
    add dl, '0'
    dec rsi
    mov [rsi], dl
    test eax, eax
    jnz .digit

.write:
    lea rdx, [rel out_buf + 20]
    sub rdx, rsi
    mov edi, 1
    mov eax, 1
    syscall
    ret

exit_program:
    xor edi, edi
    mov eax, 60
    syscall

_start:
    movzx ebx, word [rel input_word]
    xor ecx, ecx
    mov eax, ebx
    and eax, 1
    shr ebx, 1
    mov edx, 15

.check_pair:
    mov r8d, ebx
    and r8d, 1
    cmp eax, r8d
    je .same
    inc ecx

.same:
    mov eax, r8d
    shr ebx, 1
    dec edx
    jnz .check_pair

    mov [rel result], cl
    call print_result
    call exit_program
