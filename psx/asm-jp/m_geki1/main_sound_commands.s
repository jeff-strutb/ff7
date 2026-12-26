# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_geki1 801B0000 PlayGroundShock
# WHAT IT DOES: Calls StartGroundShock, which starts the attack Ground Shock.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.PlayGroundShock, "ax", @progbits
.globl PlayGroundShock
PlayGroundShock:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartGroundShock
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
