# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_aeroga 801B0000 PlayAeroga
# WHAT IT DOES: Calls AerogaStart, which starts Aeroga.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.PlayAeroga, "ax", @progbits
.globl PlayAeroga
PlayAeroga:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal AerogaStart
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
