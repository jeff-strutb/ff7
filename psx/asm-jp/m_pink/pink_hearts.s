# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_pink 801B0C94 RunPinkHeartsEffect
# WHAT IT DOES: Runs the effect: starts each part at its frame and lights the screen in pink.
# HOW: The light comes in the first 16 frames and goes in the last ones. The stream of rings and the swirl start at once, turned to the
#      middle of the targets. At frame 48 a light starts at each target, at frame 80 the targets show that they are hit.
# Entry: nothing; the running task has the caster's place, and in step the middle of the targets. Exit: nothing; it ends after 110 frames.
.section .text.RunPinkHeartsEffect, "ax", @progbits
.globl RunPinkHeartsEffect
RunPinkHeartsEffect:
    addiu $sp, $sp, -0x30
    lui $a0, %hi(pink_screen_light)
    lh $a0, %lo(pink_screen_light)($a0)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addu $a1, $zero, $zero
    sw $s1, 0x1C($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s0, 0x18($sp)
    addu $a2, $a0, $zero
    sll $v0, $v0, 5
    jal AddScreenColour
     addu $s3, $v0, $s1
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B1010
     nop
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L801B0D1C
     nop
    lui $v0, %hi(pink_screen_light)
    lhu $v0, %lo(pink_screen_light)($v0)
    nop
    addiu $v0, $v0, 0x4
    lui $at, %hi(pink_screen_light)
    sh $v0, %lo(pink_screen_light)($at)
.L801B0D1C:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x5F
    bne $v0, $zero, .L801B0D48
     nop
    lui $v0, %hi(pink_screen_light)
    lhu $v0, %lo(pink_screen_light)($v0)
    nop
    addiu $v0, $v0, -0x4
    lui $at, %hi(pink_screen_light)
    sh $v0, %lo(pink_screen_light)($at)
.L801B0D48:
    lh $v0, 0x2($s3)
    nop
    bne $v0, $zero, .L801B0ED8
     nop
    lh $v1, 0xC($s3)
    lh $a0, 0x4($s3)
    lh $v0, 0x10($s3)
    lh $a1, 0x8($s3)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    lui $a0, %hi(RunPinkRings)
    addiu $a0, $a0, %lo(RunPinkRings)
    jal StartEffectTask
     addu $s0, $v0, $zero
    sll $v0, $v0, 5
    lhu $v1, 0x4($s3)
    addu $s2, $v0, $s1
    sh $v1, 0x4($s2)
    lhu $v0, 0x6($s3)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s3)
    lui $a0, 0x6666
    sh $v0, 0x8($s2)
    lh $v1, 0xC($s3)
    lh $v0, 0x4($s3)
    ori $a0, $a0, 0x6667
    subu $v1, $v1, $v0
    mult $v1, $a0
    sh $zero, 0xE($s2)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0xC($s2)
    lh $v1, 0x10($s3)
    lh $v0, 0x8($s3)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    sh $zero, 0x1A($s2)
    lui $a0, %hi(DrawPinkSwirl)
    addiu $a0, $a0, %lo(DrawPinkSwirl)
    addu $v0, $s0, $zero
    sra $v1, $v1, 31
    sh $v0, 0x14($s2)
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    jal StartEffectTask
     sh $v0, 0x10($s2)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s3)
    addu $s2, $v0, $s1
    sh $v1, 0x4($s2)
    lhu $v0, 0x6($s3)
    addiu $s0, $s0, -0x400
    sh $v0, 0x6($s2)
    lhu $v1, 0x8($s3)
    ori $v0, $zero, 0x400
    sh $v0, 0x10($s2)
    sh $s0, 0xE($s2)
    sh $v1, 0x8($s2)
    lhu $v1, 0xC($s3)
    lhu $v0, 0x4($s3)
    nop
    subu $v1, $v1, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x10($sp)
    lhu $v1, 0x10($s3)
    lhu $v0, 0x8($s3)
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
.L801B0ED8:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x30
    bne $v1, $v0, .L801B0F90
     ori $v0, $zero, 0x50
    addu $s1, $zero, $zero
.L801B0EEC:
    lui $v1, %hi(pink_hearts_targets)
    lh $v1, %lo(pink_hearts_targets)($v1)
    sll $v0, $s1, 16
    sra $s0, $v0, 16
    srav $v1, $v1, $s0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B0F64
     addiu $v0, $s1, 0x1
    lui $a0, %hi(DrawPinkTargetLight)
    addiu $a0, $a0, %lo(DrawPinkTargetLight)
    jal StartEffectTask
     nop
    lui $s2, %hi(D_80162D78)
    addiu $s2, $s2, %lo(D_80162D78)
    addu $a0, $s0, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $a1, $v1, 5
    subu $a1, $a1, $v1
    sll $a1, $a1, 3
    subu $a1, $a1, $a0
    sll $a1, $a1, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $a1
    lbu $a1, 0x0($at)
    sll $v0, $v0, 5
    jal GetActorBonePosition
     addu $a2, $v0, $s2
    addiu $v0, $s1, 0x1
.L801B0F64:
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0EEC
     ori $a0, $zero, 0x19B
    addiu $a1, $zero, -0x1
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x50
.L801B0F90:
    bne $v1, $v0, .L801B0FE0
     nop
    addu $s1, $zero, $zero
.L801B0F9C:
    lui $v1, %hi(pink_hearts_targets)
    lh $v1, %lo(pink_hearts_targets)($v1)
    sll $v0, $s1, 16
    sra $a0, $v0, 16
    srav $v1, $v1, $a0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B0FC8
     addiu $v0, $s1, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s1, 0x1
.L801B0FC8:
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0F9C
     nop
.L801B0FE0:
    lhu $v0, 0x2($s3)
    ori $v1, $zero, 0x6E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1010
     ori $v0, $zero, 0x1
    lui $at, %hi(pink_hearts_done)
    sh $v0, %lo(pink_hearts_done)($at)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B1010:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_pink 801B11D4 StartPinkHeartsTask
# WHAT IT DOES: Starts the effect with the pink hearts.
# HOW: Starts the task that gives the program its own packet memory, brings in the textures, starts the task that runs the effect with the
#      caster's place and the middle of the targets, and marks all rings and hearts as free.
# Entry: a bit for each target, the caster. Exit: nothing.
.section .text.StartPinkHeartsTask, "ax", @progbits
.globl StartPinkHeartsTask
StartPinkHeartsTask:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    lui $a0, %hi(PinkHeartsPacketBufferTask)
    addiu $a0, $a0, %lo(PinkHeartsPacketBufferTask)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    lui $a0, %hi(pink_hearts_textures)
    addiu $a0, $a0, %lo(pink_hearts_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(RunPinkHeartsEffect)
    addiu $a0, $a0, %lo(RunPinkHeartsEffect)
    lui $at, %hi(pink_hearts_targets)
    sh $s1, %lo(pink_hearts_targets)($at)
    jal StartEffectTask
     nop
    addu $a0, $s2, $zero
    sll $a1, $s2, 1
    addu $a1, $a1, $s2
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $s2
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
    jal GetTargetsCentre
     addiu $a1, $s0, 0xC
    addu $v1, $zero, $zero
    sll $v0, $v1, 16
.L801B1288:
    sra $v0, $v0, 13
    lui $at, %hi(pink_rings)
    addiu $at, $at, %lo(pink_rings)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $v0, $v1, 0x1
    addu $v1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC8
    bne $v0, $zero, .L801B1288
     sll $v0, $v1, 16
    jal StartPinkParticles
     nop
    ori $a0, $zero, 0x11F
    addu $a1, $s2, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
