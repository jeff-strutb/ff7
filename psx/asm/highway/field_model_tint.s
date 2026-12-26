# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine highway 800B2E58 ModelTint
# WHAT IT DOES: Adds a colour to a model.
# HOW: Hands the colour on to each part.
# Entry: the model, seven bytes: three shorts with the colour, which may be less than 0, and 1 for all polygons or
#        0 for those in the picture only. Exit: 1.
.section .text.ModelTint, "ax", @progbits
.globl ModelTint
ModelTint:
    addiu $sp, $sp, -0x40
    sw $s1, 0x24($sp)
    addu $s1, $zero, $zero
    sw $ra, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s0, 0x20($sp)
    lbu $s4, 0x3($a0)
    lhu $t3, 0x18($a0)
    lw $a3, 0x1C($a0)
    lbu $v1, 0x1($a1)
    lbu $t0, 0x0($a1)
    lbu $a0, 0x3($a1)
    lbu $t1, 0x2($a1)
    lbu $a2, 0x5($a1)
    lbu $t2, 0x4($a1)
    lbu $v0, 0x6($a1)
    addu $t3, $t3, $a3
    sll $v1, $v1, 8
    or $a1, $t0, $v1
    sll $a0, $a0, 8
    or $t1, $t1, $a0
    sll $a2, $a2, 8
    lui $at, %hi(D_1F800200)
    sw $v0, %lo(D_1F800200)($at)
    beq $s4, $zero, .L800B2F00
     or $a3, $t2, $a2
    sll $s5, $a1, 16
    sll $s3, $t1, 16
    sll $s2, $a3, 16
    addu $s0, $t3, $zero
.L800B2EDC:
    addu $a0, $s0, $zero
    sra $a1, $s5, 16
    sra $a2, $s3, 16
    jal ModelPartTint
     sra $a3, $s2, 16
    addiu $s1, $s1, 0x1
    sltu $v0, $s1, $s4
    bne $v0, $zero, .L800B2EDC
     addiu $s0, $s0, 0x20
.L800B2F00:
    ori $v0, $zero, 0x1
    lw $ra, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine highway 800B2F2C ModelPartTint
# WHAT IT DOES: Adds a colour to the polygons of one part of a model.
# HOW: The geometry processor adds 16 times the colour from the model's file to 16 times the tint and gives a
#      sixteenth of it, kept between 0 and 255. The packet's code, which it writes over, is put back.
# Entry: the part, the colour; the first word of the work at 1F800200 is 1 for all polygons, else only those that
#        are in the picture are done. Exit: nothing.
.section .text.ModelPartTint, "ax", @progbits
.globl ModelPartTint
ModelPartTint:
    addiu $sp, $sp, -0x80
    addu $t8, $a0, $zero
    lw $t0, 0x1C($t8)
    lhu $v0, 0xE($t8)
    lw $v1, 0x18($t8)
    lui $a0, %hi(chase_frame_parity)
    lbu $a0, %lo(chase_frame_parity)($a0)
    nop
    beq $a0, $zero, .L800B2F60
     addu $t1, $v0, $v1
    lhu $v0, 0x16($t8)
    nop
    addu $t0, $t0, $v0
.L800B2F60:
    ori $t9, $zero, 0x10
    mtc2 $t9, $8
    sll $v0, $a1, 16
    sra $t3, $v0, 12
    sll $v0, $a2, 16
    sra $t2, $v0, 12
    sll $v1, $a3, 16
    lui $v0, %hi(D_1F800200)
    lw $v0, %lo(D_1F800200)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800B3574
     sra $v1, $v1, 12
    lw $t7, 0x4($t8)
    nop
    andi $a3, $t7, 0xFF
    beq $a3, $zero, .L800B30BC
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B2FAC:
    lbu $a2, 0x0($a1)
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0x4
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0x8
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0xC
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t0, 0x4
    swc2 $20, 0x0($v0)
    addiu $v0, $t0, 0x10
    swc2 $21, 0x0($v0)
    addiu $v0, $t0, 0x1C
    swc2 $22, 0x0($v0)
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0x10
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t0, 0x28
    swc2 $22, 0x0($v0)
    addiu $a0, $a0, 0x1
    addiu $t0, $t0, 0x34
    addiu $t1, $t1, 0x18
    sltu $v0, $a0, $a3
    sb $a2, 0x0($a1)
    bne $v0, $zero, .L800B2FAC
     addiu $a1, $a1, 0x34
.L800B30BC:
    andi $v0, $t7, 0xFF00
    srl $a3, $v0, 8
    beq $a3, $zero, .L800B31A4
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B30D0:
    lbu $a2, 0x0($a1)
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0x4
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0x8
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0xC
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t0, 0x4
    swc2 $20, 0x0($v0)
    addiu $v0, $t0, 0x10
    swc2 $21, 0x0($v0)
    addiu $v0, $t0, 0x1C
    swc2 $22, 0x0($v0)
    addiu $a0, $a0, 0x1
    addiu $t0, $t0, 0x28
    addiu $t1, $t1, 0x14
    sltu $v0, $a0, $a3
    sb $a2, 0x0($a1)
    bne $v0, $zero, .L800B30D0
     addiu $a1, $a1, 0x28
.L800B31A4:
    srl $v0, $t7, 16
    andi $a3, $v0, 0xFF
    beq $a3, $zero, .L800B3214
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B31B8:
    lbu $a2, 0x0($a1)
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0x4
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t0, 0x4
    swc2 $22, 0x0($v0)
    addiu $a0, $a0, 0x1
    addiu $t0, $t0, 0x28
    addiu $t1, $t1, 0xC
    sltu $v0, $a0, $a3
    sb $a2, 0x0($a1)
    bne $v0, $zero, .L800B31B8
     addiu $a1, $a1, 0x28
.L800B3214:
    srl $a3, $t7, 24
    beq $a3, $zero, .L800B3280
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B3224:
    lbu $a2, 0x0($a1)
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0x4
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t0, 0x4
    swc2 $22, 0x0($v0)
    addiu $a0, $a0, 0x1
    addiu $t0, $t0, 0x20
    addiu $t1, $t1, 0xC
    sltu $v0, $a0, $a3
    sb $a2, 0x0($a1)
    bne $v0, $zero, .L800B3224
     addiu $a1, $a1, 0x20
.L800B3280:
    lw $t7, 0x8($t8)
    nop
    andi $a3, $t7, 0xFF
    beq $a3, $zero, .L800B32F4
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B3298:
    lbu $a2, 0x0($a1)
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0x4
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t0, 0x4
    swc2 $22, 0x0($v0)
    addiu $a0, $a0, 0x1
    addiu $t0, $t0, 0x14
    addiu $t1, $t1, 0x8
    sltu $v0, $a0, $a3
    sb $a2, 0x0($a1)
    bne $v0, $zero, .L800B3298
     addiu $a1, $a1, 0x14
.L800B32F4:
    andi $v0, $t7, 0xFF00
    srl $a3, $v0, 8
    beq $a3, $zero, .L800B3364
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B3308:
    lbu $a2, 0x0($a1)
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0x4
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t0, 0x4
    swc2 $22, 0x0($v0)
    addiu $a0, $a0, 0x1
    addiu $t0, $t0, 0x18
    addiu $t1, $t1, 0x8
    sltu $v0, $a0, $a3
    sb $a2, 0x0($a1)
    bne $v0, $zero, .L800B3308
     addiu $a1, $a1, 0x18
.L800B3364:
    srl $v0, $t7, 16
    andi $a3, $v0, 0xFF
    beq $a3, $zero, .L800B344C
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B3378:
    lbu $a2, 0x0($a1)
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0x4
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0x8
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0xC
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t0, 0x4
    swc2 $20, 0x0($v0)
    addiu $v0, $t0, 0xC
    swc2 $21, 0x0($v0)
    addiu $v0, $t0, 0x14
    swc2 $22, 0x0($v0)
    addiu $a0, $a0, 0x1
    addiu $t0, $t0, 0x1C
    addiu $t1, $t1, 0x10
    sltu $v0, $a0, $a3
    sb $a2, 0x0($a1)
    bne $v0, $zero, .L800B3378
     addiu $a1, $a1, 0x1C
.L800B344C:
    srl $a3, $t7, 24
    beq $a3, $zero, .L800B3BEC
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B345C:
    lbu $a2, 0x0($a1)
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0x4
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0x8
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0xC
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t0, 0x4
    swc2 $20, 0x0($v0)
    addiu $v0, $t0, 0xC
    swc2 $21, 0x0($v0)
    addiu $v0, $t0, 0x14
    swc2 $22, 0x0($v0)
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0x10
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t0, 0x1C
    swc2 $22, 0x0($v0)
    addiu $a0, $a0, 0x1
    addiu $t0, $t0, 0x24
    addiu $t1, $t1, 0x14
    sltu $v0, $a0, $a3
    sb $a2, 0x0($a1)
    bne $v0, $zero, .L800B345C
     addiu $a1, $a1, 0x24
    j .L800B3BEC
     nop
.L800B3574:
    lw $t7, 0x4($t8)
    nop
    andi $a3, $t7, 0xFF
    beq $a3, $zero, .L800B36B0
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B358C:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B3698
     nop
    lbu $a2, 0x0($a1)
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0x4
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0x8
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0xC
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t0, 0x4
    swc2 $20, 0x0($v0)
    addiu $v0, $t0, 0x10
    swc2 $21, 0x0($v0)
    addiu $v0, $t0, 0x1C
    swc2 $22, 0x0($v0)
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0x10
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t0, 0x28
    swc2 $22, 0x0($v0)
    sb $a2, 0x0($a1)
.L800B3698:
    addiu $a0, $a0, 0x1
    addiu $a1, $a1, 0x34
    addiu $t0, $t0, 0x34
    sltu $v0, $a0, $a3
    bne $v0, $zero, .L800B358C
     addiu $t1, $t1, 0x18
.L800B36B0:
    andi $v0, $t7, 0xFF00
    srl $a3, $v0, 8
    beq $a3, $zero, .L800B37AC
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B36C4:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B3794
     nop
    lbu $a2, 0x0($a1)
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0x4
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0x8
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0xC
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t0, 0x4
    swc2 $20, 0x0($v0)
    addiu $v0, $t0, 0x10
    swc2 $21, 0x0($v0)
    addiu $v0, $t0, 0x1C
    swc2 $22, 0x0($v0)
    sb $a2, 0x0($a1)
.L800B3794:
    addiu $a0, $a0, 0x1
    addiu $a1, $a1, 0x28
    addiu $t0, $t0, 0x28
    sltu $v0, $a0, $a3
    bne $v0, $zero, .L800B36C4
     addiu $t1, $t1, 0x14
.L800B37AC:
    srl $v0, $t7, 16
    andi $a3, $v0, 0xFF
    beq $a3, $zero, .L800B3830
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B37C0:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B3818
     nop
    lbu $a2, 0x0($a1)
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0x4
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t0, 0x4
    swc2 $22, 0x0($v0)
    sb $a2, 0x0($a1)
.L800B3818:
    addiu $a0, $a0, 0x1
    addiu $a1, $a1, 0x28
    addiu $t0, $t0, 0x28
    sltu $v0, $a0, $a3
    bne $v0, $zero, .L800B37C0
     addiu $t1, $t1, 0xC
.L800B3830:
    srl $a3, $t7, 24
    beq $a3, $zero, .L800B38B0
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B3840:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B3898
     nop
    lbu $a2, 0x0($a1)
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0x4
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t0, 0x4
    swc2 $22, 0x0($v0)
    sb $a2, 0x0($a1)
.L800B3898:
    addiu $a0, $a0, 0x1
    addiu $a1, $a1, 0x20
    addiu $t0, $t0, 0x20
    sltu $v0, $a0, $a3
    bne $v0, $zero, .L800B3840
     addiu $t1, $t1, 0xC
.L800B38B0:
    lw $t7, 0x8($t8)
    nop
    andi $a3, $t7, 0xFF
    beq $a3, $zero, .L800B3938
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B38C8:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B3920
     nop
    lbu $a2, 0x0($a1)
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0x4
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t0, 0x4
    swc2 $22, 0x0($v0)
    sb $a2, 0x0($a1)
.L800B3920:
    addiu $a0, $a0, 0x1
    addiu $a1, $a1, 0x14
    addiu $t0, $t0, 0x14
    sltu $v0, $a0, $a3
    bne $v0, $zero, .L800B38C8
     addiu $t1, $t1, 0x8
.L800B3938:
    andi $v0, $t7, 0xFF00
    srl $a3, $v0, 8
    beq $a3, $zero, .L800B39BC
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B394C:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B39A4
     nop
    lbu $a2, 0x0($a1)
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0x4
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t0, 0x4
    swc2 $22, 0x0($v0)
    sb $a2, 0x0($a1)
.L800B39A4:
    addiu $a0, $a0, 0x1
    addiu $a1, $a1, 0x18
    addiu $t0, $t0, 0x18
    sltu $v0, $a0, $a3
    bne $v0, $zero, .L800B394C
     addiu $t1, $t1, 0x8
.L800B39BC:
    srl $v0, $t7, 16
    andi $a3, $v0, 0xFF
    beq $a3, $zero, .L800B3AB8
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B39D0:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B3AA0
     nop
    lbu $a2, 0x0($a1)
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0x4
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0x8
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0xC
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t0, 0x4
    swc2 $20, 0x0($v0)
    addiu $v0, $t0, 0xC
    swc2 $21, 0x0($v0)
    addiu $v0, $t0, 0x14
    swc2 $22, 0x0($v0)
    sb $a2, 0x0($a1)
.L800B3AA0:
    addiu $a0, $a0, 0x1
    addiu $a1, $a1, 0x1C
    addiu $t0, $t0, 0x1C
    sltu $v0, $a0, $a3
    bne $v0, $zero, .L800B39D0
     addiu $t1, $t1, 0x10
.L800B3AB8:
    srl $a3, $t7, 24
    beq $a3, $zero, .L800B3BEC
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B3AC8:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B3BD4
     nop
    lbu $a2, 0x0($a1)
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0x4
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0x8
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0xC
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t0, 0x4
    swc2 $20, 0x0($v0)
    addiu $v0, $t0, 0xC
    swc2 $21, 0x0($v0)
    addiu $v0, $t0, 0x14
    swc2 $22, 0x0($v0)
    mtc2 $t3, $25
    mtc2 $t2, $26
    mtc2 $v1, $27
    addiu $v0, $t1, 0x10
    lbu $t4, 0x0($v0)
    lbu $t5, 0x1($v0)
    lbu $t6, 0x2($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    addiu $v0, $t0, 0x1C
    swc2 $22, 0x0($v0)
    sb $a2, 0x0($a1)
.L800B3BD4:
    addiu $a0, $a0, 0x1
    addiu $a1, $a1, 0x24
    addiu $t0, $t0, 0x24
    sltu $v0, $a0, $a3
    bne $v0, $zero, .L800B3AC8
     addiu $t1, $t1, 0x14
.L800B3BEC:
    addiu $sp, $sp, 0x80
    jr $ra
     nop
