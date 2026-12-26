# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hakai 801B0000 PlayDestructionCrackle
# WHAT IT DOES: Calls StartDestructionCrackle, which starts the task of every target and the sound of the crackle of destruction.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.PlayDestructionCrackle, "ax", @progbits
.globl PlayDestructionCrackle
PlayDestructionCrackle:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartDestructionCrackle
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
