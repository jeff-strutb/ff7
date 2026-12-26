# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hanmmer 801B0054 StartMagicHammerEffect
# WHAT IT DOES: Calls BeginMagicHammer, which starts a hammer for each target of Magic Hammer.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartMagicHammerEffect, "ax", @progbits
.globl StartMagicHammerEffect
StartMagicHammerEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal BeginMagicHammer
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
