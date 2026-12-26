# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine chocobo 800B00DC ModelTint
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
    beq $s4, $zero, .L800B0184
     or $a3, $t2, $a2
    sll $s5, $a1, 16
    sll $s3, $t1, 16
    sll $s2, $a3, 16
    addu $s0, $t3, $zero
.L800B0160:
    addu $a0, $s0, $zero
    sra $a1, $s5, 16
    sra $a2, $s3, 16
    jal ModelPartTint
     sra $a3, $s2, 16
    addiu $s1, $s1, 0x1
    sltu $v0, $s1, $s4
    bne $v0, $zero, .L800B0160
     addiu $s0, $s0, 0x20
.L800B0184:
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

# @routine chocobo 800B01B0 ModelPartTint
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
    lui $a0, %hi(picture_number)
    lbu $a0, %lo(picture_number)($a0)
    nop
    beq $a0, $zero, .L800B01E4
     addu $t1, $v0, $v1
    lhu $v0, 0x16($t8)
    nop
    addu $t0, $t0, $v0
.L800B01E4:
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
    beq $v0, $zero, .L800B07F8
     sra $v1, $v1, 12
    lw $t7, 0x4($t8)
    nop
    andi $a3, $t7, 0xFF
    beq $a3, $zero, .L800B0340
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B0230:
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
    bne $v0, $zero, .L800B0230
     addiu $a1, $a1, 0x34
.L800B0340:
    andi $v0, $t7, 0xFF00
    srl $a3, $v0, 8
    beq $a3, $zero, .L800B0428
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B0354:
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
    bne $v0, $zero, .L800B0354
     addiu $a1, $a1, 0x28
.L800B0428:
    srl $v0, $t7, 16
    andi $a3, $v0, 0xFF
    beq $a3, $zero, .L800B0498
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B043C:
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
    bne $v0, $zero, .L800B043C
     addiu $a1, $a1, 0x28
.L800B0498:
    srl $a3, $t7, 24
    beq $a3, $zero, .L800B0504
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B04A8:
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
    bne $v0, $zero, .L800B04A8
     addiu $a1, $a1, 0x20
.L800B0504:
    lw $t7, 0x8($t8)
    nop
    andi $a3, $t7, 0xFF
    beq $a3, $zero, .L800B0578
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B051C:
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
    bne $v0, $zero, .L800B051C
     addiu $a1, $a1, 0x14
.L800B0578:
    andi $v0, $t7, 0xFF00
    srl $a3, $v0, 8
    beq $a3, $zero, .L800B05E8
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B058C:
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
    bne $v0, $zero, .L800B058C
     addiu $a1, $a1, 0x18
.L800B05E8:
    srl $v0, $t7, 16
    andi $a3, $v0, 0xFF
    beq $a3, $zero, .L800B06D0
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B05FC:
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
    bne $v0, $zero, .L800B05FC
     addiu $a1, $a1, 0x1C
.L800B06D0:
    srl $a3, $t7, 24
    beq $a3, $zero, .L800B0E70
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B06E0:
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
    bne $v0, $zero, .L800B06E0
     addiu $a1, $a1, 0x24
    j .L800B0E70
     nop
.L800B07F8:
    lw $t7, 0x4($t8)
    nop
    andi $a3, $t7, 0xFF
    beq $a3, $zero, .L800B0934
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B0810:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B091C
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
.L800B091C:
    addiu $a0, $a0, 0x1
    addiu $a1, $a1, 0x34
    addiu $t0, $t0, 0x34
    sltu $v0, $a0, $a3
    bne $v0, $zero, .L800B0810
     addiu $t1, $t1, 0x18
.L800B0934:
    andi $v0, $t7, 0xFF00
    srl $a3, $v0, 8
    beq $a3, $zero, .L800B0A30
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B0948:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B0A18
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
.L800B0A18:
    addiu $a0, $a0, 0x1
    addiu $a1, $a1, 0x28
    addiu $t0, $t0, 0x28
    sltu $v0, $a0, $a3
    bne $v0, $zero, .L800B0948
     addiu $t1, $t1, 0x14
.L800B0A30:
    srl $v0, $t7, 16
    andi $a3, $v0, 0xFF
    beq $a3, $zero, .L800B0AB4
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B0A44:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B0A9C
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
.L800B0A9C:
    addiu $a0, $a0, 0x1
    addiu $a1, $a1, 0x28
    addiu $t0, $t0, 0x28
    sltu $v0, $a0, $a3
    bne $v0, $zero, .L800B0A44
     addiu $t1, $t1, 0xC
.L800B0AB4:
    srl $a3, $t7, 24
    beq $a3, $zero, .L800B0B34
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B0AC4:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B0B1C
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
.L800B0B1C:
    addiu $a0, $a0, 0x1
    addiu $a1, $a1, 0x20
    addiu $t0, $t0, 0x20
    sltu $v0, $a0, $a3
    bne $v0, $zero, .L800B0AC4
     addiu $t1, $t1, 0xC
.L800B0B34:
    lw $t7, 0x8($t8)
    nop
    andi $a3, $t7, 0xFF
    beq $a3, $zero, .L800B0BBC
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B0B4C:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B0BA4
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
.L800B0BA4:
    addiu $a0, $a0, 0x1
    addiu $a1, $a1, 0x14
    addiu $t0, $t0, 0x14
    sltu $v0, $a0, $a3
    bne $v0, $zero, .L800B0B4C
     addiu $t1, $t1, 0x8
.L800B0BBC:
    andi $v0, $t7, 0xFF00
    srl $a3, $v0, 8
    beq $a3, $zero, .L800B0C40
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B0BD0:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B0C28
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
.L800B0C28:
    addiu $a0, $a0, 0x1
    addiu $a1, $a1, 0x18
    addiu $t0, $t0, 0x18
    sltu $v0, $a0, $a3
    bne $v0, $zero, .L800B0BD0
     addiu $t1, $t1, 0x8
.L800B0C40:
    srl $v0, $t7, 16
    andi $a3, $v0, 0xFF
    beq $a3, $zero, .L800B0D3C
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B0C54:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B0D24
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
.L800B0D24:
    addiu $a0, $a0, 0x1
    addiu $a1, $a1, 0x1C
    addiu $t0, $t0, 0x1C
    sltu $v0, $a0, $a3
    bne $v0, $zero, .L800B0C54
     addiu $t1, $t1, 0x10
.L800B0D3C:
    srl $a3, $t7, 24
    beq $a3, $zero, .L800B0E70
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800B0D4C:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800B0E58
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
.L800B0E58:
    addiu $a0, $a0, 0x1
    addiu $a1, $a1, 0x24
    addiu $t0, $t0, 0x24
    sltu $v0, $a0, $a3
    bne $v0, $zero, .L800B0D4C
     addiu $t1, $t1, 0x14
.L800B0E70:
    addiu $sp, $sp, 0x80
    jr $ra
     nop
