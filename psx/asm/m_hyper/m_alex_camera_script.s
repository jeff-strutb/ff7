# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hyper 801B0000 StartHyperJumpEffect
# WHAT IT DOES: Calls StartHyperJump, which starts Hyper Jump.
# HOW: Hands the movements that the attack brings with it back to the battle.
# Entry: that of what it calls. Exit: the address of the movements' table.
.section .text.StartHyperJumpEffect, "ax", @progbits
.globl StartHyperJumpEffect
StartHyperJumpEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartHyperJump
     nop
    lui $v0, %hi(hyper_jump_movements)
    addiu $v0, $v0, %lo(hyper_jump_movements)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
