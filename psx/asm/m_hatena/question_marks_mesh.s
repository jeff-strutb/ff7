# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hatena 801B0074 DrawQuestionMarksTexturedTriangles
# WHAT IT DOES: Draws the triangles with a texture of the model of the skill ????.
# HOW: For each face copies its corners to the work area and projects them. A face that shows its front gets a packet with one fixed
#      colour, half clear; its middle depth gives its place in the order.
# Entry: the work area, the corners of the model, the list of the faces. Exit: the list that follows; packet pointer and
#        count of faces in the work area move on.
.section .text.DrawQuestionMarksTexturedTriangles, "ax", @progbits
.globl DrawQuestionMarksTexturedTriangles
DrawQuestionMarksTexturedTriangles:
    addiu $sp, $sp, -0x20
    addu $a3, $a0, $zero
    addu $t6, $a1, $zero
    sw $s4, 0x18($sp)
    lui $s4, 0x2680
    ori $s4, $s4, 0x8080
    addiu $t4, $a2, 0x4
    addu $t3, $zero, $zero
    ori $v1, $zero, 0xE
    sw $s3, 0x14($sp)
    sw $s2, 0x10($sp)
    sw $s1, 0xC($sp)
    sw $s0, 0x8($sp)
    lw $t7, 0x24($a3)
    lw $t1, 0xC($a3)
    lw $v0, 0x8($a3)
    lhu $t9, 0x0($a2)
    nop
    beq $t9, $zero, .L801B0280
     subu $t8, $v1, $v0
    addiu $s3, $a3, 0x28
    addiu $s2, $a3, 0x30
    addiu $s1, $a3, 0x38
    lui $t5, 0xFF
    ori $t5, $t5, 0xFFFF
    lui $s0, 0xFF00
    addiu $t2, $a2, 0x12
    addiu $t0, $t1, 0x18
.L801B00E4:
    lhu $v0, 0x0($t4)
    nop
    addu $v0, $t6, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x2B($a3)
    swr $v1, 0x28($a3)
    swl $a0, 0x2F($a3)
    swr $a0, 0x2C($a3)
    lhu $v0, -0xC($t2)
    nop
    addu $v0, $t6, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x33($a3)
    swr $v1, 0x30($a3)
    swl $a0, 0x37($a3)
    swr $a0, 0x34($a3)
    lhu $v0, -0xA($t2)
    nop
    addu $v0, $t6, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x3B($a3)
    swr $v1, 0x38($a3)
    swl $a0, 0x3F($a3)
    swr $a0, 0x3C($a3)
    lwc2 $0, 0x0($s3)
    lwc2 $1, 0x4($s3)
    lwc2 $2, 0x0($s2)
    lwc2 $3, 0x4($s2)
    lwc2 $4, 0x0($s1)
    lwc2 $5, 0x4($s1)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    ori $v0, $zero, 0x7
    sb $v0, -0x15($t0)
    sw $s4, -0x14($t0)
    lhu $v0, -0x2($t2)
    lw $v1, 0x10($a3)
    nop
    or $v0, $v0, $v1
    sw $v0, -0x4($t0)
    lw $v0, -0x6($t2)
    nop
    sw $v0, -0xC($t0)
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    lhu $v0, 0x0($t2)
    nop
    sh $v0, 0x4($t0)
    addiu $v0, $a3, 0x14
    swc2 $24, 0x0($v0)
    lw $v0, 0x14($a3)
    nop
    blez $v0, .L801B026C
     addiu $t3, $t3, 0x1
    addiu $v1, $t1, 0x8
    addiu $v0, $t1, 0x10
    swc2 $12, 0x0($v1)
    swc2 $13, 0x0($v0)
    swc2 $14, 0x0($t0)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addiu $v0, $a3, 0x1C
    swc2 $7, 0x0($v0)
    addiu $t0, $t0, 0x20
    and $a0, $t1, $t5
    lw $v0, 0x1C($a3)
    lw $v1, 0x4($a3)
    srav $v0, $v0, $t8
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t1)
    lw $v0, 0x0($v0)
    and $v1, $v1, $s0
    and $v0, $v0, $t5
    or $v1, $v1, $v0
    sw $v1, 0x0($t1)
    lw $v1, 0x1C($a3)
    lw $v0, 0x4($a3)
    srav $v1, $v1, $t8
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $t1, $t1, 0x20
    and $v0, $v0, $s0
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B026C:
    addiu $t7, $t7, 0x1
    addiu $t2, $t2, 0x10
    slt $v0, $t3, $t9
    bne $v0, $zero, .L801B00E4
     addiu $t4, $t4, 0x10
.L801B0280:
    addu $v0, $t4, $zero
    sw $t7, 0x24($a3)
    sw $t1, 0xC($a3)
    lw $s4, 0x18($sp)
    lw $s3, 0x14($sp)
    lw $s2, 0x10($sp)
    lw $s1, 0xC($sp)
    lw $s0, 0x8($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_hatena 801B02AC DrawQuestionMarksTexturedQuads
# WHAT IT DOES: Draws the quads with a texture of the model of the skill ????.
# HOW: As for the triangles; the fourth corner is projected only when the face is drawn.
# Entry: the work area, the corners of the model, the list of the faces. Exit: the list that follows; packet pointer and
#        count of faces in the work area move on.
.section .text.DrawQuestionMarksTexturedQuads, "ax", @progbits
.globl DrawQuestionMarksTexturedQuads
DrawQuestionMarksTexturedQuads:
    addiu $sp, $sp, -0x20
    addu $a3, $a0, $zero
    addu $t3, $a1, $zero
    sw $s5, 0x1C($sp)
    lui $s5, 0x2E80
    ori $s5, $s5, 0x8080
    addiu $t5, $a2, 0x4
    addu $t4, $zero, $zero
    ori $v1, $zero, 0xE
    sw $s4, 0x18($sp)
    sw $s3, 0x14($sp)
    sw $s2, 0x10($sp)
    sw $s1, 0xC($sp)
    sw $s0, 0x8($sp)
    lw $t7, 0x24($a3)
    lw $t2, 0xC($a3)
    lw $v0, 0x8($a3)
    lhu $t9, 0x0($a2)
    nop
    beq $t9, $zero, .L801B0514
     subu $t8, $v1, $v0
    addiu $s4, $a3, 0x28
    addiu $s3, $a3, 0x30
    addiu $s2, $a3, 0x38
    addiu $s1, $a3, 0x40
    lui $t6, 0xFF
    ori $t6, $t6, 0xFFFF
    lui $s0, 0xFF00
    addiu $t1, $a2, 0x14
    addiu $t0, $t2, 0x20
.L801B0324:
    lhu $v0, 0x0($t5)
    nop
    addu $v0, $t3, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x2B($a3)
    swr $v1, 0x28($a3)
    swl $a0, 0x2F($a3)
    swr $a0, 0x2C($a3)
    lhu $v0, -0xE($t1)
    nop
    addu $v0, $t3, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x33($a3)
    swr $v1, 0x30($a3)
    swl $a0, 0x37($a3)
    swr $a0, 0x34($a3)
    lhu $v0, -0xC($t1)
    nop
    addu $v0, $t3, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x3B($a3)
    swr $v1, 0x38($a3)
    swl $a0, 0x3F($a3)
    swr $a0, 0x3C($a3)
    lhu $v0, -0xA($t1)
    nop
    addu $v0, $t3, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x43($a3)
    swr $v1, 0x40($a3)
    swl $a0, 0x47($a3)
    swr $a0, 0x44($a3)
    lwc2 $0, 0x0($s4)
    lwc2 $1, 0x4($s4)
    lwc2 $2, 0x0($s3)
    lwc2 $3, 0x4($s3)
    lwc2 $4, 0x0($s2)
    lwc2 $5, 0x4($s2)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    ori $v0, $zero, 0x9
    sb $v0, -0x1D($t0)
    sw $s5, -0x1C($t0)
    lhu $v0, -0x4($t1)
    lw $v1, 0x10($a3)
    nop
    or $v0, $v0, $v1
    sw $v0, -0xC($t0)
    lw $v0, -0x8($t1)
    nop
    sw $v0, -0x14($t0)
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    lhu $v0, -0x2($t1)
    nop
    sh $v0, -0x4($t0)
    lhu $v0, 0x0($t1)
    nop
    sh $v0, 0x4($t0)
    addiu $v0, $a3, 0x14
    swc2 $24, 0x0($v0)
    lw $v0, 0x14($a3)
    nop
    blez $v0, .L801B0500
     addiu $t4, $t4, 0x1
    addiu $a0, $t2, 0x8
    addiu $v1, $t2, 0x10
    addiu $v0, $t2, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    lwc2 $0, 0x0($s1)
    lwc2 $1, 0x4($s1)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    swc2 $14, 0x0($t0)
    nop
    nop
    .word 0x4B68002E         # cop2 0x168002E
    addiu $v0, $a3, 0x1C
    swc2 $7, 0x0($v0)
    addiu $t0, $t0, 0x28
    and $a0, $t2, $t6
    lw $v0, 0x1C($a3)
    lw $v1, 0x4($a3)
    srav $v0, $v0, $t8
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t2)
    lw $v0, 0x0($v0)
    and $v1, $v1, $s0
    and $v0, $v0, $t6
    or $v1, $v1, $v0
    sw $v1, 0x0($t2)
    lw $v1, 0x1C($a3)
    lw $v0, 0x4($a3)
    srav $v1, $v1, $t8
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $t2, $t2, 0x28
    and $v0, $v0, $s0
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B0500:
    addiu $t7, $t7, 0x1
    addiu $t1, $t1, 0x14
    slt $v0, $t4, $t9
    bne $v0, $zero, .L801B0324
     addiu $t5, $t5, 0x14
.L801B0514:
    addu $v0, $t5, $zero
    sw $t7, 0x24($a3)
    sw $t2, 0xC($a3)
    lw $s5, 0x1C($sp)
    lw $s4, 0x18($sp)
    lw $s3, 0x14($sp)
    lw $s2, 0x10($sp)
    lw $s1, 0xC($sp)
    lw $s0, 0x8($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_hatena 801B0544 DrawQuestionMarksShadedTriangles
# WHAT IT DOES: Draws the triangles with a colour at each corner of the model of the skill ????.
# HOW: As for those with a texture. The count of this list is a whole word.
# Entry: the work area, the corners of the model, the list of the faces. Exit: the list that follows; packet pointer and
#        count of faces in the work area move on.
.section .text.DrawQuestionMarksShadedTriangles, "ax", @progbits
.globl DrawQuestionMarksShadedTriangles
DrawQuestionMarksShadedTriangles:
    addiu $sp, $sp, -0x18
    addu $a3, $a0, $zero
    addu $t6, $a1, $zero
    addiu $t4, $a2, 0x4
    addu $t3, $zero, $zero
    ori $v1, $zero, 0xE
    sw $s3, 0x14($sp)
    sw $s2, 0x10($sp)
    sw $s1, 0xC($sp)
    sw $s0, 0x8($sp)
    lw $t7, 0x24($a3)
    lw $t1, 0xC($a3)
    lw $v0, 0x8($a3)
    lw $t9, 0x0($a2)
    nop
    blez $t9, .L801B073C
     subu $t8, $v1, $v0
    addiu $s3, $a3, 0x28
    addiu $s2, $a3, 0x30
    addiu $s1, $a3, 0x38
    lui $t5, 0xFF
    ori $t5, $t5, 0xFFFF
    lui $s0, 0xFF00
    addiu $t2, $a2, 0x14
    addiu $t0, $t1, 0x18
.L801B05A8:
    lhu $v0, 0x0($t4)
    nop
    addu $v0, $t6, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x2B($a3)
    swr $v1, 0x28($a3)
    swl $a0, 0x2F($a3)
    swr $a0, 0x2C($a3)
    lhu $v0, -0xE($t2)
    nop
    addu $v0, $t6, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x33($a3)
    swr $v1, 0x30($a3)
    swl $a0, 0x37($a3)
    swr $a0, 0x34($a3)
    lhu $v0, -0xC($t2)
    nop
    addu $v0, $t6, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x3B($a3)
    swr $v1, 0x38($a3)
    swl $a0, 0x3F($a3)
    swr $a0, 0x3C($a3)
    lwc2 $0, 0x0($s3)
    lwc2 $1, 0x4($s3)
    lwc2 $2, 0x0($s2)
    lwc2 $3, 0x4($s2)
    lwc2 $4, 0x0($s1)
    lwc2 $5, 0x4($s1)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lw $v0, -0x8($t2)
    nop
    sw $v0, -0x14($t0)
    lw $v0, -0x4($t2)
    nop
    sw $v0, -0xC($t0)
    lw $v1, 0x0($t2)
    ori $v0, $zero, 0x6
    sb $v0, -0x15($t0)
    ori $v0, $zero, 0x30
    sb $v0, -0x11($t0)
    sw $v1, -0x4($t0)
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $a3, 0x14
    swc2 $24, 0x0($v0)
    lw $v0, 0x14($a3)
    nop
    blez $v0, .L801B0728
     addiu $t3, $t3, 0x1
    addiu $v1, $t1, 0x8
    addiu $v0, $t1, 0x10
    swc2 $12, 0x0($v1)
    swc2 $13, 0x0($v0)
    swc2 $14, 0x0($t0)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addiu $v0, $a3, 0x1C
    swc2 $7, 0x0($v0)
    addiu $t0, $t0, 0x1C
    and $a0, $t1, $t5
    lw $v0, 0x1C($a3)
    lw $v1, 0x4($a3)
    srav $v0, $v0, $t8
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t1)
    lw $v0, 0x0($v0)
    and $v1, $v1, $s0
    and $v0, $v0, $t5
    or $v1, $v1, $v0
    sw $v1, 0x0($t1)
    lw $v1, 0x1C($a3)
    lw $v0, 0x4($a3)
    srav $v1, $v1, $t8
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $t1, $t1, 0x1C
    and $v0, $v0, $s0
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B0728:
    addiu $t7, $t7, 0x1
    addiu $t2, $t2, 0x14
    slt $v0, $t3, $t9
    bne $v0, $zero, .L801B05A8
     addiu $t4, $t4, 0x14
.L801B073C:
    addu $v0, $t4, $zero
    sw $t7, 0x24($a3)
    sw $t1, 0xC($a3)
    lw $s3, 0x14($sp)
    lw $s2, 0x10($sp)
    lw $s1, 0xC($sp)
    lw $s0, 0x8($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_hatena 801B0764 DrawQuestionMarksShadedQuads
# WHAT IT DOES: Draws the quads with a colour at each corner of the model of the skill ????.
# HOW: As for those with a texture.
# Entry: the work area, the corners of the model, the list of the faces. Exit: the list that follows; packet pointer and
#        count of faces in the work area move on.
.section .text.DrawQuestionMarksShadedQuads, "ax", @progbits
.globl DrawQuestionMarksShadedQuads
DrawQuestionMarksShadedQuads:
    addiu $sp, $sp, -0x20
    addu $a3, $a0, $zero
    addu $t3, $a1, $zero
    addiu $t5, $a2, 0x4
    addu $t4, $zero, $zero
    ori $v1, $zero, 0xE
    sw $s4, 0x18($sp)
    sw $s3, 0x14($sp)
    sw $s2, 0x10($sp)
    sw $s1, 0xC($sp)
    sw $s0, 0x8($sp)
    lw $t7, 0x24($a3)
    lw $t2, 0xC($a3)
    lw $v0, 0x8($a3)
    lhu $t9, 0x0($a2)
    nop
    beq $t9, $zero, .L801B09B8
     subu $t8, $v1, $v0
    addiu $s4, $a3, 0x28
    addiu $s3, $a3, 0x30
    addiu $s2, $a3, 0x38
    addiu $s1, $a3, 0x40
    lui $t6, 0xFF
    ori $t6, $t6, 0xFFFF
    lui $s0, 0xFF00
    addiu $t1, $a2, 0x18
    addiu $t0, $t2, 0x20
.L801B07D0:
    lhu $v0, 0x0($t5)
    nop
    addu $v0, $t3, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x2B($a3)
    swr $v1, 0x28($a3)
    swl $a0, 0x2F($a3)
    swr $a0, 0x2C($a3)
    lhu $v0, -0x12($t1)
    nop
    addu $v0, $t3, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x33($a3)
    swr $v1, 0x30($a3)
    swl $a0, 0x37($a3)
    swr $a0, 0x34($a3)
    lhu $v0, -0x10($t1)
    nop
    addu $v0, $t3, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x3B($a3)
    swr $v1, 0x38($a3)
    swl $a0, 0x3F($a3)
    swr $a0, 0x3C($a3)
    lhu $v0, -0xE($t1)
    nop
    addu $v0, $t3, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x43($a3)
    swr $v1, 0x40($a3)
    swl $a0, 0x47($a3)
    swr $a0, 0x44($a3)
    lwc2 $0, 0x0($s4)
    lwc2 $1, 0x4($s4)
    lwc2 $2, 0x0($s3)
    lwc2 $3, 0x4($s3)
    lwc2 $4, 0x0($s2)
    lwc2 $5, 0x4($s2)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lw $v0, -0xC($t1)
    nop
    sw $v0, -0x1C($t0)
    lw $v0, -0x8($t1)
    nop
    sw $v0, -0x14($t0)
    lw $v0, -0x4($t1)
    nop
    sw $v0, -0xC($t0)
    lw $v1, 0x0($t1)
    ori $v0, $zero, 0x8
    sb $v0, -0x1D($t0)
    ori $v0, $zero, 0x38
    sb $v0, -0x19($t0)
    sw $v1, -0x4($t0)
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $a3, 0x14
    swc2 $24, 0x0($v0)
    lw $v0, 0x14($a3)
    nop
    blez $v0, .L801B09A4
     addiu $t4, $t4, 0x1
    addiu $a0, $t2, 0x8
    addiu $v1, $t2, 0x10
    addiu $v0, $t2, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    lwc2 $0, 0x0($s1)
    lwc2 $1, 0x4($s1)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    swc2 $14, 0x0($t0)
    nop
    nop
    .word 0x4B68002E         # cop2 0x168002E
    addiu $v0, $a3, 0x1C
    swc2 $7, 0x0($v0)
    addiu $t0, $t0, 0x24
    and $a0, $t2, $t6
    lw $v0, 0x1C($a3)
    lw $v1, 0x4($a3)
    srav $v0, $v0, $t8
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t2)
    lw $v0, 0x0($v0)
    and $v1, $v1, $s0
    and $v0, $v0, $t6
    or $v1, $v1, $v0
    sw $v1, 0x0($t2)
    lw $v1, 0x1C($a3)
    lw $v0, 0x4($a3)
    srav $v1, $v1, $t8
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $t2, $t2, 0x24
    and $v0, $v0, $s0
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B09A4:
    addiu $t7, $t7, 0x1
    addiu $t1, $t1, 0x18
    slt $v0, $t4, $t9
    bne $v0, $zero, .L801B07D0
     addiu $t5, $t5, 0x18
.L801B09B8:
    addu $v0, $t5, $zero
    sw $t7, 0x24($a3)
    sw $t2, 0xC($a3)
    lw $s4, 0x18($sp)
    lw $s3, 0x14($sp)
    lw $s2, 0x10($sp)
    lw $s1, 0xC($sp)
    lw $s0, 0x8($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_hatena 801B09E4 DrawQuestionMarksModel
# WHAT IT DOES: Draws all faces of the model of the skill ????.
# HOW: The first list also holds the texture page, in the upper half of its count. The stack stands at the end of the fast RAM while the four lists
#      are drawn.
# Entry: the work area, with the model, the order, the shift and the packet pointer. Exit: the place behind the last packet.
.section .text.DrawQuestionMarksModel, "ax", @progbits
.globl DrawQuestionMarksModel
DrawQuestionMarksModel:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    lw $s0, 0x0($s1)
    lui $v1, 0xFFFF
    lw $a2, 0x0($s0)
    addiu $s0, $s0, 0x4
    addu $a2, $s0, $a2
    lw $v0, 0x0($a2)
    lui $a3, 0x1F80
    ori $a3, $a3, 0x3FC
    sw $zero, 0x24($s1)
    and $v0, $v0, $v1
    sw $v0, 0x10($s1)
    addu $t0, $a3, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    jal DrawQuestionMarksTexturedTriangles
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    jal DrawQuestionMarksTexturedQuads
     addu $a2, $v0, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    jal DrawQuestionMarksShadedTriangles
     addu $a2, $v0, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    jal DrawQuestionMarksShadedQuads
     addu $a2, $v0, $zero
    addiu $sp, $sp, 0x4
    lw $sp, 0x0($sp)
    lw $v0, 0xC($s1)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
