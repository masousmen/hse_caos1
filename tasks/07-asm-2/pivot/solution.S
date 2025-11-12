.intel_syntax noprefix
.section .note.GNU-stack

.text
.global Partition
Partition:
    push rbp
    mov rbp, rsp
    mov rdx, 0
    mov rcx, 0

.loop:
    movsx r8, word ptr [rbx + rcx * 2]
    cmp r8, rdi
    jl .swap
    jmp .next

.swap:
    mov r9w, word ptr [rbx + rdx * 2]
    mov r8w, word ptr [rbx + rcx * 2]
    mov word ptr [rbx + rdx * 2], r8w
    mov word ptr [rbx + rcx * 2], r9w
    add rdx, 1

.next:
    add rcx, 1
    sub esi, 1
    jnz .loop
    pop rbp
    ret
