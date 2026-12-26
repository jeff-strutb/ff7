# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_cho_kyu 801B0000 PlayUltimaBeam
# WHAT IT DOES: Calls AimUltimaBeam, which starts Ultima Beam.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.PlayUltimaBeam, "ax", @progbits
.globl PlayUltimaBeam
PlayUltimaBeam:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal AimUltimaBeam
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
