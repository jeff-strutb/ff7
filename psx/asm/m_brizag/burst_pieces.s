# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_brizag 801B0E48 SetUpIce3BurstPieces
# WHAT IT DOES: Gives every triangle of the block its speed.
# HOW: The speed goes along the triangle's normal, with a random length for each. The drag has the same way and a random length of its own.
# Entry: the setup, the points, the list of triangles. Exit: where the list ends; the number of pieces grows.
.section .text.SetUpIce3BurstPieces, "ax", @progbits
.globl SetUpIce3BurstPieces
SetUpIce3BurstPieces:
    addiu $sp, $sp, -0x40
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s6, 0x30($sp)
    addu $s6, $a1, $zero
    sw $s2, 0x20($sp)
    addiu $s2, $a2, 0x4
    sw $s3, 0x24($sp)
    sw $ra, 0x38($sp)
    sw $s7, 0x34($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s1, 0x1C($sp)
    lw $s7, 0x0($a2)
    lw $s4, 0x24($s0)
    blez $s7, .L801B10DC
     addu $s3, $zero, $zero
    addiu $s5, $s0, 0x9C
    sll $v0, $s4, 1
    addu $v0, $v0, $s4
    sll $s1, $v0, 3
.L801B0E9C:
    lhu $a1, 0x2($s2)
    lhu $a0, 0x4($s2)
    addu $a1, $s6, $a1
    addu $a0, $s6, $a0
    lh $v0, 0x0($a1)
    lh $v1, 0x0($a0)
    lhu $a2, 0x0($s2)
    subu $v0, $v0, $v1
    sw $v0, 0x7C($s0)
    lh $v0, 0x2($a1)
    lh $v1, 0x2($a0)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x80($s0)
    lh $v0, 0x4($a1)
    lh $v1, 0x4($a0)
    addu $a2, $s6, $a2
    subu $v0, $v0, $v1
    sw $v0, 0x84($s0)
    lh $v0, 0x0($a2)
    lh $v1, 0x0($a1)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x8C($s0)
    lh $v0, 0x2($a2)
    lh $v1, 0x2($a1)
    addiu $a0, $s0, 0x7C
    subu $v0, $v0, $v1
    sw $v0, 0x90($s0)
    lh $v1, 0x4($a1)
    addiu $a1, $s0, 0x8C
    lh $v0, 0x4($a2)
    addu $a2, $s5, $zero
    subu $v0, $v0, $v1
    jal OuterProduct12
     sw $v0, 0x94($s0)
    addu $a0, $s5, $zero
    jal func_8003A08C
     addu $a1, $s5, $zero
    lui $v0, %hi(ice3_pieces)
    addiu $v0, $v0, %lo(ice3_pieces)
    addu $v0, $s1, $v0
    sh $zero, 0x4($v0)
    sh $zero, 0x2($v0)
    slti $v0, $s3, 0x80
    lui $at, %hi(ice3_pieces)
    addiu $at, $at, %lo(ice3_pieces)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
    beq $v0, $zero, .L801B0F8C
     addiu $s3, $s3, 0x1
    lw $v0, 0x9C($s0)
    lw $v1, 0xA4($s0)
    subu $v0, $zero, $v0
    sw $v0, 0x9C($s0)
    lw $v0, 0xA0($s0)
    subu $v1, $zero, $v1
    sw $v1, 0xA4($s0)
    subu $v0, $zero, $v0
    sw $v0, 0xA0($s0)
.L801B0F8C:
    jal func_80042DA8
     addiu $s4, $s4, 0x1
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $v0, $v0, $a0
    lw $v1, 0x9C($s0)
    addiu $a0, $v0, 0x118
    mult $a0, $v1
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801D9618)
    addiu $at, $at, %lo(D_801D9618)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lw $v0, 0xA0($s0)
    nop
    mult $a0, $v0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801D961A)
    addiu $at, $at, %lo(D_801D961A)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lw $v0, 0xA4($s0)
    nop
    mult $a0, $v0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801D961C)
    addiu $at, $at, %lo(D_801D961C)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042DA8
     addiu $s2, $s2, 0x14
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 1
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    lw $v1, 0x9C($s0)
    addiu $a0, $v0, 0x9
    mult $a0, $v1
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801D9620)
    addiu $at, $at, %lo(D_801D9620)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lw $v0, 0xA0($s0)
    nop
    mult $a0, $v0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801D9622)
    addiu $at, $at, %lo(D_801D9622)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lw $v0, 0xA4($s0)
    nop
    mult $a0, $v0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801D9624)
    addiu $at, $at, %lo(D_801D9624)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    slt $v0, $s3, $s7
    bne $v0, $zero, .L801B0E9C
     addiu $s1, $s1, 0x18
.L801B10DC:
    sw $s4, 0x24($s0)
    addu $v0, $s2, $zero
    lw $ra, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_brizag 801B1114 SetUpIce3Burst
# WHAT IT DOES: Makes the pieces the block will burst into over several targets.
# HOW: The list of triangles stands behind the model's points. The stack lies in the fast RAM while it is read.
# Entry: the setup. Exit: nothing.
.section .text.SetUpIce3Burst, "ax", @progbits
.globl SetUpIce3Burst
SetUpIce3Burst:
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
    jal SetUpIce3BurstPieces
     addiu $a2, $a2, 0x8
    addiu $sp, $sp, 0x4
    lw $sp, 0x0($sp)
    nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_brizag 801B116C DrawIce3BurstPieces
# WHAT IT DOES: Moves and draws the pieces of the block that bursts.
# HOW: A piece does not turn: what it has moved is added to its three corners. Its speed loses the drag in each frame. After six frames the colours
#      go to the far colour, an eighth part a frame.
# Entry: the drawing work, the points, the list of triangles, frames since the burst. Exit: where the list ends; packets are added.
.section .text.DrawIce3BurstPieces, "ax", @progbits
.globl DrawIce3BurstPieces
DrawIce3BurstPieces:
    addiu $sp, $sp, -0x68
    addu $t0, $a0, $zero
    sw $s4, 0x50($sp)
    addu $s4, $a1, $zero
    ori $v1, $zero, 0xE
    sw $fp, 0x60($sp)
    sw $s7, 0x5C($sp)
    sw $s6, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    lw $v0, 0x8($t0)
    lw $s2, 0x24($t0)
    subu $v1, $v1, $v0
    sw $v1, 0x38($sp)
    lw $s6, 0x0($a2)
    slti $v0, $a3, 0x7
    beq $v0, $zero, .L801B11C8
     sw $s6, 0x30($sp)
    j .L801B11D4
     sw $zero, 0x28($sp)
.L801B11C8:
    addiu $v0, $a3, -0x6
    sll $v0, $v0, 9
    sw $v0, 0x28($sp)
.L801B11D4:
    addiu $t7, $a2, 0x4
    lw $s7, 0x30($sp)
    lw $a3, 0xC($t0)
    blez $s7, .L801B156C
     addu $s1, $zero, $zero
    addiu $s5, $t0, 0xB4
    addiu $s6, $t0, 0xBC
    addiu $s7, $t0, 0xC4
    lui $s3, 0xFF
    ori $s3, $s3, 0xFFFF
    lui $fp, 0xFF00
    addiu $t8, $a2, 0x14
    sll $v1, $s2, 1
    addu $v1, $v1, $s2
    sll $v1, $v1, 3
    lui $v0, %hi(D_801D961C)
    addiu $v0, $v0, %lo(D_801D961C)
    addu $t6, $v1, $v0
    addiu $a0, $v0, -0x2
    addu $t5, $v1, $a0
    addiu $a0, $v0, -0x4
    addu $t4, $v1, $a0
    addiu $a0, $v0, -0x8
    addu $t3, $v1, $a0
    addiu $a0, $v0, -0xA
    addu $t2, $v1, $a0
    addiu $v0, $v0, -0xC
    addu $s0, $v1, $v0
    addu $t1, $v1, $zero
    addiu $t9, $a3, 0x7
    sw $s5, 0x0($sp)
    sw $s6, 0x8($sp)
    sw $s7, 0x10($sp)
.L801B1258:
    lhu $v0, 0x0($t7)
    nop
    addu $v0, $s4, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xB7($t0)
    swr $v1, 0xB4($t0)
    swl $a0, 0xBB($t0)
    swr $a0, 0xB8($t0)
    lhu $v0, -0xE($t8)
    nop
    addu $v0, $s4, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xBF($t0)
    swr $v1, 0xBC($t0)
    swl $a0, 0xC3($t0)
    swr $a0, 0xC0($t0)
    lhu $v0, -0xC($t8)
    nop
    addu $v0, $s4, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0xC7($t0)
    swr $v1, 0xC4($t0)
    swl $a0, 0xCB($t0)
    swr $a0, 0xC8($t0)
    lh $a0, 0x0($s0)
    lh $a1, 0x0($t2)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lh $a2, 0x0($t3)
    bne $v0, $zero, .L801B1390
     addu $v1, $a0, $zero
    lhu $v0, 0x0($t4)
    nop
    addu $v0, $v1, $v0
    sh $v0, 0x0($s0)
    lhu $v0, 0x0($t2)
    lhu $v1, 0x0($t5)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($t2)
    lhu $v0, 0x0($t3)
    lhu $v1, 0x0($t6)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($t3)
    lhu $v0, 0x0($t4)
    lui $at, %hi(D_801D9620)
    addiu $at, $at, %lo(D_801D9620)
    addu $at, $at, $t1
    lhu $v1, 0x0($at)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($t4)
    lhu $v0, 0x0($t5)
    lui $at, %hi(D_801D9622)
    addiu $at, $at, %lo(D_801D9622)
    addu $at, $at, $t1
    lhu $v1, 0x0($at)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($t5)
    lhu $v0, 0x0($t6)
    lui $at, %hi(D_801D9624)
    addiu $at, $at, %lo(D_801D9624)
    addu $at, $at, $t1
    lhu $v1, 0x0($at)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($t6)
.L801B1390:
    lhu $v0, 0xB4($t0)
    lhu $v1, 0xB8($t0)
    addu $v0, $v0, $a0
    sh $v0, 0xB4($t0)
    lhu $v0, 0xB6($t0)
    addu $v1, $v1, $a2
    sh $v1, 0xB8($t0)
    lhu $v1, 0xBE($t0)
    addu $v0, $v0, $a1
    sh $v0, 0xB6($t0)
    lhu $v0, 0xBC($t0)
    addu $v1, $v1, $a1
    sh $v1, 0xBE($t0)
    lhu $v1, 0xC4($t0)
    addu $v0, $v0, $a0
    sh $v0, 0xBC($t0)
    lhu $v0, 0xC0($t0)
    addu $v1, $v1, $a0
    sh $v1, 0xC4($t0)
    lhu $v1, 0xC8($t0)
    addu $v0, $v0, $a2
    sh $v0, 0xC0($t0)
    lhu $v0, 0xC6($t0)
    addu $v1, $v1, $a2
    sh $v1, 0xC8($t0)
    addu $v0, $v0, $a1
    sh $v0, 0xC6($t0)
    lw $s5, 0x0($sp)
    lw $s6, 0x8($sp)
    lw $s7, 0x10($sp)
    lwc2 $0, 0x0($s5)
    lwc2 $1, 0x4($s5)
    lwc2 $2, 0x0($s6)
    lwc2 $3, 0x4($s6)
    lwc2 $4, 0x0($s7)
    lwc2 $5, 0x4($s7)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $t0, 0x14
    swc2 $24, 0x0($v0)
    lw $v0, 0x14($t0)
    nop
    blez $v0, .L801B1534
     addiu $s1, $s1, 0x1
    addiu $a0, $a3, 0x8
    addiu $v1, $a3, 0x10
    addiu $v0, $a3, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addiu $v0, $t0, 0x1C
    swc2 $7, 0x0($v0)
    addiu $v1, $t7, 0x8
    addiu $v0, $t7, 0xC
    lwc2 $20, 0x0($v1)
    lwc2 $21, 0x0($v0)
    lwc2 $22, 0x0($t8)
    lwc2 $6, 0x0($t8)
    lw $s5, 0x28($sp)
    nop
    mtc2 $s5, $8
    nop
    nop
    .word 0x4AF8002A         # cop2 0x0F8002A
    addiu $a0, $a3, 0x4
    addiu $v1, $a3, 0xC
    addiu $v0, $a3, 0x14
    swc2 $20, 0x0($a0)
    swc2 $21, 0x0($v1)
    swc2 $22, 0x0($v0)
    ori $v0, $zero, 0x6
    sb $v0, -0x4($t9)
    ori $v0, $zero, 0x32
    sb $v0, 0x0($t9)
    addiu $t9, $t9, 0x1C
    and $a0, $a3, $s3
    lw $v0, 0x1C($t0)
    lw $s6, 0x38($sp)
    lw $v1, 0x4($t0)
    srav $v0, $v0, $s6
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($a3)
    lw $v0, 0x0($v0)
    and $v1, $v1, $fp
    and $v0, $v0, $s3
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v1, 0x1C($t0)
    lw $v0, 0x4($t0)
    srav $v1, $v1, $s6
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $a3, $a3, 0x1C
    and $v0, $v0, $fp
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B1534:
    addiu $t6, $t6, 0x18
    addiu $t5, $t5, 0x18
    addiu $t4, $t4, 0x18
    addiu $t3, $t3, 0x18
    addiu $t2, $t2, 0x18
    addiu $s0, $s0, 0x18
    addiu $t1, $t1, 0x18
    addiu $s2, $s2, 0x1
    addiu $t8, $t8, 0x14
    lw $s7, 0x30($sp)
    nop
    slt $v0, $s1, $s7
    bne $v0, $zero, .L801B1258
     addiu $t7, $t7, 0x14
.L801B156C:
    addu $v0, $t7, $zero
    sw $s2, 0x24($t0)
    sw $a3, 0xC($t0)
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

# @routine m_brizag 801B15A8 DrawIce3BurstBlock
# WHAT IT DOES: Draws the block of ice in its pieces while it bursts.
# HOW: All pieces are drawn with one matrix, the block's size and place seen by the camera. The stack lies in the fast RAM meanwhile.
# Entry: the drawing work, frames since the burst. Exit: the packet pointer after the last packet.
.section .text.DrawIce3BurstBlock, "ax", @progbits
.globl DrawIce3BurstBlock
DrawIce3BurstBlock:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s4, 0x20($sp)
    addu $s4, $a1, $zero
    addiu $a0, $s0, 0x2C
    sw $s3, 0x1C($sp)
    addiu $s3, $s0, 0x4C
    addu $a1, $s3, $zero
    sw $ra, 0x24($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    lw $s2, 0x0($s0)
    lhu $v0, 0x6C($s0)
    lh $a3, 0xAC($s0)
    lh $t0, 0xAE($s0)
    lh $t1, 0xB0($s0)
    lw $s1, 0x0($s2)
    addiu $s2, $s2, 0x4
    addu $s1, $s2, $s1
    lw $v1, 0x0($s1)
    addu $a2, $s3, $zero
    sh $v0, 0x5C($s0)
    sh $v0, 0x54($s0)
    sh $v0, 0x4C($s0)
    lui $v0, 0xFFFF
    sw $zero, 0x24($s0)
    sh $zero, 0x5A($s0)
    sh $zero, 0x58($s0)
    sh $zero, 0x56($s0)
    sh $zero, 0x52($s0)
    sh $zero, 0x50($s0)
    sh $zero, 0x4E($s0)
    sw $a3, 0x60($s0)
    sw $t0, 0x64($s0)
    sw $t1, 0x68($s0)
    and $v1, $v1, $v0
    jal CompMatrix
     sw $v1, 0x10($s0)
    jal SetRotMatrix
     addu $a0, $s3, $zero
    jal SetTransMatrix
     addu $a0, $s3, $zero
    lui $t2, 0x1F80
    ori $t2, $t2, 0x3FC
    addu $t0, $t2, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    addu $a0, $s0, $zero
    addu $a1, $s2, $zero
    addiu $a2, $s1, 0x8
    jal DrawIce3BurstPieces
     addu $a3, $s4, $zero
    addiu $sp, $sp, 0x4
    lw $sp, 0x0($sp)
    lw $v0, 0xC($s0)
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
