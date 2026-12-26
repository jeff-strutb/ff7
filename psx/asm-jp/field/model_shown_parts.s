# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800B5E38 ModelShowParts
# WHAT IT DOES: Effect 10: shows or hides single parts of a model.
# HOW: Goes through the pairs of bytes in the effect's data. Pairs that name a part the model does not have are left
#      out.
# Entry: the model, the effect's bytes: how many pairs, then a part's number and 1 or 0 for each. Exit: 1.
.section .text.ModelShowParts, "ax", @progbits
.globl ModelShowParts
ModelShowParts:
    lbu $a3, 0x0($a1)
    nop
    blez $a3, .L800B5E90
     addiu $sp, $sp, -0x8
    lhu $v1, 0x18($a0)
    lw $v0, 0x1C($a0)
    addu $a2, $zero, $zero
    beq $a3, $zero, .L800B5E90
     addu $t0, $v1, $v0
.L800B5E5C:
    lbu $v1, 0x1($a1)
    lbu $v0, 0x3($a0)
    nop
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800B5E84
     addiu $a2, $a2, 0x1
    sll $v0, $v1, 5
    lbu $v1, 0x2($a1)
    addu $v0, $v0, $t0
    sb $v1, 0x0($v0)
.L800B5E84:
    slt $v0, $a2, $a3
    bne $v0, $zero, .L800B5E5C
     addiu $a1, $a1, 0x2
.L800B5E90:
    ori $v0, $zero, 0x1
    addiu $sp, $sp, 0x8
    jr $ra
     nop
