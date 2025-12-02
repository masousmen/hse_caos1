.intel_syntax noprefix

.section .note.GNU-stack

.text

.global AtomicStore
AtomicStore:
    xchg [rdi], rsi
    ret

.global AtomicLoad
AtomicLoad:
    mov rax, [rdi]
    ret

.global AtomicFetchAdd
AtomicFetchAdd:
    lock xadd [rdi], rsi
    mov rax, rsi
    ret

.global AtomicExchange
AtomicExchange:
    mov rax, rsi
    xchg [rdi], rax
    ret
