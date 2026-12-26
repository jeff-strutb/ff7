# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_brizag 801B303C SetUpIce3
# WHAT IT DOES: Starts the spell's course and prepares the pieces of the block of ice for it.
# HOW: Counts the targets. A single one gets the shards at the middle of its body, with a size from its radius, and a block that melts. For several
#      the ribbons start at their middle, 0x500 above the ground, and the block will burst. The task ends at once.
# Entry: nothing; the targets are in the effect's global. Exit: the pieces, and for several targets their middle.
.section .text.SetUpIce3, "ax", @progbits
.globl SetUpIce3
SetUpIce3:
    addiu $sp, $sp, -0x20
    addu $v1, $zero, $zero
    addu $a0, $zero, $zero
    lui $a2, %hi(ice3_targets)
    lw $a2, %lo(ice3_targets)($a2)
    ori $a1, $zero, 0x1
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sllv $v0, $a1, $v1
.L801B3068:
    and $v0, $v0, $a2
    beq $v0, $zero, .L801B3084
     nop
    addiu $a0, $a0, 0x1
    bne $a0, $a1, .L801B3084
     nop
    addu $s2, $v1, $zero
.L801B3084:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B3068
     sllv $v0, $a1, $v1
    addiu $v1, $zero, -0x1
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $v0, %hi(ice3_block_model)
    addiu $v0, $v0, %lo(ice3_block_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0xA
    lui $at, %hi(D_1F800014)
    sw $v0, %lo(D_1F800014)($at)
    ori $v0, $zero, 0xC
    lui $at, %hi(D_1F800018)
    sw $v0, %lo(D_1F800018)($at)
    ori $v0, $zero, 0x1
    bne $a0, $v0, .L801B31A4
     nop
    lui $a0, %hi(RunIce3Shards)
    addiu $a0, $a0, %lo(RunIce3Shards)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    addu $a0, $s2, $zero
    sll $v0, $s2, 1
    addu $v0, $v0, $a0
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $a0
    sll $s0, $s0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x100
    sh $v0, 0x10($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x66D
    bne $v0, $zero, .L801B3178
     lui $a0, 0x1F80
    ori $v0, $zero, 0x66C
    sh $v0, 0x10($s1)
.L801B3178:
    sh $zero, 0x1A($s1)
    jal SetUpIce3Melt
     sh $zero, 0x18($s1)
    lui $a0, %hi(ice3_targets)
    lw $a0, %lo(ice3_targets)($a0)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    j .L801B3228
     ori $a2, $zero, 0x79
.L801B31A4:
    lui $a0, %hi(RunIce3Ribbons)
    addiu $a0, $a0, %lo(RunIce3Ribbons)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    lui $a0, %hi(ice3_targets)
    lw $a0, %lo(ice3_targets)($a0)
    jal GetTargetsCentre
     addiu $a1, $s1, 0x4
    addiu $v0, $zero, -0x500
    sh $v0, 0x6($s1)
    ori $v0, $zero, 0x700
    sh $v0, 0x10($s1)
    lui $a1, %hi(ice3_targets_middle)
    addiu $a1, $a1, %lo(ice3_targets_middle)
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    swl $v1, 0x7($a1)
    swr $v1, 0x4($a1)
    jal SetUpIce3Burst
     lui $a0, 0x1F80
    lui $a0, %hi(ice3_targets)
    lw $a0, %lo(ice3_targets)($a0)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x29
    addu $a1, $v0, $zero
    ori $a2, $zero, 0xA3
.L801B3228:
    jal PlayEffectSound
     nop
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
