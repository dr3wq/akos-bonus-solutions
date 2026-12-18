.intel_syntax noprefix
.text
.globl bit_runs
.type bit_runs, @function
bit_runs:
    xor eax, eax
    xor ecx, ecx
.loop:
    cmp rdi, 0
    jz .done
    mov edx, edi
    and edx, 1
    cmp edx, 0
    jz .next
    cmp ecx, 0
    jnz .next
    add eax, 1
.next:
    mov ecx, edx
    shr rdi, 1
    jmp .loop
.done:
    ret
.size bit_runs, .-bit_runs
.section .note.GNU-stack,"",@progbits
