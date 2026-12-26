# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_spark 801B0054 StartLivewireEffect
# WHAT IT DOES: Calls StartLivewire, which starts the limit break Livewire.
# HOW: The same few steps as StartBeastFlare of m_beast.
# Entry and exit: those of what it calls.
.section .text.StartLivewireEffect, "ax", @progbits
.globl StartLivewireEffect
StartLivewireEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartLivewire
     nop
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
