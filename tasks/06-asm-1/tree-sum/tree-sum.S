.intel_syntax noprefix
.section .note.GNU-stack

.section .text

.global TreeSum
TreeSum:
    mov rax, 0
    add rdi, 0
    jz .end
    sub rsp, 8
    mov [rsp], rbx
    sub rsp, 8
    mov [rsp], rsi
    mov rbx, 0
    add rbx, [rdi]
    mov rsi, rdi
    mov rdi, [rsi + 8]
    call TreeSum
    add rbx, rax
    mov rdi, [rsi + 16]
    call TreeSum
    add rbx, rax
    mov rax, rbx
    mov rsi, [rsp]
    add rsp, 8
    mov rbx, [rsp]
    add rsp, 8
.end:
    ret