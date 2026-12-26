# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sflea 801B0054 StartShadowFlareEffect
# WHAT IT DOES: Calls BeginShadowFlare, which starts Shadow Flare on the first of the targets.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartShadowFlareEffect, "ax", @progbits
.globl StartShadowFlareEffect
StartShadowFlareEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal BeginShadowFlare
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
