# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_satan 801B0540 DrawSatanSlamTriangles
# WHAT IT DOES: Draws the textured triangles of the ground.
# HOW: A face is left out when a corner lies too far out, or when it shows its back and not both sides are wanted. Its grey either is
#      mixed with the far colour or, by an option, becomes the far colour itself. The depth of its middle gives its place in the order.
# Entry: the work record, the points, the list with its count in front, the fade. Exit: the place behind the list; the work record's
#        packet pointer moves on.
.section .text.DrawSatanSlamTriangles, "ax", @progbits
.globl DrawSatanSlamTriangles
DrawSatanSlamTriangles:
    addiu $sp, $sp, -0x28
    addu $t0, $a0, $zero
    sw $s0, 0x8($sp)
    addu $s0, $a1, $zero
    sw $s7, 0x24($sp)
    addu $s7, $a3, $zero
    addiu $t8, $a2, 0x4
    addu $t7, $zero, $zero
    ori $v0, $zero, 0xE
    sw $s6, 0x20($sp)
    sw $s5, 0x1C($sp)
    sw $s4, 0x18($sp)
    sw $s3, 0x14($sp)
    sw $s2, 0x10($sp)
    sw $s1, 0xC($sp)
    lw $t1, 0xC($t0)
    lw $v1, 0x8($t0)
    lhu $s2, 0x0($a2)
    lw $a3, 0x10($t0)
    beq $s2, $zero, .L801B07E4
     subu $s1, $v0, $v1
    addiu $s6, $t0, 0x70
    addiu $s5, $t0, 0x78
    addiu $s4, $t0, 0x80
    lui $t9, 0xFF
    ori $t9, $t9, 0xFFFF
    lui $s3, 0xFF00
    addiu $t2, $a2, 0xA
    addiu $t3, $t1, 0x7
.L801B05B4:
    lhu $v0, 0x0($t8)
    nop
    addu $v0, $s0, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x73($t0)
    swr $v1, 0x70($t0)
    swl $a0, 0x77($t0)
    swr $a0, 0x74($t0)
    lhu $v0, -0x4($t2)
    nop
    addu $v0, $s0, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x7B($t0)
    swr $v1, 0x78($t0)
    swl $a0, 0x7F($t0)
    swr $a0, 0x7C($t0)
    lhu $v0, -0x2($t2)
    nop
    addu $v0, $s0, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x83($t0)
    swr $v1, 0x80($t0)
    swl $a0, 0x87($t0)
    swr $a0, 0x84($t0)
    lwc2 $0, 0x0($s6)
    lwc2 $1, 0x4($s6)
    lwc2 $2, 0x0($s5)
    lwc2 $3, 0x4($s5)
    lwc2 $4, 0x0($s4)
    lwc2 $5, 0x4($s4)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    ori $v0, $zero, 0x7
    sb $v0, -0x4($t3)
    lhu $v0, 0x6($t2)
    lw $v1, 0x14($t0)
    nop
    or $v0, $v0, $v1
    sw $v0, 0xD($t3)
    lw $v0, 0x2($t2)
    nop
    sw $v0, 0x5($t3)
    addiu $v0, $t0, 0x24
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($v0)
    lw $v0, 0x24($t0)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B07D0
     nop
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    lhu $v0, 0x8($t2)
    nop
    sh $v0, 0x15($t3)
    addiu $v0, $t0, 0x18
    swc2 $24, 0x0($v0)
    lw $v0, 0x18($t0)
    nop
    bgtz $v0, .L801B06E4
     addiu $a0, $t1, 0x8
    andi $v0, $a3, 0x1
    beq $v0, $zero, .L801B07D0
     nop
.L801B06E4:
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
    lbu $a0, 0x0($t2)
    andi $v0, $a3, 0x2
    beq $v0, $zero, .L801B073C
     sll $v0, $a0, 16
    sll $t4, $a0, 4
    sll $t5, $a0, 4
    sll $t6, $a0, 4
    .word 0x48CCA800         # ctc2 $t4, $21
    .word 0x48CDB000         # ctc2 $t5, $22
    .word 0x48CEB800         # ctc2 $t6, $23
    j .L801B0750
     addiu $v0, $t0, 0x28
.L801B073C:
    sll $v1, $a0, 8
    or $v0, $v0, $v1
    or $v0, $v0, $a0
    sw $v0, 0x28($t0)
    addiu $v0, $t0, 0x28
.L801B0750:
    lwc2 $6, 0x0($v0)
    mtc2 $s7, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $t1, 0x4
    swc2 $22, 0x0($v0)
    ori $v0, $zero, 0x24
    sb $v0, 0x0($t3)
    addiu $t3, $t3, 0x20
    and $a0, $t1, $t9
    lw $v0, 0x20($t0)
    lw $v1, 0x4($t0)
    srav $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t1)
    lw $v0, 0x0($v0)
    and $v1, $v1, $s3
    and $v0, $v0, $t9
    or $v1, $v1, $v0
    sw $v1, 0x0($t1)
    lw $v1, 0x20($t0)
    lw $v0, 0x4($t0)
    srav $v1, $v1, $s1
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $t1, $t1, 0x20
    and $v0, $v0, $s3
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B07D0:
    addiu $t7, $t7, 0x1
    addiu $t2, $t2, 0x10
    slt $v0, $t7, $s2
    bne $v0, $zero, .L801B05B4
     addiu $t8, $t8, 0x10
.L801B07E4:
    sw $t1, 0xC($t0)
    addu $v0, $t8, $zero
    lw $s7, 0x24($sp)
    lw $s6, 0x20($sp)
    lw $s5, 0x1C($sp)
    lw $s4, 0x18($sp)
    lw $s3, 0x14($sp)
    lw $s2, 0x10($sp)
    lw $s1, 0xC($sp)
    lw $s0, 0x8($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_satan 801B0818 DrawSatanSlamQuads
# WHAT IT DOES: Draws the textured quads of the ground.
# HOW: The same as for the triangles. The fourth corner goes through the view on its own. A quad whose depth comes out as 0 is left out
#      too.
# Entry: the work record, the points, the list with its count in front, the fade. Exit: the place behind the list; the work record's
#        packet pointer moves on.
.section .text.DrawSatanSlamQuads, "ax", @progbits
.globl DrawSatanSlamQuads
DrawSatanSlamQuads:
    addiu $sp, $sp, -0x30
    addu $t0, $a0, $zero
    addu $t7, $a1, $zero
    sw $fp, 0x28($sp)
    addu $fp, $a3, $zero
    addiu $t9, $a2, 0x4
    addu $t8, $zero, $zero
    ori $v0, $zero, 0xE
    sw $s7, 0x24($sp)
    sw $s6, 0x20($sp)
    sw $s5, 0x1C($sp)
    sw $s4, 0x18($sp)
    sw $s3, 0x14($sp)
    sw $s2, 0x10($sp)
    sw $s1, 0xC($sp)
    sw $s0, 0x8($sp)
    lw $t2, 0xC($t0)
    lw $v1, 0x8($t0)
    lw $s2, 0x0($a2)
    lw $s0, 0x10($t0)
    blez $s2, .L801B0B24
     subu $s1, $v0, $v1
    addiu $s7, $t0, 0x70
    addiu $s6, $t0, 0x78
    addiu $s5, $t0, 0x80
    addiu $s4, $t0, 0x88
    lui $a3, 0xFF
    ori $a3, $a3, 0xFFFF
    lui $s3, 0xFF00
    addiu $t1, $a2, 0x16
    addiu $t3, $t2, 0x7
.L801B0894:
    lhu $v0, 0x0($t9)
    nop
    addu $v0, $t7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x73($t0)
    swr $v1, 0x70($t0)
    swl $a0, 0x77($t0)
    swr $a0, 0x74($t0)
    lhu $v0, -0x10($t1)
    nop
    addu $v0, $t7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x7B($t0)
    swr $v1, 0x78($t0)
    swl $a0, 0x7F($t0)
    swr $a0, 0x7C($t0)
    lhu $v0, -0xE($t1)
    nop
    addu $v0, $t7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x83($t0)
    swr $v1, 0x80($t0)
    swl $a0, 0x87($t0)
    swr $a0, 0x84($t0)
    lhu $v0, -0xC($t1)
    nop
    addu $v0, $t7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x8B($t0)
    swr $v1, 0x88($t0)
    swl $a0, 0x8F($t0)
    swr $a0, 0x8C($t0)
    lwc2 $0, 0x0($s7)
    lwc2 $1, 0x4($s7)
    lwc2 $2, 0x0($s6)
    lwc2 $3, 0x4($s6)
    lwc2 $4, 0x0($s5)
    lwc2 $5, 0x4($s5)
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
    addiu $v0, $t0, 0x24
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($v0)
    lw $v0, 0x24($t0)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B0B10
     nop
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
    bgtz $v0, .L801B09FC
     addiu $a0, $t2, 0x8
    andi $v0, $s0, 0x1
    beq $v0, $zero, .L801B0B10
     nop
.L801B09FC:
    addiu $v1, $t2, 0x10
    addiu $v0, $t2, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    lwc2 $0, 0x0($s4)
    lwc2 $1, 0x4($s4)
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
    lw $v0, 0x20($t0)
    nop
    blez $v0, .L801B0B10
     andi $v0, $s0, 0x2
    lbu $a0, 0x0($t1)
    beq $v0, $zero, .L801B0A7C
     sll $v0, $a0, 16
    sll $t4, $a0, 4
    sll $t5, $a0, 4
    sll $t6, $a0, 4
    .word 0x48CCA800         # ctc2 $t4, $21
    .word 0x48CDB000         # ctc2 $t5, $22
    .word 0x48CEB800         # ctc2 $t6, $23
    j .L801B0A90
     addiu $v0, $t0, 0x28
.L801B0A7C:
    sll $v1, $a0, 8
    or $v0, $v0, $v1
    or $v0, $v0, $a0
    sw $v0, 0x28($t0)
    addiu $v0, $t0, 0x28
.L801B0A90:
    lwc2 $6, 0x0($v0)
    mtc2 $fp, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $t2, 0x4
    swc2 $22, 0x0($v0)
    ori $v0, $zero, 0x2C
    sb $v0, 0x0($t3)
    addiu $t3, $t3, 0x28
    and $a0, $t2, $a3
    lw $v0, 0x20($t0)
    lw $v1, 0x4($t0)
    srav $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t2)
    lw $v0, 0x0($v0)
    and $v1, $v1, $s3
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($t2)
    lw $v1, 0x20($t0)
    lw $v0, 0x4($t0)
    srav $v1, $v1, $s1
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $t2, $t2, 0x28
    and $v0, $v0, $s3
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B0B10:
    addiu $t8, $t8, 0x1
    addiu $t1, $t1, 0x14
    slt $v0, $t8, $s2
    bne $v0, $zero, .L801B0894
     addiu $t9, $t9, 0x14
.L801B0B24:
    sw $t2, 0xC($t0)
    addu $v0, $t9, $zero
    lw $fp, 0x28($sp)
    lw $s7, 0x24($sp)
    lw $s6, 0x20($sp)
    lw $s5, 0x1C($sp)
    lw $s4, 0x18($sp)
    lw $s3, 0x14($sp)
    lw $s2, 0x10($sp)
    lw $s1, 0xC($sp)
    lw $s0, 0x8($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_satan 801B0B5C DrawSatanSlamGround
# WHAT IT DOES: Draws the ground in one piece.
# HOW: Finds the points and the lists of the mesh and draws triangles and quads with the stack in the fast RAM.
# Entry: the work record with model, order table, shift, options and packet pointer; the fade. Exit: the place behind the last packet.
.section .text.DrawSatanSlamGround, "ax", @progbits
.globl DrawSatanSlamGround
DrawSatanSlamGround:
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
    jal DrawSatanSlamTriangles
     addu $a3, $s2, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    jal DrawSatanSlamQuads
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
