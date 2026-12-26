# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_reazer 801B0088 StartLaserSkillEffect
# WHAT IT DOES: Calls BeginLaserSkill, which begins the enemy skill Laser.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartLaserSkillEffect, "ax", @progbits
.globl StartLaserSkillEffect
StartLaserSkillEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal BeginLaserSkill
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
