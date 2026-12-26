# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_bio 801B0000 RunBioFume
# WHAT IT DOES: Draws one cloud of fumes and lets it rise.
# HOW: Seven pictures follow one another. The cloud stays bright for 10 frames, gets dark in 10 more and ends. While the battle is paused it is drawn
#      but does not move.
# Entry: nothing; the running task holds the place, the size and the speed. Exit: the packet pointer moves on.
.section .text.RunBioFume, "ax", @progbits
.globl RunBioFume
RunBioFume:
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
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B0050
     lui $v0, 0x2C80
    ori $v0, $v0, 0x8080
    lui $at, %hi(D_801B7874)
    sw $v0, %lo(D_801B7874)($at)
    j .L801B00BC
     lui $v0, 0x9249
.L801B0050:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B00B0
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    subu $v1, $zero, $v1
    mult $v1, $v0
    ori $v0, $zero, 0x2E
    sra $v1, $v1, 31
    lui $at, %hi(D_801B7877)
    sb $v0, %lo(D_801B7877)($at)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x80
    lui $at, %hi(D_801B7876)
    sb $v0, %lo(D_801B7876)($at)
    lui $at, %hi(D_801B7875)
    sb $v0, %lo(D_801B7875)($at)
    lui $at, %hi(D_801B7874)
    sb $v0, %lo(D_801B7874)($at)
    j .L801B00BC
     lui $v0, 0x9249
.L801B00B0:
    addiu $v0, $zero, -0x1
    j .L801B0160
     sh $v0, 0x0($s1)
.L801B00BC:
    lhu $v1, 0x2($s1)
    ori $v0, $v0, 0x2493
    sll $v1, $v1, 16
    sra $a1, $v1, 16
    mult $a1, $v0
    addiu $a0, $s1, 0x8
    lui $s0, %hi(D_801B7878)
    addiu $s0, $s0, %lo(D_801B7878)
    sra $v1, $v1, 31
    mfhi $v0
    addu $v0, $v0, $a1
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    subu $a1, $a1, $v1
    sh $a1, 0x0($s0)
    lh $a1, 0x10($s1)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(bio_packet_pointer)
    lw $a3, %lo(bio_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(bio_packet_pointer)
    sw $v0, %lo(bio_packet_pointer)($at)
    bne $v1, $zero, .L801B0160
     nop
    lhu $v0, 0x2($s1)
    lhu $v1, 0xA($s1)
    lhu $a0, 0x12($s1)
    addiu $v0, $v0, 0x1
    subu $v1, $v1, $a0
    sh $v0, 0x2($s1)
    sh $v1, 0xA($s1)
.L801B0160:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_bio 801B0178 RunBioBubble
# WHAT IT DOES: Draws one bubble that bursts.
# HOW: It stays in its place and shows a new picture in each of its 6 frames. While the battle is paused it is drawn but does not go on.
# Entry: nothing; the running task holds the place and the size. Exit: the packet pointer moves on.
.section .text.RunBioBubble, "ax", @progbits
.globl RunBioBubble
RunBioBubble:
    addiu $sp, $sp, -0x20
    addu $a2, $zero, $zero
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
    lui $s0, %hi(D_801B7884)
    addiu $s0, $s0, %lo(D_801B7884)
    sh $v0, 0x0($s0)
    lh $a1, 0x10($s1)
    jal PlaceScaledBillboard
     addiu $a0, $s1, 0x8
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(bio_packet_pointer)
    lw $a3, %lo(bio_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(bio_packet_pointer)
    sw $v0, %lo(bio_packet_pointer)($at)
    bne $v1, $zero, .L801B0220
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L801B0220
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0220:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_bio 801B0238 RunBioEffect
# WHAT IT DOES: Runs Bio on one target frame by frame.
# HOW: For 15 frames every fourth one starts a cloud on the ground, up to 500 from the target, and every second one a bubble up to 400 from its
#      middle. Frame 15 tells the battle of the hit and ends the task. Nothing happens while the battle is paused.
# Entry: nothing; the running task holds the target and its middle. Exit: nothing.
.section .text.RunBioEffect, "ax", @progbits
.globl RunBioEffect
RunBioEffect:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0534
     addu $s1, $v0, $s3
    lhu $v0, 0x2($s1)
    nop
    sltiu $v0, $v0, 0xF
    beq $v0, $zero, .L801B04F4
     nop
    lhu $v0, 0x2($s1)
    nop
    andi $v0, $v0, 0x3
    bne $v0, $zero, .L801B03B8
     nop
    lui $a0, %hi(RunBioFume)
    addiu $a0, $a0, %lo(RunBioFume)
    jal StartEffectTask
     lui $s0, 0x1062
    sll $v0, $v0, 5
    jal func_80042BE0
     addu $s2, $v0, $s3
    ori $s0, $s0, 0x4DD3
    mult $v0, $s0
    lhu $a1, 0x8($s1)
    sra $v1, $v0, 31
    sh $zero, 0xA($s2)
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x8($s2)
    mult $v0, $s0
    lhu $a1, 0xC($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0xC($s2)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1000
    jal func_80042BE0
     sh $v0, 0x10($s2)
    lui $v1, 0xB60B
    ori $v1, $v1, 0x60B7
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x3C
    sh $v0, 0x12($s2)
.L801B03B8:
    lhu $v0, 0x2($s1)
    nop
    sltiu $v0, $v0, 0xF
    beq $v0, $zero, .L801B04F4
     nop
    lhu $v0, 0x2($s1)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B04F4
     nop
    lui $a0, %hi(RunBioBubble)
    addiu $a0, $a0, %lo(RunBioBubble)
    jal StartEffectTask
     lui $s0, 0x51EB
    sll $v0, $v0, 5
    jal func_80042BE0
     addu $s2, $v0, $s3
    ori $s0, $s0, 0x851F
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    lhu $a0, 0x8($s1)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x190
    jal func_80042BE0
     sh $a0, 0x8($s2)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    lhu $a0, 0xA($s1)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x190
    jal func_80042BE0
     sh $a0, 0xA($s2)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    lhu $a0, 0xC($s1)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x190
    jal func_80042BE0
     sh $a0, 0xC($s2)
    lui $v1, 0x38E3
    ori $v1, $v1, 0x8E39
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x700
    sh $v0, 0x10($s2)
.L801B04F4:
    lh $s0, 0x2($s1)
    ori $v0, $zero, 0xF
    bne $s0, $v0, .L801B0524
     nop
    lh $a0, 0x4($s1)
    jal ShowTargetHit
     nop
    lh $v0, 0x2($s1)
    nop
    bne $v0, $s0, .L801B0524
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0524:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0534:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_bio 801B0554 StartBioOnTarget
# WHAT IT DOES: Starts Bio on one target.
# HOW: The task takes the target's middle.
# Entry: the target, the number of the action. Exit: nothing.
.section .text.StartBioOnTarget, "ax", @progbits
.globl StartBioOnTarget
StartBioOnTarget:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(RunBioEffect)
    addiu $a0, $a0, %lo(RunBioEffect)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    addu $a0, $s0, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    sh $a0, 0x4($v0)
    sh $s1, 0x6($v0)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $v0, 0x8
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_bio 801B0640 StartBioEffect
# WHAT IT DOES: The way into the program: starts Bio.
# HOW: Loads the textures, starts the task for the drawing memory, starts all targets in the same frame, and plays the sound from their direction.
# Entry: the targets as bits, the number of the action. Exit: nothing.
.section .text.StartBioEffect, "ax", @progbits
.globl StartBioEffect
StartBioEffect:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    lui $a0, %hi(bio_textures)
    addiu $a0, $a0, %lo(bio_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(BioPacketBufferTask)
    addiu $a0, $a0, %lo(BioPacketBufferTask)
    jal StartEffectTask
     nop
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    lui $a3, %hi(StartBioOnTarget)
    addiu $a3, $a3, %lo(StartBioOnTarget)
    jal ForEachTarget
     addu $a2, $zero, $zero
    jal GetTargetsSoundPan
     addu $a0, $s1, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x3F
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
