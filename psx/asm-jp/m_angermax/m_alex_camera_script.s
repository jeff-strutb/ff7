# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_angermax 801B0000 AngermaxEntry
# WHAT IT DOES: Calls StartAngermax, which starts the limit break Angermax.
# HOW: The same few steps as AlexanderEntry of m_alex.
# Entry and exit: those of what it calls.
.section .text.AngermaxEntry, "ax", @progbits
.globl AngermaxEntry
AngermaxEntry:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartAngermax
     nop
    lui $v0, %hi(angermax_battle_data)
    addiu $v0, $v0, %lo(angermax_battle_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
