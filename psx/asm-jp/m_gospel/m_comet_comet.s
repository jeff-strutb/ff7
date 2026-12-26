# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_gospel 801B3394 StartGreatGospelSparkles
# WHAT IT DOES: Starts the sparkles round one target.
# HOW: The task gets the target's number and the place of its middle.
# Entry: the target's number. Exit: nothing.
.section .text.StartGreatGospelSparkles, "ax", @progbits
.globl StartGreatGospelSparkles
StartGreatGospelSparkles:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(RunGreatGospelSparkles)
    addiu $a0, $a0, %lo(RunGreatGospelSparkles)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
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
    sh $a0, 0x0($v0)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $v0, 0x4
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
