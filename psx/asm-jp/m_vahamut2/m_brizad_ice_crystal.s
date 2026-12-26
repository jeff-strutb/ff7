# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut2 801B6EAC StartNeoBahamutTargetRide
# WHAT IT DOES: Starts the ride of one enemy through the sky.
# HOW: The task gets the enemy's number. The battle calls this for every enemy, when the timetable asks for it.
# Entry: the enemy's number. Exit: nothing.
.section .text.StartNeoBahamutTargetRide, "ax", @progbits
.globl StartNeoBahamutTargetRide
StartNeoBahamutTargetRide:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(RunNeoBahamutTargetRide)
    addiu $a0, $a0, %lo(RunNeoBahamutTargetRide)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $s0, 0x0($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
