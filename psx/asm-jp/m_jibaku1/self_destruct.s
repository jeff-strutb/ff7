# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_jibaku1 801B0128 RunJibaku1
# WHAT IT DOES: Runs the blast for one target.
# HOW: The target is hit at once. A burst starts in each of the first 10 frames, up to 500 to each side of the place, and the task ends in frame 20.
# Entry: nothing; the running task holds the place and the target. Exit: the bursts run as tasks.
.section .text.RunJibaku1, "ax", @progbits
.globl RunJibaku1
RunJibaku1:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0294
     addu $s2, $v0, $s1
    lhu $v0, 0x2($s2)
    nop
    sltiu $v0, $v0, 0xA
    beq $v0, $zero, .L801B0254
     nop
    lui $a0, %hi(DrawJibaku1Blast)
    addiu $a0, $a0, %lo(DrawJibaku1Blast)
    jal StartEffectTask
     nop
    sll $s0, $v0, 5
    jal func_80042BE0
     addu $s0, $s0, $s1
    lui $s1, 0x1062
    ori $s1, $s1, 0x4DD3
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lhu $a0, 0x4($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x1F4
    jal func_80042BE0
     sh $a0, 0x4($s0)
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lhu $a0, 0x6($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x1F4
    jal func_80042BE0
     sh $a0, 0x6($s0)
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lhu $a0, 0x8($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x1F4
    sh $a0, 0x8($s0)
.L801B0254:
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B0270
     nop
    lh $a0, 0x14($s2)
    jal ShowTargetHit
     nop
.L801B0270:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x14
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0294
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0294:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_jibaku1 801B02B0 StartJibaku1OnTarget
# WHAT IT DOES: Starts the blast for one target.
# HOW: It lies at the user's middle, not at the target.
# Entry: the target, the user. Exit: the running task.
.section .text.StartJibaku1OnTarget, "ax", @progbits
.globl StartJibaku1OnTarget
StartJibaku1OnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunJibaku1)
    addiu $a0, $a0, %lo(RunJibaku1)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    addu $a0, $s0, $zero
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    sh $s1, 0x14($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_jibaku1 801B0338 StartJibaku1Effect
# WHAT IT DOES: Starts the skill: its packets, its textures, one blast for each target four frames apart, and its sound.
# HOW: As said.
# Entry: the targets, one bit for each actor; the user. Exit: the running tasks.
.section .text.StartJibaku1Effect, "ax", @progbits
.globl StartJibaku1Effect
StartJibaku1Effect:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(Jibaku1PacketBufferTask)
    addiu $a0, $a0, %lo(Jibaku1PacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(jibaku1_textures)
    addiu $a0, $a0, %lo(jibaku1_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartJibaku1OnTarget)
    addiu $a3, $a3, %lo(StartJibaku1OnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x7C
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
