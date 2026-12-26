# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tail 801B0180 DrawTailLaserSmoke
# WHAT IT DOES: Draws one cloud of smoke.
# HOW: It grows and gets darker all the time. After its eighth picture it keeps the last one until frame 24.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawTailLaserSmoke, "ax", @progbits
.globl DrawTailLaserSmoke
DrawTailLaserSmoke:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    nop
    sll $v1, $v0, 16
    sra $s0, $v1, 16
    slti $v0, $s0, 0x8
    bne $v0, $zero, .L801B01C8
     addiu $a0, $s1, 0x4
    ori $s0, $zero, 0x7
.L801B01C8:
    sra $v0, $v1, 16
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 6
    addiu $a1, $a1, 0x2000
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $v0, %hi(D_801D2BFC)
    addiu $v0, $v0, %lo(D_801D2BFC)
    addiu $a0, $v0, -0x8
    ori $a2, $zero, 0xC
    ori $v1, $zero, 0x60
    sh $s0, 0x0($v0)
    lh $v0, 0x2($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(tail_laser_packet_pointer)
    lw $a3, %lo(tail_laser_packet_pointer)($a3)
    sll $v0, $v0, 2
    subu $v1, $v1, $v0
    lui $at, %hi(D_801D2BFA)
    sb $v1, %lo(D_801D2BFA)($at)
    lui $at, %hi(D_801D2BF9)
    sb $v1, %lo(D_801D2BF9)($at)
    lui $at, %hi(D_801D2BF8)
    sb $v1, %lo(D_801D2BF8)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(tail_laser_packet_pointer)
    sw $v0, %lo(tail_laser_packet_pointer)($at)
    bne $v1, $zero, .L801B027C
     ori $v1, $zero, 0x18
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B027C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B027C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_tail 801B04C4 DrawTailLaserSpark
# WHAT IT DOES: Draws one streak of light that flies from the middle.
# HOW: A sprite with a turn of its own in space. It gets darker in each of its eight frames.
# Entry: nothing; the running drawing task holds place and step, and its turn in valueC and stepC. Exit: the packet pointer moves on.
.section .text.DrawTailLaserSpark, "ax", @progbits
.globl DrawTailLaserSpark
DrawTailLaserSpark:
    addiu $sp, $sp, -0x70
    addu $a0, $zero, $zero
    addiu $a1, $sp, 0x10
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x6C($sp)
    sw $s2, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
.L801B04F8:
    sll $v0, $a0, 16
    addiu $v1, $a0, 0x1
    addu $a0, $v1, $zero
    sra $v0, $v0, 15
    addu $v0, $v0, $a1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x3
    sh $zero, 0x2C($v0)
    sh $zero, 0x26($v0)
    bne $v1, $zero, .L801B04F8
     sh $zero, 0x20($v0)
    lhu $v0, 0x14($s2)
    lui $s1, %hi(battle_camera_matrix)
    addiu $s1, $s1, %lo(battle_camera_matrix)
    sh $zero, 0x50($sp)
    addiu $v0, $v0, 0x400
    sh $v0, 0x54($sp)
    lhu $v0, 0x16($s2)
    addu $a0, $s1, $zero
    jal SetRotMatrix
     sh $v0, 0x52($sp)
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addiu $a0, $s2, 0x4
    addiu $a1, $sp, 0x44
    jal RotTrans
     addiu $a2, $sp, 0x58
    addiu $s0, $sp, 0x30
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    ori $v0, $zero, 0x6000
    sh $v0, 0x40($sp)
    sh $v0, 0x38($sp)
    jal MulMatrix
     sh $v0, 0x30($sp)
    addiu $a0, $sp, 0x50
    jal RotMatrixYXZ
     addiu $a1, $sp, 0x10
    addu $a0, $s0, $zero
    jal MulMatrix
     addiu $a1, $sp, 0x10
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $t0, %hi(D_801D2C10)
    addiu $t0, $t0, %lo(D_801D2C10)
    addiu $a0, $t0, -0x4
    ori $a2, $zero, 0xC
    addiu $v1, $zero, -0x80
    lh $v0, 0x2($s2)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $v0, $v0, 4
    subu $v1, $v1, $v0
    addiu $a1, $a1, 0x70
    lui $at, %hi(D_801D2C12)
    sb $v1, %lo(D_801D2C12)($at)
    lui $at, %hi(D_801D2C11)
    sb $v1, %lo(D_801D2C11)($at)
    jal DrawEffectSpriteFrame
     sb $v1, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0668
     nop
    lhu $v0, 0x4($s2)
    lhu $a0, 0xC($s2)
    lhu $v1, 0x6($s2)
    lhu $a1, 0xE($s2)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x6($s2)
    lhu $v1, 0x8($s2)
    lhu $a0, 0x10($s2)
    sh $v0, 0x4($s2)
    lhu $v0, 0x2($s2)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x8($s2)
    ori $v1, $zero, 0x8
    bne $v0, $v1, .L801B0668
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0668:
    lw $ra, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop
