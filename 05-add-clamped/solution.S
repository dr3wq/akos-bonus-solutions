.intel_syntax noprefix
.text
.globl add_clamped
.type add_clamped, @function
add_clamped:
    # TODO: implement the function.
    xor eax, eax
    xor ecx, ecx
.loop:
    cmp rcx, rdx
    jae .done
    movsx r8d, word ptr [rdi + rcx * 2]
    movsx r9d, word ptr [rsi + rcx * 2]
    add r8d, r9d
    cmp r8d, 32767
    jg .flag1
    cmp r8d, -32768
    jl .flag2
    jmp .next
.next:
    mov [rdi + rcx * 2], r8w
    add rcx, 1
    jmp .loop
.done:
    ret
.flag1:
    mov r8d, 32767
    add rax, 1
    jmp .next
.flag2:
    mov r8d, -32768
    add rax, 1
    jmp .next
.size add_clamped, .-add_clamped
.section .note.GNU-stack,"",@progbits
