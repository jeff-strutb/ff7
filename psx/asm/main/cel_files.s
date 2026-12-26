# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 80036244 CelFind
# WHAT IT DOES: Finds a cel of a figure and its first part.
# HOW: The rows of the cels stand behind the table of the parts' places. The first word at such a place is
#      the count of the parts. The original is from an assembly file: its two globals lie in the code, right
#      in front of it.
# Entry: the figure's file, the number of the cel. Exit: the count; the cel in found_cel, its first part
#      in found_cel_parts.
.section .text.CelFind, "ax", @progbits
.globl CelFind
CelFind:
    lh $v1, 0x2($a0)
    sll $v0, $a1, 3
    sll $v1, $v1, 2
    addu $a2, $v0, $v1
    addu $a2, $a2, $a0
    addiu $a2, $a2, 0x4
    lh $v0, 0x2($a2)
    nop
    sll $v0, $v0, 2
    addu $a3, $v0, $a0
    lw $a3, 0x4($a3)
    nop
    addu $a3, $a3, $a0
    lw $v0, 0x0($a3)
    addiu $a3, $a3, 0x4
    lui $at, %hi(found_cel)
    sw $a2, %lo(found_cel)($at)
    lui $at, %hi(found_cel_parts)
    sw $a3, %lo(found_cel_parts)($at)
    jr $ra
     nop

# @routine main 80062518 EmptyRoutine
# WHAT IT DOES: Does nothing.
# HOW: It stands among the library's routines; the original is two returns in a row. Nothing is known to
#      reach it.
# Entry: nothing. Exit: nothing.
.section .text.EmptyRoutine, "ax", @progbits
.globl EmptyRoutine
EmptyRoutine:
    jr $ra
     jr $ra
