.intel_syntax noprefix
.section .note.GNU-stack

.text

.global my.args.forward
my.args.forward:
    push rbp
    mov rbp, rsp
    mov rax, rdi
    mov rdi, rdx
    mov rdx, rsi
    mov rsi, rax
    call process
    mov rsp, rbp
    pop rbp
    neg rax
    ret
