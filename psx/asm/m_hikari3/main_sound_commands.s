# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hikari3 801B0000 StartRedHikariEffect
# WHAT IT DOES: Calls StartRedHikariTasks, which loads the textures and starts the attack on every target.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartRedHikariEffect, "ax", @progbits
.globl StartRedHikariEffect
StartRedHikariEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartRedHikariTasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
