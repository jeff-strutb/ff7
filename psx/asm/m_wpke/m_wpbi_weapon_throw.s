# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wpke 801B0C88 BeginCaitSithWeaponFlight
# WHAT IT DOES: First step of the throw: takes the places of thrower and target and starts the task for the way the weapon flies.
# HOW: Both places are the body parts that effects are aimed at. The turn of the thrower is kept beside its place and gives the direction it faces.
#      Motion 0 is the only one there is. It runs once.
# Entry: nothing. Exit: the places, the direction the thrower faces.
.section .text.BeginCaitSithWeaponFlight, "ax", @progbits
.globl BeginCaitSithWeaponFlight
BeginCaitSithWeaponFlight:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(cait_sith_throw_target)
    lw $a0, %lo(cait_sith_throw_target)($a0)
    addiu $sp, $sp, -0x48
    sw $s2, 0x40($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x44($sp)
    sw $s1, 0x3C($sp)
    sw $s0, 0x38($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $s2
    addiu $v0, $zero, -0x1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, 0x0($s1)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    lui $a2, %hi(cait_sith_throw_target_place)
    addiu $a2, $a2, %lo(cait_sith_throw_target_place)
    jal GetActorBonePosition
     nop
    lui $a0, %hi(cait_sith_throw_thrower)
    lw $a0, %lo(cait_sith_throw_thrower)($a0)
    nop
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
    lui $a2, %hi(cait_sith_throw_start_place)
    addiu $a2, $a2, %lo(cait_sith_throw_start_place)
    jal GetActorBonePosition
     nop
    addiu $a0, $sp, 0x10
    lui $a1, %hi(cait_sith_throw_thrower)
    lw $a1, %lo(cait_sith_throw_thrower)($a1)
    addiu $s0, $sp, 0x18
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addu $a1, $s0, $zero
    sh $zero, 0x10($sp)
    sh $zero, 0x14($sp)
    lui $at, %hi(D_801CCA1E)
    sh $v0, %lo(D_801CCA1E)($at)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lui $a1, %hi(cait_sith_model_axis)
    addiu $a1, $a1, %lo(cait_sith_model_axis)
    lui $a2, %hi(cait_sith_throw_facing)
    addiu $a2, $a2, %lo(cait_sith_throw_facing)
    jal ApplyMatrixLV
     addu $a0, $s0, $zero
    lui $v0, %hi(cait_sith_throw_motion)
    lw $v0, %lo(cait_sith_throw_motion)($v0)
    nop
    bne $v0, $zero, .L801B0DE4
     nop
    lui $a0, %hi(RunCaitSithWeaponFlight)
    addiu $a0, $a0, %lo(RunCaitSithWeaponFlight)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s2
.L801B0DE4:
    sh $zero, 0x1C($s1)
    lw $ra, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop
