.intel_syntax noprefix
.section .note.GNU-stack

.section .rodata, "a", @progbits
write_fmt:
    .asciz "%d\n"

.text
.global Solve
Solve:
   push rbp
   mov rbp, rsp
   jmp Process + 8
   mov rsp, rbp
   pop rbp
   ret

.print:
    mov rsi, rax
    lea rdi, [rip + write_fmt]
    xor rax, rax
    call printf
    mov rsp, rbp
    pop rbp
    xor rax, rax
    ret

