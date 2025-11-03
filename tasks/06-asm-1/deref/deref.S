.intel_syntax noprefix
.section .note.GNU-stack

.section .text

.global Deref
Deref:
    mov rax, rdi
    sub rsi, 0
    jz .end
.L1:
    mov rax, [rax]
    sub rsi, 1
    jnz .L1
    ret
.end:
    ret