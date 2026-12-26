# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_minimam 801B0074 DrawMiniStars
# WHAT IT DOES: Draws three stars.
# HOW: One picture for each frame, up to frame 7. While the battle is paused they are drawn but do not go on.
# Entry: nothing; the running task holds the number of the first star in valueD. Exit: the packet pointer moves on.
.section .text.DrawMiniStars, "ax", @progbits
.globl DrawMiniStars
DrawMiniStars:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lhu $v0, 0x2($s2)
    nop
    lui $at, %hi(D_801B48A8)
    sh $v0, %lo(D_801B48A8)($at)
    lh $v0, 0x18($s2)
    addu $s1, $zero, $zero
    sll $s0, $v0, 3
.L801B00BC:
    lui $a0, %hi(mini_stars)
    addiu $a0, $a0, %lo(mini_stars)
    addu $a0, $s0, $a0
    lui $at, %hi(D_801CC8BE)
    addiu $at, $at, %lo(D_801CC8BE)
    addu $at, $at, $s0
    lhu $a2, 0x0($at)
    addiu $s0, $s0, 0x8
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 18
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $a0, %hi(mini_star_request)
    addiu $a0, $a0, %lo(mini_star_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(mini_packet_pointer)
    lw $a3, %lo(mini_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(mini_packet_pointer)
    sw $v0, %lo(mini_packet_pointer)($at)
    slti $v0, $s0, 0xDE0
    bne $v0, $zero, .L801B012C
     addiu $s1, $s1, 0x1
    addu $s0, $zero, $zero
.L801B012C:
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801B00BC
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x7
    bne $v0, $zero, .L801B0150
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0150:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0174
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0174:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_minimam 801B0190 RunMini
# WHAT IT DOES: Runs the spell on one target.
# HOW: Three stars come in each of the frames 2 to 27, at random places around and over the target and of random size. All targets share one ring of
#      stars. Frame 28 shows what the spell does, with a sound, and the task ends after frame 35. Nothing happens while the battle is paused.
# Entry: nothing; the running task holds the place, half the width of the stars' space in step.vx and the whole in step.vy, its height in step.vz and
#        step.pad, the size in valueC and the target in valueD. Exit: the number of the next star.
.section .text.RunMini, "ax", @progbits
.globl RunMini
RunMini:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B03F0
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x2
    sltiu $v0, $v0, 0x1A
    beq $v0, $zero, .L801B0394
     nop
    lui $a0, %hi(DrawMiniStars)
    addiu $a0, $a0, %lo(DrawMiniStars)
    lui $s3, %hi(mini_next_star)
    lw $s3, %lo(mini_next_star)($s3)
    jal StartEffectTask
     addu $s4, $zero, $zero
    sll $v0, $v0, 5
    addu $v0, $v0, $s0
    sll $s2, $s3, 3
    sh $s3, 0x18($v0)
.L801B0210:
    jal func_80042BE0
     nop
    bgez $v0, .L801B0224
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0224:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    jal func_80042BE0
     addiu $s0, $s0, 0x800
    lh $v1, 0xE($s1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0250
     nop
    break 7
.L801B0250:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0268
     lui $at, 0x8000
    bne $v0, $at, .L801B0268
     nop
    break 6
.L801B0268:
    mfhi $a0
    lhu $v0, 0x4($s1)
    lhu $v1, 0xC($s1)
    addu $v0, $v0, $a0
    subu $v0, $v0, $v1
    lui $at, %hi(mini_stars)
    addiu $at, $at, %lo(mini_stars)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal func_80042BE0
     addiu $s3, $s3, 0x1
    lh $v1, 0x12($s1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B02AC
     nop
    break 7
.L801B02AC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B02C4
     lui $at, 0x8000
    bne $v0, $at, .L801B02C4
     nop
    break 6
.L801B02C4:
    mfhi $a0
    lhu $v0, 0x6($s1)
    lhu $v1, 0x10($s1)
    subu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lui $at, %hi(D_801CC8BA)
    addiu $at, $at, %lo(D_801CC8BA)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    lh $v1, 0xE($s1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0308
     nop
    break 7
.L801B0308:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0320
     lui $at, 0x8000
    bne $v0, $at, .L801B0320
     nop
    break 6
.L801B0320:
    mfhi $a0
    lhu $v0, 0x8($s1)
    lhu $v1, 0xC($s1)
    addu $v0, $v0, $a0
    subu $v0, $v0, $v1
    lui $at, %hi(D_801CC8BC)
    addiu $at, $at, %lo(D_801CC8BC)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lh $v0, 0x14($s1)
    nop
    mult $v0, $s0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801CC8BE)
    addiu $at, $at, %lo(D_801CC8BE)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    slti $v0, $s3, 0x1BC
    bne $v0, $zero, .L801B037C
     addiu $s2, $s2, 0x8
    addu $s2, $zero, $zero
    addu $s3, $zero, $zero
.L801B037C:
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x3
    bne $v0, $zero, .L801B0210
     nop
    lui $at, %hi(mini_next_star)
    sw $s3, %lo(mini_next_star)($at)
.L801B0394:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x1C
    bne $v1, $v0, .L801B03C8
     nop
    lh $a0, 0x18($s1)
    jal ShowTargetHit
     nop
    jal GetSoundPan
     addiu $a0, $s1, 0x4
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0xB1
.L801B03C8:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x23
    bne $v0, $zero, .L801B03E0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B03E0:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B03F0:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_minimam 801B0414 StartMiniOnTarget
# WHAT IT DOES: Starts the spell on one target.
# HOW: The stars' space is as wide as the target and a little more, up to a limit, and goes from the ground to twice the height of the target's
#      middle.
# Entry: the target. Exit: nothing.
.section .text.StartMiniOnTarget, "ax", @progbits
.globl StartMiniOnTarget
StartMiniOnTarget:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    lui $a0, %hi(RunMini)
    addiu $a0, $a0, %lo(RunMini)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    addu $a0, $s2, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    sll $v0, $s2, 1
    addu $v0, $v0, $s2
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $s2
    sll $s0, $s0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    addiu $v1, $v0, 0xE0
    slti $v0, $v1, 0x4F3
    bne $v0, $zero, .L801B04A8
     lui $v0, 0xF2B9
    ori $v1, $zero, 0x4F2
.L801B04A8:
    ori $v0, $v0, 0xD649
    sll $a0, $v1, 12
    mult $a0, $v0
    lhu $v0, 0x6($s1)
    sh $v1, 0xC($s1)
    sll $v1, $v1, 1
    sh $v1, 0xE($s1)
    sh $s2, 0x18($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    subu $v0, $zero, $v0
    sh $v0, 0x10($s1)
    sll $v0, $v0, 2
    sh $v0, 0x12($s1)
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 9
    sra $a0, $a0, 31
    subu $v0, $v0, $a0
    sh $v0, 0x14($s1)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_minimam 801B0514 StartMiniOnTargets
# WHAT IT DOES: Begins Mini.
# HOW: Starts the task that changes the packet buffer, loads the textures, starts the spell on every target, one frame apart, and plays the sound.
# Entry: the targets as bits, the attacker. Exit: the ring of stars begins at its first place.
.section .text.StartMiniOnTargets, "ax", @progbits
.globl StartMiniOnTargets
StartMiniOnTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(MiniPacketBufferTask)
    addiu $a0, $a0, %lo(MiniPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(mini_textures)
    addiu $a0, $a0, %lo(mini_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(mini_packet_task)
    sw $v0, %lo(mini_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartMiniOnTarget)
    addiu $a3, $a3, %lo(StartMiniOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x1
    lui $at, %hi(mini_next_star)
    sw $zero, %lo(mini_next_star)($at)
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x134
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
