# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wlaser 801B07A8 TwinLaserTargetFire
# WHAT IT DOES: Starts the attack at one target.
# HOW: The task gets the middle of the target's body in step, and the numbers of both actors.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.TwinLaserTargetFire, "ax", @progbits
.globl TwinLaserTargetFire
TwinLaserTargetFire:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    lui $a0, %hi(RunTwinLaser)
    addiu $a0, $a0, %lo(RunTwinLaser)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    addu $a0, $s1, $zero
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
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
