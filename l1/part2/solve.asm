global max_elements

section .text
max_elements:
    xor eax, eax
    test rdi, rdi
    jz .done
.loop:
    mov r8d, [rsi + rax*4]
    mov r9d, [rdx + rax*4]
    cmp r8d, r9d
    jae .store
    mov r8d, r9d
.store:
    mov [rcx + rax*4], r8d
    inc rax
    cmp rax, rdi
    jb .loop
.done:
    ret

section .note.GNU-stack noalloc noexec nowrite progbits
