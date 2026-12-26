# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_antlion 801B0040 PlayWhirlsand
# WHAT IT DOES: Calls StartWhirlsand, which starts the effect Whirlsand.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.PlayWhirlsand, "ax", @progbits
.globl PlayWhirlsand
PlayWhirlsand:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartWhirlsand
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
