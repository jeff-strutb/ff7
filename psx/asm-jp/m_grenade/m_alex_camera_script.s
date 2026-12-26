# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_grenade 801B0000 PlayGrenadeBomb
# WHAT IT DOES: Calls StartGrenadeBomb, which starts Grenade Bomb.
# HOW: Hands the movements that the attack brings with it back to the battle.
# Entry: that of what it calls. Exit: the address of the movements' table.
.section .text.PlayGrenadeBomb, "ax", @progbits
.globl PlayGrenadeBomb
PlayGrenadeBomb:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartGrenadeBomb
     nop
    lui $v0, %hi(grenade_movements)
    addiu $v0, $v0, %lo(grenade_movements)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
