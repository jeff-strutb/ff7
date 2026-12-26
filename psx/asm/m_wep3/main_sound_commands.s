# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wep3 801B0054 StartEmeraldBeamEffect
# WHAT IT DOES: Calls StartEmeraldBeamTasks, which starts the attack Emerald Beam.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartEmeraldBeamEffect, "ax", @progbits
.globl StartEmeraldBeamEffect
StartEmeraldBeamEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartEmeraldBeamTasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
