# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_m_break 801B0000 StartMindblowEffect
# WHAT IT DOES: Calls StartMindblowTargets, which starts the limit break.
# HOW: The same few steps as AlexanderEntry of m_alex.
# Entry and exit: those of what it calls.
.section .text.StartMindblowEffect, "ax", @progbits
.globl StartMindblowEffect
StartMindblowEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartMindblowTargets
     nop
    lui $v0, %hi(mindblow_data)
    addiu $v0, $v0, %lo(mindblow_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
