# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_deadsef 801B0060 DrawDeadSephirothPart
# WHAT IT DOES: Draws one part of the body from faces that move on their own.
# HOW: Goes through the four lists of the model. A face's corners are its middle and four ways from there, which three tables hold together with
#      how white the face is. A face is left out when a corner lies too far out; its back shows too. The depth of its middle gives its place
#      in the order. The whiteness mixes the colours with the far colour; textured faces take it only when they use their own shade.
# Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets, and where the
#        pointers into the three tables are kept. Exit: the place behind the last packet; the three pointers move on by the part's faces.
.section .text.DrawDeadSephirothPart, "ax", @progbits
.globl DrawDeadSephirothPart
DrawDeadSephirothPart:
    addiu $sp, $sp, -0x68
    sw $s2, 0x48($sp)
    addu $s2, $a0, $zero
    sw $s5, 0x54($sp)
    addu $s5, $a1, $zero
    sw $s0, 0x40($sp)
    addu $s0, $zero, $zero
    sw $fp, 0x60($sp)
    sw $s7, 0x5C($sp)
    sw $s6, 0x58($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s1, 0x44($sp)
    sw $a2, 0x10($sp)
    lw $v0, 0x0($s2)
    lw $s7, 0x78($sp)
    lw $v1, 0x0($v0)
    addiu $v0, $v0, 0x4
    lw $s1, 0x0($s7)
    lw $s7, 0x7C($sp)
    addu $t8, $v0, $v1
    lh $s3, 0x0($t8)
    addiu $t8, $t8, 0x2
    lhu $v0, 0x0($t8)
    addiu $t8, $t8, 0x2
    lw $t3, 0x0($s7)
    lw $s7, 0x80($sp)
    lhu $v1, 0xC($s2)
    andi $v0, $v0, 0x19F
    lw $t9, 0x0($s7)
    or $v1, $v1, $v0
    blez $s3, .L801B03D8
     sh $v1, 0x38($sp)
    ori $v0, $zero, 0xE
    subu $fp, $v0, $a2
    lui $s4, 0xFF
    ori $s4, $s4, 0xFFFF
    lui $s6, 0xFF00
    addiu $a2, $t8, 0x6
    addiu $t0, $a3, 0x7
    addiu $t2, $t3, 0x4
    addiu $t1, $s1, 0x14
.L801B0108:
    lhu $v0, 0x0($s1)
    lhu $v1, 0x0($t3)
    lui $a0, %hi(dead_sephiroth_face_corners)
    lw $a0, %lo(dead_sephiroth_face_corners)($a0)
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lhu $v0, -0x12($t1)
    lhu $v1, -0x2($t2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x2($a0)
    lhu $v0, -0x10($t1)
    lhu $v1, 0x0($t2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($a0)
    lhu $v0, -0xC($t1)
    lhu $v1, 0x0($t3)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($a0)
    lhu $v0, -0xA($t1)
    lhu $v1, -0x2($t2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0xA($a0)
    lhu $v0, -0x8($t1)
    lhu $v1, 0x0($t2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0xC($a0)
    lhu $v0, -0x4($t1)
    lhu $v1, 0x0($t3)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x10($a0)
    lhu $v0, -0x2($t1)
    lhu $v1, -0x2($t2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x12($a0)
    lhu $v0, 0x0($t1)
    lhu $v1, 0x0($t2)
    lui $s7, %hi(dead_sephiroth_face_corners)
    lw $s7, %lo(dead_sephiroth_face_corners)($s7)
    addu $v0, $v0, $v1
    sh $v0, 0x14($a0)
    addu $t4, $s7, $zero
    lui $v0, %hi(dead_sephiroth_face_corners)
    lw $v0, %lo(dead_sephiroth_face_corners)($v0)
    nop
    addiu $v0, $v0, 0x8
    addu $t5, $v0, $zero
    lui $v0, %hi(dead_sephiroth_face_corners)
    lw $v0, %lo(dead_sephiroth_face_corners)($v0)
    nop
    addiu $v0, $v0, 0x10
    addu $t6, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    addiu $t1, $t1, 0x20
    addiu $s1, $s1, 0x20
    addiu $t2, $t2, 0x8
    addiu $t3, $t3, 0x8
    addu $t4, $sp, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B03C0
     nop
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    lui $v0, 0x700
    sw $v0, 0x0($a3)
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $7, 0x0($t4)
    lw $a0, 0x4($sp)
    lw $v1, 0x0($a3)
    srav $a0, $a0, $fp
    sll $a0, $a0, 2
    addu $a0, $a0, $s5
    lw $v0, 0x0($a0)
    and $v1, $v1, $s6
    and $v0, $v0, $s4
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $s4
    and $v0, $v0, $s6
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    addiu $v0, $a3, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $a3, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $a3, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lw $v0, 0x2($a2)
    nop
    sw $v0, 0x5($t0)
    lhu $v0, 0x6($a2)
    nop
    sh $v0, 0xD($t0)
    lhu $s7, 0x38($sp)
    lhu $v0, 0x8($a2)
    sh $s7, 0xF($t0)
    sh $v0, 0x15($t0)
    lw $v0, 0x4($s2)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L801B0378
     lui $v1, 0x2400
    lbu $a1, 0x0($a2)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    or $a1, $a1, $a0
    sw $a1, 0x8($sp)
    lh $v0, 0x0($t9)
    nop
    beq $v0, $zero, .L801B0370
     addiu $v0, $sp, 0x8
    addu $t4, $v0, $zero
    lwc2 $6, 0x0($t4)
    lhu $s7, 0x0($t9)
    nop
    addu $t4, $s7, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $a3, 0x4
    addu $t4, $v0, $zero
    swc2 $22, 0x0($t4)
    ori $v0, $zero, 0x24
    j .L801B0398
     sb $v0, 0x0($t0)
.L801B0370:
    j .L801B0398
     sw $a1, -0x3($t0)
.L801B0378:
    lw $a1, 0x8($sp)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    or $a0, $a0, $a1
    sw $a0, -0x3($t0)
.L801B0398:
    lw $v0, 0x4($s2)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B03BC
     addiu $a3, $a3, 0x20
    lbu $v0, 0x0($t0)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($t0)
.L801B03BC:
    addiu $t0, $t0, 0x20
.L801B03C0:
    addiu $t9, $t9, 0x2
    addiu $a2, $a2, 0x10
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $s3
    bne $v0, $zero, .L801B0108
     addiu $t8, $t8, 0x10
.L801B03D8:
    lh $s3, 0x0($t8)
    addiu $t8, $t8, 0x4
    blez $s3, .L801B0744
     addu $s0, $zero, $zero
    lui $s6, 0x900
    ori $v0, $zero, 0xE
    lw $s7, 0x10($sp)
    lui $s4, 0xFF
    ori $s4, $s4, 0xFFFF
    addiu $a2, $t8, 0x12
    addiu $t2, $t3, 0x4
    addiu $t0, $s1, 0x1C
    addiu $t1, $a3, 0x7
    subu $fp, $v0, $s7
.L801B0410:
    lhu $v0, 0x0($s1)
    lhu $v1, 0x0($t3)
    lui $a0, %hi(dead_sephiroth_face_corners)
    lw $a0, %lo(dead_sephiroth_face_corners)($a0)
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lhu $v0, -0x1A($t0)
    lhu $v1, -0x2($t2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x2($a0)
    lhu $v0, -0x18($t0)
    lhu $v1, 0x0($t2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($a0)
    lhu $v0, -0x14($t0)
    lhu $v1, 0x0($t3)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($a0)
    lhu $v0, -0x12($t0)
    lhu $v1, -0x2($t2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0xA($a0)
    lhu $v0, -0x10($t0)
    lhu $v1, 0x0($t2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0xC($a0)
    lhu $v0, -0xC($t0)
    lhu $v1, 0x0($t3)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x10($a0)
    lhu $v0, -0xA($t0)
    lhu $v1, -0x2($t2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x12($a0)
    lhu $v0, -0x8($t0)
    lhu $v1, 0x0($t2)
    lui $s7, %hi(dead_sephiroth_face_corners)
    lw $s7, %lo(dead_sephiroth_face_corners)($s7)
    addu $v0, $v0, $v1
    sh $v0, 0x14($a0)
    addu $t4, $s7, $zero
    lui $v0, %hi(dead_sephiroth_face_corners)
    lw $v0, %lo(dead_sephiroth_face_corners)($v0)
    nop
    addiu $v0, $v0, 0x8
    addu $t5, $v0, $zero
    lui $v0, %hi(dead_sephiroth_face_corners)
    lw $v0, %lo(dead_sephiroth_face_corners)($v0)
    nop
    addiu $v0, $v0, 0x10
    addu $t6, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    addu $t4, $sp, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B071C
     addiu $v0, $a3, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $a3, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $a3, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lhu $v0, -0x4($t0)
    lhu $v1, 0x0($t3)
    lui $a0, %hi(dead_sephiroth_face_corners)
    lw $a0, %lo(dead_sephiroth_face_corners)($a0)
    addu $v0, $v0, $v1
    sh $v0, 0x10($a0)
    lhu $v0, -0x2($t0)
    lhu $v1, -0x2($t2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x12($a0)
    lhu $v0, 0x0($t0)
    lhu $v1, 0x0($t2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($a0)
    addiu $a0, $a0, 0x10
    addu $t4, $a0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $a3, 0x20
    addu $t4, $v0, $zero
    swc2 $14, 0x0($t4)
    nop
    nop
    .word 0x4B68002E         # cop2 0x168002E
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $7, 0x0($t4)
    lw $a0, 0x4($sp)
    sw $s6, 0x0($a3)
    srav $a0, $a0, $fp
    sll $a0, $a0, 2
    addu $a0, $a0, $s5
    lw $v0, 0x0($a0)
    lui $s7, 0xFF00
    and $v0, $v0, $s4
    or $v0, $v0, $s6
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $s4
    and $v0, $v0, $s7
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lw $v0, -0xA($a2)
    nop
    sw $v0, 0x5($t1)
    lhu $v0, -0x6($a2)
    nop
    sh $v0, 0xD($t1)
    lhu $v0, -0x4($a2)
    nop
    sh $v0, 0x15($t1)
    lhu $s7, 0x38($sp)
    lhu $v0, -0x2($a2)
    sh $s7, 0xF($t1)
    sh $v0, 0x1D($t1)
    lw $v0, 0x4($s2)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L801B06D0
     lui $v1, 0x2C00
    lbu $a1, 0x0($a2)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    or $a0, $a0, $a1
    sw $a0, 0x8($sp)
    lh $v0, 0x0($t9)
    nop
    beq $v0, $zero, .L801B06F0
     addiu $v0, $sp, 0x8
    addu $t4, $v0, $zero
    lwc2 $6, 0x0($t4)
    lhu $s7, 0x0($t9)
    nop
    addu $t4, $s7, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $a3, 0x4
    addu $t4, $v0, $zero
    swc2 $22, 0x0($t4)
    ori $v0, $zero, 0x2C
    j .L801B06F4
     sb $v0, 0x0($t1)
.L801B06D0:
    lbu $a1, 0xA($s2)
    nop
    sll $a0, $a1, 16
    sll $v0, $a1, 8
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    or $a0, $a0, $a1
    sw $a1, 0x8($sp)
.L801B06F0:
    sw $a0, -0x3($t1)
.L801B06F4:
    lw $v0, 0x4($s2)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B0718
     addiu $a3, $a3, 0x28
    lbu $v0, 0x0($t1)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($t1)
.L801B0718:
    addiu $t1, $t1, 0x28
.L801B071C:
    addiu $t0, $t0, 0x20
    addiu $s1, $s1, 0x20
    addiu $t2, $t2, 0x8
    addiu $t3, $t3, 0x8
    addiu $t9, $t9, 0x2
    addiu $a2, $a2, 0x14
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $s3
    bne $v0, $zero, .L801B0410
     addiu $t8, $t8, 0x14
.L801B0744:
    lh $s3, 0x0($t8)
    addiu $t8, $t8, 0x4
    blez $s3, .L801B0A1C
     addu $s0, $zero, $zero
    ori $v0, $zero, 0xE
    lw $s7, 0x10($sp)
    lui $a2, 0xFF
    ori $a2, $a2, 0xFFFF
    lui $s4, 0xFF00
    addiu $t2, $t8, 0x10
    addiu $t1, $a3, 0x7
    addiu $t0, $t3, 0x4
    addiu $a1, $s1, 0x14
    subu $s6, $v0, $s7
.L801B077C:
    lhu $v0, 0x0($s1)
    lhu $v1, 0x0($t3)
    lui $a0, %hi(dead_sephiroth_face_corners)
    lw $a0, %lo(dead_sephiroth_face_corners)($a0)
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lhu $v0, -0x12($a1)
    lhu $v1, -0x2($t0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x2($a0)
    lhu $v0, -0x10($a1)
    lhu $v1, 0x0($t0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($a0)
    lhu $v0, -0xC($a1)
    lhu $v1, 0x0($t3)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($a0)
    lhu $v0, -0xA($a1)
    lhu $v1, -0x2($t0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0xA($a0)
    lhu $v0, -0x8($a1)
    lhu $v1, 0x0($t0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0xC($a0)
    lhu $v0, -0x4($a1)
    lhu $v1, 0x0($t3)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x10($a0)
    lhu $v0, -0x2($a1)
    lhu $v1, -0x2($t0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x12($a0)
    lhu $v0, 0x0($a1)
    lhu $v1, 0x0($t0)
    lui $s7, %hi(dead_sephiroth_face_corners)
    lw $s7, %lo(dead_sephiroth_face_corners)($s7)
    addu $v0, $v0, $v1
    sh $v0, 0x14($a0)
    addu $t4, $s7, $zero
    lui $v0, %hi(dead_sephiroth_face_corners)
    lw $v0, %lo(dead_sephiroth_face_corners)($v0)
    nop
    addiu $v0, $v0, 0x8
    addu $t5, $v0, $zero
    lui $v0, %hi(dead_sephiroth_face_corners)
    lw $v0, %lo(dead_sephiroth_face_corners)($v0)
    nop
    addiu $v0, $v0, 0x10
    addu $t6, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    addiu $a1, $a1, 0x20
    addiu $s1, $s1, 0x20
    addiu $t0, $t0, 0x8
    addiu $t3, $t3, 0x8
    addu $t4, $sp, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B0A04
     nop
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    lui $v0, 0x600
    sw $v0, 0x0($a3)
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $7, 0x0($t4)
    lw $a0, 0x4($sp)
    lw $v1, 0x0($a3)
    srav $a0, $a0, $s6
    sll $a0, $a0, 2
    addu $a0, $a0, $s5
    lw $v0, 0x0($a0)
    and $v1, $v1, $s4
    and $v0, $v0, $a2
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $a2
    and $v0, $v0, $s4
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    addiu $v0, $a3, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $a3, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $a3, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lh $v0, 0x0($t9)
    nop
    beq $v0, $zero, .L801B09B8
     addiu $v0, $t8, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $t8, 0xC
    addu $t5, $v0, $zero
    addu $t6, $t2, $zero
    lwc2 $20, 0x0($t4)
    lwc2 $21, 0x0($t5)
    lwc2 $22, 0x0($t6)
    lwc2 $6, 0x0($t6)
    lhu $s7, 0x0($t9)
    nop
    addu $t4, $s7, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4AF8002A         # cop2 0x0F8002A
    addiu $v0, $a3, 0x4
    addu $t4, $v0, $zero
    addiu $v0, $a3, 0xC
    addu $t5, $v0, $zero
    addiu $v0, $a3, 0x14
    addu $t6, $v0, $zero
    swc2 $20, 0x0($t4)
    swc2 $21, 0x0($t5)
    swc2 $22, 0x0($t6)
    ori $v0, $zero, 0x30
    j .L801B09DC
     sb $v0, 0x0($t1)
.L801B09B8:
    lw $v0, -0x8($t2)
    nop
    sw $v0, -0x3($t1)
    lw $v0, -0x4($t2)
    nop
    sw $v0, 0x5($t1)
    lw $v0, 0x0($t2)
    nop
    sw $v0, 0xD($t1)
.L801B09DC:
    lw $v0, 0x4($s2)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B0A00
     addiu $a3, $a3, 0x1C
    lbu $v0, 0x0($t1)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($t1)
.L801B0A00:
    addiu $t1, $t1, 0x1C
.L801B0A04:
    addiu $t9, $t9, 0x2
    addiu $t2, $t2, 0x14
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $s3
    bne $v0, $zero, .L801B077C
     addiu $t8, $t8, 0x14
.L801B0A1C:
    lh $s3, 0x0($t8)
    addiu $t8, $t8, 0x4
    blez $s3, .L801B0D90
     addu $s0, $zero, $zero
    lui $s6, 0x800
    ori $v0, $zero, 0xE
    lw $s7, 0x10($sp)
    lui $s4, 0xFF
    ori $s4, $s4, 0xFFFF
    addiu $t2, $t8, 0x14
    addiu $t0, $t3, 0x4
    addiu $a1, $s1, 0x1C
    addiu $t1, $a3, 0x7
    subu $a2, $v0, $s7
.L801B0A54:
    lhu $v0, 0x0($s1)
    lhu $v1, 0x0($t3)
    lui $a0, %hi(dead_sephiroth_face_corners)
    lw $a0, %lo(dead_sephiroth_face_corners)($a0)
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lhu $v0, -0x1A($a1)
    lhu $v1, -0x2($t0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x2($a0)
    lhu $v0, -0x18($a1)
    lhu $v1, 0x0($t0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($a0)
    lhu $v0, -0x14($a1)
    lhu $v1, 0x0($t3)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($a0)
    lhu $v0, -0x12($a1)
    lhu $v1, -0x2($t0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0xA($a0)
    lhu $v0, -0x10($a1)
    lhu $v1, 0x0($t0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0xC($a0)
    lhu $v0, -0xC($a1)
    lhu $v1, 0x0($t3)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x10($a0)
    lhu $v0, -0xA($a1)
    lhu $v1, -0x2($t0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x12($a0)
    lhu $v0, -0x8($a1)
    lhu $v1, 0x0($t0)
    lui $s7, %hi(dead_sephiroth_face_corners)
    lw $s7, %lo(dead_sephiroth_face_corners)($s7)
    addu $v0, $v0, $v1
    sh $v0, 0x14($a0)
    addu $t4, $s7, $zero
    lui $v0, %hi(dead_sephiroth_face_corners)
    lw $v0, %lo(dead_sephiroth_face_corners)($v0)
    nop
    addiu $v0, $v0, 0x8
    addu $t5, $v0, $zero
    lui $v0, %hi(dead_sephiroth_face_corners)
    lw $v0, %lo(dead_sephiroth_face_corners)($v0)
    nop
    addiu $v0, $v0, 0x10
    addu $t6, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    addu $t4, $sp, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x0($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B0D68
     addiu $v0, $a3, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $a3, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $a3, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lhu $v0, -0x4($a1)
    lhu $v1, 0x0($t3)
    lui $a0, %hi(dead_sephiroth_face_corners)
    lw $a0, %lo(dead_sephiroth_face_corners)($a0)
    addu $v0, $v0, $v1
    sh $v0, 0x10($a0)
    lhu $v0, -0x2($a1)
    lhu $v1, -0x2($t0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x12($a0)
    lhu $v0, 0x0($a1)
    lhu $v1, 0x0($t0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($a0)
    addiu $a0, $a0, 0x10
    addu $t4, $a0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $a3, 0x20
    addu $t4, $v0, $zero
    swc2 $14, 0x0($t4)
    nop
    nop
    .word 0x4B68002E         # cop2 0x168002E
    addiu $v0, $sp, 0x4
    addu $t4, $v0, $zero
    swc2 $7, 0x0($t4)
    lw $a0, 0x4($sp)
    sw $s6, 0x0($a3)
    srav $a0, $a0, $a2
    sll $a0, $a0, 2
    addu $a0, $a0, $s5
    lw $v0, 0x0($a0)
    lui $s7, 0xFF00
    and $v0, $v0, $s4
    or $v0, $v0, $s6
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $s4
    and $v0, $v0, $s7
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lh $v0, 0x0($t9)
    nop
    beq $v0, $zero, .L801B0D10
     addiu $v0, $t8, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $t8, 0xC
    addu $t5, $v0, $zero
    addiu $v0, $t8, 0x10
    addu $t6, $v0, $zero
    lwc2 $20, 0x0($t4)
    lwc2 $21, 0x0($t5)
    lwc2 $22, 0x0($t6)
    lwc2 $6, 0x0($t6)
    lhu $s7, 0x0($t9)
    nop
    addu $t4, $s7, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4AF8002A         # cop2 0x0F8002A
    addiu $v0, $a3, 0x4
    addu $t4, $v0, $zero
    addiu $v0, $a3, 0xC
    addu $t5, $v0, $zero
    addiu $v0, $a3, 0x14
    addu $t6, $v0, $zero
    swc2 $20, 0x0($t4)
    swc2 $21, 0x0($t5)
    swc2 $22, 0x0($t6)
    addu $t4, $t2, $zero
    lwc2 $6, 0x0($t4)
    lhu $s7, 0x0($t9)
    nop
    addu $t4, $s7, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $a3, 0x1C
    addu $t4, $v0, $zero
    swc2 $22, 0x0($t4)
    ori $v0, $zero, 0x38
    j .L801B0D40
     sb $v0, 0x0($t1)
.L801B0D10:
    lw $v0, -0xC($t2)
    nop
    sw $v0, -0x3($t1)
    lw $v0, -0x8($t2)
    nop
    sw $v0, 0x5($t1)
    lw $v0, -0x4($t2)
    nop
    sw $v0, 0xD($t1)
    lw $v0, 0x0($t2)
    nop
    sw $v0, 0x15($t1)
.L801B0D40:
    lw $v0, 0x4($s2)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B0D64
     addiu $a3, $a3, 0x24
    lbu $v0, 0x0($t1)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($t1)
.L801B0D64:
    addiu $t1, $t1, 0x24
.L801B0D68:
    addiu $a1, $a1, 0x20
    addiu $s1, $s1, 0x20
    addiu $t0, $t0, 0x8
    addiu $t3, $t3, 0x8
    addiu $t9, $t9, 0x2
    addiu $t2, $t2, 0x18
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $s3
    bne $v0, $zero, .L801B0A54
     addiu $t8, $t8, 0x18
.L801B0D90:
    lw $s7, 0x78($sp)
    nop
    sw $s1, 0x0($s7)
    lw $s7, 0x7C($sp)
    nop
    sw $t3, 0x0($s7)
    lw $s7, 0x80($sp)
    addu $v0, $a3, $zero
    sw $t9, 0x0($s7)
    lw $fp, 0x60($sp)
    lw $s7, 0x5C($sp)
    lw $s6, 0x58($sp)
    lw $s5, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop
