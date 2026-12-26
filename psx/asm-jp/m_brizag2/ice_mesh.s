# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_brizag2 801B048C DrawIce3AllTexturedTriangles
# WHAT IT DOES: Draws the triangles with a texture of a model of ice.
# HOW: Copies the corners of each face to the work area and projects them. A face that is turned to the camera gets its brightness, brought nearer to
#      the far colour. The depth of its middle gives its place in the order.
# Entry: the work area, the points, the list of faces, how far the colours go to the far colour. Exit: where the list ends; the packet pointer in the
#        work area moves on.
.section .text.DrawIce3AllTexturedTriangles, "ax", @progbits
.globl DrawIce3AllTexturedTriangles
DrawIce3AllTexturedTriangles:
    addiu $sp, $sp, -0x18
    addu $t0, $a0, $zero
    addu $t7, $a1, $zero
    sw $s3, 0x14($sp)
    addu $s3, $a3, $zero
    addiu $t5, $a2, 0x4
    addu $t4, $zero, $zero
    ori $v1, $zero, 0xE
    sw $s2, 0x10($sp)
    sw $s1, 0xC($sp)
    sw $s0, 0x8($sp)
    lw $t2, 0xC($t0)
    lw $v0, 0x8($t0)
    lhu $t9, 0x0($a2)
    nop
    beq $t9, $zero, .L801B06D4
     subu $t8, $v1, $v0
    addiu $s2, $t0, 0xBC
    addiu $s1, $t0, 0xC4
    addiu $s0, $t0, 0xCC
    lui $t6, 0xFF
    ori $t6, $t6, 0xFFFF
    lui $a3, 0xFF00
    addiu $t1, $a2, 0xA
    addiu $t3, $t2, 0x7
.L801B04F0:
    lhu $v0, 0x0($t5)
    nop
    addu $v0, $t7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xBF($t0)
    swr $v1, 0xBC($t0)
    swl $a0, 0xC3($t0)
    swr $a0, 0xC0($t0)
    lhu $v0, -0x4($t1)
    nop
    addu $v0, $t7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xC7($t0)
    swr $v1, 0xC4($t0)
    swl $a0, 0xCB($t0)
    swr $a0, 0xC8($t0)
    lhu $v0, -0x2($t1)
    nop
    addu $v0, $t7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xCF($t0)
    swr $v1, 0xCC($t0)
    swl $a0, 0xD3($t0)
    swr $a0, 0xD0($t0)
    lwc2 $0, 0x0($s2)
    lwc2 $1, 0x4($s2)
    lwc2 $2, 0x0($s1)
    lwc2 $3, 0x4($s1)
    lwc2 $4, 0x0($s0)
    lwc2 $5, 0x4($s0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    ori $v0, $zero, 0x7
    sb $v0, -0x4($t3)
    lhu $v0, 0x6($t1)
    lw $v1, 0x14($t0)
    nop
    or $v0, $v0, $v1
    sw $v0, 0xD($t3)
    lw $v0, 0x2($t1)
    nop
    sw $v0, 0x5($t3)
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    lhu $v0, 0x8($t1)
    nop
    sh $v0, 0x15($t3)
    addiu $v0, $t0, 0x18
    swc2 $24, 0x0($v0)
    lw $v0, 0x18($t0)
    nop
    blez $v0, .L801B06C4
     addiu $t4, $t4, 0x1
    addiu $a0, $t2, 0x8
    addiu $v1, $t2, 0x10
    addiu $v0, $t2, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addiu $v0, $t0, 0x20
    swc2 $7, 0x0($v0)
    lbu $a0, 0x0($t1)
    nop
    sll $v0, $a0, 16
    sll $v1, $a0, 8
    or $v0, $v0, $v1
    or $v0, $v0, $a0
    sw $v0, 0x28($t0)
    addiu $v0, $t0, 0x28
    lwc2 $6, 0x0($v0)
    mtc2 $s3, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $t2, 0x4
    swc2 $22, 0x0($v0)
    lhu $v0, 0x0($t1)
    and $a0, $t2, $t6
    srl $v0, $v0, 8
    ori $v0, $v0, 0x24
    sb $v0, 0x0($t3)
    addiu $t3, $t3, 0x20
    lw $v0, 0x20($t0)
    lw $v1, 0x4($t0)
    srav $v0, $v0, $t8
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t2)
    lw $v0, 0x0($v0)
    and $v1, $v1, $a3
    and $v0, $v0, $t6
    or $v1, $v1, $v0
    sw $v1, 0x0($t2)
    lw $v1, 0x20($t0)
    lw $v0, 0x4($t0)
    srav $v1, $v1, $t8
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $t2, $t2, 0x20
    and $v0, $v0, $a3
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B06C4:
    addiu $t1, $t1, 0x10
    slt $v0, $t4, $t9
    bne $v0, $zero, .L801B04F0
     addiu $t5, $t5, 0x10
.L801B06D4:
    sw $t2, 0xC($t0)
    addu $v0, $t5, $zero
    lw $s3, 0x14($sp)
    lw $s2, 0x10($sp)
    lw $s1, 0xC($sp)
    lw $s0, 0x8($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_brizag2 801B06F8 DrawIce3AllTexturedQuads
# WHAT IT DOES: Draws the quads with a texture of a model of ice.
# HOW: As for the triangles; the fourth corner is projected only when the face is drawn.
# Entry: the work area, the points, the list of faces, how far the colours go to the far colour. Exit: where the list ends; the packet pointer in the
#        work area moves on.
.section .text.DrawIce3AllTexturedQuads, "ax", @progbits
.globl DrawIce3AllTexturedQuads
DrawIce3AllTexturedQuads:
    addiu $sp, $sp, -0x20
    addu $t0, $a0, $zero
    addu $t4, $a1, $zero
    sw $s4, 0x18($sp)
    addu $s4, $a3, $zero
    addiu $t6, $a2, 0x4
    addu $t5, $zero, $zero
    ori $v1, $zero, 0xE
    sw $s3, 0x14($sp)
    sw $s2, 0x10($sp)
    sw $s1, 0xC($sp)
    sw $s0, 0x8($sp)
    lw $t2, 0xC($t0)
    lw $v0, 0x8($t0)
    lhu $t9, 0x0($a2)
    nop
    beq $t9, $zero, .L801B099C
     subu $t8, $v1, $v0
    addiu $s3, $t0, 0xBC
    addiu $s2, $t0, 0xC4
    addiu $s1, $t0, 0xCC
    addiu $s0, $t0, 0xD4
    lui $t7, 0xFF
    ori $t7, $t7, 0xFFFF
    lui $a3, 0xFF00
    addiu $t1, $a2, 0x16
    addiu $t3, $t2, 0x7
.L801B0764:
    lhu $v0, 0x0($t6)
    nop
    addu $v0, $t4, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xBF($t0)
    swr $v1, 0xBC($t0)
    swl $a0, 0xC3($t0)
    swr $a0, 0xC0($t0)
    lhu $v0, -0x10($t1)
    nop
    addu $v0, $t4, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xC7($t0)
    swr $v1, 0xC4($t0)
    swl $a0, 0xCB($t0)
    swr $a0, 0xC8($t0)
    lhu $v0, -0xE($t1)
    nop
    addu $v0, $t4, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xCF($t0)
    swr $v1, 0xCC($t0)
    swl $a0, 0xD3($t0)
    swr $a0, 0xD0($t0)
    lhu $v0, -0xC($t1)
    nop
    addu $v0, $t4, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xD7($t0)
    swr $v1, 0xD4($t0)
    swl $a0, 0xDB($t0)
    swr $a0, 0xD8($t0)
    lwc2 $0, 0x0($s3)
    lwc2 $1, 0x4($s3)
    lwc2 $2, 0x0($s2)
    lwc2 $3, 0x4($s2)
    lwc2 $4, 0x0($s1)
    lwc2 $5, 0x4($s1)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    ori $v0, $zero, 0x9
    sb $v0, -0x4($t3)
    lhu $v0, -0x6($t1)
    lw $v1, 0x14($t0)
    nop
    or $v0, $v0, $v1
    sw $v0, 0xD($t3)
    lw $v0, -0xA($t1)
    nop
    sw $v0, 0x5($t3)
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    lhu $v0, -0x4($t1)
    nop
    sh $v0, 0x15($t3)
    lhu $v0, -0x2($t1)
    nop
    sh $v0, 0x1D($t3)
    addiu $v0, $t0, 0x18
    swc2 $24, 0x0($v0)
    lw $v0, 0x18($t0)
    nop
    blez $v0, .L801B098C
     addiu $t5, $t5, 0x1
    addiu $a0, $t2, 0x8
    addiu $v1, $t2, 0x10
    addiu $v0, $t2, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    lwc2 $0, 0x0($s0)
    lwc2 $1, 0x4($s0)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $t2, 0x20
    swc2 $14, 0x0($v0)
    nop
    nop
    .word 0x4B68002E         # cop2 0x168002E
    addiu $v0, $t0, 0x20
    swc2 $7, 0x0($v0)
    lbu $a0, 0x0($t1)
    nop
    sll $v0, $a0, 16
    sll $v1, $a0, 8
    or $v0, $v0, $v1
    or $v0, $v0, $a0
    sw $v0, 0x28($t0)
    addiu $v0, $t0, 0x28
    lwc2 $6, 0x0($v0)
    mtc2 $s4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $t2, 0x4
    swc2 $22, 0x0($v0)
    lhu $v0, 0x0($t1)
    and $a0, $t2, $t7
    srl $v0, $v0, 8
    ori $v0, $v0, 0x2C
    sb $v0, 0x0($t3)
    addiu $t3, $t3, 0x28
    lw $v0, 0x20($t0)
    lw $v1, 0x4($t0)
    srav $v0, $v0, $t8
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t2)
    lw $v0, 0x0($v0)
    and $v1, $v1, $a3
    and $v0, $v0, $t7
    or $v1, $v1, $v0
    sw $v1, 0x0($t2)
    lw $v1, 0x20($t0)
    lw $v0, 0x4($t0)
    srav $v1, $v1, $t8
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $t2, $t2, 0x28
    and $v0, $v0, $a3
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B098C:
    addiu $t1, $t1, 0x14
    slt $v0, $t5, $t9
    bne $v0, $zero, .L801B0764
     addiu $t6, $t6, 0x14
.L801B099C:
    sw $t2, 0xC($t0)
    addu $v0, $t6, $zero
    lw $s4, 0x18($sp)
    lw $s3, 0x14($sp)
    lw $s2, 0x10($sp)
    lw $s1, 0xC($sp)
    lw $s0, 0x8($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_brizag2 801B09C4 DrawIce3AllShadedTriangles
# WHAT IT DOES: Draws the triangles with a colour at each corner of a model of ice.
# HOW: As for those with a texture; the three colours go to the far colour at once. The count of this list is a whole word.
# Entry: the work area, the points, the list of faces, how far the colours go to the far colour. Exit: where the list ends; the packet pointer in the
#        work area moves on.
.section .text.DrawIce3AllShadedTriangles, "ax", @progbits
.globl DrawIce3AllShadedTriangles
DrawIce3AllShadedTriangles:
    addiu $sp, $sp, -0x18
    addu $t0, $a0, $zero
    addu $t7, $a1, $zero
    sw $s3, 0x14($sp)
    addu $s3, $a3, $zero
    addiu $t3, $a2, 0x4
    addu $t5, $zero, $zero
    ori $v1, $zero, 0xE
    sw $s2, 0x10($sp)
    sw $s1, 0xC($sp)
    sw $s0, 0x8($sp)
    lw $t1, 0xC($t0)
    lw $v0, 0x8($t0)
    lw $t9, 0x0($a2)
    nop
    blez $t9, .L801B0BE0
     subu $t8, $v1, $v0
    addiu $s2, $t0, 0xBC
    addiu $s1, $t0, 0xC4
    addiu $s0, $t0, 0xCC
    lui $t6, 0xFF
    ori $t6, $t6, 0xFFFF
    lui $a3, 0xFF00
    addiu $t2, $a2, 0xC
    addiu $t4, $t1, 0x7
.L801B0A28:
    lhu $v0, 0x0($t3)
    nop
    addu $v0, $t7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xBF($t0)
    swr $v1, 0xBC($t0)
    swl $a0, 0xC3($t0)
    swr $a0, 0xC0($t0)
    lhu $v0, -0x6($t2)
    nop
    addu $v0, $t7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xC7($t0)
    swr $v1, 0xC4($t0)
    swl $a0, 0xCB($t0)
    swr $a0, 0xC8($t0)
    lhu $v0, -0x4($t2)
    nop
    addu $v0, $t7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xCF($t0)
    swr $v1, 0xCC($t0)
    swl $a0, 0xD3($t0)
    swr $a0, 0xD0($t0)
    lwc2 $0, 0x0($s2)
    lwc2 $1, 0x4($s2)
    lwc2 $2, 0x0($s1)
    lwc2 $3, 0x4($s1)
    lwc2 $4, 0x0($s0)
    lwc2 $5, 0x4($s0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $t0, 0x18
    swc2 $24, 0x0($v0)
    lw $v0, 0x18($t0)
    nop
    blez $v0, .L801B0BD0
     addiu $t5, $t5, 0x1
    addiu $a0, $t1, 0x8
    addiu $v1, $t1, 0x10
    addiu $v0, $t1, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addiu $v0, $t0, 0x20
    swc2 $7, 0x0($v0)
    addiu $v1, $t3, 0xC
    addiu $v0, $t3, 0x10
    lwc2 $20, 0x0($t2)
    lwc2 $21, 0x0($v1)
    lwc2 $22, 0x0($v0)
    lwc2 $6, 0x0($v0)
    mtc2 $s3, $8
    nop
    nop
    .word 0x4AF8002A         # cop2 0x0F8002A
    addiu $a0, $t1, 0x4
    addiu $v1, $t1, 0xC
    addiu $v0, $t1, 0x14
    swc2 $20, 0x0($a0)
    swc2 $21, 0x0($v1)
    swc2 $22, 0x0($v0)
    ori $v0, $zero, 0x6
    sb $v0, -0x4($t4)
    lbu $v0, 0x3($t2)
    and $a0, $t1, $t6
    ori $v0, $v0, 0x30
    sb $v0, 0x0($t4)
    addiu $t4, $t4, 0x1C
    lw $v0, 0x20($t0)
    lw $v1, 0x4($t0)
    srav $v0, $v0, $t8
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t1)
    lw $v0, 0x0($v0)
    and $v1, $v1, $a3
    and $v0, $v0, $t6
    or $v1, $v1, $v0
    sw $v1, 0x0($t1)
    lw $v1, 0x20($t0)
    lw $v0, 0x4($t0)
    srav $v1, $v1, $t8
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $t1, $t1, 0x1C
    and $v0, $v0, $a3
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B0BD0:
    addiu $t2, $t2, 0x14
    slt $v0, $t5, $t9
    bne $v0, $zero, .L801B0A28
     addiu $t3, $t3, 0x14
.L801B0BE0:
    sw $t1, 0xC($t0)
    addu $v0, $t3, $zero
    lw $s3, 0x14($sp)
    lw $s2, 0x10($sp)
    lw $s1, 0xC($sp)
    lw $s0, 0x8($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_brizag2 801B0C04 DrawIce3AllShadedQuads
# WHAT IT DOES: Draws the quads with a colour at each corner of a model of ice.
# HOW: As for the triangles; the fourth colour goes to the far colour by itself.
# Entry: the work area, the points, the list of faces, how far the colours go to the far colour. Exit: where the list ends; the packet pointer in the
#        work area moves on.
.section .text.DrawIce3AllShadedQuads, "ax", @progbits
.globl DrawIce3AllShadedQuads
DrawIce3AllShadedQuads:
    addiu $sp, $sp, -0x20
    addu $t0, $a0, $zero
    addu $t5, $a1, $zero
    addiu $t3, $a2, 0x4
    addu $t6, $zero, $zero
    ori $v1, $zero, 0xE
    sw $s4, 0x18($sp)
    sw $s3, 0x14($sp)
    sw $s2, 0x10($sp)
    sw $s1, 0xC($sp)
    sw $s0, 0x8($sp)
    lw $t1, 0xC($t0)
    lw $v0, 0x8($t0)
    lhu $t9, 0x0($a2)
    nop
    beq $t9, $zero, .L801B0E8C
     subu $t8, $v1, $v0
    addiu $s4, $t0, 0xBC
    addiu $s3, $t0, 0xC4
    addiu $s2, $t0, 0xCC
    addiu $s1, $t0, 0xD4
    lui $t7, 0xFF
    ori $t7, $t7, 0xFFFF
    lui $s0, 0xFF00
    addiu $t2, $a2, 0xC
    addiu $t4, $t1, 0x7
.L801B0C6C:
    lhu $v0, 0x0($t3)
    nop
    addu $v0, $t5, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xBF($t0)
    swr $v1, 0xBC($t0)
    swl $a0, 0xC3($t0)
    swr $a0, 0xC0($t0)
    lhu $v0, -0x6($t2)
    nop
    addu $v0, $t5, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xC7($t0)
    swr $v1, 0xC4($t0)
    swl $a0, 0xCB($t0)
    swr $a0, 0xC8($t0)
    lhu $v0, -0x4($t2)
    nop
    addu $v0, $t5, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xCF($t0)
    swr $v1, 0xCC($t0)
    swl $a0, 0xD3($t0)
    swr $a0, 0xD0($t0)
    lhu $v0, -0x2($t2)
    nop
    addu $v0, $t5, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xD7($t0)
    swr $v1, 0xD4($t0)
    swl $a0, 0xDB($t0)
    swr $a0, 0xD8($t0)
    lwc2 $0, 0x0($s4)
    lwc2 $1, 0x4($s4)
    lwc2 $2, 0x0($s3)
    lwc2 $3, 0x4($s3)
    lwc2 $4, 0x0($s2)
    lwc2 $5, 0x4($s2)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $t0, 0x18
    swc2 $24, 0x0($v0)
    lw $v0, 0x18($t0)
    nop
    blez $v0, .L801B0E7C
     addiu $t6, $t6, 0x1
    addiu $a0, $t1, 0x8
    addiu $v1, $t1, 0x10
    addiu $v0, $t1, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    lwc2 $0, 0x0($s1)
    lwc2 $1, 0x4($s1)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $t1, 0x20
    swc2 $14, 0x0($v0)
    nop
    nop
    .word 0x4B68002E         # cop2 0x168002E
    addiu $v0, $t0, 0x20
    swc2 $7, 0x0($v0)
    addiu $v1, $t3, 0xC
    addiu $v0, $t3, 0x10
    lwc2 $20, 0x0($t2)
    lwc2 $21, 0x0($v1)
    lwc2 $22, 0x0($v0)
    lwc2 $6, 0x0($v0)
    mtc2 $a3, $8
    nop
    nop
    .word 0x4AF8002A         # cop2 0x0F8002A
    addiu $a0, $t1, 0x4
    addiu $v1, $t1, 0xC
    addiu $v0, $t1, 0x14
    swc2 $20, 0x0($a0)
    swc2 $21, 0x0($v1)
    swc2 $22, 0x0($v0)
    addiu $v0, $t3, 0x14
    lwc2 $6, 0x0($v0)
    mtc2 $a3, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $t1, 0x1C
    swc2 $22, 0x0($v0)
    ori $v0, $zero, 0x8
    sb $v0, -0x4($t4)
    lbu $v0, 0x3($t2)
    and $a0, $t1, $t7
    ori $v0, $v0, 0x38
    sb $v0, 0x0($t4)
    addiu $t4, $t4, 0x24
    lw $v0, 0x20($t0)
    lw $v1, 0x4($t0)
    srav $v0, $v0, $t8
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t1)
    lw $v0, 0x0($v0)
    and $v1, $v1, $s0
    and $v0, $v0, $t7
    or $v1, $v1, $v0
    sw $v1, 0x0($t1)
    lw $v1, 0x20($t0)
    lw $v0, 0x4($t0)
    srav $v1, $v1, $t8
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $t1, $t1, 0x24
    and $v0, $v0, $s0
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B0E7C:
    addiu $t2, $t2, 0x18
    slt $v0, $t6, $t9
    bne $v0, $zero, .L801B0C6C
     addiu $t3, $t3, 0x18
.L801B0E8C:
    sw $t1, 0xC($t0)
    addu $v0, $t3, $zero
    lw $s4, 0x18($sp)
    lw $s3, 0x14($sp)
    lw $s2, 0x10($sp)
    lw $s1, 0xC($sp)
    lw $s0, 0x8($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_brizag2 801B0EB4 DrawIce3AllMesh
# WHAT IT DOES: Draws a whole model of ice.
# HOW: The first list also holds the texture page, in the upper half of its count. The stack stands at the end of the fast RAM while the four lists
#      are drawn.
# Entry: the work area with the model, the order, the shift and the packet pointer; how far the colours go to the far colour. Exit: the place behind
#        the last packet.
.section .text.DrawIce3AllMesh, "ax", @progbits
.globl DrawIce3AllMesh
DrawIce3AllMesh:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $ra, 0x1C($sp)
    sw $s0, 0x10($sp)
    lw $s0, 0x0($s1)
    lui $v1, 0xFFFF
    lw $a2, 0x0($s0)
    addiu $s0, $s0, 0x4
    addu $a2, $s0, $a2
    lw $v0, 0x0($a2)
    lui $t1, 0x1F80
    ori $t1, $t1, 0x3FC
    and $v0, $v0, $v1
    sw $v0, 0x14($s1)
    addu $t0, $t1, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    addu $a1, $s0, $zero
    jal DrawIce3AllTexturedTriangles
     addu $a3, $s2, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    jal DrawIce3AllTexturedQuads
     addu $a3, $s2, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    jal DrawIce3AllShadedTriangles
     addu $a3, $s2, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    jal DrawIce3AllShadedQuads
     addu $a3, $s2, $zero
    addiu $sp, $sp, 0x4
    lw $sp, 0x0($sp)
    lw $v0, 0xC($s1)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
