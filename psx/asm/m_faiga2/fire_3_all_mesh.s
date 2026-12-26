# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_faiga2 801B00A4 DrawFire3AllTexturedTriangles
# WHAT IT DOES: Draws the triangles with a texture of the blast.
# HOW: For each face copies its corners to the work area and projects them. A face that shows its front gets its brightness, brought nearer to the
#      far colour, and is drawn half clear; its middle depth gives its place in the order.
# Entry: the work area, the corners of the model, the list of the faces, how far the colours go to the far colour. Exit: the list that follows; the
#        packet pointer in the work area moves on.
.section .text.DrawFire3AllTexturedTriangles, "ax", @progbits
.globl DrawFire3AllTexturedTriangles
DrawFire3AllTexturedTriangles:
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
    lw $t1, 0xC($t0)
    lw $v0, 0x8($t0)
    lhu $t9, 0x0($a2)
    nop
    beq $t9, $zero, .L801B02E4
     subu $t8, $v1, $v0
    addiu $s2, $t0, 0x2C
    addiu $s1, $t0, 0x34
    addiu $s0, $t0, 0x3C
    lui $t6, 0xFF
    ori $t6, $t6, 0xFFFF
    lui $a3, 0xFF00
    addiu $t2, $a2, 0xA
    addiu $t3, $t1, 0x7
.L801B0108:
    lhu $v0, 0x0($t5)
    nop
    addu $v0, $t7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x2F($t0)
    swr $v1, 0x2C($t0)
    swl $a0, 0x33($t0)
    swr $a0, 0x30($t0)
    lhu $v0, -0x4($t2)
    nop
    addu $v0, $t7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x37($t0)
    swr $v1, 0x34($t0)
    swl $a0, 0x3B($t0)
    swr $a0, 0x38($t0)
    lhu $v0, -0x2($t2)
    nop
    addu $v0, $t7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x3F($t0)
    swr $v1, 0x3C($t0)
    swl $a0, 0x43($t0)
    swr $a0, 0x40($t0)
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
    lhu $v0, 0x6($t2)
    lw $v1, 0x10($t0)
    nop
    or $v0, $v0, $v1
    sw $v0, 0xD($t3)
    lw $v0, 0x2($t2)
    nop
    sw $v0, 0x5($t3)
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    lhu $v0, 0x8($t2)
    nop
    sh $v0, 0x15($t3)
    addiu $v0, $t0, 0x14
    swc2 $24, 0x0($v0)
    lw $v0, 0x14($t0)
    nop
    blez $v0, .L801B02D4
     addiu $t4, $t4, 0x1
    addiu $a0, $t1, 0x8
    addiu $v1, $t1, 0x10
    addiu $v0, $t1, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addiu $v0, $t0, 0x1C
    swc2 $7, 0x0($v0)
    lbu $a0, 0x0($t2)
    nop
    sll $v0, $a0, 16
    sll $v1, $a0, 8
    or $v0, $v0, $v1
    or $v0, $v0, $a0
    sw $v0, 0x24($t0)
    addiu $v0, $t0, 0x24
    lwc2 $6, 0x0($v0)
    mtc2 $s3, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $t1, 0x4
    swc2 $22, 0x0($v0)
    ori $v0, $zero, 0x26
    sb $v0, 0x0($t3)
    addiu $t3, $t3, 0x20
    and $a0, $t1, $t6
    lw $v0, 0x1C($t0)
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
    lw $v1, 0x1C($t0)
    lw $v0, 0x4($t0)
    srav $v1, $v1, $t8
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $t1, $t1, 0x20
    and $v0, $v0, $a3
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B02D4:
    addiu $t2, $t2, 0x10
    slt $v0, $t4, $t9
    bne $v0, $zero, .L801B0108
     addiu $t5, $t5, 0x10
.L801B02E4:
    sw $t1, 0xC($t0)
    addu $v0, $t5, $zero
    lw $s3, 0x14($sp)
    lw $s2, 0x10($sp)
    lw $s1, 0xC($sp)
    lw $s0, 0x8($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_faiga2 801B0308 DrawFire3AllTexturedQuads
# WHAT IT DOES: Draws the quads with a texture of the blast.
# HOW: As for the triangles; the fourth corner is projected only when the face is drawn.
# Entry: the work area, the corners of the model, the list of the faces, how far the colours go to the far colour. Exit: the list that follows; the
#        packet pointer in the work area moves on.
.section .text.DrawFire3AllTexturedQuads, "ax", @progbits
.globl DrawFire3AllTexturedQuads
DrawFire3AllTexturedQuads:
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
    beq $t9, $zero, .L801B05A4
     subu $t8, $v1, $v0
    addiu $s3, $t0, 0x2C
    addiu $s2, $t0, 0x34
    addiu $s1, $t0, 0x3C
    addiu $s0, $t0, 0x44
    lui $t7, 0xFF
    ori $t7, $t7, 0xFFFF
    lui $a3, 0xFF00
    addiu $t1, $a2, 0x16
    addiu $t3, $t2, 0x7
.L801B0374:
    lhu $v0, 0x0($t6)
    nop
    addu $v0, $t4, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x2F($t0)
    swr $v1, 0x2C($t0)
    swl $a0, 0x33($t0)
    swr $a0, 0x30($t0)
    lhu $v0, -0x10($t1)
    nop
    addu $v0, $t4, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x37($t0)
    swr $v1, 0x34($t0)
    swl $a0, 0x3B($t0)
    swr $a0, 0x38($t0)
    lhu $v0, -0xE($t1)
    nop
    addu $v0, $t4, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x3F($t0)
    swr $v1, 0x3C($t0)
    swl $a0, 0x43($t0)
    swr $a0, 0x40($t0)
    lhu $v0, -0xC($t1)
    nop
    addu $v0, $t4, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x47($t0)
    swr $v1, 0x44($t0)
    swl $a0, 0x4B($t0)
    swr $a0, 0x48($t0)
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
    lw $v1, 0x10($t0)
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
    addiu $v0, $t0, 0x14
    swc2 $24, 0x0($v0)
    lw $v0, 0x14($t0)
    nop
    blez $v0, .L801B0594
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
    addiu $v0, $t0, 0x1C
    swc2 $7, 0x0($v0)
    lbu $a0, 0x0($t1)
    nop
    sll $v0, $a0, 16
    sll $v1, $a0, 8
    or $v0, $v0, $v1
    or $v0, $v0, $a0
    sw $v0, 0x24($t0)
    addiu $v0, $t0, 0x24
    lwc2 $6, 0x0($v0)
    mtc2 $s4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $t2, 0x4
    swc2 $22, 0x0($v0)
    ori $v0, $zero, 0x2E
    sb $v0, 0x0($t3)
    addiu $t3, $t3, 0x28
    and $a0, $t2, $t7
    lw $v0, 0x1C($t0)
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
    lw $v1, 0x1C($t0)
    lw $v0, 0x4($t0)
    srav $v1, $v1, $t8
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $t2, $t2, 0x28
    and $v0, $v0, $a3
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B0594:
    addiu $t1, $t1, 0x14
    slt $v0, $t5, $t9
    bne $v0, $zero, .L801B0374
     addiu $t6, $t6, 0x14
.L801B05A4:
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

# @routine m_faiga2 801B05CC DrawFire3AllShadedTriangles
# WHAT IT DOES: Draws the triangles with a colour at each corner of the blast.
# HOW: As for those with a texture; the three colours go to the far colour at once. The count of this list is a whole word.
# Entry: the work area, the corners of the model, the list of the faces, how far the colours go to the far colour. Exit: the list that follows; the
#        packet pointer in the work area moves on.
.section .text.DrawFire3AllShadedTriangles, "ax", @progbits
.globl DrawFire3AllShadedTriangles
DrawFire3AllShadedTriangles:
    addiu $sp, $sp, -0x18
    addu $t0, $a0, $zero
    addu $t7, $a1, $zero
    sw $s3, 0x14($sp)
    addu $s3, $a3, $zero
    addiu $t4, $a2, 0x4
    addu $t5, $zero, $zero
    ori $v1, $zero, 0xE
    sw $s2, 0x10($sp)
    sw $s1, 0xC($sp)
    sw $s0, 0x8($sp)
    lw $t1, 0xC($t0)
    lw $v0, 0x8($t0)
    lw $t9, 0x0($a2)
    nop
    blez $t9, .L801B0808
     subu $t8, $v1, $v0
    addiu $s2, $t0, 0x2C
    addiu $s1, $t0, 0x34
    addiu $s0, $t0, 0x3C
    lui $t6, 0xFF
    ori $t6, $t6, 0xFFFF
    lui $a3, 0xFF00
    addiu $t2, $a2, 0x14
    addiu $t3, $t1, 0x7
.L801B0630:
    lhu $v0, 0x0($t4)
    nop
    addu $v0, $t7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x2F($t0)
    swr $v1, 0x2C($t0)
    swl $a0, 0x33($t0)
    swr $a0, 0x30($t0)
    lhu $v0, -0xE($t2)
    nop
    addu $v0, $t7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x37($t0)
    swr $v1, 0x34($t0)
    swl $a0, 0x3B($t0)
    swr $a0, 0x38($t0)
    lhu $v0, -0xC($t2)
    nop
    addu $v0, $t7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x3F($t0)
    swr $v1, 0x3C($t0)
    swl $a0, 0x43($t0)
    swr $a0, 0x40($t0)
    lwc2 $0, 0x0($s2)
    lwc2 $1, 0x4($s2)
    lwc2 $2, 0x0($s1)
    lwc2 $3, 0x4($s1)
    lwc2 $4, 0x0($s0)
    lwc2 $5, 0x4($s0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lw $v0, -0x8($t2)
    nop
    sw $v0, -0x3($t3)
    lw $v0, -0x4($t2)
    nop
    sw $v0, 0x5($t3)
    lw $v0, 0x0($t2)
    nop
    sw $v0, 0xD($t3)
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $t0, 0x14
    swc2 $24, 0x0($v0)
    lw $v0, 0x14($t0)
    nop
    blez $v0, .L801B07F8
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
    addiu $v0, $t0, 0x1C
    swc2 $7, 0x0($v0)
    addiu $v1, $t4, 0x8
    addiu $v0, $t4, 0xC
    lwc2 $20, 0x0($v1)
    lwc2 $21, 0x0($v0)
    lwc2 $22, 0x0($t2)
    lwc2 $6, 0x0($t2)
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
    sb $v0, -0x4($t3)
    ori $v0, $zero, 0x32
    sb $v0, 0x0($t3)
    addiu $t3, $t3, 0x1C
    and $a0, $t1, $t6
    lw $v0, 0x1C($t0)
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
    lw $v1, 0x1C($t0)
    lw $v0, 0x4($t0)
    srav $v1, $v1, $t8
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $t1, $t1, 0x1C
    and $v0, $v0, $a3
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B07F8:
    addiu $t2, $t2, 0x14
    slt $v0, $t5, $t9
    bne $v0, $zero, .L801B0630
     addiu $t4, $t4, 0x14
.L801B0808:
    sw $t1, 0xC($t0)
    addu $v0, $t4, $zero
    lw $s3, 0x14($sp)
    lw $s2, 0x10($sp)
    lw $s1, 0xC($sp)
    lw $s0, 0x8($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_faiga2 801B082C DrawFire3AllShadedQuads
# WHAT IT DOES: Draws the quads with a colour at each corner of the blast.
# HOW: As for the triangles; the fourth colour goes to the far colour by itself.
# Entry: the work area, the corners of the model, the list of the faces, how far the colours go to the far colour. Exit: the list that follows; the
#        packet pointer in the work area moves on.
.section .text.DrawFire3AllShadedQuads, "ax", @progbits
.globl DrawFire3AllShadedQuads
DrawFire3AllShadedQuads:
    addiu $sp, $sp, -0x20
    addu $t0, $a0, $zero
    addu $t5, $a1, $zero
    addiu $t4, $a2, 0x4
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
    beq $t9, $zero, .L801B0AE0
     subu $t8, $v1, $v0
    addiu $s4, $t0, 0x2C
    addiu $s3, $t0, 0x34
    addiu $s2, $t0, 0x3C
    addiu $s1, $t0, 0x44
    lui $t7, 0xFF
    ori $t7, $t7, 0xFFFF
    lui $s0, 0xFF00
    addiu $t2, $a2, 0x18
    addiu $t3, $t1, 0x7
.L801B0894:
    lhu $v0, 0x0($t4)
    nop
    addu $v0, $t5, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x2F($t0)
    swr $v1, 0x2C($t0)
    swl $a0, 0x33($t0)
    swr $a0, 0x30($t0)
    lhu $v0, -0x12($t2)
    nop
    addu $v0, $t5, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x37($t0)
    swr $v1, 0x34($t0)
    swl $a0, 0x3B($t0)
    swr $a0, 0x38($t0)
    lhu $v0, -0x10($t2)
    nop
    addu $v0, $t5, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x3F($t0)
    swr $v1, 0x3C($t0)
    swl $a0, 0x43($t0)
    swr $a0, 0x40($t0)
    lhu $v0, -0xE($t2)
    nop
    addu $v0, $t5, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x47($t0)
    swr $v1, 0x44($t0)
    swl $a0, 0x4B($t0)
    swr $a0, 0x48($t0)
    lwc2 $0, 0x0($s4)
    lwc2 $1, 0x4($s4)
    lwc2 $2, 0x0($s3)
    lwc2 $3, 0x4($s3)
    lwc2 $4, 0x0($s2)
    lwc2 $5, 0x4($s2)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lw $v0, -0xC($t2)
    nop
    sw $v0, -0x3($t3)
    lw $v0, -0x8($t2)
    nop
    sw $v0, 0x5($t3)
    lw $v0, -0x4($t2)
    nop
    sw $v0, 0xD($t3)
    lw $v0, 0x0($t2)
    nop
    sw $v0, 0x15($t3)
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $t0, 0x14
    swc2 $24, 0x0($v0)
    lw $v0, 0x14($t0)
    nop
    blez $v0, .L801B0AD0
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
    addiu $v0, $t0, 0x1C
    swc2 $7, 0x0($v0)
    addiu $a0, $t4, 0x8
    addiu $v1, $t4, 0xC
    addiu $v0, $t4, 0x10
    lwc2 $20, 0x0($a0)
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
    lwc2 $6, 0x0($t2)
    mtc2 $a3, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $t1, 0x1C
    swc2 $22, 0x0($v0)
    ori $v0, $zero, 0x8
    sb $v0, -0x4($t3)
    ori $v0, $zero, 0x3A
    sb $v0, 0x0($t3)
    addiu $t3, $t3, 0x24
    and $a0, $t1, $t7
    lw $v0, 0x1C($t0)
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
    lw $v1, 0x1C($t0)
    lw $v0, 0x4($t0)
    srav $v1, $v1, $t8
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $t1, $t1, 0x24
    and $v0, $v0, $s0
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B0AD0:
    addiu $t2, $t2, 0x18
    slt $v0, $t6, $t9
    bne $v0, $zero, .L801B0894
     addiu $t4, $t4, 0x18
.L801B0AE0:
    sw $t1, 0xC($t0)
    addu $v0, $t4, $zero
    lw $s4, 0x18($sp)
    lw $s3, 0x14($sp)
    lw $s2, 0x10($sp)
    lw $s1, 0xC($sp)
    lw $s0, 0x8($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_faiga2 801B0B08 DrawFire3AllModel
# WHAT IT DOES: Draws all faces of the blast.
# HOW: The first list also holds the texture page, in the upper half of its count. The stack stands at the end of the fast RAM while the four lists
#      are drawn.
# Entry: the work area, with the model, the order, the shift and the packet pointer; how far the colours go to the far colour. Exit: the place behind
#        the last packet.
.section .text.DrawFire3AllModel, "ax", @progbits
.globl DrawFire3AllModel
DrawFire3AllModel:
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
    sw $zero, 0x28($s1)
    and $v0, $v0, $v1
    sw $v0, 0x10($s1)
    addu $t0, $t1, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    addu $a1, $s0, $zero
    jal DrawFire3AllTexturedTriangles
     addu $a3, $s2, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    jal DrawFire3AllTexturedQuads
     addu $a3, $s2, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    jal DrawFire3AllShadedTriangles
     addu $a3, $s2, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    jal DrawFire3AllShadedQuads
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
