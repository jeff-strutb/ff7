# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_gospel 801B1270 ClearGreatGospelDrops
# WHAT IT DOES: Frees all places for drops.
# HOW: A place is free when it has no routine.
# Entry: nothing. Exit: nothing.
.section .text.ClearGreatGospelDrops, "ax", @progbits
.globl ClearGreatGospelDrops
ClearGreatGospelDrops:
    ori $v1, $zero, 0x12B
    lui $v0, %hi(D_801E25DC)
    addiu $v0, $v0, %lo(D_801E25DC)
.L801B127C:
    sw $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L801B127C
     addiu $v0, $v0, -0x4
    jr $ra
     nop

# @routine m_gospel 801B1294 TakeGreatGospelDrop
# WHAT IT DOES: Takes a free place for a drop or a splash.
# HOW: The first one without a routine. Its state and its frame begin at 0.
# Entry: the routine that is to run it. Exit: the place, or 0 when none is free.
.section .text.TakeGreatGospelDrop, "ax", @progbits
.globl TakeGreatGospelDrop
TakeGreatGospelDrop:
    addu $a2, $zero, $zero
    lui $a3, %hi(gospel_drops)
    addiu $a3, $a3, %lo(gospel_drops)
    addu $a1, $zero, $zero
    lui $v1, %hi(gospel_drop_routines)
    addiu $v1, $v1, %lo(gospel_drop_routines)
.L801B12AC:
    lw $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L801B12E8
     addu $v0, $a3, $zero
    sw $a0, 0x0($v1)
    lui $at, %hi(gospel_drops)
    addiu $at, $at, %lo(gospel_drops)
    addu $at, $at, $a1
    sh $zero, 0x0($at)
    lui $at, %hi(D_801E09C2)
    addiu $at, $at, %lo(D_801E09C2)
    addu $at, $at, $a1
    sh $zero, 0x0($at)
    j .L801B1304
     nop
.L801B12E8:
    addiu $a3, $a3, 0x14
    addiu $a1, $a1, 0x14
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x12C
    bne $v0, $zero, .L801B12AC
     addiu $v1, $v1, 0x4
    addu $v0, $zero, $zero
.L801B1304:
    jr $ra
     nop

# @routine m_gospel 801B130C RunGreatGospelRain
# WHAT IT DOES: Runs all drops and splashes.
# HOW: Calls the routine of each place that has one and frees the place when that is through. The task ends when nothing is left of
#      the rain and no other effect task runs beside it.
# Entry: nothing. Exit: nothing.
.section .text.RunGreatGospelRain, "ax", @progbits
.globl RunGreatGospelRain
RunGreatGospelRain:
    addiu $sp, $sp, -0x30
    sw $s4, 0x20($sp)
    addu $s4, $zero, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $s0, 0x10($sp)
    lui $s0, %hi(gospel_drop_routines)
    addiu $s0, $s0, %lo(gospel_drop_routines)
    sw $s2, 0x18($sp)
    lui $s2, %hi(gospel_drops)
    addiu $s2, $s2, %lo(gospel_drops)
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sll $v0, $v0, 5
    addu $s5, $v0, $v1
.L801B1360:
    lw $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L801B13A0
     nop
    jalr $v0
     addu $a0, $s2, $zero
    lui $at, %hi(gospel_drops)
    addiu $at, $at, %lo(gospel_drops)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L801B139C
     nop
    j .L801B13A0
     sw $zero, 0x0($s0)
.L801B139C:
    addiu $s4, $s4, 0x1
.L801B13A0:
    addiu $s0, $s0, 0x4
    addiu $s2, $s2, 0x14
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x12C
    bne $v0, $zero, .L801B1360
     addiu $s1, $s1, 0x14
    bne $s4, $zero, .L801B13DC
     nop
    lui $v0, %hi(effect_task_count)
    lh $v0, %lo(effect_task_count)($v0)
    nop
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L801B13DC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B13DC:
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_gospel 801B1404 DrawGreatGospelUnusedDisc
# WHAT IT DOES: Draws a white disc on the screen that opens and closes in four frames.
# HOW: Sixteen half clear triangles, white in the middle and black at the edge, behind all else. Only StartGreatGospelUnusedDiscs starts it.
#      16 bytes of its stack are never used.
# Entry: nothing; the running task has the place on the screen and the radius in valueC. Exit: the packet pointer moves on.
.section .text.DrawGreatGospelUnusedDisc, "ax", @progbits
.globl DrawGreatGospelUnusedDisc
DrawGreatGospelUnusedDisc:
    addiu $sp, $sp, -0x40
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $v1, 0x2($s3)
    nop
    slti $v0, $v1, 0x2
    beq $v0, $zero, .L801B145C
     sll $a0, $v1, 11
    lh $v0, 0x14($s3)
    j .L801B148C
     mult $v0, $a0
.L801B145C:
    addiu $v1, $v1, -0x2
    slti $v0, $v1, 0x2
    bne $v0, $zero, .L801B1478
     sll $v0, $v1, 12
    addiu $v0, $zero, -0x1
    j .L801B15AC
     sh $v0, 0x0($s3)
.L801B1478:
    sra $a0, $v0, 1
    lh $v1, 0x14($s3)
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $a0
    mult $v1, $v0
.L801B148C:
    mflo $v0
    sra $s4, $v0, 12
    lui $s5, %hi(gospel_packet_pointer)
    lw $s5, %lo(gospel_packet_pointer)($s5)
    addu $s1, $zero, $zero
    addu $s2, $s5, $zero
    lui $v1, 0x32FF
.L801B14A8:
    ori $v1, $v1, 0xFFFF
    lui $v0, 0x600
    sw $v0, 0x0($s5)
    sw $v1, 0x4($s2)
    sw $zero, 0xC($s2)
    sw $zero, 0x14($s2)
    lhu $v0, 0x4($s3)
    sll $s0, $s1, 8
    sh $v0, 0x8($s2)
    lhu $v0, 0x6($s3)
    addu $a0, $s0, $zero
    jal rsin
     sh $v0, 0xA($s2)
    mult $s4, $v0
    addu $a0, $s0, $zero
    lhu $v1, 0x4($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x10($s2)
    mult $s4, $v0
    addiu $s1, $s1, 0x1
    sll $s0, $s1, 8
    addu $a0, $s0, $zero
    lhu $v1, 0x6($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rsin
     sh $v1, 0x12($s2)
    mult $s4, $v0
    addu $a0, $s0, $zero
    lhu $v1, 0x4($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x18($s2)
    mult $s4, $v0
    addiu $s5, $s5, 0x1C
    addu $a1, $s2, $zero
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lhu $v1, 0x6($s3)
    addiu $a0, $a0, 0x4084
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x1A($s2)
    jal AddPrim
     addiu $s2, $s2, 0x1C
    slti $v0, $s1, 0x10
    bne $v0, $zero, .L801B14A8
     lui $v1, 0x32FF
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $at, %hi(gospel_packet_pointer)
    sw $s5, %lo(gospel_packet_pointer)($at)
    bne $v0, $zero, .L801B15AC
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B15AC:
    lw $ra, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_gospel 801B15D4 StartGreatGospelUnusedDiscs
# WHAT IT DOES: Starts white discs for 22 frames.
# HOW: A count grows by a chance number from 64 to 255 in every frame; for each full 256 a disc starts at a chance place in the right part of the
#      screen. Nothing starts this task.
# Entry: nothing. Exit: nothing.
.section .text.StartGreatGospelUnusedDiscs, "ax", @progbits
.globl StartGreatGospelUnusedDiscs
StartGreatGospelUnusedDiscs:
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
    bne $a0, $zero, .L801B1780
     addu $s2, $v0, $v1
    lui $v0, %hi(gospel_unused_disc_amount)
    lw $v0, %lo(gospel_unused_disc_amount)($v0)
    nop
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L801B1710
     nop
    lui $s1, 0x8888
    ori $s1, $s1, 0x8889
.L801B162C:
    lui $a0, %hi(DrawGreatGospelUnusedDisc)
    addiu $a0, $a0, %lo(DrawGreatGospelUnusedDisc)
    jal StartEffectTask
     nop
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $s0, $v0
    mult $v0, $s1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0xC8
    jal func_80042DA8
     sh $v0, 0x4($s0)
    mult $v0, $s1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    subu $v0, $v0, $a0
    addiu $v0, $v0, -0x1E
    jal func_80042DA8
     sh $v0, 0x6($s0)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    lui $a1, %hi(gospel_unused_disc_amount)
    lw $a1, %lo(gospel_unused_disc_amount)($a1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x100
    lui $at, %hi(gospel_unused_disc_amount)
    sw $a1, %lo(gospel_unused_disc_amount)($at)
    slti $a1, $a1, 0x100
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x64
    beq $a1, $zero, .L801B162C
     sh $v0, 0x14($s0)
.L801B1710:
    jal func_80042DA8
     nop
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    lhu $a1, 0x2($s2)
    lui $a2, %hi(gospel_unused_disc_amount)
    lw $a2, %lo(gospel_unused_disc_amount)($a2)
    addiu $a1, $a1, 0x1
    addiu $a2, $a2, 0x40
    sh $a1, 0x2($s2)
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x16
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    lui $at, %hi(gospel_unused_disc_amount)
    sw $a2, %lo(gospel_unused_disc_amount)($at)
    bne $a1, $zero, .L801B1780
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1780:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_gospel 801B179C DrawGreatGospelSplash
# WHAT IT DOES: Draws the splash of a drop on the ground.
# HOW: A sprite that lies in the scene and shows its pictures once.
# Entry: the splash. Exit: the packet pointer moves on.
.section .text.DrawGreatGospelSplash, "ax", @progbits
.globl DrawGreatGospelSplash
DrawGreatGospelSplash:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a2, %hi(gospel_splash_work)
    lw $a2, %lo(gospel_splash_work)($a2)
    lui $a0, %hi(gospel_view_matrix)
    addiu $a0, $a0, %lo(gospel_view_matrix)
    sw $ra, 0x14($sp)
    lh $v0, 0x4($s0)
    lui $a1, %hi(D_801E07CC)
    addiu $a1, $a1, %lo(D_801E07CC)
    sw $v0, 0x0($a1)
    lh $v0, 0x8($s0)
    nop
    lui $at, %hi(D_801E07D4)
    sw $v0, %lo(D_801E07D4)($at)
    jal CompMatrix
     addiu $a1, $a1, -0x14
    lui $a0, %hi(gospel_splash_work)
    lw $a0, %lo(gospel_splash_work)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(gospel_splash_work)
    lw $a0, %lo(gospel_splash_work)($a0)
    jal SetTransMatrix
     nop
    lui $v1, %hi(D_801E07B4)
    addiu $v1, $v1, %lo(D_801E07B4)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(gospel_packet_pointer)
    lw $a3, %lo(gospel_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(gospel_packet_pointer)
    sw $v0, %lo(gospel_packet_pointer)($at)
    bne $v1, $zero, .L801B187C
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(gospel_splash_frames)
    lbu $v1, %lo(gospel_splash_frames)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B187C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B187C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_gospel 801B1890 DrawGreatGospelRainDrop
# WHAT IT DOES: Moves and draws one drop.
# HOW: A line from where it is to where it will be. When that lies below the ground the drop ends and a splash takes a place of its own.
# Entry: the drop. Exit: the packet pointer moves on.
.section .text.DrawGreatGospelRainDrop, "ax", @progbits
.globl DrawGreatGospelRainDrop
DrawGreatGospelRainDrop:
    addiu $sp, $sp, -0x30
    sw $s1, 0x24($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x28($sp)
    sw $s0, 0x20($sp)
    lhu $v0, 0x4($s1)
    lhu $v1, 0xC($s1)
    lui $a0, %hi(gospel_drop_work)
    lw $a0, %lo(gospel_drop_work)($a0)
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lhu $v0, 0x6($s1)
    lhu $v1, 0xE($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x2($a0)
    lhu $v0, 0x8($s1)
    lhu $v1, 0x10($s1)
    lh $a1, 0x2($a0)
    addu $v0, $v0, $v1
    blez $a1, .L801B1928
     sh $v0, 0x4($a0)
    lui $a0, %hi(DrawGreatGospelSplash)
    addiu $a0, $a0, %lo(DrawGreatGospelSplash)
    jal TakeGreatGospelDrop
     nop
    lui $a0, %hi(gospel_drop_work)
    lw $a0, %lo(gospel_drop_work)($a0)
    nop
    lhu $v1, 0x0($a0)
    sh $zero, 0x6($v0)
    sh $v1, 0x4($v0)
    lhu $v1, 0x4($a0)
    nop
    sh $v1, 0x8($v0)
    addiu $v0, $zero, -0x1
    j .L801B1A30
     sh $v0, 0x0($s1)
.L801B1928:
    lui $s0, %hi(gospel_view_matrix)
    addiu $s0, $s0, %lo(gospel_view_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    lui $s0, %hi(gospel_packet_pointer)
    lw $s0, %lo(gospel_packet_pointer)($s0)
    lui $a1, %hi(gospel_drop_work)
    lw $a1, %lo(gospel_drop_work)($a1)
    addiu $v0, $s0, 0x10
    sw $v0, 0x10($sp)
    sw $v0, 0x14($sp)
    addiu $v0, $a1, 0xC
    sw $v0, 0x18($sp)
    addiu $v0, $a1, 0x10
    addu $a2, $a1, $zero
    addiu $a3, $s0, 0x8
    jal RotTransPers3
     sw $v0, 0x1C($sp)
    lui $a1, %hi(gospel_drop_work)
    lw $a1, %lo(gospel_drop_work)($a1)
    nop
    sw $v0, 0x8($a1)
    lw $v0, 0x10($a1)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B19EC
     lui $v1, 0x60
    lui $a0, 0x5220
    ori $a0, $a0, 0x2020
    ori $v1, $v1, 0x6060
    lui $v0, 0x400
    sw $v0, 0x0($s0)
    sw $a0, 0x4($s0)
    sw $v1, 0xC($s0)
    lw $a0, 0x8($a1)
    addu $a1, $s0, $zero
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s0, 0x14
    lui $at, %hi(gospel_packet_pointer)
    sw $v0, %lo(gospel_packet_pointer)($at)
.L801B19EC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1A30
     nop
    lui $v1, %hi(gospel_drop_work)
    lw $v1, %lo(gospel_drop_work)($v1)
    nop
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x4($s1)
    lhu $v0, 0x2($v1)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x4($v1)
    nop
    sh $v0, 0x8($s1)
.L801B1A30:
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_gospel 801B1A48 StartGreatGospelRain
# WHAT IT DOES: Lets the rain fall for 60 frames.
# HOW: It gets denser for 22 frames, goes on for 18 at up to 16 drops a frame, and gets thinner over half the width in the last 20. The drops
#      begin high up at chance places and all fall alike.
# Entry: nothing. Exit: nothing.
.section .text.StartGreatGospelRain, "ax", @progbits
.globl StartGreatGospelRain
StartGreatGospelRain:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B1C48
     addu $s4, $v0, $v1
    lh $v1, 0x2($s4)
    nop
    slti $v0, $v1, 0x16
    beq $v0, $zero, .L801B1AC4
     lui $v0, 0x2E8B
    ori $v0, $v0, 0xA2E9
    sll $v1, $v1, 12
    mult $v1, $v0
    addu $s3, $zero, $zero
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v1, $v0, $v1
    j .L801B1B24
     sll $v0, $v1, 12
.L801B1AC4:
    addiu $v1, $v1, -0x16
    slti $v0, $v1, 0x12
    beq $v0, $zero, .L801B1ADC
     ori $s1, $zero, 0x1000
    j .L801B1B28
     addu $s3, $zero, $zero
.L801B1ADC:
    addiu $v1, $v1, -0x12
    slti $v0, $v1, 0x14
    bne $v0, $zero, .L801B1AF8
     lui $v0, 0x6666
    addiu $v0, $zero, -0x1
    j .L801B1C48
     sh $v0, 0x0($s4)
.L801B1AF8:
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    ori $s3, $zero, 0x1
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v1, $v0, $v1
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
    sll $v0, $v0, 12
.L801B1B24:
    sra $s1, $v0, 12
.L801B1B28:
    lh $v0, 0x2($s4)
    nop
    mult $s1, $v0
    mflo $v0
    andi $v0, $v0, 0xFF
    addu $s1, $s1, $v0
    slti $v0, $s1, 0x100
    bne $v0, $zero, .L801B1C38
     nop
    lui $s2, 0x1062
    ori $s2, $s2, 0x4DD3
.L801B1B54:
    lui $a0, %hi(DrawGreatGospelRainDrop)
    addiu $a0, $a0, %lo(DrawGreatGospelRainDrop)
    jal TakeGreatGospelDrop
     addiu $s1, $s1, -0x100
    jal func_80042DA8
     addu $s0, $v0, $zero
    mult $v0, $s2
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
    addiu $v0, $v0, -0x7D0
    srav $v0, $v0, $s3
    jal func_80042DA8
     sh $v0, 0x4($s0)
    mult $v0, $s2
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x1388
    jal func_80042DA8
     sh $v0, 0x6($s0)
    mult $v0, $s2
    ori $v1, $zero, 0x1F4
    sh $v1, 0xE($s0)
    addiu $v1, $zero, -0x32
    sh $v1, 0x10($s0)
    sra $v1, $v0, 31
    sh $zero, 0xC($s0)
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x7D0
    srav $v0, $v0, $s3
    sh $v0, 0x8($s0)
    slti $v0, $s1, 0x100
    beq $v0, $zero, .L801B1B54
     nop
.L801B1C38:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B1C48:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
