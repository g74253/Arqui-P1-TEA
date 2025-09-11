    .text
    .align 2

    .globl tea_encrypt_opt
tea_encrypt_opt:
    addi    sp, sp, -16
    sw      s0, 0(sp)
    sw      s1, 4(sp)
    sw      s2, 8(sp)
    sw      ra, 12(sp)

    li      s1, 0x9E3779B9
    li      s0, 0
    li      s2, 16

encrypt_loop:
    add     s0, s0, s1

    sll     t0, a1, 4
    add     t0, t0, a2
    add     t1, a1, s0
    xor     t0, t0, t1
    srl     t1, a1, 5
    add     t1, t1, a3
    xor     t0, t0, t1
    add     a0, a0, t0

    sll     t0, a0, 4
    add     t0, t0, a4
    add     t1, a0, s0
    xor     t0, t0, t1
    srl     t1, a0, 5
    add     t1, t1, a5
    xor     t0, t0, t1
    add     a1, a1, t0

    add     s0, s0, s1

    sll     t0, a1, 4
    add     t0, t0, a2
    add     t1, a1, s0
    xor     t0, t0, t1
    srl     t1, a1, 5
    add     t1, t1, a3
    xor     t0, t0, t1
    add     a0, a0, t0

    sll     t0, a0, 4
    add     t0, t0, a4
    add     t1, a0, s0
    xor     t0, t0, t1
    srl     t1, a0, 5
    add     t1, t1, a5
    xor     t0, t0, t1
    add     a1, a1, t0

    addi    s2, s2, -1
    bnez    s2, encrypt_loop

    lw      s0, 0(sp)
    lw      s1, 4(sp)
    lw      s2, 8(sp)
    lw      ra, 12(sp)
    addi    sp, sp, 16
    ret

    .globl tea_decrypt_opt
tea_decrypt_opt:
    addi    sp, sp, -16
    sw      s0, 0(sp)
    sw      s1, 4(sp)
    sw      s2, 8(sp)
    sw      ra, 12(sp)

    li      s1, 0x9E3779B9
    li      s0, 0xC6EF3720
    li      s2, 16

decrypt_loop:
    sll     t0, a0, 4
    add     t0, t0, a4
    add     t1, a0, s0
    xor     t0, t0, t1
    srl     t1, a0, 5
    add     t1, t1, a5
    xor     t0, t0, t1
    sub     a1, a1, t0

    sll     t0, a1, 4
    add     t0, t0, a2
    add     t1, a1, s0
    xor     t0, t0, t1
    srl     t1, a1, 5
    add     t1, t1, a3
    xor     t0, t0, t1
    sub     a0, a0, t0

    sub     s0, s0, s1

    sll     t0, a0, 4
    add     t0, t0, a4
    add     t1, a0, s0
    xor     t0, t0, t1
    srl     t1, a0, 5
    add     t1, t1, a5
    xor     t0, t0, t1
    sub     a1, a1, t0

    sll     t0, a1, 4
    add     t0, t0, a2
    add     t1, a1, s0
    xor     t0, t0, t1
    srl     t1, a1, 5
    add     t1, t1, a3
    xor     t0, t0, t1
    sub     a0, a0, t0

    sub     s0, s0, s1

    addi    s2, s2, -1
    bnez    s2, decrypt_loop

    lw      s0, 0(sp)
    lw      s1, 4(sp)
    lw      s2, 8(sp)
    lw      ra, 12(sp)
    addi    sp, sp, 16
    ret

