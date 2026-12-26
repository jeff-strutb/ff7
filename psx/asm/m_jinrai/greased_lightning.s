# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_jinrai 801B00E0 RunGreasedLightning
# WHAT IT DOES: Runs the two flashes at one target.
# HOW: A flash with its sound in the frames 22 and 55, another sound in frame 30. The hit comes with the second flash, and frame 70 is the end.
# Entry: nothing; the running task holds the target's middle in step. Exit: nothing.
.section .text.RunGreasedLightning, "ax", @progbits
.globl RunGreasedLightning
RunGreasedLightning:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B01CC
     addu $s0, $v0, $s1
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x16
    beq $v1, $v0, .L801B012C
     ori $v0, $zero, 0x37
    bne $v1, $v0, .L801B0178
     ori $v0, $zero, 0x1E
.L801B012C:
    lui $a0, %hi(UpdateGreasedLightningCut)
    addiu $a0, $a0, %lo(UpdateGreasedLightningCut)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0xC($s0)
    addu $v0, $v0, $s1
    sh $v1, 0x4($v0)
    lhu $v1, 0xE($s0)
    nop
    sh $v1, 0x6($v0)
    lhu $v1, 0x10($s0)
    ori $a0, $zero, 0x155
    sh $v1, 0x8($v0)
    lh $a1, 0x1E($s0)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x1E
.L801B0178:
    bne $v1, $v0, .L801B018C
     ori $a0, $zero, 0x30
    lh $a1, 0x1E($s0)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
.L801B018C:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x37
    bne $v1, $v0, .L801B01A8
     nop
    lh $a0, 0x1C($s0)
    jal ShowTargetHit
     nop
.L801B01A8:
    lhu $v0, 0x2($s0)
    ori $v1, $zero, 0x46
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B01CC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B01CC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_jinrai 801B01E4 StartGreasedLightningOnTarget
# WHAT IT DOES: Starts the flashes at one target.
# HOW: Their task starts with the middle of the attacker's body as its place and the middle of the target's body in step.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.StartGreasedLightningOnTarget, "ax", @progbits
.globl StartGreasedLightningOnTarget
StartGreasedLightningOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    lui $a0, %hi(RunGreasedLightning)
    addiu $a0, $a0, %lo(RunGreasedLightning)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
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
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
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
    sh $s2, 0x1E($s0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
