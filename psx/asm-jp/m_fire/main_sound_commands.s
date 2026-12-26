# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_fire 801B037C CallNothingForFire
# WHAT IT DOES: Calls MagicNothing, which does nothing.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.CallNothingForFire, "ax", @progbits
.globl CallNothingForFire
CallNothingForFire:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal MagicNothing
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
