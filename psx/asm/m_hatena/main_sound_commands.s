# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hatena 801B0054 StartQuestionMarksEffect
# WHAT IT DOES: Calls BeginQuestionMarks, which starts the tasks of the skill ????, takes its target and plays its sound.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartQuestionMarksEffect, "ax", @progbits
.globl StartQuestionMarksEffect
StartQuestionMarksEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal BeginQuestionMarks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
