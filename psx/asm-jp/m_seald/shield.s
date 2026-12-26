# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_seald 801B0074 PrepareShieldTriangles
# WHAT IT DOES: Moves every triangle of the shell away from its place.
# HOW: Each goes a random way of 1000 to 4999 along the line that stands on it, and will come back by a twelfth of that in each frame. The first 128
#      go the opposite way, since their corners run the other way round.
# Entry: the working memory, the points, the list of triangles. Exit: where the list ends; the number of triangles in the working memory grows.
.section .text.PrepareShieldTriangles, "ax", @progbits
.globl PrepareShieldTriangles
PrepareShieldTriangles:
    addiu $sp, $sp, -0x48
    sw $s0, 0x20($sp)
    addu $s0, $a0, $zero
    sw $fp, 0x40($sp)
    addu $fp, $a1, $zero
    sw $s4, 0x30($sp)
    addiu $s4, $a2, 0x4
    sw $ra, 0x44($sp)
    sw $s7, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    lhu $a2, 0x0($a2)
    nop
    sw $a2, 0x10($sp)
    lw $s6, 0x24($s0)
    beq $a2, $zero, .L801B02F4
     addu $s5, $zero, $zero
    addiu $s7, $s0, 0xA0
    sll $v0, $s6, 1
    addu $v0, $v0, $s6
    sll $s2, $v0, 3
.L801B00D4:
    lhu $a1, 0x2($s4)
    lhu $a0, 0x4($s4)
    addu $a1, $fp, $a1
    addu $a0, $fp, $a0
    lh $v0, 0x0($a1)
    lh $v1, 0x0($a0)
    lhu $a2, 0x0($s4)
    subu $v0, $v0, $v1
    sw $v0, 0x80($s0)
    lh $v0, 0x2($a1)
    lh $v1, 0x2($a0)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x84($s0)
    lh $v0, 0x4($a1)
    lh $v1, 0x4($a0)
    addu $a2, $fp, $a2
    subu $v0, $v0, $v1
    sw $v0, 0x88($s0)
    lh $v0, 0x0($a2)
    lh $v1, 0x0($a1)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x90($s0)
    lh $v0, 0x2($a2)
    lh $v1, 0x2($a1)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x94($s0)
    lh $v0, 0x4($a2)
    lh $v1, 0x4($a1)
    nop
    subu $v0, $v0, $v1
    jal func_80042BE0
     sw $v0, 0x98($s0)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    lui $a1, 0x2AAA
    ori $a1, $a1, 0xAAAB
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addiu $s1, $v0, 0x3E8
    mult $s1, $a1
    addu $a2, $s7, $zero
    addiu $a0, $s0, 0x80
    addiu $a1, $s0, 0x90
    sra $v1, $s1, 31
    mfhi $v0
    sra $v0, $v0, 1
    jal OuterProduct12
     subu $s3, $v0, $v1
    addu $a0, $s7, $zero
    jal func_80039EC4
     addu $a1, $s7, $zero
    slti $v0, $s5, 0x80
    beq $v0, $zero, .L801B0200
     addiu $s6, $s6, 0x1
    lw $v0, 0xA0($s0)
    lw $v1, 0xA8($s0)
    subu $v0, $zero, $v0
    sw $v0, 0xA0($s0)
    lw $v0, 0xA4($s0)
    subu $v1, $zero, $v1
    sw $v1, 0xA8($s0)
    subu $v0, $zero, $v0
    sw $v0, 0xA4($s0)
.L801B0200:
    lw $v0, 0xA0($s0)
    nop
    mult $s1, $v0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(shield_pieces)
    addiu $at, $at, %lo(shield_pieces)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lw $v0, 0xA4($s0)
    nop
    mult $s1, $v0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801DB3C2)
    addiu $at, $at, %lo(D_801DB3C2)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lw $v0, 0xA8($s0)
    nop
    mult $s1, $v0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801DB3C4)
    addiu $at, $at, %lo(D_801DB3C4)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lw $v0, 0xA0($s0)
    nop
    mult $s3, $v0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801DB3C8)
    addiu $at, $at, %lo(D_801DB3C8)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lw $v0, 0xA4($s0)
    nop
    mult $s3, $v0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801DB3CA)
    addiu $at, $at, %lo(D_801DB3CA)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lw $v0, 0xA8($s0)
    nop
    mult $s3, $v0
    addiu $s4, $s4, 0x10
    addiu $s5, $s5, 0x1
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801DB3CC)
    addiu $at, $at, %lo(D_801DB3CC)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lw $a3, 0x10($sp)
    nop
    slt $v0, $s5, $a3
    bne $v0, $zero, .L801B00D4
     addiu $s2, $s2, 0x18
.L801B02F4:
    sw $s6, 0x24($s0)
    addu $v0, $s4, $zero
    lw $ra, 0x44($sp)
    lw $fp, 0x40($sp)
    lw $s7, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine m_seald 801B0330 PrepareShieldPieces
# WHAT IT DOES: Gets the triangles of the shell ready.
# HOW: The list of the triangles stands behind the model's points. The stack lies in the fast RAM while it is read.
# Entry: the working memory with the model. Exit: nothing.
.section .text.PrepareShieldPieces, "ax", @progbits
.globl PrepareShieldPieces
PrepareShieldPieces:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $a1, 0x0($a0)
    lui $v1, 0x1F80
    ori $v1, $v1, 0x3FC
    lw $a2, 0x0($a1)
    addiu $a1, $a1, 0x4
    sw $zero, 0x24($a0)
    addu $a2, $a1, $a2
    addu $t0, $v1, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    jal PrepareShieldTriangles
     nop
    addiu $sp, $sp, 0x4
    lw $sp, 0x0($sp)
    nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_seald 801B0388 DrawShieldTriangles
# WHAT IT DOES: Draws the triangles of the shell and moves each nearer to its place.
# HOW: Every triangle is drawn, also one that shows its back. All get brighter for 8 frames. They stand still while the battle is halted.
# Entry: the working memory, the points, the list of triangles, the frame. Exit: where the list ends; packet pointer and number of triangles in
#        the working memory move on.
.section .text.DrawShieldTriangles, "ax", @progbits
.globl DrawShieldTriangles
DrawShieldTriangles:
    addiu $sp, $sp, -0x38
    addu $t0, $a0, $zero
    sw $s1, 0x14($sp)
    ori $v1, $zero, 0xE
    sw $fp, 0x30($sp)
    sw $s7, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    lw $t9, 0x24($t0)
    lw $v0, 0x8($t0)
    lhu $s4, 0x0($a2)
    subu $s3, $v1, $v0
    slti $v0, $a3, 0x8
    beq $v0, $zero, .L801B03F8
     addu $s1, $a1, $zero
    sll $v0, $a3, 4
    subu $v0, $v0, $a3
    sll $v0, $v0, 4
    addu $v0, $v0, $a3
    sll $v1, $v0, 12
    subu $s2, $v1, $v0
    lui $v0, 0x2600
    j .L801B0400
     or $s2, $s2, $v0
.L801B03F8:
    lui $s2, 0x2680
    ori $s2, $s2, 0x8080
.L801B0400:
    addiu $t8, $a2, 0x4
    lw $t1, 0xC($t0)
    beq $s4, $zero, .L801B06EC
     addu $t7, $zero, $zero
    addiu $fp, $t0, 0xB8
    addiu $s7, $t0, 0xC0
    addiu $s6, $t0, 0xC8
    lui $s0, 0xFF
    ori $s0, $s0, 0xFFFF
    lui $s5, 0xFF00
    addiu $t2, $a2, 0x12
    sll $v0, $t9, 1
    addu $v0, $v0, $t9
    sll $v0, $v0, 3
    lui $v1, %hi(D_801DB3C4)
    addiu $v1, $v1, %lo(D_801DB3C4)
    addu $t5, $v0, $v1
    addiu $a0, $v1, -0x2
    addu $t4, $v0, $a0
    addiu $v1, $v1, -0x4
    addu $t6, $v0, $v1
    addu $t3, $v0, $zero
    addiu $a3, $t1, 0x18
.L801B045C:
    lhu $v0, 0x0($t8)
    nop
    addu $v0, $s1, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xBB($t0)
    swr $v1, 0xB8($t0)
    swl $a0, 0xBF($t0)
    swr $a0, 0xBC($t0)
    lhu $v0, -0xC($t2)
    nop
    addu $v0, $s1, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xC3($t0)
    swr $v1, 0xC0($t0)
    swl $a0, 0xC7($t0)
    swr $a0, 0xC4($t0)
    lhu $v0, -0xA($t2)
    nop
    addu $v0, $s1, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xCB($t0)
    swr $v1, 0xC8($t0)
    swl $a0, 0xCF($t0)
    swr $a0, 0xCC($t0)
    lh $a0, 0x0($t6)
    lh $a1, 0x0($t4)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lh $a2, 0x0($t5)
    bne $v0, $zero, .L801B0558
     addu $v1, $a0, $zero
    lui $at, %hi(D_801DB3C8)
    addiu $at, $at, %lo(D_801DB3C8)
    addu $at, $at, $t3
    lhu $v0, 0x0($at)
    nop
    subu $v0, $v1, $v0
    sh $v0, 0x0($t6)
    lhu $v0, 0x0($t4)
    lui $at, %hi(D_801DB3CA)
    addiu $at, $at, %lo(D_801DB3CA)
    addu $at, $at, $t3
    lhu $v1, 0x0($at)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($t4)
    lhu $v0, 0x0($t5)
    lui $at, %hi(D_801DB3CC)
    addiu $at, $at, %lo(D_801DB3CC)
    addu $at, $at, $t3
    lhu $v1, 0x0($at)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($t5)
.L801B0558:
    lhu $v0, 0xB8($t0)
    lhu $v1, 0xBC($t0)
    addu $v0, $v0, $a0
    sh $v0, 0xB8($t0)
    lhu $v0, 0xBA($t0)
    addu $v1, $v1, $a2
    sh $v1, 0xBC($t0)
    lhu $v1, 0xC2($t0)
    addu $v0, $v0, $a1
    sh $v0, 0xBA($t0)
    lhu $v0, 0xC0($t0)
    addu $v1, $v1, $a1
    sh $v1, 0xC2($t0)
    lhu $v1, 0xC8($t0)
    addu $v0, $v0, $a0
    sh $v0, 0xC0($t0)
    lhu $v0, 0xC4($t0)
    addu $v1, $v1, $a0
    sh $v1, 0xC8($t0)
    lhu $v1, 0xCC($t0)
    addu $v0, $v0, $a2
    sh $v0, 0xC4($t0)
    lhu $v0, 0xCA($t0)
    addu $v1, $v1, $a2
    sh $v1, 0xCC($t0)
    addu $v0, $v0, $a1
    sh $v0, 0xCA($t0)
    lwc2 $0, 0x0($fp)
    lwc2 $1, 0x4($fp)
    lwc2 $2, 0x0($s7)
    lwc2 $3, 0x4($s7)
    lwc2 $4, 0x0($s6)
    lwc2 $5, 0x4($s6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    ori $v0, $zero, 0x7
    sb $v0, -0x15($a3)
    ori $v0, $zero, 0x24
    sb $v0, -0x11($a3)
    sw $s2, -0x14($a3)
    lhu $v0, -0x2($t2)
    lw $v1, 0x10($t0)
    nop
    or $v0, $v0, $v1
    sw $v0, -0x4($a3)
    lw $v0, -0x6($t2)
    nop
    sw $v0, -0xC($a3)
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    lhu $v0, 0x0($t2)
    nop
    sh $v0, 0x4($a3)
    addiu $v0, $t0, 0x14
    swc2 $24, 0x0($v0)
    addiu $v1, $t1, 0x8
    addiu $v0, $t1, 0x10
    swc2 $12, 0x0($v1)
    swc2 $13, 0x0($v0)
    swc2 $14, 0x0($a3)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addiu $v0, $t0, 0x1C
    swc2 $7, 0x0($v0)
    addiu $a3, $a3, 0x20
    addiu $t7, $t7, 0x1
    addiu $t5, $t5, 0x18
    addiu $t4, $t4, 0x18
    addiu $t6, $t6, 0x18
    addiu $t3, $t3, 0x18
    addiu $t9, $t9, 0x1
    addiu $t2, $t2, 0x10
    addiu $t8, $t8, 0x10
    and $a0, $t1, $s0
    lw $v0, 0x1C($t0)
    lw $v1, 0x4($t0)
    srav $v0, $v0, $s3
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($t1)
    lw $v0, 0x0($v0)
    and $v1, $v1, $s5
    and $v0, $v0, $s0
    or $v1, $v1, $v0
    sw $v1, 0x0($t1)
    lw $v1, 0x1C($t0)
    lw $v0, 0x4($t0)
    srav $v1, $v1, $s3
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    nop
    and $v0, $v0, $s5
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
    slt $v0, $t7, $s4
    bne $v0, $zero, .L801B045C
     addiu $t1, $t1, 0x20
.L801B06EC:
    addu $v0, $t8, $zero
    sw $t9, 0x24($t0)
    sw $t1, 0xC($t0)
    lw $fp, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_seald 801B0728 DrawShieldPieces
# WHAT IT DOES: Draws the shell while it closes.
# HOW: The word in front of the list has the number of triangles and the texture page. The stack lies in the fast RAM meanwhile.
# Entry: the working memory with model, order, depth shift and packet pointer; the frame. Exit: the new packet pointer.
.section .text.DrawShieldPieces, "ax", @progbits
.globl DrawShieldPieces
DrawShieldPieces:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    addu $a3, $a1, $zero
    sw $ra, 0x14($sp)
    lw $a1, 0x0($s0)
    lui $v1, 0xFFFF
    lw $a2, 0x0($a1)
    addiu $a1, $a1, 0x4
    addu $a2, $a1, $a2
    lw $v0, 0x0($a2)
    lui $t1, 0x1F80
    ori $t1, $t1, 0x3FC
    sw $zero, 0x24($s0)
    and $v0, $v0, $v1
    sw $v0, 0x10($s0)
    addu $t0, $t1, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    jal DrawShieldTriangles
     nop
    addiu $sp, $sp, 0x4
    lw $sp, 0x0($sp)
    lw $v0, 0xC($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_seald 801B07A0 DrawShieldBurst
# WHAT IT DOES: Draws the shell that bursts off the target.
# HOW: It turns about all three axes, each with a speed of its own. From frame 12 on it fades to black; it ends after 25 frames.
# Entry: nothing; the running task holds the place, the three angles in stepX, stepZ and valueC, their speeds in stepY, valueB and stepC, and the
#        size in valueD. Exit: the packet pointer moves on.
.section .text.DrawShieldBurst, "ax", @progbits
.globl DrawShieldBurst
DrawShieldBurst:
    addiu $sp, $sp, -0x58
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0xC($s1)
    addiu $a0, $sp, 0x10
    sh $v0, 0x10($sp)
    lhu $v0, 0x10($s1)
    addiu $s0, $sp, 0x18
    sh $v0, 0x12($sp)
    lhu $v0, 0x14($s1)
    addu $a1, $s0, $zero
    jal RotMatrix
     sh $v0, 0x14($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x18($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(shield_burst_model)
    addiu $v0, $v0, %lo(shield_burst_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x88
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0xC
    bne $v0, $zero, .L801B08C4
     addu $a1, $zero, $zero
    addiu $v0, $v1, -0xC
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $a0, $v1, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lui $at, %hi(D_1F80000A)
    sh $v1, %lo(D_1F80000A)($at)
.L801B08C4:
    addu $a0, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(shield_packet_pointer)
    lw $a3, %lo(shield_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(shield_packet_pointer)
    sw $v0, %lo(shield_packet_pointer)($at)
    slti $v1, $v1, 0x18
    bne $v1, $zero, .L801B090C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B090C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B095C
     nop
    lhu $v0, 0xC($s1)
    lhu $a2, 0x2($s1)
    lhu $v1, 0xE($s1)
    lhu $a0, 0x12($s1)
    lhu $a1, 0x16($s1)
    addu $v0, $v0, $v1
    sh $v0, 0xC($s1)
    lhu $v0, 0x10($s1)
    lhu $v1, 0x14($s1)
    addiu $a2, $a2, 0x1
    sh $a2, 0x2($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x10($s1)
    sh $v1, 0x14($s1)
.L801B095C:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_seald 801B0974 DrawShieldShell
# WHAT IT DOES: Draws the shell that closes round the target.
# HOW: For 12 frames its triangles come together; then the whole model is drawn half clear, until the task ends after 15 frames.
# Entry: nothing; the running task holds the place and the size. Exit: the packet pointer moves on.
.section .text.DrawShieldShell, "ax", @progbits
.globl DrawShieldShell
DrawShieldShell:
    addiu $sp, $sp, -0x60
    addiu $a0, $sp, 0x10
    sw $s0, 0x50($sp)
    addiu $s0, $sp, 0x20
    addu $a1, $s0, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s1, $v1, $v0
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x34($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x38($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x3C($sp)
    lh $v0, 0x18($s1)
    addiu $a1, $sp, 0x40
    sw $v0, 0x48($sp)
    sw $v0, 0x44($sp)
    jal ScaleMatrix
     sw $v0, 0x40($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xC
    bne $v0, $zero, .L801B0A94
     lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(shield_packet_pointer)
    lw $a3, %lo(shield_packet_pointer)($a3)
    lui $v0, %hi(shield_shell_model)
    addiu $v0, $v0, %lo(shield_shell_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x8
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    j .L801B0AE0
     nop
.L801B0A94:
    lui $v0, %hi(shield_shell_model)
    addiu $v0, $v0, %lo(shield_shell_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0xC
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $v1, %hi(shield_packet_pointer)
    lw $v1, %lo(shield_packet_pointer)($v1)
    addiu $v0, $v0, 0x70
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F80000C)
    sw $v1, %lo(D_1F80000C)($at)
    lh $a1, 0x2($s1)
    jal DrawShieldPieces
     lui $a0, 0x1F80
.L801B0AE0:
    lui $at, %hi(shield_packet_pointer)
    sw $v0, %lo(shield_packet_pointer)($at)
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xE
    bne $v0, $zero, .L801B0B00
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0B00:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0B24
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0B24:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_seald 801B0B3C RunShield
# WHAT IT DOES: Runs the spell frame by frame.
# HOW: The shell starts in frame 1. The screen goes white in frame 14 and comes back from 16 on; between them, in 15, the second shell bursts off
#      with random speeds. Frame 32 lets the target react, frame 44 ends it.
# Entry: nothing; the running task holds the target's middle and the sizes of the two shells in valueD and stepD. Exit: nothing.
.section .text.RunShield, "ax", @progbits
.globl RunShield
RunShield:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0D30
     addu $s1, $v0, $s2
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B0BD0
     ori $v0, $zero, 0xE
    lui $a0, %hi(DrawShieldShell)
    addiu $a0, $a0, %lo(DrawShieldShell)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s2
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    lhu $v0, 0x18($s1)
    nop
    sh $v0, 0x18($s0)
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0xE
.L801B0BD0:
    bne $v1, $v0, .L801B0BE0
     nop
    jal FadeScreenToWhite
     ori $a0, $zero, 0x1
.L801B0BE0:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x10
    bne $v1, $v0, .L801B0C00
     ori $v0, $zero, 0xF
    jal FadeScreenFromWhite
     ori $a0, $zero, 0x3
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0xF
.L801B0C00:
    bne $v1, $v0, .L801B0CE8
     nop
    lui $a0, %hi(DrawShieldBurst)
    addiu $a0, $a0, %lo(DrawShieldBurst)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s2
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042BE0
     sh $zero, 0xC($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0C5C
     sra $v0, $v0, 4
    addiu $v0, $v1, 0xF
    sra $v0, $v0, 4
.L801B0C5C:
    sll $v0, $v0, 4
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x2A
    sh $v0, 0xE($s0)
    ori $v0, $zero, 0x10
    jal func_80042BE0
     sh $v0, 0x10($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0C8C
     sra $v0, $v0, 3
    addiu $v0, $v1, 0x7
    sra $v0, $v0, 3
.L801B0C8C:
    sll $v0, $v0, 3
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x8
    sh $v0, 0x12($s0)
    ori $v0, $zero, 0x4
    jal func_80042BE0
     sh $v0, 0x14($s0)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 2
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x20
    sh $v0, 0x16($s0)
    lhu $v0, 0x1A($s1)
    nop
    sh $v0, 0x18($s0)
.L801B0CE8:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x20
    bne $v1, $v0, .L801B0D08
     nop
    lui $a0, %hi(shield_target)
    lw $a0, %lo(shield_target)($a0)
    jal ShowTargetHit
     nop
.L801B0D08:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x2C
    bne $v0, $zero, .L801B0D20
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0D20:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0D30:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_seald 801B0D4C SetUpShield
# WHAT IT DOES: Sets the spell up.
# HOW: Ends the task it runs in and starts the timetable at the target's middle. The shells get sizes that fit the target's body, up to a radius of
#      1900. The triangles of the shell are moved apart.
# Entry: nothing; the target is in a global. Exit: nothing.
.section .text.SetUpShield, "ax", @progbits
.globl SetUpShield
SetUpShield:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(RunShield)
    addiu $a0, $a0, %lo(RunShield)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $s0, 0x10($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $a0, %hi(shield_target)
    lw $a0, %lo(shield_target)($a0)
    addu $s0, $v0, $s0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    lui $a0, %hi(shield_target)
    lw $a0, %lo(shield_target)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    addiu $v1, $v0, 0x120
    slti $v0, $v1, 0x76D
    bne $v0, $zero, .L801B0E24
     lui $a0, 0x1346
    ori $v1, $zero, 0x76C
.L801B0E24:
    lui $v0, 0x1062
    ori $v0, $v0, 0x4DD3
    sll $a1, $v1, 12
    mult $a1, $v0
    addiu $v1, $v1, 0x240
    mfhi $v0
    ori $a0, $a0, 0x79AD
    sll $v1, $v1, 12
    mult $v1, $a0
    sra $a1, $a1, 31
    sra $v0, $v0, 6
    subu $v0, $v0, $a1
    sra $v1, $v1, 31
    sh $v0, 0x18($s0)
    mfhi $v0
    sra $v0, $v0, 5
    subu $v0, $v0, $v1
    sh $v0, 0x1A($s0)
    lui $v0, %hi(shield_shell_model)
    addiu $v0, $v0, %lo(shield_shell_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    jal PrepareShieldPieces
     lui $a0, 0x1F80
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_seald 801B0E98 StartShieldTasks
# WHAT IT DOES: Starts Shield.
# HOW: Starts the task for the drawing memory, sends the textures, takes the first of the targets, starts the scene and plays the sound.
# Entry: the targets as bits. Exit: the target in a global.
.section .text.StartShieldTasks, "ax", @progbits
.globl StartShieldTasks
StartShieldTasks:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(ShieldPacketBufferTask)
    addiu $a0, $a0, %lo(ShieldPacketBufferTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $a0, %hi(shield_textures)
    addiu $a0, $a0, %lo(shield_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(shield_packet_task)
    sw $v0, %lo(shield_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $v1, $zero, $zero
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    srav $v0, $s0, $v1
.L801B0EF8:
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0F18
     nop
    addiu $a0, $a0, 0x1
    bne $a0, $a1, .L801B0F18
     nop
    lui $at, %hi(shield_target)
    sw $v1, %lo(shield_target)($at)
.L801B0F18:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B0EF8
     srav $v0, $s0, $v1
    lui $a0, %hi(SetUpShield)
    addiu $a0, $a0, %lo(SetUpShield)
    jal StartEffectTask
     nop
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x16D
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
