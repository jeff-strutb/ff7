# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_gravira 801B0000 Demi2Entry
# WHAT IT DOES: Calls StartDemi2, which starts the spell Demi2.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.Demi2Entry, "ax", @progbits
.globl Demi2Entry
Demi2Entry:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartDemi2
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
