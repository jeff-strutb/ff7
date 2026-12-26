# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_shinra 801B0000 StartAllCreationEffect
# WHAT IT DOES: Calls StartAllCreation, which starts All Creation.
# HOW: The same few steps as AlexanderEntry of m_alex.
# Entry and exit: those of what it calls.
.section .text.StartAllCreationEffect, "ax", @progbits
.globl StartAllCreationEffect
StartAllCreationEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartAllCreation
     nop
    lui $v0, %hi(all_creation_movements)
    addiu $v0, $v0, %lo(all_creation_movements)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
