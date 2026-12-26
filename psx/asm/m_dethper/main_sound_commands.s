# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_dethper 801B0054 PlayDeSpell
# WHAT IT DOES: Calls StartDeSpellOnTargets, which starts the spell DeSpell.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.PlayDeSpell, "ax", @progbits
.globl PlayDeSpell
PlayDeSpell:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartDeSpellOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
