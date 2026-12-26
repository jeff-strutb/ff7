# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wep4 801B3934 PrepareAireTam
# WHAT IT DOES: Starts the timetable of the attack.
# HOW: Runs for one frame. It also finds the middle of the targets.
# Entry: nothing; the targets are in the attack's globals. Exit: the timetable's task runs.
.section .text.PrepareAireTam, "ax", @progbits
.globl PrepareAireTam
PrepareAireTam:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(RunAireTam)
    addiu $a0, $a0, %lo(RunAireTam)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x18($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $a0, %hi(aire_tam_targets)
    lw $a0, %lo(aire_tam_targets)($a0)
    lui $a1, %hi(aire_tam_centre)
    addiu $a1, $a1, %lo(aire_tam_centre)
    lui $at, %hi(D_80162994)
    addiu $at, $at, %lo(D_80162994)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    jal GetTargetsCentre
     nop
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
