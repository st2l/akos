global _start, input_word, result, finished

section .data
    input_word dw 0xA5A5
    result db 0

section .text
_start:
    movzx ebx, word [rel input_word]
    mov eax, ebx
    and eax, 1
    shr ebx, 1
    xor ecx, ecx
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

finished:
    mov eax, 60
    xor edi, edi
    syscall

section .note.GNU-stack noalloc noexec nowrite progbits
