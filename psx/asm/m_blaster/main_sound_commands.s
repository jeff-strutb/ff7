# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_blaster 801B0000 PlayBlaster
# WHAT IT DOES: Calls StartBlaster, which starts the attack.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.PlayBlaster, "ax", @progbits
.globl PlayBlaster
PlayBlaster:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartBlaster
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
