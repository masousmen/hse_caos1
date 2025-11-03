.intel_syntax noprefix
.section .note.GNU-stack

.section .text

.global IncRef
IncRef:
    add qword ptr [rdi + 8], 1
    ret

.global DecRef
DecRef:
    sub rsp, 8
    mov [rsp], rbx
    add rdi, 0
    jz .dec_end
.loop:
    sub qword ptr [rdi + 8], 1
    jnz .dec_end
    mov rbx, qword ptr [rdi]
    call free
    mov rdi, rbx
    add rdi, 0
    jnz .loop
.dec_end:
    mov rbx, [rsp]
    add rsp, 8
    ret

.global Push
Push:
    sub rsp, 24
    mov qword ptr [rsp], rdi
    mov qword ptr [rsp + 8], rsi
    mov rdi, 24
    call malloc
    mov rdx, qword ptr [rsp]
    add rsp, 8
    mov rsi, qword ptr [rsp]
    add rsp, 16
    add rax, 0
    jz .push_end
    mov qword ptr [rax], rdx
    mov qword ptr [rax + 8], 1
    mov qword ptr [rax + 16], rsi
    add rdx, 0
    jz .push_end
    sub rsp, 8
    mov rdi, rdx
    call IncRef
    add rsp, 8
.push_end:
    ret
