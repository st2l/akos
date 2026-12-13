.intel_syntax noprefix
.text
.globl max_elements
.type max_elements, @function
max_elements:
    xor eax, eax
    test rdi, rdi
    jz done
loop:
    mov r8d, [rsi + rax*4]
    mov r9d, [rdx + rax*4]
    cmp r8d, r9d
    jae store
    mov r8d, r9d
store:
    mov [rcx + rax*4], r8d
    inc rax
    cmp rax, rdi
    jb loop
done:
    ret
.size max_elements, .-max_elements
.section .note.GNU-stack,"",@progbits
