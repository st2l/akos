    global max_elements

    section .text
max_elements:
    xor eax, eax
    test rcx, rcx
    jz .done
.loop:
    mov r10d, [rdx + rax*4]
    mov r11d, [r8 + rax*4]
    cmp r10d, r11d
    jae .a_greater_or_equal
    mov r10d, r11d
.a_greater_or_equal:
    mov [r9 + rax*4], r10d
    inc rax
    cmp rax, rcx
    jb .loop
.done:
    ret
