.intel_syntax noprefix
.section .note.GNU-stack

.section .rodata
.enter:
    .string "\n"

.text
.global print_args
print_args:
    mov rax, [rsp]
    lea r8, [rsp + 8]
.print_args:
    mov rbx, [r8]
    add rbx, 0
    je .print_enter
    mov rcx, 0
.args_read:
    mov al, [rbx + rcx]
    cmp al, 0
    je .args_write
    add rcx, 1
    jmp .args_read
.args_write:
    mov rax, 1
    mov rdi, 1
    mov rsi, rbx
    mov rdx, rcx
    syscall
.args_enter_write:
    lea rsi, [rip + .enter]
    mov rax, 1
    mov rdi, 1
    mov rdx, 1
    syscall
    add r8, 8
    jmp .print_args
.print_enter:
    lea rsi, [rip + .enter]
    mov rax, 1
    mov rdi, 1
    mov rdx, 1
    syscall
    add r8, 8
.print_env:
    mov rbx, [r8]
    add rbx, 0
    je .return_from_loop
    mov rcx, 0
.loop_env:
    mov al, [rbx + rcx]
    cmp al, 0
    je .wirite_elem
    add rcx, 1
    jmp .loop_env
.wirite_elem:
    mov rsi, rbx
    mov rax, 1
    mov rdi, 1
    mov rdx, rcx
    syscall
    jmp .print_enter
.return_from_loop:
    mov rax, 60
    mov rdi, 0
    syscall
    ret
