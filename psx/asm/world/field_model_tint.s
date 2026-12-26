# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800C2450 ModelTint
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
    beq $s4, $zero, .L800C24F8
     or $a3, $t2, $a2
    sll $s5, $a1, 16
    sll $s3, $t1, 16
    sll $s2, $a3, 16
    addu $s0, $t3, $zero
.L800C24D4:
    addu $a0, $s0, $zero
    sra $a1, $s5, 16
    sra $a2, $s3, 16
    jal ModelPartTint
     sra $a3, $s2, 16
    addiu $s1, $s1, 0x1
    sltu $v0, $s1, $s4
    bne $v0, $zero, .L800C24D4
     addiu $s0, $s0, 0x20
.L800C24F8:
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

# @routine world 800C2524 ModelPartTint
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
    lui $a0, %hi(world_model_ordering)
    lbu $a0, %lo(world_model_ordering)($a0)
    nop
    beq $a0, $zero, .L800C2558
     addu $t1, $v0, $v1
    lhu $v0, 0x16($t8)
    nop
    addu $t0, $t0, $v0
.L800C2558:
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
    beq $v0, $zero, .L800C2B6C
     sra $v1, $v1, 12
    lw $t7, 0x4($t8)
    nop
    andi $a3, $t7, 0xFF
    beq $a3, $zero, .L800C26B4
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800C25A4:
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
    bne $v0, $zero, .L800C25A4
     addiu $a1, $a1, 0x34
.L800C26B4:
    andi $v0, $t7, 0xFF00
    srl $a3, $v0, 8
    beq $a3, $zero, .L800C279C
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800C26C8:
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
    bne $v0, $zero, .L800C26C8
     addiu $a1, $a1, 0x28
.L800C279C:
    srl $v0, $t7, 16
    andi $a3, $v0, 0xFF
    beq $a3, $zero, .L800C280C
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800C27B0:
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
    bne $v0, $zero, .L800C27B0
     addiu $a1, $a1, 0x28
.L800C280C:
    srl $a3, $t7, 24
    beq $a3, $zero, .L800C2878
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800C281C:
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
    bne $v0, $zero, .L800C281C
     addiu $a1, $a1, 0x20
.L800C2878:
    lw $t7, 0x8($t8)
    nop
    andi $a3, $t7, 0xFF
    beq $a3, $zero, .L800C28EC
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800C2890:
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
    bne $v0, $zero, .L800C2890
     addiu $a1, $a1, 0x14
.L800C28EC:
    andi $v0, $t7, 0xFF00
    srl $a3, $v0, 8
    beq $a3, $zero, .L800C295C
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800C2900:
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
    bne $v0, $zero, .L800C2900
     addiu $a1, $a1, 0x18
.L800C295C:
    srl $v0, $t7, 16
    andi $a3, $v0, 0xFF
    beq $a3, $zero, .L800C2A44
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800C2970:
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
    bne $v0, $zero, .L800C2970
     addiu $a1, $a1, 0x1C
.L800C2A44:
    srl $a3, $t7, 24
    beq $a3, $zero, .L800C31E4
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800C2A54:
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
    bne $v0, $zero, .L800C2A54
     addiu $a1, $a1, 0x24
    j .L800C31E4
     nop
.L800C2B6C:
    lw $t7, 0x4($t8)
    nop
    andi $a3, $t7, 0xFF
    beq $a3, $zero, .L800C2CA8
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800C2B84:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800C2C90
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
.L800C2C90:
    addiu $a0, $a0, 0x1
    addiu $a1, $a1, 0x34
    addiu $t0, $t0, 0x34
    sltu $v0, $a0, $a3
    bne $v0, $zero, .L800C2B84
     addiu $t1, $t1, 0x18
.L800C2CA8:
    andi $v0, $t7, 0xFF00
    srl $a3, $v0, 8
    beq $a3, $zero, .L800C2DA4
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800C2CBC:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800C2D8C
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
.L800C2D8C:
    addiu $a0, $a0, 0x1
    addiu $a1, $a1, 0x28
    addiu $t0, $t0, 0x28
    sltu $v0, $a0, $a3
    bne $v0, $zero, .L800C2CBC
     addiu $t1, $t1, 0x14
.L800C2DA4:
    srl $v0, $t7, 16
    andi $a3, $v0, 0xFF
    beq $a3, $zero, .L800C2E28
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800C2DB8:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800C2E10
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
.L800C2E10:
    addiu $a0, $a0, 0x1
    addiu $a1, $a1, 0x28
    addiu $t0, $t0, 0x28
    sltu $v0, $a0, $a3
    bne $v0, $zero, .L800C2DB8
     addiu $t1, $t1, 0xC
.L800C2E28:
    srl $a3, $t7, 24
    beq $a3, $zero, .L800C2EA8
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800C2E38:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800C2E90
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
.L800C2E90:
    addiu $a0, $a0, 0x1
    addiu $a1, $a1, 0x20
    addiu $t0, $t0, 0x20
    sltu $v0, $a0, $a3
    bne $v0, $zero, .L800C2E38
     addiu $t1, $t1, 0xC
.L800C2EA8:
    lw $t7, 0x8($t8)
    nop
    andi $a3, $t7, 0xFF
    beq $a3, $zero, .L800C2F30
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800C2EC0:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800C2F18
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
.L800C2F18:
    addiu $a0, $a0, 0x1
    addiu $a1, $a1, 0x14
    addiu $t0, $t0, 0x14
    sltu $v0, $a0, $a3
    bne $v0, $zero, .L800C2EC0
     addiu $t1, $t1, 0x8
.L800C2F30:
    andi $v0, $t7, 0xFF00
    srl $a3, $v0, 8
    beq $a3, $zero, .L800C2FB4
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800C2F44:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800C2F9C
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
.L800C2F9C:
    addiu $a0, $a0, 0x1
    addiu $a1, $a1, 0x18
    addiu $t0, $t0, 0x18
    sltu $v0, $a0, $a3
    bne $v0, $zero, .L800C2F44
     addiu $t1, $t1, 0x8
.L800C2FB4:
    srl $v0, $t7, 16
    andi $a3, $v0, 0xFF
    beq $a3, $zero, .L800C30B0
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800C2FC8:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800C3098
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
.L800C3098:
    addiu $a0, $a0, 0x1
    addiu $a1, $a1, 0x1C
    addiu $t0, $t0, 0x1C
    sltu $v0, $a0, $a3
    bne $v0, $zero, .L800C2FC8
     addiu $t1, $t1, 0x10
.L800C30B0:
    srl $a3, $t7, 24
    beq $a3, $zero, .L800C31E4
     addu $a0, $zero, $zero
    addiu $a1, $t0, 0x7
.L800C30C0:
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 8
    beq $v0, $zero, .L800C31CC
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
.L800C31CC:
    addiu $a0, $a0, 0x1
    addiu $a1, $a1, 0x24
    addiu $t0, $t0, 0x24
    sltu $v0, $a0, $a3
    bne $v0, $zero, .L800C30C0
     addiu $t1, $t1, 0x14
.L800C31E4:
    addiu $sp, $sp, 0x80
    jr $ra
     nop
