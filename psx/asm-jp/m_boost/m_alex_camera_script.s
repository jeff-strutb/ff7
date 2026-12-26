# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_boost 801B0000 BoostJumpEntry
# WHAT IT DOES: Calls StartBoostJump, which starts the limit break.
# HOW: The same few steps as AlexanderEntry of m_alex.
# Entry and exit: those of what it calls.
.section .text.BoostJumpEntry, "ax", @progbits
.globl BoostJumpEntry
BoostJumpEntry:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartBoostJump
     nop
    lui $v0, %hi(boost_jump_battle_data)
    addiu $v0, $v0, %lo(boost_jump_battle_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
