# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_awa 801B0000 PlayFoamJet
# WHAT IT DOES: Calls StartFoamJet, which starts the foam.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.PlayFoamJet, "ax", @progbits
.globl PlayFoamJet
PlayFoamJet:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartFoamJet
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
