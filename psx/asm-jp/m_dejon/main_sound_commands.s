# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_dejon 801B0000 PlayRemove
# WHAT IT DOES: Calls StartRemove, which starts the spell Remove.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.PlayRemove, "ax", @progbits
.globl PlayRemove
PlayRemove:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartRemove
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
