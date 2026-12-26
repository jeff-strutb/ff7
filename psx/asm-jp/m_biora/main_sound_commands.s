# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_biora 801B0000 PlayBio2
# WHAT IT DOES: Calls StartBio2, which starts the spell.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.PlayBio2, "ax", @progbits
.globl PlayBio2
PlayBio2:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartBio2
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
