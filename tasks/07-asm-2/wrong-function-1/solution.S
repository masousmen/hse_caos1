.intel_syntax noprefix
.section .note.GNU-stack

.section .rodata, "a", @progbits
write_fmt:
    .asciz "%d\n"

.text
.global Solve
Solve:
    push rbp
    mov  rbp, rsp
    mov  [rsp - 16], rbp
    lea  rax, [rip + .print]
    mov  [rsp - 8], rax
    sub rsp, 16
    mov  rbp, rsp
    jmp  Process

.print:
    mov rsi, rax
    lea rdi, [rip + write_fmt]
    xor rax, rax
    call printf

    mov rsp, rbp
    pop rbp
    xor rax, rax
    ret
