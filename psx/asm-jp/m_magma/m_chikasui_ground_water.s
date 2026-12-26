# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_magma 801B008C TakeMagmaDrop
# WHAT IT DOES: Finds a free place for a drop and marks it as used.
# HOW: Goes through the table from the front.
# Entry: nothing. Exit: the drop, not fading yet, or NULL when all are used.
.section .text.TakeMagmaDrop, "ax", @progbits
.globl TakeMagmaDrop
TakeMagmaDrop:
    addu $a0, $zero, $zero
    ori $a2, $zero, 0x1
    lui $a1, %hi(magma_drops)
    addiu $a1, $a1, %lo(magma_drops)
    sll $v0, $a0, 16
.L801B00A0:
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $at, %hi(magma_drops)
    addiu $at, $at, %lo(magma_drops)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L801B00F4
     addiu $v0, $a0, 0x1
    lui $at, %hi(magma_drops)
    addiu $at, $at, %lo(magma_drops)
    addu $at, $at, $v1
    sh $a2, 0x0($at)
    lui $at, %hi(D_801C8D9E)
    addiu $at, $at, %lo(D_801C8D9E)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    j .L801B0110
     addu $v0, $v1, $a1
.L801B00F4:
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x12C
    bne $v0, $zero, .L801B00A0
     sll $v0, $a0, 16
    addu $v0, $zero, $zero
.L801B0110:
    jr $ra
     nop

# @routine m_magma 801B071C StartMagmaOnTarget
# WHAT IT DOES: Starts the attack against one target.
# HOW: Keeps the place of the attacker's part for the fountain, and the target's middle in the task's step.
# Entry: the target, the attacker. Exit: nothing.
.section .text.StartMagmaOnTarget, "ax", @progbits
.globl StartMagmaOnTarget
StartMagmaOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunMagma)
    addiu $a0, $a0, %lo(RunMagma)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    addu $a0, $s0, $zero
    lui $a2, %hi(magma_fountain_place)
    addiu $a2, $a2, %lo(magma_fountain_place)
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
    lui $at, %hi(D_80151D14)
    addiu $at, $at, %lo(D_80151D14)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $s0, $s0, $v0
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
    sh $s1, 0x18($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
