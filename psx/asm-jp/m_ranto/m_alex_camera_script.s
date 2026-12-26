# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_ranto 801B0000 StartBigBrawlEffect
# WHAT IT DOES: Calls StartBigBrawl, which starts the whole effect.
# HOW: The same few steps as AlexanderEntry of m_alex.
# Entry and exit: those of what it calls.
.section .text.StartBigBrawlEffect, "ax", @progbits
.globl StartBigBrawlEffect
StartBigBrawlEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartBigBrawl
     nop
    lui $v0, %hi(big_brawl_movements)
    addiu $v0, $v0, %lo(big_brawl_movements)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
