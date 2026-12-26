# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_carel 801B0020 DrawHealSparkle
# WHAT IT DOES: Draws one sparkle of the healing effects.
# HOW: The sprite faces the camera and is put together in the fast RAM. A table gives the column of the texture for each frame. A sparkle lives 9
#      frames, one of row 128 only 8.
# Entry: nothing; the running task has the place, the size, and the row, the palette and the page of the texture. Exit: the packet pointer.
.section .text.DrawHealSparkle, "ax", @progbits
.globl DrawHealSparkle
DrawHealSparkle:
    addiu $sp, $sp, -0x18
    addiu $a2, $zero, -0x1F4
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x10($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $t0, 0x2E80
    addiu $v0, $zero, -0x10
    ori $t0, $t0, 0x8080
    lui $at, %hi(D_1F800002)
    sh $v0, %lo(D_1F800002)($at)
    lui $at, %hi(D_1F800000)
    sh $v0, %lo(D_1F800000)($at)
    lh $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(heal_sparkle_packet_pointer)
    lw $a3, %lo(heal_sparkle_packet_pointer)($a3)
    lui $at, %hi(heal_sparkle_columns)
    addiu $at, $at, %lo(heal_sparkle_columns)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    lui $a0, 0x1F80
    lui $at, %hi(D_1F800004)
    sb $v0, %lo(D_1F800004)($at)
    lbu $v1, 0xD($s0)
    ori $v0, $zero, 0x1F
    lui $at, %hi(D_1F800006)
    sb $v0, %lo(D_1F800006)($at)
    lui $at, %hi(D_1F800007)
    sb $v0, %lo(D_1F800007)($at)
    lui $at, %hi(D_1F800005)
    sb $v1, %lo(D_1F800005)($at)
    lhu $v0, 0x16($s0)
    ori $a2, $zero, 0xC
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lhu $v0, 0xE($s0)
    lui $at, %hi(D_1F800008)
    sw $t0, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000E)
    sh $v0, %lo(D_1F80000E)($at)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(heal_sparkle_packet_pointer)
    sw $v0, %lo(heal_sparkle_packet_pointer)($at)
    bne $v1, $zero, .L801B0148
     nop
    lhu $v0, 0x2($s0)
    lbu $v1, 0xD($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    ori $v0, $zero, 0x80
    bne $v1, $v0, .L801B013C
     slti $v0, $a0, 0x9
    slti $v0, $a0, 0x8
    beq $v0, $zero, .L801B0144
     addiu $v0, $zero, -0x1
    j .L801B0148
     nop
.L801B013C:
    bne $v0, $zero, .L801B0148
     addiu $v0, $zero, -0x1
.L801B0144:
    sh $v0, 0x0($s0)
.L801B0148:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_carel 801B015C ThrowHealSparkles
# WHAT IT DOES: Throws the sparkles of the healing effects around a target for 30 frames.
# HOW: Makes two sparkles in each frame, each at another body part, moved by up to 250 to any side and with a random size. At the end the battle is
#      told that the target is hit.
# Entry: nothing; the running task has the target and what the sparkles look like. Exit: new sparkle tasks.
.section .text.ThrowHealSparkles, "ax", @progbits
.globl ThrowHealSparkles
ThrowHealSparkles:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0380
     addu $s1, $v0, $v1
    addu $s3, $zero, $zero
    lui $s2, 0x1062
    ori $s2, $s2, 0x4DD3
.L801B01A4:
    jal func_80042BE0
     addiu $s3, $s3, 0x1
    andi $v0, $v0, 0x3
    lh $a0, 0x14($s1)
    lh $a1, 0x12($s1)
    addu $a0, $a0, $v0
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addiu $a0, $a0, 0x1
    div $zero, $a0, $v0
    bne $v0, $zero, .L801B01FC
     nop
    break 7
.L801B01FC:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B0214
     lui $at, 0x8000
    bne $a0, $at, .L801B0214
     nop
    break 6
.L801B0214:
    mfhi $v0
    lui $a0, %hi(DrawHealSparkle)
    addiu $a0, $a0, %lo(DrawHealSparkle)
    jal StartEffectTask
     sh $v0, 0x14($s1)
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lh $a0, 0x12($s1)
    lh $a1, 0x14($s1)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    jal func_80042BE0
     nop
    mult $v0, $s2
    lhu $a1, 0x4($s0)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0xFA
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s0)
    mult $v0, $s2
    lhu $a1, 0x6($s0)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0xFA
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s0)
    mult $v0, $s2
    lhu $a1, 0x8($s0)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0xFA
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    sh $a1, 0x8($s0)
    lbu $v0, 0xD($s1)
    nop
    sb $v0, 0xD($s0)
    lhu $v0, 0xE($s1)
    jal func_80042BE0
     sh $v0, 0xE($s0)
    andi $v0, $v0, 0xFFF
    addiu $v0, $v0, 0x1000
    sh $v0, 0x10($s0)
    lhu $v0, 0x16($s1)
    nop
    sh $v0, 0x16($s0)
    slti $v0, $s3, 0x2
    bne $v0, $zero, .L801B01A4
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B0380
     nop
    lh $a0, 0x12($s1)
    jal ShowTargetHit
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0380:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_carel 801B03A0 ThrowCure3Sparkles
# WHAT IT DOES: Throws the coloured sparkles of Cure3 around a target for 30 frames.
# HOW: Makes two sparkles in each frame, each at another body part, moved by up to 250 to any side, with a random size, one of three rows and one of
#      five palettes. At the end the battle is told that the target is hit.
# Entry: nothing; the running task has the target. Exit: new sparkle tasks.
.section .text.ThrowCure3Sparkles, "ax", @progbits
.globl ThrowCure3Sparkles
ThrowCure3Sparkles:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0628
     addu $s1, $v0, $v1
    addu $s3, $zero, $zero
    lui $s2, 0x1062
    ori $s2, $s2, 0x4DD3
.L801B03E8:
    lui $a0, %hi(DrawHealSparkle)
    addiu $a0, $a0, %lo(DrawHealSparkle)
    jal StartEffectTask
     addiu $s3, $s3, 0x1
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal func_80042BE0
     addu $s0, $s0, $v0
    andi $v0, $v0, 0x3
    lh $a0, 0x14($s1)
    lh $a1, 0x12($s1)
    addu $a0, $a0, $v0
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addiu $a0, $a0, 0x1
    div $zero, $a0, $v0
    bne $v0, $zero, .L801B045C
     nop
    break 7
.L801B045C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B0474
     lui $at, 0x8000
    bne $a0, $at, .L801B0474
     nop
    break 6
.L801B0474:
    mfhi $a1
    lh $a0, 0x12($s1)
    addiu $a2, $s0, 0x4
    sh $a1, 0x14($s1)
    sll $a1, $a1, 16
    jal GetActorBonePosition
     sra $a1, $a1, 16
    jal func_80042BE0
     nop
    mult $v0, $s2
    lhu $a1, 0x4($s0)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0xFA
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s0)
    mult $v0, $s2
    lhu $a1, 0x6($s0)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0xFA
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s0)
    mult $v0, $s2
    lhu $a1, 0x8($s0)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0xFA
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x8($s0)
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    sll $v0, $v0, 5
    jal func_80042BE0
     sb $v0, 0xD($s0)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 1
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(cure3_sparkle_palettes)
    addiu $at, $at, %lo(cure3_sparkle_palettes)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    jal func_80042BE0
     sh $v0, 0xE($s0)
    andi $v0, $v0, 0xFFF
    addiu $v0, $v0, 0x1000
    sh $v0, 0x10($s0)
    lhu $v0, 0x16($s1)
    nop
    sh $v0, 0x16($s0)
    slti $v0, $s3, 0x2
    bne $v0, $zero, .L801B03E8
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B0628
     nop
    lh $a0, 0x12($s1)
    jal ShowTargetHit
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0628:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_carel 801B0648 ThrowPoisonaSparkles
# WHAT IT DOES: Throws the sparkles of Poisona around a target for 16 frames.
# HOW: Makes two sparkles in each frame, each at another body part, with a random size and one of two pictures. The places are moved with a mask of
#      500 instead of a remainder, so only some distances come up. At the end the battle is told that the target is hit.
# Entry: nothing; the running task has the target. Exit: new sparkle tasks.
.section .text.ThrowPoisonaSparkles, "ax", @progbits
.globl ThrowPoisonaSparkles
ThrowPoisonaSparkles:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B07F8
     addu $s1, $v0, $v1
    addu $s2, $zero, $zero
.L801B0684:
    lui $a0, %hi(DrawHealSparkle)
    addiu $a0, $a0, %lo(DrawHealSparkle)
    jal StartEffectTask
     addiu $s2, $s2, 0x1
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal func_80042BE0
     addu $s0, $s0, $v0
    andi $v0, $v0, 0x3
    lh $a0, 0x14($s1)
    lh $a1, 0x12($s1)
    addu $a0, $a0, $v0
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addiu $a0, $a0, 0x1
    div $zero, $a0, $v0
    bne $v0, $zero, .L801B06F8
     nop
    break 7
.L801B06F8:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B0710
     lui $at, 0x8000
    bne $a0, $at, .L801B0710
     nop
    break 6
.L801B0710:
    mfhi $a1
    lh $a0, 0x12($s1)
    addiu $a2, $s0, 0x4
    sh $a1, 0x14($s1)
    sll $a1, $a1, 16
    jal GetActorBonePosition
     sra $a1, $a1, 16
    jal func_80042BE0
     nop
    lhu $v1, 0x4($s0)
    andi $v0, $v0, 0x1F4
    addiu $v1, $v1, -0xFA
    addu $v1, $v1, $v0
    jal func_80042BE0
     sh $v1, 0x4($s0)
    lhu $v1, 0x6($s0)
    andi $v0, $v0, 0x1F4
    addiu $v1, $v1, -0xFA
    addu $v1, $v1, $v0
    jal func_80042BE0
     sh $v1, 0x6($s0)
    lhu $v1, 0x8($s0)
    andi $v0, $v0, 0x1F4
    addiu $v1, $v1, -0xFA
    addu $v1, $v1, $v0
    jal func_80042BE0
     sh $v1, 0x8($s0)
    andi $v0, $v0, 0x1
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 5
    addiu $v1, $v1, 0x20
    ori $v0, $zero, 0x7887
    sb $v1, 0xD($s0)
    jal func_80042BE0
     sh $v0, 0xE($s0)
    andi $v0, $v0, 0xFFF
    addiu $v0, $v0, 0x1000
    sh $v0, 0x10($s0)
    lhu $v0, 0x16($s1)
    nop
    sh $v0, 0x16($s0)
    slti $v0, $s2, 0x2
    bne $v0, $zero, .L801B0684
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L801B07F8
     sh $v1, 0x2($s1)
    lh $a0, 0x12($s1)
    jal ShowTargetHit
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B07F8:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_carel 801B0874 StartCureSparkles
# WHAT IT DOES: Starts the sparkles of Cure on one target.
# HOW: Makes a task and gives it the row and the palette of the picture. The routine that throws the sparkles is shared by the healing effects.
# Entry: the target. Exit: nothing.
.section .text.StartCureSparkles, "ax", @progbits
.globl StartCureSparkles
StartCureSparkles:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(ThrowHealSparkles)
    addiu $a0, $a0, %lo(ThrowHealSparkles)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x7807
    sh $v1, 0xE($v0)
    ori $v1, $zero, 0x3A
    sh $s0, 0x12($v0)
    sh $zero, 0x14($v0)
    sb $zero, 0xD($v0)
    sh $v1, 0x16($v0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_carel 801B08D4 StartCureEffect
# WHAT IT DOES: Starts the effect of Cure.
# HOW: Starts the sparkles on every target, with a pause of 10 frames between them when there are five or more, and plays sound 6 from the side of
#      the targets.
# Entry: the mask of the targets, the acting actor. Exit: nothing.
.section .text.StartCureEffect, "ax", @progbits
.globl StartCureEffect
StartCureEffect:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(HealSparklePacketBufferTask)
    addiu $a0, $a0, %lo(HealSparklePacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    jal CountTargets
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    slti $v0, $v0, 0x5
    xori $v0, $v0, 0x1
    subu $v0, $zero, $v0
    lui $a3, %hi(StartCureSparkles)
    addiu $a3, $a3, %lo(StartCureSparkles)
    jal ForEachTarget
     andi $a2, $v0, 0xA
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x6
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_carel 801B0954 StartCure2Sparkles
# WHAT IT DOES: Starts the sparkles of Cure2 on one target.
# HOW: Makes a task and gives it the row and the palette of the picture. The routine that throws the sparkles is shared by the healing effects.
# Entry: the target. Exit: nothing.
.section .text.StartCure2Sparkles, "ax", @progbits
.globl StartCure2Sparkles
StartCure2Sparkles:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(ThrowHealSparkles)
    addiu $a0, $a0, %lo(ThrowHealSparkles)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x40
    sb $v1, 0xD($v0)
    ori $v1, $zero, 0x7947
    sh $v1, 0xE($v0)
    ori $v1, $zero, 0x3A
    sh $s0, 0x12($v0)
    sh $zero, 0x14($v0)
    sh $v1, 0x16($v0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_carel 801B09B8 StartCure2Effect
# WHAT IT DOES: Starts the effect of Cure2.
# HOW: Starts the sparkles on every target, with a pause of 10 frames between them when there are five or more, and plays sound 8 from the side of
#      the targets.
# Entry: the mask of the targets, the acting actor. Exit: nothing.
.section .text.StartCure2Effect, "ax", @progbits
.globl StartCure2Effect
StartCure2Effect:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(HealSparklePacketBufferTask)
    addiu $a0, $a0, %lo(HealSparklePacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    jal CountTargets
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    slti $v0, $v0, 0x5
    xori $v0, $v0, 0x1
    subu $v0, $zero, $v0
    lui $a3, %hi(StartCure2Sparkles)
    addiu $a3, $a3, %lo(StartCure2Sparkles)
    jal ForEachTarget
     andi $a2, $v0, 0xA
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x8
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_carel 801B0A38 StartCure3Sparkles
# WHAT IT DOES: Starts the sparkles of Cure3 on one target.
# HOW: Makes a task. Row and palette are picked later, for each sparkle anew.
# Entry: the target. Exit: nothing.
.section .text.StartCure3Sparkles, "ax", @progbits
.globl StartCure3Sparkles
StartCure3Sparkles:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(ThrowCure3Sparkles)
    addiu $a0, $a0, %lo(ThrowCure3Sparkles)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x3A
    sh $s0, 0x12($v0)
    sh $zero, 0x14($v0)
    sh $v1, 0x16($v0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_carel 801B0A8C StartCure3Effect
# WHAT IT DOES: Starts the effect of Cure3.
# HOW: Starts the sparkles on every target, with a pause of 10 frames between them when there are five or more, and plays sound 69 from the side of
#      the targets.
# Entry: the mask of the targets, the acting actor. Exit: nothing.
.section .text.StartCure3Effect, "ax", @progbits
.globl StartCure3Effect
StartCure3Effect:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(HealSparklePacketBufferTask)
    addiu $a0, $a0, %lo(HealSparklePacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    jal CountTargets
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    slti $v0, $v0, 0x5
    xori $v0, $v0, 0x1
    subu $v0, $zero, $v0
    lui $a3, %hi(StartCure3Sparkles)
    addiu $a3, $a3, %lo(StartCure3Sparkles)
    jal ForEachTarget
     andi $a2, $v0, 0xA
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x45
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_carel 801B0B0C StartPoisonaSparkles
# WHAT IT DOES: Starts the sparkles of Poisona on one target.
# HOW: Makes a task. The row is picked later, for each sparkle anew.
# Entry: the target. Exit: nothing.
.section .text.StartPoisonaSparkles, "ax", @progbits
.globl StartPoisonaSparkles
StartPoisonaSparkles:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(ThrowPoisonaSparkles)
    addiu $a0, $a0, %lo(ThrowPoisonaSparkles)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x3A
    sh $s0, 0x12($v0)
    sh $zero, 0x14($v0)
    sh $v1, 0x16($v0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_carel 801B0B60 StartPoisonaEffect
# WHAT IT DOES: Starts the effect of Poisona.
# HOW: Starts the sparkles on every target, with a pause of 10 frames between them when there are five or more, and plays sound 92 from the side of
#      the targets.
# Entry: the mask of the targets, the acting actor. Exit: nothing.
.section .text.StartPoisonaEffect, "ax", @progbits
.globl StartPoisonaEffect
StartPoisonaEffect:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(HealSparklePacketBufferTask)
    addiu $a0, $a0, %lo(HealSparklePacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    jal CountTargets
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    slti $v0, $v0, 0x5
    xori $v0, $v0, 0x1
    subu $v0, $zero, $v0
    lui $a3, %hi(StartPoisonaSparkles)
    addiu $a3, $a3, %lo(StartPoisonaSparkles)
    jal ForEachTarget
     andi $a2, $v0, 0xA
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x5C
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_carel 801B0BE0 StartRegenSparkles
# WHAT IT DOES: Starts the sparkles of Regen on one target.
# HOW: Makes a task and gives it the row and the palette of the picture. The routine that throws the sparkles is shared by the healing effects.
# Entry: the target. Exit: nothing.
.section .text.StartRegenSparkles, "ax", @progbits
.globl StartRegenSparkles
StartRegenSparkles:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(ThrowHealSparkles)
    addiu $a0, $a0, %lo(ThrowHealSparkles)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x60
    sb $v1, 0xD($v0)
    ori $v1, $zero, 0x7887
    sh $v1, 0xE($v0)
    ori $v1, $zero, 0x3A
    sh $s0, 0x12($v0)
    sh $zero, 0x14($v0)
    sh $v1, 0x16($v0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_carel 801B0C44 StartEtherEffect
# WHAT IT DOES: Starts the effect of Regen.
# HOW: Starts the sparkles on every target, with a pause of 10 frames between them when there are five or more, and plays sound 91 from the side of
#      the targets.
# Entry: the mask of the targets, the acting actor. Exit: nothing.
.section .text.StartEtherEffect, "ax", @progbits
.globl StartEtherEffect
StartEtherEffect:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(HealSparklePacketBufferTask)
    addiu $a0, $a0, %lo(HealSparklePacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    jal CountTargets
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    slti $v0, $v0, 0x5
    xori $v0, $v0, 0x1
    subu $v0, $zero, $v0
    lui $a3, %hi(StartRegenSparkles)
    addiu $a3, $a3, %lo(StartRegenSparkles)
    jal ForEachTarget
     andi $a2, $v0, 0xA
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x5B
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_carel 801B0CC4 StartEtherSparkles
# WHAT IT DOES: Starts the sparkles of an Ether on one target.
# HOW: Makes a task and gives it the row and the palette of the picture. The routine that throws the sparkles is shared by the healing effects.
# Entry: the target. Exit: nothing.
.section .text.StartEtherSparkles, "ax", @progbits
.globl StartEtherSparkles
StartEtherSparkles:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(ThrowHealSparkles)
    addiu $a0, $a0, %lo(ThrowHealSparkles)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x7A47
    sh $v1, 0xE($v0)
    ori $v1, $zero, 0x3A
    sh $s0, 0x12($v0)
    sh $zero, 0x14($v0)
    sb $zero, 0xD($v0)
    sh $v1, 0x16($v0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_carel 801B0D24 StartTurboEtherEffect
# WHAT IT DOES: Starts the effect of an Ether.
# HOW: Starts the sparkles on every target, with a pause of 10 frames between them when there are five or more, and plays sound 31 from the side of
#      the targets.
# Entry: the mask of the targets, the acting actor. Exit: nothing.
.section .text.StartTurboEtherEffect, "ax", @progbits
.globl StartTurboEtherEffect
StartTurboEtherEffect:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(HealSparklePacketBufferTask)
    addiu $a0, $a0, %lo(HealSparklePacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    jal CountTargets
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    slti $v0, $v0, 0x5
    xori $v0, $v0, 0x1
    subu $v0, $zero, $v0
    lui $a3, %hi(StartEtherSparkles)
    addiu $a3, $a3, %lo(StartEtherSparkles)
    jal ForEachTarget
     andi $a2, $v0, 0xA
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1F
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_carel 801B0DA4 StartTurboEtherSparkles
# WHAT IT DOES: Starts the sparkles of a Turbo Ether on one target.
# HOW: Makes a task and gives it the row and the palette of the picture. The routine that throws the sparkles is shared by the healing effects.
# Entry: the target. Exit: nothing.
.section .text.StartTurboEtherSparkles, "ax", @progbits
.globl StartTurboEtherSparkles
StartTurboEtherSparkles:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(ThrowHealSparkles)
    addiu $a0, $a0, %lo(ThrowHealSparkles)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x20
    sb $v1, 0xD($v0)
    ori $v1, $zero, 0x7907
    sh $v1, 0xE($v0)
    ori $v1, $zero, 0x3A
    sh $s0, 0x12($v0)
    sh $zero, 0x14($v0)
    sh $v1, 0x16($v0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_carel 801B0E08 StartPhoenixDownEffect
# WHAT IT DOES: Starts the effect of a Turbo Ether.
# HOW: Starts the sparkles on every target, with a pause of 10 frames between them when there are five or more, and plays sound 31 from the side of
#      the targets.
# Entry: the mask of the targets, the acting actor. Exit: nothing.
.section .text.StartPhoenixDownEffect, "ax", @progbits
.globl StartPhoenixDownEffect
StartPhoenixDownEffect:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(HealSparklePacketBufferTask)
    addiu $a0, $a0, %lo(HealSparklePacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    jal CountTargets
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    slti $v0, $v0, 0x5
    xori $v0, $v0, 0x1
    subu $v0, $zero, $v0
    lui $a3, %hi(StartTurboEtherSparkles)
    addiu $a3, $a3, %lo(StartTurboEtherSparkles)
    jal ForEachTarget
     andi $a2, $v0, 0xA
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1F
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_carel 801B0E88 StartPhoenixDownSparkles
# WHAT IT DOES: Starts the sparkles of a Phoenix Down on one target.
# HOW: Makes a task and gives it the row and the palette of the picture. The routine that throws the sparkles is shared by the healing effects.
# Entry: the target. Exit: nothing.
.section .text.StartPhoenixDownSparkles, "ax", @progbits
.globl StartPhoenixDownSparkles
StartPhoenixDownSparkles:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(ThrowHealSparkles)
    addiu $a0, $a0, %lo(ThrowHealSparkles)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x20
    sb $v1, 0xD($v0)
    ori $v1, $zero, 0x78C7
    sh $v1, 0xE($v0)
    ori $v1, $zero, 0x3A
    sh $s0, 0x12($v0)
    sh $zero, 0x14($v0)
    sh $v1, 0x16($v0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_carel 801B0EEC StartEnemySparkleEffect
# WHAT IT DOES: Starts the effect of a Phoenix Down.
# HOW: Starts the sparkles on every target, with a pause of 10 frames between them when there are five or more, and plays sound 382 from the side of
#      the targets.
# Entry: the mask of the targets, the acting actor. Exit: nothing.
.section .text.StartEnemySparkleEffect, "ax", @progbits
.globl StartEnemySparkleEffect
StartEnemySparkleEffect:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(HealSparklePacketBufferTask)
    addiu $a0, $a0, %lo(HealSparklePacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    jal CountTargets
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    slti $v0, $v0, 0x5
    xori $v0, $v0, 0x1
    subu $v0, $zero, $v0
    lui $a3, %hi(StartPhoenixDownSparkles)
    addiu $a3, $a3, %lo(StartPhoenixDownSparkles)
    jal ForEachTarget
     andi $a2, $v0, 0xA
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x17E
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_carel 801B0F6C StartEnemySparkles
# WHAT IT DOES: Starts the sparkles that the program's first entry starts, on one target.
# HOW: Makes a task and gives it the row and the palette of the picture. The routine that throws the sparkles is shared by the healing effects.
# Entry: the target. Exit: nothing.
.section .text.StartEnemySparkles, "ax", @progbits
.globl StartEnemySparkles
StartEnemySparkles:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(ThrowHealSparkles)
    addiu $a0, $a0, %lo(ThrowHealSparkles)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x7A07
    sh $v1, 0xE($v0)
    ori $v1, $zero, 0x3A
    sh $s0, 0x12($v0)
    sh $zero, 0x14($v0)
    sb $zero, 0xD($v0)
    sh $v1, 0x16($v0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_carel 801B0FCC StartEnemySparklesOnAll
# WHAT IT DOES: Starts a sparkle effect that the program's first entry leads to; which action it belongs to is not known.
# HOW: Starts the sparkles on every target at once and plays sound 358 from the side of the targets.
# Entry: the mask of the targets, the acting actor. Exit: nothing.
.section .text.StartEnemySparklesOnAll, "ax", @progbits
.globl StartEnemySparklesOnAll
StartEnemySparklesOnAll:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(HealSparklePacketBufferTask)
    addiu $a0, $a0, %lo(HealSparklePacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    lui $a3, %hi(StartEnemySparkles)
    addiu $a3, $a3, %lo(StartEnemySparkles)
    jal ForEachTarget
     addu $a2, $zero, $zero
    jal GetTargetsSoundPan
     addu $a0, $s1, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x166
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_carel 801B1038 StartHiPotionSparkles
# WHAT IT DOES: Starts the sparkles of a Hi-Potion on one target.
# HOW: Makes a task and gives it the row and the palette of the picture. The routine that throws the sparkles is shared by the healing effects.
# Entry: the target. Exit: nothing.
.section .text.StartHiPotionSparkles, "ax", @progbits
.globl StartHiPotionSparkles
StartHiPotionSparkles:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(ThrowHealSparkles)
    addiu $a0, $a0, %lo(ThrowHealSparkles)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x20
    sb $v1, 0xD($v0)
    ori $v1, $zero, 0x7847
    sh $v1, 0xE($v0)
    ori $v1, $zero, 0x3A
    sh $s0, 0x12($v0)
    sh $zero, 0x14($v0)
    sh $v1, 0x16($v0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_carel 801B109C StartHiPotionEffect
# WHAT IT DOES: Starts the effect of a Hi-Potion.
# HOW: Starts the sparkles on every target, with a pause of 10 frames between them when there are five or more, and plays sound 7 from the side of
#      the targets.
# Entry: the mask of the targets, the acting actor. Exit: nothing.
.section .text.StartHiPotionEffect, "ax", @progbits
.globl StartHiPotionEffect
StartHiPotionEffect:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(HealSparklePacketBufferTask)
    addiu $a0, $a0, %lo(HealSparklePacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    jal CountTargets
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    slti $v0, $v0, 0x5
    xori $v0, $v0, 0x1
    subu $v0, $zero, $v0
    lui $a3, %hi(StartHiPotionSparkles)
    addiu $a3, $a3, %lo(StartHiPotionSparkles)
    jal ForEachTarget
     andi $a2, $v0, 0xA
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x7
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
