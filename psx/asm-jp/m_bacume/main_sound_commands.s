# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_bacume 801B0000 PlayVacuum
# WHAT IT DOES: Calls StartVacuum, which starts Vacuum.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.PlayVacuum, "ax", @progbits
.globl PlayVacuum
PlayVacuum:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartVacuum
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
