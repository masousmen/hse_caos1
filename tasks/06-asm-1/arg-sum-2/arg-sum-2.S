.intel_syntax noprefix
.section .note.GNU-stack

.section .text

.global ArgSumShort
ArgSumShort:
    mov rax, rdi
    mov rdi, [rsi]
    add rax, rdi
    mov rsi, [rdx]
    mov rdi, [rsi]
    add rax, rdi
    ret

.global ArgSumLong
ArgSumLong:
    mov rdi, r9
    mov rsi, [rsp + 8]
    mov rdx, [rsp + 16]
    jmp ArgSumShort
    ret
