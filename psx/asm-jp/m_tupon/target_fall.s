# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tupon 801B550C DropTyphonTarget
# WHAT IT DOES: Lets a target fall into the sky.
# HOW: It falls faster and faster until its edge strikes. There is a ring of smoke each time. The first time it bounces, the second time it is
#      hit and the task ends.
# Entry: nothing; the running task has the actor in its state and the speed in its step. Exit: the actor's height.
.section .text.DropTyphonTarget, "ax", @progbits
.globl DropTyphonTarget
DropTyphonTarget:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B5734
     addu $s3, $v0, $v1
    lhu $a1, 0xE($s3)
    lh $a0, 0x0($s3)
    addiu $a1, $a1, -0x32
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(battleModels)
    addiu $v1, $v1, %lo(battleModels)
    addu $s2, $v0, $v1
    sh $a1, 0xE($s3)
    lhu $v0, 0x16A($s2)
    lh $v1, 0x12($s2)
    addu $v0, $v0, $a1
    sh $v0, 0x16A($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $v1
    slti $v0, $v0, -0x4E1F
    beq $v0, $zero, .L801B5734
     addu $a0, $v1, $zero
    addiu $v0, $a0, -0x4E20
    sh $v0, 0x16A($s2)
    addu $s5, $zero, $zero
    addu $s4, $zero, $zero
.L801B55C0:
    lui $a0, %hi(DrawTyphonTargetSmoke)
    addiu $a0, $a0, %lo(DrawTyphonTargetSmoke)
    jal TakeTyphonPiece
     addiu $s5, $s5, 0x1
    jal func_80042BE0
     addu $s1, $v0, $zero
    lui $v1, 0xA00A
    ori $v1, $v1, 0xA1
    addu $s0, $v0, $zero
    mult $s0, $v1
    sra $v0, $s0, 31
    mfhi $v1
    addu $v1, $v1, $s0
    sra $v1, $v1, 9
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v1, $v0, 6
    subu $v1, $v1, $v0
    subu $s0, $s0, $v1
    addu $s0, $s4, $s0
    jal rsin
     addu $a0, $s0, $zero
    lh $v1, 0x12($s2)
    nop
    mult $v1, $v0
    addu $a0, $s0, $zero
    lhu $v1, 0x168($s2)
    addiu $v0, $zero, -0x4E20
    sh $v0, 0x6($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x4($s1)
    lh $v1, 0x12($s2)
    nop
    mult $v1, $v0
    lhu $v1, 0x16C($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042BE0
     sh $v1, 0x8($s1)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 13
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 12
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x3000
    sh $v0, 0x18($s1)
    slti $v0, $s5, 0x5
    bne $v0, $zero, .L801B55C0
     addiu $s4, $s4, 0x333
    lh $v0, 0x2($s3)
    nop
    bne $v0, $zero, .L801B5720
     nop
    jal func_80042BE0
     nop
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    lhu $v1, 0x2($s3)
    nop
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s3)
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xC8
    j .L801B5734
     sh $v0, 0xE($s3)
.L801B5720:
    lh $a0, 0x0($s3)
    jal ShowTargetHit
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B5734:
    lw $ra, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_tupon 801B575C StartTyphonTargetFall
# WHAT IT DOES: Starts the fall of one target.
# HOW: Starts a task that has the actor in its state, with a falling speed of 0.
# Entry: the actor. Exit: nothing; the fall runs as a task.
.section .text.StartTyphonTargetFall, "ax", @progbits
.globl StartTyphonTargetFall
StartTyphonTargetFall:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(DropTyphonTarget)
    addiu $a0, $a0, %lo(DropTyphonTarget)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sh $s0, 0x0($v0)
    sh $zero, 0xE($v0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
