# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_carel 801B0000 PlayEnemySparklesOnAll
# WHAT IT DOES: Calls StartEnemySparklesOnAll, which starts a sparkle effect that the program's first entry leads to; which action it
#      belongs to is not known.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.PlayEnemySparklesOnAll, "ax", @progbits
.globl PlayEnemySparklesOnAll
PlayEnemySparklesOnAll:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartEnemySparklesOnAll
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
