# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hmoon 801B0054 StartHowlingMoonEffect
# WHAT IT DOES: Calls StartHowlingMoon, which starts the limit break Howling Moon.
# HOW: Hands the movements that the attack brings with it back to the battle.
# Entry: that of what it calls. Exit: the address of the movements' table.
.section .text.StartHowlingMoonEffect, "ax", @progbits
.globl StartHowlingMoonEffect
StartHowlingMoonEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartHowlingMoon
     nop
    lui $v0, %hi(howling_moon_movements)
    addiu $v0, $v0, %lo(howling_moon_movements)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
