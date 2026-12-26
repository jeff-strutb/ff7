# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_chikasui 801B0000 PlayGroundWater
# WHAT IT DOES: Calls StartGroundWater, which starts Ground Water.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.PlayGroundWater, "ax", @progbits
.globl PlayGroundWater
PlayGroundWater:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartGroundWater
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
