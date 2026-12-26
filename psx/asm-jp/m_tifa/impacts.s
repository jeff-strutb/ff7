# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tifa 801B2378 StartTifaFootDust
# WHAT IT DOES: Lets dust rise under one of Tifa's feet.
# HOW: Two puffs, the second a little beside the first and up to 29 lower.
# Entry: which foot. Exit: nothing.
.section .text.StartTifaFootDust, "ax", @progbits
.globl StartTifaFootDust
StartTifaFootDust:
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    beq $a0, $zero, .L801B2398
     sw $s0, 0x18($sp)
    lui $a0, %hi(tifa_actor)
    lw $a0, %lo(tifa_actor)($a0)
    j .L801B23A4
     ori $a1, $zero, 0x17
.L801B2398:
    lui $a0, %hi(tifa_actor)
    lw $a0, %lo(tifa_actor)($a0)
    ori $a1, $zero, 0x10
.L801B23A4:
    jal GetActorBonePosition
     addiu $a2, $sp, 0x10
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x1000
    jal StartDustPuff
     ori $a2, $zero, 0x1000
    jal func_80042BE0
     lui $s0, 0x51EB
    ori $s0, $s0, 0x851F
    mult $v0, $s0
    lhu $a1, 0x10($sp)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x32
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x10($sp)
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 1
    lhu $v1, 0x12($sp)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    jal func_80042BE0
     sh $v1, 0x12($sp)
    mult $v0, $s0
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x1000
    ori $a2, $zero, 0x1000
    lhu $t0, 0x14($sp)
    sra $v1, $v0, 31
    addiu $t0, $t0, -0x32
    mfhi $a3
    sra $a3, $a3, 5
    subu $a3, $a3, $v1
    sll $v1, $a3, 1
    addu $v1, $v1, $a3
    sll $v1, $v1, 3
    addu $v1, $v1, $a3
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $t0, $t0, $v0
    jal StartDustPuff
     sh $t0, 0x14($sp)
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_tifa 801B24A8 HitPictureTask
# WHAT IT DOES: Draws the picture of a hit, eight frames long.
# HOW: Turned to the camera and drawn a little nearer than it is, with the palette that is asked for. Beat Rush, the
#      somersault and the water kick use it.
# Entry: nothing; the running task has the place, the size in step.vx and the palette in valueD. Exit: the packet pointer moves
#        on.
.section .text.HitPictureTask, "ax", @progbits
.globl HitPictureTask
HitPictureTask:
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
    lui $s0, %hi(D_801F3B7C)
    addiu $s0, $s0, %lo(D_801F3B7C)
    ori $v0, $v0, 0x8000
    sh $v0, 0x0($s0)
    lhu $v0, 0x18($s1)
    nop
    sll $v0, $v0, 6
    lui $at, %hi(D_801F3B7E)
    sh $v0, %lo(D_801F3B7E)($at)
    lhu $a2, 0xC($s1)
    addiu $a0, $s1, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(tifa_next_packet)
    lw $a3, %lo(tifa_next_packet)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(tifa_next_packet)
    sw $v0, %lo(tifa_next_packet)($at)
    slti $v1, $v1, 0x7
    bne $v1, $zero, .L801B2550
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B2550:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2574
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B2574:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_tifa 801B258C SplashPictureTask
# WHAT IT DOES: Draws a splash, eight frames long.
# HOW: Turned to the camera and drawn a little nearer than it is, with the palette that is asked for. The water kick
#      and Meteodrive use it.
# Entry: nothing; the running task has the place, the size in step.vx and the palette in valueD. Exit: the packet pointer moves
#        on.
.section .text.SplashPictureTask, "ax", @progbits
.globl SplashPictureTask
SplashPictureTask:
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
    lui $s0, %hi(D_801F3B88)
    addiu $s0, $s0, %lo(D_801F3B88)
    ori $v0, $v0, 0x8000
    sh $v0, 0x0($s0)
    lhu $v0, 0x18($s1)
    nop
    sll $v0, $v0, 6
    lui $at, %hi(D_801F3B8A)
    sh $v0, %lo(D_801F3B8A)($at)
    lhu $a2, 0xC($s1)
    addiu $a0, $s1, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(tifa_next_packet)
    lw $a3, %lo(tifa_next_packet)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(tifa_next_packet)
    sw $v0, %lo(tifa_next_packet)($at)
    slti $v1, $v1, 0x7
    bne $v1, $zero, .L801B2634
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B2634:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2658
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B2658:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_tifa 801B2670 SplashLongPictureTask
# WHAT IT DOES: Draws the picture of a splash up to the frame in stepD. Nothing known starts it.
# HOW: Turned to the camera and drawn a little nearer than it is, with the palette that is asked for.
# Entry: nothing; the running task has the place, the size in step.vx and the palette in valueD. Exit: the packet pointer moves
#        on.
.section .text.SplashLongPictureTask, "ax", @progbits
.globl SplashLongPictureTask
SplashLongPictureTask:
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
    lui $s0, %hi(D_801F3B94)
    addiu $s0, $s0, %lo(D_801F3B94)
    ori $v0, $v0, 0x8000
    sh $v0, 0x0($s0)
    lhu $v0, 0x18($s1)
    nop
    sll $v0, $v0, 6
    lui $at, %hi(D_801F3B96)
    sh $v0, %lo(D_801F3B96)($at)
    lhu $a2, 0xC($s1)
    addiu $a0, $s1, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(tifa_next_packet)
    lw $a3, %lo(tifa_next_packet)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lh $a0, 0x1A($s1)
    lui $at, %hi(tifa_next_packet)
    sw $v0, %lo(tifa_next_packet)($at)
    slt $v1, $v1, $a0
    bne $v1, $zero, .L801B271C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B271C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2740
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B2740:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_tifa 801B2758 HitFlashTask
# WHAT IT DOES: Draws the flash of a hit.
# HOW: A flat model that is turned to the camera, in its own size for each of the five frames.
# Entry: nothing; the running task has the place, and the size in step.vx. Exit: the packet pointer moves on.
.section .text.HitFlashTask, "ax", @progbits
.globl HitFlashTask
HitFlashTask:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    lh $v1, 0xC($s0)
    sll $v0, $v0, 2
    lui $at, %hi(hit_flash_sizes)
    addiu $at, $at, %lo(hit_flash_sizes)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    mult $v1, $v0
    addiu $a0, $s0, 0x4
    mflo $a2
    sll $a1, $a2, 4
    sra $a1, $a1, 16
    sra $a2, $a2, 16
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(tifa_next_packet)
    lw $a3, %lo(tifa_next_packet)($a3)
    lui $v0, %hi(hit_flash_model)
    addiu $v0, $v0, %lo(hit_flash_model)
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
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s0)
    lui $at, %hi(tifa_next_packet)
    sw $v0, %lo(tifa_next_packet)($at)
    slti $v1, $v1, 0x4
    bne $v1, $zero, .L801B2834
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B2834:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2858
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B2858:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_tifa 801B286C HitShortFlashTask
# WHAT IT DOES: Draws a short flash.
# HOW: A flat model that is turned to the camera, in its own size for each of the three frames.
# Entry: nothing; the running task has the place, and the size in step.vx. Exit: the packet pointer moves on.
.section .text.HitShortFlashTask, "ax", @progbits
.globl HitShortFlashTask
HitShortFlashTask:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    lh $v1, 0xC($s0)
    sll $v0, $v0, 2
    lui $at, %hi(hit_short_flash_sizes)
    addiu $at, $at, %lo(hit_short_flash_sizes)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    mult $v1, $v0
    addiu $a0, $s0, 0x4
    mflo $a2
    sll $a1, $a2, 4
    sra $a1, $a1, 16
    sra $a2, $a2, 16
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(tifa_next_packet)
    lw $a3, %lo(tifa_next_packet)($a3)
    lui $v0, %hi(hit_flash_model)
    addiu $v0, $v0, %lo(hit_flash_model)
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
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s0)
    lui $at, %hi(tifa_next_packet)
    sw $v0, %lo(tifa_next_packet)($at)
    slti $v1, $v1, 0x2
    bne $v1, $zero, .L801B2948
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B2948:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B296C
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B296C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_tifa 801B2980 DrawWaterkickRingTask
# WHAT IT DOES: Draws a ring of light that faces the camera, grows ever slower and fades to black.
# HOW: The growth loses a quarter in each frame. It fades from the frame in stepD to the one in valueD, where it ends.
# Entry: nothing; the running task has the place, the size in step.vx and its growth in step.vy. Exit: the packet pointer
#        moves on.
.section .text.DrawWaterkickRingTask, "ax", @progbits
.globl DrawWaterkickRingTask
DrawWaterkickRingTask:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lhu $a2, 0xC($s0)
    addiu $a0, $s0, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lh $a1, 0x2($s0)
    lh $a0, 0x1A($s0)
    addu $s2, $v0, $zero
    slt $v0, $a1, $a0
    bne $v0, $zero, .L801B2A2C
     addu $s1, $zero, $zero
    lh $v0, 0x18($s0)
    ori $v1, $zero, 0x1000
    subu $v0, $v0, $a0
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B29FC
     nop
    break 7
.L801B29FC:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B2A14
     lui $at, 0x8000
    bne $v1, $at, .L801B2A14
     nop
    break 6
.L801B2A14:
    mflo $v1
    subu $v0, $a1, $a0
    mult $v1, $v0
    mflo $s1
    j .L801B2A30
     lui $v1, 0x78
.L801B2A2C:
    lui $v1, 0x78
.L801B2A30:
    ori $v1, $v1, 0x5858
    lui $v0, 0x28
    ori $v0, $v0, 0x202
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $v1, 0x10($sp)
    jal SetFarColor
     sw $v0, 0x18($sp)
    addiu $a0, $sp, 0x10
    addu $a1, $s1, $zero
    jal DpqColor
     addiu $a2, $sp, 0x14
    addiu $a0, $sp, 0x18
    addu $a1, $s1, $zero
    jal DpqColor
     addiu $a2, $sp, 0x1C
    lw $v0, 0x1C($s2)
    nop
    blez $v0, .L801B2A94
     lui $a0, 0x1F80
    lw $a2, 0x14($sp)
    lw $a3, 0x1C($sp)
    jal DrawTifaRing
     ori $a1, $zero, 0x20
.L801B2A94:
    lh $v0, 0x2($s0)
    lh $v1, 0x18($s0)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B2AB0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B2AB0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2AF4
     nop
    lhu $a1, 0x2($s0)
    lhu $v0, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $v1, 0xE($s0)
    addiu $a1, $a1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0xC($s0)
    sll $v0, $v1, 16
    sra $v0, $v0, 18
    subu $v1, $v1, $v0
    sh $v1, 0xE($s0)
    sh $a1, 0x2($s0)
.L801B2AF4:
    lw $ra, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_tifa 801B2B10 GroundWaveEvenTask
# WHAT IT DOES: Draws the wave that a blow sends over the ground: a ring that grows and then fades to black.
# HOW: A model, larger in each frame. The growth stays the same. It fades from the frame in stepD to the one in valueD, where it ends.
# Entry: nothing; the running task has the place, the size in step.vx and its growth in step.vy. Exit: the packet pointer
#        moves on.
.section .text.GroundWaveEvenTask, "ax", @progbits
.globl GroundWaveEvenTask
GroundWaveEvenTask:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s1, $v1, $v0
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0xC($s1)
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
    lui $v0, %hi(ground_wave_model)
    addiu $v0, $v0, %lo(ground_wave_model)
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
    lh $a1, 0x2($s1)
    lh $a0, 0x1A($s1)
    nop
    slt $v0, $a1, $a0
    bne $v0, $zero, .L801B2C54
     ori $v1, $zero, 0x1000
    lh $v0, 0x18($s1)
    nop
    subu $v0, $v0, $a0
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B2C24
     nop
    break 7
.L801B2C24:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B2C3C
     lui $at, 0x8000
    bne $v1, $at, .L801B2C3C
     nop
    break 6
.L801B2C3C:
    mflo $v1
    subu $v0, $a1, $a0
    mult $v1, $v0
    mflo $v0
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B2C54:
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(tifa_next_packet)
    lw $a3, %lo(tifa_next_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lh $a0, 0x18($s1)
    lui $at, %hi(tifa_next_packet)
    sw $v0, %lo(tifa_next_packet)($at)
    slt $v1, $v1, $a0
    bne $v1, $zero, .L801B2CA4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B2CA4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2CD4
     nop
    lhu $v0, 0xC($s1)
    lhu $v1, 0x2($s1)
    lhu $a0, 0xE($s1)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0xC($s1)
    sh $v1, 0x2($s1)
.L801B2CD4:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_tifa 801B2CEC GroundWaveSlowingTask
# WHAT IT DOES: Draws the wave that a blow sends over the ground: a ring that grows and then fades to black.
# HOW: A model, larger in each frame. The growth loses a part in each frame, one over step.pad. It fades from the frame in stepD to the
#      one in valueD, where it ends.
# Entry: nothing; the running task has the place, the size in step.vx and its growth in step.vy. Exit: the packet pointer
#        moves on.
.section .text.GroundWaveSlowingTask, "ax", @progbits
.globl GroundWaveSlowingTask
GroundWaveSlowingTask:
    addiu $sp, $sp, -0x60
    addiu $a0, $sp, 0x10
    sw $s0, 0x50($sp)
    addiu $s0, $sp, 0x18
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
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0xC($s1)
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
    lui $v0, %hi(ground_wave_model)
    addiu $v0, $v0, %lo(ground_wave_model)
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
    lh $a1, 0x2($s1)
    lh $a0, 0x1A($s1)
    nop
    slt $v0, $a1, $a0
    bne $v0, $zero, .L801B2E30
     ori $v1, $zero, 0x1000
    lh $v0, 0x18($s1)
    nop
    subu $v0, $v0, $a0
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B2E00
     nop
    break 7
.L801B2E00:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B2E18
     lui $at, 0x8000
    bne $v1, $at, .L801B2E18
     nop
    break 6
.L801B2E18:
    mflo $v1
    subu $v0, $a1, $a0
    mult $v1, $v0
    mflo $v0
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B2E30:
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(tifa_next_packet)
    lw $a3, %lo(tifa_next_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lh $a0, 0x18($s1)
    lui $at, %hi(tifa_next_packet)
    sw $v0, %lo(tifa_next_packet)($at)
    slt $v1, $v1, $a0
    bne $v1, $zero, .L801B2E80
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B2E80:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2EF0
     nop
    lh $a2, 0xE($s1)
    lh $a0, 0x12($s1)
    nop
    div $zero, $a2, $a0
    bne $a0, $zero, .L801B2EB0
     nop
    break 7
.L801B2EB0:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B2EC8
     lui $at, 0x8000
    bne $a2, $at, .L801B2EC8
     nop
    break 6
.L801B2EC8:
    mflo $a0
    lhu $v1, 0x2($s1)
    lhu $a1, 0xE($s1)
    lhu $v0, 0xC($s1)
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s1)
    addu $v0, $v0, $a1
    sh $v0, 0xC($s1)
    subu $a2, $a2, $a0
    sh $a2, 0xE($s1)
.L801B2EF0:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop
