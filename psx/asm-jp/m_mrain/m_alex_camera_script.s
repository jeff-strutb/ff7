# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_mrain 801B0054 StartMeteorainEffect
# WHAT IT DOES: Calls StartMeteorainTasks, which starts the limit break Meteorain.
# HOW: The same few steps as AlexanderEntry of m_alex.
# Entry and exit: those of what it calls.
.section .text.StartMeteorainEffect, "ax", @progbits
.globl StartMeteorainEffect
StartMeteorainEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartMeteorainTasks
     nop
    lui $v0, %hi(meteorain_data)
    addiu $v0, $v0, %lo(meteorain_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
