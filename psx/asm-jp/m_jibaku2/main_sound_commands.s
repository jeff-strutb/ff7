# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_jibaku2 801B0000 StartJibaku2Effect
# WHAT IT DOES: Calls StartJibaku2Targets, which starts the self-destruction.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartJibaku2Effect, "ax", @progbits
.globl StartJibaku2Effect
StartJibaku2Effect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartJibaku2Targets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
