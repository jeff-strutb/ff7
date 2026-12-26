# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_awa 801B0CB4 RunFoamJet
# WHAT IT DOES: Runs the foam against one target.
# HOW: The first frame starts the stream and its swirl, turned to the target and as long as the way there. From frame 21 to 39 splashes
#      start round the target. Frame 30 starts the bubble of water and turns the stage dark blue; the hit comes in
#      frame 60, and frame 70 gives the stage its light back.
# Entry: nothing; the running task holds the start in place and the target's middle in step. Exit: nothing.
.section .text.RunFoamJet, "ax", @progbits
.globl RunFoamJet
RunFoamJet:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x30
    sw $s3, 0x24($sp)
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1048
     addu $s1, $v0, $s3
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B0E80
     nop
    lh $v1, 0xC($s1)
    lh $a0, 0x4($s1)
    lh $v0, 0x10($s1)
    lh $a1, 0x8($s1)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    lui $a0, %hi(RunFoamBubbles)
    addiu $a0, $a0, %lo(RunFoamBubbles)
    jal StartEffectTask
     addu $s0, $v0, $zero
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $s2, $v0, $s3
    sh $v1, 0x4($s2)
    lhu $v0, 0x6($s1)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s1)
    lui $a0, 0x6666
    sh $v0, 0x8($s2)
    lh $v1, 0xC($s1)
    lh $v0, 0x4($s1)
    ori $a0, $a0, 0x6667
    subu $v1, $v1, $v0
    mult $v1, $a0
    sh $zero, 0xE($s2)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0xC($s2)
    lh $v1, 0x10($s1)
    lh $v0, 0x8($s1)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    sh $zero, 0x1A($s2)
    lui $a0, %hi(DrawFoamSwirl)
    addiu $a0, $a0, %lo(DrawFoamSwirl)
    addu $v0, $s0, $zero
    sra $v1, $v1, 31
    sh $v0, 0x14($s2)
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    jal StartEffectTask
     sh $v0, 0x10($s2)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $s2, $v0, $s3
    sh $v1, 0x4($s2)
    lhu $v0, 0x6($s1)
    addiu $s0, $s0, -0x400
    sh $v0, 0x6($s2)
    lhu $v1, 0x8($s1)
    ori $v0, $zero, 0x400
    sh $v0, 0x10($s2)
    sh $s0, 0xE($s2)
    sh $v1, 0x8($s2)
    lhu $v1, 0xC($s1)
    lhu $v0, 0x4($s1)
    nop
    subu $v1, $v1, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x10($sp)
    lhu $v1, 0x10($s1)
    lhu $v0, 0x8($s1)
    nop
    subu $v1, $v1, $v0
    mflo $a1
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x14($sp)
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    lui $a0, 0x5D9F
    ori $a0, $a0, 0x7391
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 8
    mult $v1, $a0
    sra $v1, $v1, 31
    sh $zero, 0x1A($s2)
    mfhi $v0
    sra $v0, $v0, 10
    subu $v0, $v0, $v1
    sh $v0, 0x18($s2)
.L801B0E80:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x3C
    bne $v1, $v0, .L801B0EA4
     ori $v0, $zero, 0x1E
    lh $a0, 0x1C($s1)
    jal ShowTargetHit
     nop
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x1E
.L801B0EA4:
    bne $v1, $v0, .L801B0F0C
     nop
    lui $a0, %hi(RunFoamWaterBubble)
    addiu $a0, $a0, %lo(RunFoamWaterBubble)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0xC($s1)
    addu $s2, $v0, $s3
    sh $v1, 0x4($s2)
    lhu $v0, 0xE($s1)
    ori $a0, $zero, 0x1000
    sh $v0, 0x6($s2)
    lhu $v0, 0x10($s1)
    sh $zero, 0x18($s2)
    sh $zero, 0x16($s2)
    sh $v0, 0x8($s2)
    ori $v0, $zero, 0x20
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_blue)
    sb $v0, %lo(stage_colour_blue)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
.L801B0F0C:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x15
    sltiu $v0, $v0, 0x13
    beq $v0, $zero, .L801B1018
     nop
    lui $a0, %hi(DrawFoamSplash)
    addiu $a0, $a0, %lo(DrawFoamSplash)
    jal StartEffectTask
     lui $s0, 0x5D9F
    sll $v0, $v0, 5
    jal func_80042BE0
     addu $s2, $v0, $s3
    ori $s0, $s0, 0x7391
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    lhu $a0, 0xC($s1)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x2BC
    jal func_80042BE0
     sh $a0, 0x4($s2)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    lhu $a0, 0xE($s1)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x2BC
    jal func_80042BE0
     sh $a0, 0x6($s2)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    lhu $a0, 0x10($s1)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x2BC
    sh $a0, 0x8($s2)
.L801B1018:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x46
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1048
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1048:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_awa 801B1068 StartFoamJetOnTarget
# WHAT IT DOES: Starts the foam at one target.
# HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.StartFoamJetOnTarget, "ax", @progbits
.globl StartFoamJetOnTarget
StartFoamJetOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunFoamJet)
    addiu $a0, $a0, %lo(RunFoamJet)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    addu $a0, $s0, $zero
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(D_80151D13)
    addiu $at, $at, %lo(D_80151D13)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s1, $zero
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0xC
    sh $s1, 0x1C($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_awa 801B1128 StartFoamJet
# WHAT IT DOES: Starts the foam.
# HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, starts one attack for each target with four
#      frames between them, plays the sound and frees all bubbles.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartFoamJet, "ax", @progbits
.globl StartFoamJet
StartFoamJet:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(FoamJetPacketBufferTask)
    addiu $a0, $a0, %lo(FoamJetPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(foam_textures)
    addiu $a0, $a0, %lo(foam_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartFoamJetOnTarget)
    addiu $a3, $a3, %lo(StartFoamJetOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x11F
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    addu $v1, $zero, $zero
    sll $v0, $v1, 16
.L801B1194:
    sra $v0, $v0, 13
    lui $at, %hi(foam_bubbles)
    addiu $at, $at, %lo(foam_bubbles)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $v0, $v1, 0x1
    addu $v1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC8
    bne $v0, $zero, .L801B1194
     sll $v0, $v1, 16
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
