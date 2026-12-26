# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_jaki 801B0000 PlaySealEvil
# WHAT IT DOES: Calls StartSealEvil, which starts Seal Evil: its textures, its packets, its lists and one task for each target.
# HOW: Hands the movements that the attack brings with it back to the battle.
# Entry: that of what it calls. Exit: the address of the movements' table.
.section .text.PlaySealEvil, "ax", @progbits
.globl PlaySealEvil
PlaySealEvil:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartSealEvil
     nop
    lui $v0, %hi(seal_evil_movements)
    addiu $v0, $v0, %lo(seal_evil_movements)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
