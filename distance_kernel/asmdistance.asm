section .text
bits 64
default rel

global distance

distance:
    mov r10, [rsp+40]           ;r10 contains y2 (5th parameter)
    mov r11, [rsp+48]           ;r11 contains z (6th parameter)
    movsxd rcx, ecx             ;rcx contains n, rdx contains x1
    test rcx, rcx               ;r8 contains x2, r9 contains y1
    jle done                    ;skip if n <= 0
    xor rax, rax                ;i = 0

next:
    movss xmm0, [r8 + rax*4]    ;xmm0 = x2[i]
    subss xmm0, [rdx + rax*4]   ;difference in x
    mulss xmm0, xmm0            ;square the difference in x
    movss xmm1, [r10 + rax*4]   ;xmm1 = y2[i]
    subss xmm1, [r9 + rax*4]    ;difference in y
    mulss xmm1, xmm1            ;square the difference in y
    addss xmm0, xmm1            ;add the squares
    sqrtss xmm0, xmm0           ;take the square root
    movss [r11 + rax*4], xmm0   ;store the result in z[i]
    inc rax                     ;i++
    cmp rax, rcx
    jl next                     ;loop until i = n

done:
    ret