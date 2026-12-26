# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hades 801B0480 DrawHadesPillarTriangles
# WHAT IT DOES: Draws the textured triangles of a pillar.
# HOW: A triangle whose first corner lies at the limit or below it is left out; it is not cut. So is one with a corner too
#      far out or one that shows its back.
# Entry: the working memory, the points, the list of triangles, the limit. Exit: the end of the list; the packet pointer
#        in the working memory moves on.
.section .text.DrawHadesPillarTriangles, "ax", @progbits
.globl DrawHadesPillarTriangles
DrawHadesPillarTriangles:
    addiu $sp, $sp, -0x20
    addu $t0, $a0, $zero
    addu $t8, $a1, $zero
    sw $s4, 0x18($sp)
    addu $s4, $a3, $zero
    addiu $t6, $a2, 0x4
    addu $t5, $zero, $zero
    ori $v1, $zero, 0xE
    sw $s3, 0x14($sp)
    sw $s2, 0x10($sp)
    sw $s1, 0xC($sp)
    sw $s0, 0x8($sp)
    lw $t3, 0xC($t0)
    lw $v0, 0x8($t0)
    lhu $a3, 0x0($a2)
    nop
    beq $a3, $zero, .L801B06E0
     subu $t9, $v1, $v0
    addiu $s3, $t0, 0x28
    addiu $s2, $t0, 0x30
    addiu $s1, $t0, 0x38
    lui $t7, 0xFF
    ori $t7, $t7, 0xFFFF
    lui $s0, 0xFF00
    addiu $t2, $a2, 0x12
    addiu $t1, $t3, 0x18
.L801B04E8:
    lhu $v0, 0x0($t6)
    nop
    addu $v0, $t8, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x2B($t0)
    swr $v1, 0x28($t0)
    swl $a0, 0x2F($t0)
    swr $a0, 0x2C($t0)
    lh $v0, 0x2A($t0)
    nop
    slt $v0, $v0, $s4
    beq $v0, $zero, .L801B06D0
     addiu $t5, $t5, 0x1
    lhu $v0, -0xC($t2)
    nop
    addu $v0, $t8, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x33($t0)
    swr $v1, 0x30($t0)
    swl $a0, 0x37($t0)
    swr $a0, 0x34($t0)
    lhu $v0, -0xA($t2)
    nop
    addu $v0, $t8, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x3B($t0)
    swr $v1, 0x38($t0)
    swl $a0, 0x3F($t0)
    swr $a0, 0x3C($t0)
    lwc2 $0, 0x0($s3)
    lwc2 $1, 0x4($s3)
    lwc2 $2, 0x0($s2)
    lwc2 $3, 0x4($s2)
    lwc2 $4, 0x0($s1)
    lwc2 $5, 0x4($s1)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lbu $a0, -0x8($t2)
    nop
    sll $v0, $a0, 16
    sll $v1, $a0, 8
    or $v0, $v0, $v1
    or $v0, $v0, $a0
    sw $v0, -0x14($t1)
    lhu $v0, 0x10($t0)
    nop
    sh $v0, -0x2($t1)
    lhu $v0, -0x4($t2)
    nop
    sh $v0, -0xA($t1)
    lhu $v0, -0x6($t2)
    nop
    sh $v0, -0xC($t1)
    lhu $v0, -0x2($t2)
    nop
    sh $v0, -0x4($t1)
    lhu $v1, 0x0($t2)
    ori $v0, $zero, 0x7
    sb $v0, -0x15($t1)
    ori $v0, $zero, 0x24
    sb $v0, -0x11($t1)
    addiu $v0, $t0, 0x24
    sh $v1, 0x4($t1)
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($v0)
    lw $v0, 0x24($t0)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B06D0
     nop
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $t0, 0x14
    swc2 $24, 0x0($v0)
    lw $v0, 0x14($t0)
    nop
    blez $v0, .L801B06D0
     addiu $v1, $t3, 0x8
    addiu $v0, $t3, 0x10
    swc2 $12, 0x0($v1)
    swc2 $13, 0x0($v0)
    swc2 $14, 0x0($t1)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addiu $v0, $t0, 0x1C
    swc2 $7, 0x0($v0)
    addiu $t1, $t1, 0x20
    and $a0, $t3, $t7
    lw $v0, 0x1C($t0)
    lw $v1, 0x4($t0)
    srav $v0, $v0, $t9
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t3)
    lw $v0, 0x0($v0)
    and $v1, $v1, $s0
    and $v0, $v0, $t7
    or $v1, $v1, $v0
    sw $v1, 0x0($t3)
    lw $v1, 0x1C($t0)
    lw $v0, 0x4($t0)
    srav $v1, $v1, $t9
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $t3, $t3, 0x20
    and $v0, $v0, $s0
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B06D0:
    addiu $t2, $t2, 0x10
    slt $v0, $t5, $a3
    bne $v0, $zero, .L801B04E8
     addiu $t6, $t6, 0x10
.L801B06E0:
    sw $t3, 0xC($t0)
    addu $v0, $t6, $zero
    lw $s4, 0x18($sp)
    lw $s3, 0x14($sp)
    lw $s2, 0x10($sp)
    lw $s1, 0xC($sp)
    lw $s0, 0x8($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_hades 801B0708 DrawHadesPillarQuads
# WHAT IT DOES: Draws the textured quads of a pillar.
# HOW: The first two corners are one end of a quad, the last two the other. When one end lies at the limit or below it, it
#      is brought to one step below the limit and its texture places go with it. A quad with both ends there is left out.
# Entry: the working memory, the points, the list of quads, the limit. Exit: the end of the list; the packet pointer in
#        the working memory moves on.
.section .text.DrawHadesPillarQuads, "ax", @progbits
.globl DrawHadesPillarQuads
DrawHadesPillarQuads:
    addiu $sp, $sp, -0x18
    addu $t0, $a0, $zero
    addu $t6, $a1, $zero
    addiu $t8, $a2, 0x4
    addu $t7, $zero, $zero
    ori $v1, $zero, 0xE
    sw $s2, 0x10($sp)
    sw $s1, 0xC($sp)
    sw $s0, 0x8($sp)
    lw $t3, 0xC($t0)
    lw $v0, 0x8($t0)
    lw $s1, 0x0($a2)
    nop
    blez $s1, .L801B0B70
     subu $s0, $v1, $v0
    addiu $t5, $a3, 0x1
    lui $t9, 0xFF
    ori $t9, $t9, 0xFFFF
    lui $s2, 0xFF00
    addiu $t2, $a2, 0xE
    addiu $t1, $t3, 0x20
.L801B075C:
    lhu $v0, 0x0($t8)
    nop
    addu $v0, $t6, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x2B($t0)
    swr $v1, 0x28($t0)
    swl $a0, 0x2F($t0)
    swr $a0, 0x2C($t0)
    lhu $v0, -0x8($t2)
    nop
    addu $v0, $t6, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x33($t0)
    swr $v1, 0x30($t0)
    swl $a0, 0x37($t0)
    swr $a0, 0x34($t0)
    lhu $v0, -0x6($t2)
    nop
    addu $v0, $t6, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x3B($t0)
    swr $v1, 0x38($t0)
    swl $a0, 0x3F($t0)
    swr $a0, 0x3C($t0)
    lhu $v0, -0x4($t2)
    nop
    addu $v0, $t6, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x43($t0)
    swr $v1, 0x40($t0)
    swl $a0, 0x47($t0)
    swr $a0, 0x44($t0)
    lh $a2, 0x2A($t0)
    lh $a0, 0x3A($t0)
    slt $v0, $a2, $a3
    xori $v1, $v0, 0x1
    slt $v0, $a0, $a3
    bne $v0, $zero, .L801B082C
     ori $v0, $zero, 0x3
    ori $v1, $v1, 0x2
.L801B082C:
    beq $v1, $v0, .L801B0B5C
     nop
    lhu $v0, -0x2($t2)
    nop
    sh $v0, 0x130($t0)
    lhu $v0, 0x2($t2)
    nop
    sh $v0, 0x132($t0)
    lhu $v0, 0x4($t2)
    nop
    sh $v0, 0x134($t0)
    lhu $v0, 0x6($t2)
    nop
    sh $v0, 0x136($t0)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B0920
     ori $v0, $zero, 0x2
    lbu $v0, 0x131($t0)
    lbu $v1, 0x135($t0)
    subu $a1, $a3, $a0
    subu $v0, $v0, $v1
    mult $a1, $v0
    mflo $v0
    subu $a0, $a2, $a0
    div $zero, $v0, $a0
    bne $a0, $zero, .L801B089C
     nop
    break 7
.L801B089C:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B08B4
     lui $at, 0x8000
    bne $v0, $at, .L801B08B4
     nop
    break 6
.L801B08B4:
    mflo $a2
    lbu $v1, 0x137($t0)
    lbu $v0, 0x133($t0)
    nop
    subu $v0, $v0, $v1
    mult $a1, $v0
    lbu $v1, 0x135($t0)
    mflo $v0
    addu $v1, $v1, $a2
    div $zero, $v0, $a0
    bne $a0, $zero, .L801B08E8
     nop
    break 7
.L801B08E8:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B0900
     lui $at, 0x8000
    bne $v0, $at, .L801B0900
     nop
    break 6
.L801B0900:
    mflo $a2
    lbu $v0, 0x137($t0)
    sh $t5, 0x32($t0)
    sh $t5, 0x2A($t0)
    sb $v1, 0x131($t0)
    addu $v0, $v0, $a2
    j .L801B09D4
     sb $v0, 0x133($t0)
.L801B0920:
    bne $v1, $v0, .L801B09D4
     subu $a1, $a3, $a2
    lbu $v0, 0x135($t0)
    lbu $v1, 0x131($t0)
    nop
    subu $v0, $v0, $v1
    mult $a1, $v0
    mflo $v0
    subu $a0, $a0, $a2
    div $zero, $v0, $a0
    bne $a0, $zero, .L801B0954
     nop
    break 7
.L801B0954:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B096C
     lui $at, 0x8000
    bne $v0, $at, .L801B096C
     nop
    break 6
.L801B096C:
    mflo $a2
    lbu $v1, 0x133($t0)
    lbu $v0, 0x137($t0)
    nop
    subu $v0, $v0, $v1
    mult $a1, $v0
    lbu $v1, 0x131($t0)
    mflo $v0
    addu $v1, $v1, $a2
    div $zero, $v0, $a0
    bne $a0, $zero, .L801B09A0
     nop
    break 7
.L801B09A0:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B09B8
     lui $at, 0x8000
    bne $v0, $at, .L801B09B8
     nop
    break 6
.L801B09B8:
    mflo $a2
    lbu $v0, 0x133($t0)
    sh $t5, 0x42($t0)
    sh $t5, 0x3A($t0)
    sb $v1, 0x135($t0)
    addu $v0, $v0, $a2
    sb $v0, 0x137($t0)
.L801B09D4:
    addiu $a0, $t0, 0x28
    addiu $v1, $t0, 0x30
    addiu $v0, $t0, 0x38
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($v1)
    lwc2 $3, 0x4($v1)
    lwc2 $4, 0x0($v0)
    lwc2 $5, 0x4($v0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lbu $a2, 0x8($t2)
    nop
    sll $v0, $a2, 16
    sll $v1, $a2, 8
    or $v0, $v0, $v1
    or $v0, $v0, $a2
    sw $v0, -0x1C($t1)
    lhu $v0, 0x10($t0)
    nop
    sh $v0, -0xA($t1)
    lhu $v0, 0x0($t2)
    nop
    sh $v0, -0x12($t1)
    lhu $v0, 0x130($t0)
    nop
    sh $v0, -0x14($t1)
    lhu $v0, 0x132($t0)
    nop
    sh $v0, -0xC($t1)
    lhu $v0, 0x134($t0)
    nop
    sh $v0, -0x4($t1)
    lhu $v1, 0x136($t0)
    ori $v0, $zero, 0x9
    sb $v0, -0x1D($t1)
    ori $v0, $zero, 0x2C
    sb $v0, -0x19($t1)
    addiu $v0, $t0, 0x24
    sh $v1, 0x4($t1)
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($v0)
    lw $v0, 0x24($t0)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B0B5C
     nop
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $t0, 0x14
    swc2 $24, 0x0($v0)
    lw $v0, 0x14($t0)
    nop
    blez $v0, .L801B0B5C
     addiu $a0, $t3, 0x8
    addiu $v1, $t3, 0x10
    addiu $v0, $t3, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    addiu $v0, $t0, 0x40
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    swc2 $14, 0x0($t1)
    nop
    nop
    .word 0x4B68002E         # cop2 0x168002E
    addiu $v0, $t0, 0x1C
    swc2 $7, 0x0($v0)
    addiu $t1, $t1, 0x28
    and $a0, $t3, $t9
    lw $v0, 0x1C($t0)
    lw $v1, 0x4($t0)
    srav $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t3)
    lw $v0, 0x0($v0)
    and $v1, $v1, $s2
    and $v0, $v0, $t9
    or $v1, $v1, $v0
    sw $v1, 0x0($t3)
    lw $v1, 0x1C($t0)
    lw $v0, 0x4($t0)
    srav $v1, $v1, $s0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $t3, $t3, 0x28
    and $v0, $v0, $s2
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B0B5C:
    addiu $t7, $t7, 0x1
    addiu $t2, $t2, 0x14
    slt $v0, $t7, $s1
    bne $v0, $zero, .L801B075C
     addiu $t8, $t8, 0x14
.L801B0B70:
    sw $t3, 0xC($t0)
    addu $v0, $t8, $zero
    lw $s2, 0x10($sp)
    lw $s1, 0xC($sp)
    lw $s0, 0x8($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_hades 801B0B90 DrawHadesPillar
# WHAT IT DOES: Draws a pillar down to a limit.
# HOW: Finds the points and the lists of the mesh and draws triangles and quads with the stack in the fast RAM.
# Entry: the working memory with model, order table, shift and packet pointer; the limit as a height. Exit: the place
#        behind the last packet.
.section .text.DrawHadesPillar, "ax", @progbits
.globl DrawHadesPillar
DrawHadesPillar:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    lw $s0, 0x0($s1)
    addu $s2, $a1, $zero
    lw $a2, 0x0($s0)
    addiu $s0, $s0, 0x4
    addu $a2, $s0, $a2
    lhu $v0, 0x2($a2)
    lui $v1, 0x1F80
    ori $v1, $v1, 0x3FC
    sw $v0, 0x10($s1)
    addu $t0, $v1, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    addu $a1, $s0, $zero
    jal DrawHadesPillarTriangles
     addu $a3, $s2, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    jal DrawHadesPillarQuads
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

# @routine m_hades 801B0C24 DrawHadesGroundTriangles
# WHAT IT DOES: Draws the textured triangles of the ground.
# HOW: Each points at the middle with its last corner. When its first side is longer than the limit, both sides that
#      leave that corner are cut to the limit, and their texture places with them. A triangle too far out or seen from
#      behind is left out.
# Entry: the working memory, the points, the list of triangles, the limit as a length. Exit: the end of the list; the
#        packet pointer in the working memory moves on.
.section .text.DrawHadesGroundTriangles, "ax", @progbits
.globl DrawHadesGroundTriangles
DrawHadesGroundTriangles:
    addiu $sp, $sp, -0x70
    sw $s0, 0x48($sp)
    addu $s0, $a0, $zero
    sw $s4, 0x58($sp)
    addu $s4, $a3, $zero
    sw $s7, 0x64($sp)
    addiu $s7, $a2, 0x4
    sw $s6, 0x60($sp)
    addu $s6, $zero, $zero
    ori $v1, $zero, 0xE
    sw $ra, 0x6C($sp)
    sw $fp, 0x68($sp)
    sw $s5, 0x5C($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $a1, 0x10($sp)
    lw $s5, 0xC($s0)
    lw $v0, 0x8($s0)
    lhu $t6, 0x0($a2)
    subu $v1, $v1, $v0
    sw $t6, 0x18($sp)
    beq $t6, $zero, .L801B1108
     sw $v1, 0x20($sp)
    addiu $t7, $s0, 0x28
    addiu $t5, $s0, 0x30
    addiu $t6, $s0, 0x38
    lui $fp, 0xFF
    ori $fp, $fp, 0xFFFF
    addiu $s3, $a2, 0xE
    addiu $s2, $s5, 0x18
    sw $t7, 0x28($sp)
    sw $t5, 0x30($sp)
    sw $t6, 0x38($sp)
.L801B0CAC:
    lhu $v0, 0x0($s7)
    lw $t7, 0x10($sp)
    nop
    addu $v0, $t7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x2B($s0)
    swr $v1, 0x28($s0)
    swl $a0, 0x2F($s0)
    swr $a0, 0x2C($s0)
    lhu $v0, -0x8($s3)
    nop
    addu $v0, $t7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x33($s0)
    swr $v1, 0x30($s0)
    swl $a0, 0x37($s0)
    swr $a0, 0x34($s0)
    lhu $v0, -0x6($s3)
    nop
    addu $v0, $t7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x3B($s0)
    swr $v1, 0x38($s0)
    swl $a0, 0x3F($s0)
    swr $a0, 0x3C($s0)
    lhu $v0, -0x2($s3)
    lh $a2, 0x38($s0)
    lh $v1, 0x2C($s0)
    lh $a3, 0x3C($s0)
    addiu $a0, $s0, 0x110
    sh $v0, 0x130($s0)
    lhu $v0, 0x2($s3)
    addu $a1, $a0, $zero
    sh $v0, 0x132($s0)
    lhu $t0, 0x4($s3)
    lh $v0, 0x28($s0)
    subu $v1, $v1, $a3
    sw $zero, 0x114($s0)
    sw $v1, 0x118($s0)
    subu $v0, $v0, $a2
    sw $v0, 0x110($s0)
    jal func_8003A08C
     sh $t0, 0x134($s0)
    jal SquareRoot0
     addu $a0, $v0, $zero
    addiu $a0, $s0, 0x120
    addu $a1, $a0, $zero
    lh $v1, 0x30($s0)
    lh $a3, 0x38($s0)
    lh $a2, 0x34($s0)
    lh $t0, 0x3C($s0)
    addu $s1, $v0, $zero
    sw $zero, 0x124($s0)
    subu $v1, $v1, $a3
    subu $a2, $a2, $t0
    sw $v1, 0x120($s0)
    jal func_8003A08C
     sw $a2, 0x128($s0)
    jal SquareRoot0
     addu $a0, $v0, $zero
    addu $t4, $v0, $zero
    slt $v0, $s4, $s1
    beq $v0, $zero, .L801B0F8C
     nop
    lw $v0, 0x110($s0)
    nop
    mult $s4, $v0
    mflo $a3
    lw $v0, 0x118($s0)
    nop
    mult $s4, $v0
    mflo $t0
    lw $v0, 0x120($s0)
    nop
    mult $s4, $v0
    mflo $t1
    lw $v0, 0x128($s0)
    nop
    mult $s4, $v0
    lbu $v1, 0x134($s0)
    lbu $v0, 0x130($s0)
    mflo $t2
    subu $v0, $v0, $v1
    mult $s4, $v0
    mflo $v0
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B0E34
     nop
    break 7
.L801B0E34:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B0E4C
     lui $at, 0x8000
    bne $v0, $at, .L801B0E4C
     nop
    break 6
.L801B0E4C:
    mflo $t3
    lbu $v1, 0x135($s0)
    lbu $v0, 0x131($s0)
    nop
    subu $v0, $v0, $v1
    mult $s4, $v0
    lbu $a2, 0x134($s0)
    mflo $v0
    addu $a2, $a2, $t3
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B0E80
     nop
    break 7
.L801B0E80:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B0E98
     lui $at, 0x8000
    bne $v0, $at, .L801B0E98
     nop
    break 6
.L801B0E98:
    mflo $t3
    lbu $v1, 0x134($s0)
    lbu $v0, 0x132($s0)
    nop
    subu $v0, $v0, $v1
    mult $s4, $v0
    lbu $a1, 0x135($s0)
    mflo $v0
    addu $a1, $a1, $t3
    div $zero, $v0, $t4
    bne $t4, $zero, .L801B0ECC
     nop
    break 7
.L801B0ECC:
    addiu $at, $zero, -0x1
    bne $t4, $at, .L801B0EE4
     lui $at, 0x8000
    bne $v0, $at, .L801B0EE4
     nop
    break 6
.L801B0EE4:
    mflo $t3
    lbu $v1, 0x135($s0)
    lbu $v0, 0x133($s0)
    nop
    subu $v0, $v0, $v1
    mult $s4, $v0
    lbu $a0, 0x134($s0)
    mflo $v0
    addu $a0, $a0, $t3
    div $zero, $v0, $t4
    bne $t4, $zero, .L801B0F18
     nop
    break 7
.L801B0F18:
    addiu $at, $zero, -0x1
    bne $t4, $at, .L801B0F30
     lui $at, 0x8000
    bne $v0, $at, .L801B0F30
     nop
    break 6
.L801B0F30:
    mflo $t3
    sra $a3, $a3, 12
    lhu $v0, 0x38($s0)
    sra $t0, $t0, 12
    addu $v0, $v0, $a3
    sh $v0, 0x28($s0)
    lhu $v0, 0x3C($s0)
    sra $t1, $t1, 12
    addu $v0, $v0, $t0
    sh $v0, 0x2C($s0)
    lhu $v0, 0x38($s0)
    lbu $v1, 0x135($s0)
    addu $v0, $v0, $t1
    sh $v0, 0x30($s0)
    lhu $v0, 0x3C($s0)
    sra $t2, $t2, 12
    sb $a2, 0x130($s0)
    sb $a1, 0x131($s0)
    sb $a0, 0x132($s0)
    addu $v0, $v0, $t2
    sh $v0, 0x34($s0)
    addu $v1, $v1, $t3
    sb $v1, 0x133($s0)
.L801B0F8C:
    lw $t5, 0x28($sp)
    lw $t6, 0x30($sp)
    lw $t7, 0x38($sp)
    lwc2 $0, 0x0($t5)
    lwc2 $1, 0x4($t5)
    lwc2 $2, 0x0($t6)
    lwc2 $3, 0x4($t6)
    lwc2 $4, 0x0($t7)
    lwc2 $5, 0x4($t7)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lbu $t3, -0x4($s3)
    nop
    sll $v0, $t3, 16
    sll $v1, $t3, 8
    or $v0, $v0, $v1
    or $v0, $v0, $t3
    sw $v0, -0x14($s2)
    lhu $v0, 0x10($s0)
    nop
    sh $v0, -0x2($s2)
    lhu $v0, 0x0($s3)
    nop
    sh $v0, -0xA($s2)
    lhu $v0, 0x130($s0)
    nop
    sh $v0, -0xC($s2)
    lhu $v0, 0x132($s0)
    nop
    sh $v0, -0x4($s2)
    lhu $v1, 0x134($s0)
    ori $v0, $zero, 0x7
    sb $v0, -0x15($s2)
    ori $v0, $zero, 0x24
    sb $v0, -0x11($s2)
    addiu $v0, $s0, 0x24
    sh $v1, 0x4($s2)
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($v0)
    lw $v0, 0x24($s0)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B10F0
     addiu $s6, $s6, 0x1
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $s0, 0x14
    swc2 $24, 0x0($v0)
    lw $v0, 0x14($s0)
    nop
    blez $v0, .L801B10F0
     addiu $v1, $s5, 0x8
    addiu $v0, $s5, 0x10
    swc2 $12, 0x0($v1)
    swc2 $13, 0x0($v0)
    swc2 $14, 0x0($s2)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addiu $v0, $s0, 0x1C
    swc2 $7, 0x0($v0)
    lui $a1, 0xFF00
    addiu $s2, $s2, 0x20
    and $a0, $s5, $fp
    lw $v0, 0x1C($s0)
    lw $t5, 0x20($sp)
    lw $v1, 0x4($s0)
    srav $v0, $v0, $t5
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($s5)
    lw $v0, 0x0($v0)
    and $v1, $v1, $a1
    and $v0, $v0, $fp
    or $v1, $v1, $v0
    sw $v1, 0x0($s5)
    lw $v1, 0x1C($s0)
    lw $v0, 0x4($s0)
    srav $v1, $v1, $t5
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $s5, $s5, 0x20
    and $v0, $v0, $a1
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B10F0:
    addiu $s3, $s3, 0x10
    lw $t6, 0x18($sp)
    nop
    slt $v0, $s6, $t6
    bne $v0, $zero, .L801B0CAC
     addiu $s7, $s7, 0x10
.L801B1108:
    sw $s5, 0xC($s0)
    addu $v0, $s7, $zero
    lw $ra, 0x6C($sp)
    lw $fp, 0x68($sp)
    lw $s7, 0x64($sp)
    lw $s6, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_hades 801B1144 DrawHadesGroundQuads
# WHAT IT DOES: Draws the textured quads of the ground.
# HOW: They are never cut: the limit is not looked at. One that is too far out or seen from behind is left out.
# Entry: the working memory, the points, the list of quads, the limit. Exit: the end of the list; the packet pointer in
#        the working memory moves on.
.section .text.DrawHadesGroundQuads, "ax", @progbits
.globl DrawHadesGroundQuads
DrawHadesGroundQuads:
    addiu $sp, $sp, -0x20
    addu $a3, $a0, $zero
    addu $t3, $a1, $zero
    addiu $t6, $a2, 0x4
    addu $t5, $zero, $zero
    ori $v1, $zero, 0xE
    sw $s4, 0x18($sp)
    sw $s3, 0x14($sp)
    sw $s2, 0x10($sp)
    sw $s1, 0xC($sp)
    sw $s0, 0x8($sp)
    lw $t2, 0xC($a3)
    lw $v0, 0x8($a3)
    lw $t9, 0x0($a2)
    nop
    blez $t9, .L801B13E4
     subu $t8, $v1, $v0
    addiu $s4, $a3, 0x28
    addiu $s3, $a3, 0x30
    addiu $s2, $a3, 0x38
    addiu $s1, $a3, 0x40
    lui $t7, 0xFF
    ori $t7, $t7, 0xFFFF
    lui $s0, 0xFF00
    addiu $t1, $a2, 0x14
    addiu $t0, $t2, 0x20
.L801B11AC:
    lhu $v0, 0x0($t6)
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
    lbu $a0, 0x2($t1)
    nop
    sll $v0, $a0, 16
    sll $v1, $a0, 8
    or $v0, $v0, $v1
    or $v0, $v0, $a0
    sw $v0, -0x1C($t0)
    lhu $v0, 0x10($a3)
    nop
    sh $v0, -0xA($t0)
    lhu $v0, -0x6($t1)
    nop
    sh $v0, -0x12($t0)
    lhu $v0, -0x8($t1)
    nop
    sh $v0, -0x14($t0)
    lhu $v0, -0x4($t1)
    nop
    sh $v0, -0xC($t0)
    lhu $v0, -0x2($t1)
    nop
    sh $v0, -0x4($t0)
    lhu $v1, 0x0($t1)
    ori $v0, $zero, 0x9
    sb $v0, -0x1D($t0)
    ori $v0, $zero, 0x2C
    sb $v0, -0x19($t0)
    addiu $v0, $a3, 0x24
    sh $v1, 0x4($t0)
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($v0)
    lw $v0, 0x24($a3)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B13D4
     addiu $t5, $t5, 0x1
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $a3, 0x14
    swc2 $24, 0x0($v0)
    lw $v0, 0x14($a3)
    nop
    blez $v0, .L801B13D4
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
    and $a0, $t2, $t7
    lw $v0, 0x1C($a3)
    lw $v1, 0x4($a3)
    srav $v0, $v0, $t8
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t2)
    lw $v0, 0x0($v0)
    and $v1, $v1, $s0
    and $v0, $v0, $t7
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
.L801B13D4:
    addiu $t1, $t1, 0x14
    slt $v0, $t5, $t9
    bne $v0, $zero, .L801B11AC
     addiu $t6, $t6, 0x14
.L801B13E4:
    sw $t2, 0xC($a3)
    addu $v0, $t6, $zero
    lw $s4, 0x18($sp)
    lw $s3, 0x14($sp)
    lw $s2, 0x10($sp)
    lw $s1, 0xC($sp)
    lw $s0, 0x8($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_hades 801B140C DrawHadesGround
# WHAT IT DOES: Draws the ground out to a limit.
# HOW: Finds the points and the lists of the mesh and draws triangles and quads with the stack in the fast RAM.
# Entry: the working memory with model, order table, shift and packet pointer; the limit as a length. Exit: the place
#        behind the last packet.
.section .text.DrawHadesGround, "ax", @progbits
.globl DrawHadesGround
DrawHadesGround:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    lw $s0, 0x0($s1)
    addu $s2, $a1, $zero
    lw $a2, 0x0($s0)
    addiu $s0, $s0, 0x4
    addu $a2, $s0, $a2
    lhu $v0, 0x2($a2)
    lui $v1, 0x1F80
    ori $v1, $v1, 0x3FC
    sw $v0, 0x10($s1)
    addu $t0, $v1, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    addu $a1, $s0, $zero
    jal DrawHadesGroundTriangles
     addu $a3, $s2, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    jal DrawHadesGroundQuads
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
