# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_heart2 801B1518 PullTargetIntoHeartVortex
# WHAT IT DOES: Draws one actor into the vortex.
# HOW: Over 30 frames the actor gets smaller down to nothing and moves on by the step. Then its place and size are put back and its special
#      look ends.
# Entry: nothing; the running task holds the first place, the step, the first size in valueC and the actor in stepC. Exit: the actor's record.
.section .text.PullTargetIntoHeartVortex, "ax", @progbits
.globl PullTargetIntoHeartVortex
PullTargetIntoHeartVortex:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B178C
     addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x1E
    bne $v0, $zero, .L801B1620
     nop
    lh $a0, 0x16($s0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lwl $v1, 0x7($s0)
    lwr $v1, 0x4($s0)
    lwl $a0, 0xB($s0)
    lwr $a0, 0x8($s0)
    lui $at, %hi(D_80151A4F)
    addiu $at, $at, %lo(D_80151A4F)
    addu $at, $at, $v0
    swl $v1, 0x0($at)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    swr $v1, 0x0($at)
    lui $at, %hi(D_80151A53)
    addiu $at, $at, %lo(D_80151A53)
    addu $at, $at, $v0
    swl $a0, 0x0($at)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    swr $a0, 0x0($at)
    lh $a0, 0x16($s0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    lhu $v1, 0x14($s0)
    sll $v0, $v0, 2
    lui $at, %hi(D_801518EA)
    addiu $at, $at, %lo(D_801518EA)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lbu $a0, 0x16($s0)
    jal EndActorSpecialLook
     nop
    addiu $v0, $zero, -0x1
    j .L801B178C
     sh $v0, 0x0($s0)
.L801B1620:
    lh $a2, 0x14($s0)
    nop
    subu $v0, $zero, $a2
    mult $v0, $v1
    mflo $a1
    lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    mult $a1, $v0
    lh $a0, 0x16($s0)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    mfhi $v0
    addu $v0, $v0, $a1
    sra $v0, $v0, 4
    sra $a1, $a1, 31
    subu $v0, $v0, $a1
    addu $a2, $a2, $v0
    lui $at, %hi(D_801518EA)
    addiu $at, $at, %lo(D_801518EA)
    addu $at, $at, $v1
    sh $a2, 0x0($at)
    lh $a0, 0x16($s0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lhu $a0, 0xC($s0)
    nop
    addu $v1, $v1, $a0
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $a0, 0x16($s0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lhu $a0, 0xE($s0)
    nop
    addu $v1, $v1, $a0
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $a0, 0x16($s0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lhu $a0, 0x10($s0)
    nop
    addu $v1, $v1, $a0
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B178C:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
