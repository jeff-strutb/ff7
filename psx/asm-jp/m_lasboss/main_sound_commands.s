# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_lasboss 801B0040 StartLasboss1Effect
# WHAT IT DOES: Calls StartLasboss1Tasks, which starts the attack.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartLasboss1Effect, "ax", @progbits
.globl StartLasboss1Effect
StartLasboss1Effect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartLasboss1Tasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
