.intel_syntax noprefix
.section .note.GNU-stack

.text
# uint64_t Indirect.Call(
#     uint64_t (*rax)(uint64_t, uint64_t),
#     uint64_t (*rbx)(),
#     uint64_t (*rcx)()
# );
.global Indirect.Call
Indirect.Call:
    push rbp
    mov rbp, rsp
    push rdx
    push rdi
    push rsi
    push r8
    push r9
    push r10
    push r11
    push r12
    push r13
    push r14
    push r15
    mov r12, rax
    mov r13, rbx
    mov r14, rcx
    sub rsp, 8
    call r13
    mov r15, rax
    call r14
    mov rsi, rax
    mov rdi, r15
    call r12
    add rsp, 8
    mov rbx, r13
    mov rcx, r14
    pop r15
    pop r14
    pop r13
    pop r12
    pop r11
    pop r10
    pop r9
    pop r8
    pop rsi
    pop rdi
    pop rdx
    pop rbp
    ret
