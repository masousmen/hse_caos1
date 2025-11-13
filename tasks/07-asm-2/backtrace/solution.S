.intel_syntax noprefix

.section .rodata
s_print_tb:
    .string "print_tb"
s_foo:
    .string "foo"
s_bar:
    .string "bar"
s_main:
    .string "main"

.section .text
.global print_tb
print_tb:
    push rbp
    mov rbp, rsp
    sub rsp, 16
    lea rdi, [rip + s_print_tb]
    call puts
    mov rax, rbp
    mov [rbp - 8], rax

.loop:
    mov rax, [rbp - 8]
    add rax, 0
    je .end
    mov rdx, -1
    mov r8, 3
    mov rcx, [rax + 8]
    lea r9, [rip + foo]
    mov r11, rcx
    sub r11, r9
    jb .check_bar
    cmp r11, rdx
    jae .check_bar
    mov r8, 0
    mov rdx, r11

.check_bar:
    mov r11, rcx
    lea r9, [rip + bar]
    sub r11, r9
    jb .check_main
    cmp r11, rdx
    jae .check_main
    mov rdx, r11
    mov r8, 1

.check_main:
    lea r9, [rip + main]
    mov r11, rcx
    sub r11, r9
    jb .try
    cmp r11, rdx
    jae .try
    mov rdx, r11
    mov r8, 2

.try:
    cmp r8, 3
    je .end
    cmp r8, 0
    je .print_foo
    cmp r8, 1
    je .print_bar
    cmp r8, 2
    je .print_main
    jmp .loop

.print_main:
    lea rdi, [rip + s_main]
    call puts
    jmp .end

.print_foo:
    lea rdi, [rip + s_foo]
    call puts
    cmp r8, 2
    je .end
    mov rax, [rbp - 8]
    mov rax, [rax]
    mov [rbp-8], rax
    jmp .loop

.print_bar:
    lea rdi, [rip + s_bar]
    call puts
    cmp r8, 2
    je .end
    mov rax, [rbp - 8]
    mov rax, [rax]
    mov [rbp - 8], rax
    jmp .loop

.end:
    add rsp, 16
    pop rbp
    ret
