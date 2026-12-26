# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine itemmenu 801D03B4 WordsExchange
# WHAT IT DOES: Changes two words over, for the ends of the parts that are being sorted.
# HOW: Through a local.
# Entry: the two words. Exit: nothing.
.section .text.WordsExchange, "ax", @progbits
.globl WordsExchange
WordsExchange:
    lw $v0, 0x0($a1)
    lw $v1, 0x0($a0)
    sw $v0, 0x0($a0)
    jr $ra
     sw $v1, 0x0($a1)
