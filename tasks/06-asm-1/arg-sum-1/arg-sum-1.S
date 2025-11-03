.intel_syntax noprefix
.section .note.GNU-stack

.section .text

.global ArgSum
ArgSum:
    add rdi, rsi
    add rdi, rdx
    add rdi, rcx
    mov rax, rdi
    ret
