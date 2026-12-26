# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_q_shu 801B0C5C RunAbsorbing
# WHAT IT DOES: Runs the attack on one target.
# HOW: It sends the thing off at once, from above the attacker to a place above the target, in 20 steps. At frame 90 the target is hit and the
#      attacker sounds. Round that time four sparks a frame appear near random parts of the attacker. It ends at frame 110.
# Entry: nothing; the running task holds the attacker's middle in place, the target's in step, and both numbers. Exit: nothing.
.section .text.RunAbsorbing, "ax", @progbits
.globl RunAbsorbing
RunAbsorbing:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0F3C
     addu $s1, $v0, $s0
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B0D5C
     nop
    lui $a0, %hi(DrawAbsorbingModel)
    addiu $a0, $a0, %lo(DrawAbsorbingModel)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $s0, $v0, $s0
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s1)
    nop
    addiu $v0, $v0, -0x190
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s1)
    lui $a0, 0x6666
    sh $v0, 0x8($s0)
    lh $v1, 0xC($s1)
    lh $v0, 0x4($s0)
    ori $a0, $a0, 0x6667
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    lh $v0, 0x6($s0)
    lh $v1, 0xE($s1)
    addiu $v0, $v0, 0x320
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0xE($s0)
    lh $v1, 0x10($s1)
    lh $v0, 0x8($s0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0x10($s0)
.L801B0D5C:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x5A
    bne $v1, $v0, .L801B0D88
     nop
    lh $a0, 0x1C($s1)
    jal ShowTargetHit
     nop
    ori $a0, $zero, 0x1F
    lh $a1, 0x1E($s1)
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B0D88:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x57
    sltiu $v0, $v0, 0xF
    beq $v0, $zero, .L801B0F18
     nop
    addu $s3, $zero, $zero
    lui $s2, 0x1B4E
    ori $s2, $s2, 0x81B5
.L801B0DAC:
    lui $a0, %hi(DrawAbsorbingAttackerSpark)
    addiu $a0, $a0, %lo(DrawAbsorbingAttackerSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $v0, $v1
    lh $a0, 0x1E($s1)
    nop
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $v1
    lh $v1, 0x0($at)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0E18
     nop
    break 7
.L801B0E18:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0E30
     lui $at, 0x8000
    bne $v0, $at, .L801B0E30
     nop
    break 6
.L801B0E30:
    mfhi $a1
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    jal func_80042DA8
     nop
    mult $v0, $s2
    lhu $a1, 0x4($s0)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x12C
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x4($s0)
    mult $v0, $s2
    lhu $a1, 0x6($s0)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x12C
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x6($s0)
    mult $v0, $s2
    addiu $a1, $s3, 0x1
    addu $s3, $a1, $zero
    sra $a0, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    lhu $a2, 0x8($s0)
    slti $a1, $a1, 0x4
    addiu $a2, $a2, -0x12C
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    bne $a1, $zero, .L801B0DAC
     sh $a2, 0x8($s0)
.L801B0F18:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x6E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0F3C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0F3C:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
