# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_freeze 801B0020 DrawFreezeSnowflake
# WHAT IT DOES: Draws one snowflake and moves it on.
# HOW: It appears over five frames. Up to frame 25 of the snow it sinks and rises by a sine; then it flies to the target in five frames and ends.
# Entry: nothing; the running task has the place, the size and the frame of the snow it began in. Exit: the packet pointer moves on.
.section .text.DrawFreezeSnowflake, "ax", @progbits
.globl DrawFreezeSnowflake
DrawFreezeSnowflake:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B0078
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    j .L801B007C
     subu $v0, $v0, $v1
.L801B0078:
    ori $v0, $zero, 0x80
.L801B007C:
    lui $at, %hi(D_801D5E2E)
    sb $v0, %lo(D_801D5E2E)($at)
    lui $at, %hi(D_801D5E2D)
    sb $v0, %lo(D_801D5E2D)($at)
    lui $at, %hi(D_801D5E2C)
    sb $v0, %lo(D_801D5E2C)($at)
    lh $a0, 0x2($s0)
    lh $v0, 0x0($s0)
    nop
    addu $v1, $a0, $v0
    slti $v0, $v1, 0x19
    beq $v0, $zero, .L801B010C
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B01FC
     lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    sll $v0, $a0, 12
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    jal rsin
     subu $a0, $a0, $v0
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $v1, $v1, 1
    lhu $v0, 0x6($s0)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    j .L801B01FC
     sh $v0, 0x6($s0)
.L801B010C:
    addiu $v1, $v1, -0x19
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B01F0
     nop
    bne $v1, $zero, .L801B01A8
     lui $a0, 0x6666
    lui $v1, %hi(freeze_target_place)
    lh $v1, %lo(freeze_target_place)($v1)
    lh $v0, 0x4($s0)
    ori $a0, $a0, 0x6667
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    lui $v1, %hi(D_801E5F3A)
    lh $v1, %lo(D_801E5F3A)($v1)
    lh $v0, 0x6($s0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    sh $v0, 0xE($s0)
    lui $v1, %hi(D_801E5F3C)
    lh $v1, %lo(D_801E5F3C)($v1)
    lh $v0, 0x8($s0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    sh $v0, 0x10($s0)
.L801B01A8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0200
     addiu $a0, $s0, 0x4
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x6($s0)
    j .L801B01FC
     sh $v1, 0x8($s0)
.L801B01F0:
    addiu $v0, $zero, -0x1
    j .L801B0258
     sh $v0, 0x0($s0)
.L801B01FC:
    addiu $a0, $s0, 0x4
.L801B0200:
    lh $a1, 0x14($s0)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $a0, %hi(freeze_snowflake_request)
    addiu $a0, $a0, %lo(freeze_snowflake_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(freeze_packet_pointer)
    lw $a3, %lo(freeze_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(freeze_packet_pointer)
    sw $v0, %lo(freeze_packet_pointer)($at)
    bne $v1, $zero, .L801B0258
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0258:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_freeze 801B026C StartFreezeSnow
# WHAT IT DOES: Starts the snow round the target.
# HOW: Three flakes in each of 20 frames, 2000 to 4999 from the target in a random direction, most of them above it. Their size is random.
# Entry: nothing. Exit: nothing.
.section .text.StartFreezeSnow, "ax", @progbits
.globl StartFreezeSnow
StartFreezeSnow:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $fp, 0x30($sp)
    sw $s7, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0484
     addu $s6, $v0, $v1
    lui $s4, %hi(D_1F80001C)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x20
    lui $s3, 0x1F80
    ori $s3, $s3, 0x28
    lui $fp, 0x1F80
    ori $fp, $fp, 0x38
    addu $s5, $zero, $zero
    lui $s7, %hi(freeze_target_place)
    addiu $s7, $s7, %lo(freeze_target_place)
.L801B02E4:
    lui $a0, %hi(DrawFreezeSnowflake)
    addiu $a0, $a0, %lo(DrawFreezeSnowflake)
    jal StartEffectTask
     addiu $s5, $s5, 0x1
    sll $s1, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    lhu $v1, 0x2($s6)
    addu $s1, $s1, $v0
    jal func_80042DA8
     sh $v1, 0x0($s1)
    lui $v1, 0x576
    ori $v1, $v1, 0x19F1
    addu $s0, $v0, $zero
    mult $s0, $v1
    sra $v0, $s0, 31
    sh $zero, 0x0($s2)
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $s0, $s0, $v0
    jal func_80042DA8
     addiu $s0, $s0, 0x7D0
    andi $v0, $v0, 0xFFF
    jal func_80042DA8
     sh $v0, 0x2($s2)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    addu $a0, $s2, $zero
    addu $a1, $s4, $zero
    sra $v1, $v0, 31
    mfhi $a2
    sra $a2, $a2, 10
    subu $a2, $a2, $v1
    sll $v1, $a2, 2
    addu $v1, $v1, $a2
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    ori $v1, $zero, 0x100
    subu $v1, $v1, $v0
    jal RotMatrixYXZ
     sh $v1, 0x4($s2)
    lh $v0, 0x0($s7)
    lh $v1, 0x2($s7)
    lh $a1, 0x4($s7)
    addu $a0, $s4, $zero
    sw $v0, %lo(D_1F800014)($s4)
    sw $v1, %lo(D_1F800018)($s4)
    jal SetRotMatrix
     sw $a1, %lo(D_1F80001C)($s4)
    jal SetTransMatrix
     addu $a0, $s4, $zero
    addu $a0, $s2, $zero
    addu $a1, $s3, $zero
    addu $a2, $fp, $zero
    sh $s0, 0x0($s2)
    sh $zero, 0x2($s2)
    jal RotTrans
     sh $zero, 0x4($s2)
    lhu $v0, 0x0($s3)
    nop
    sh $v0, 0x4($s1)
    lhu $v0, 0x4($s3)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s3)
    jal func_80042DA8
     sh $v0, 0x8($s1)
    lui $v1, 0x4EC4
    ori $v1, $v1, 0xEC4F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x500
    sh $v0, 0x14($s1)
    slti $v0, $s5, 0x3
    bne $v0, $zero, .L801B02E4
     nop
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s6)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x14
    bne $v0, $zero, .L801B0484
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s6)
.L801B0484:
    lw $ra, 0x34($sp)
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
