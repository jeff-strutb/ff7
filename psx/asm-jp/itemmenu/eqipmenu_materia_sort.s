# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine itemmenu 801D03C8 QuickSortItems
# WHAT IT DOES: Sorts any list whose entries can be compared and changed over.
# HOW: Quicksort without recursion. The first entry of a part divides it. The parts still to do lie in
#      two tables of 64 places, the smaller one is done first. The two routines get the address of
#      the parameter that holds the list.
# Entry: the list, its length, the routine that compares two entries and the one that changes them over.
# Exit: 1, or 0 if the tables were too small.
.section .text.QuickSortItems, "ax", @progbits
.globl QuickSortItems
QuickSortItems:
    addiu $sp, $sp, -0x238
    sw $s2, 0x228($sp)
    addu $s2, $a2, $zero
    sw $s3, 0x22C($sp)
    addu $s3, $a3, $zero
    sltiu $v0, $a1, 0x2
    sw $ra, 0x230($sp)
    sw $s1, 0x224($sp)
    sw $s0, 0x220($sp)
    sw $a0, 0x238($sp)
    beq $v0, $zero, .L801D0408
     sw $a1, 0x23C($sp)
    j .L801D05F8
     ori $v0, $zero, 0x1
.L801D0400:
    j .L801D05F8
     addu $v0, $zero, $zero
.L801D0408:
    addu $s1, $zero, $zero
    addiu $s0, $sp, 0x10
    addiu $v0, $a1, -0x1
    sw $zero, 0x10($sp)
    sw $v0, 0x110($sp)
.L801D041C:
    lw $v0, 0x0($s0)
    nop
    sw $v0, 0x214($sp)
    lw $v1, 0x100($s0)
    addiu $v0, $v0, 0x1
    sw $v0, 0x218($sp)
    sltu $v0, $v0, $v1
    sw $v1, 0x210($sp)
    beq $v0, $zero, .L801D0504
     sw $v1, 0x23C($sp)
.L801D0444:
    lw $a0, 0x218($sp)
    lw $a1, 0x214($sp)
    jalr $s2
     addiu $a2, $sp, 0x238
    bgtz $v0, .L801D0478
     nop
    lw $v0, 0x218($sp)
    lw $v1, 0x210($sp)
    addiu $v0, $v0, 0x1
    sw $v0, 0x218($sp)
    sltu $v0, $v0, $v1
    bne $v0, $zero, .L801D0444
     nop
.L801D0478:
    lw $a1, 0x210($sp)
    lw $v0, 0x218($sp)
    nop
    sltu $v0, $a1, $v0
    bne $v0, $zero, .L801D04C4
     nop
.L801D0490:
    lw $a0, 0x214($sp)
    jalr $s2
     addiu $a2, $sp, 0x238
    bgtz $v0, .L801D04C0
     nop
    lw $v0, 0x210($sp)
    lw $v1, 0x218($sp)
    addiu $v0, $v0, -0x1
    addu $a1, $v0, $zero
    sltu $v1, $v0, $v1
    beq $v1, $zero, .L801D0490
     sw $a1, 0x210($sp)
.L801D04C0:
    lw $a1, 0x210($sp)
.L801D04C4:
    lw $a0, 0x218($sp)
    nop
    sltu $v0, $a0, $a1
    beq $v0, $zero, .L801D0504
     addiu $a2, $sp, 0x238
    addiu $v0, $a0, 0x1
    sw $v0, 0x218($sp)
    addiu $v0, $a1, -0x1
    jalr $s3
     sw $v0, 0x210($sp)
    lw $v1, 0x210($sp)
    lw $v0, 0x218($sp)
    nop
    sltu $v0, $v0, $v1
    bne $v0, $zero, .L801D0444
     nop
.L801D0504:
    lw $a0, 0x214($sp)
    lw $a1, 0x210($sp)
    jalr $s2
     addiu $a2, $sp, 0x238
    blez $v0, .L801D052C
     nop
    lw $a0, 0x214($sp)
    lw $a1, 0x210($sp)
    jalr $s3
     addiu $a2, $sp, 0x238
.L801D052C:
    lw $v1, 0x210($sp)
    lw $a2, 0x214($sp)
    nop
    sltu $v0, $a2, $v1
    beq $v0, $zero, .L801D05B4
     addiu $a0, $v1, -0x1
    sltu $v0, $a2, $a0
    beq $v0, $zero, .L801D05B4
     sw $a0, 0x210($sp)
    lw $v1, 0x23C($sp)
    lw $a1, 0x218($sp)
    nop
    sltu $v0, $a1, $v1
    beq $v0, $zero, .L801D058C
     subu $v0, $a0, $a2
    subu $v1, $v1, $a1
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L801D058C
     addiu $a0, $sp, 0x210
    jal WordsExchange
     addiu $a1, $sp, 0x23C
    addiu $a0, $sp, 0x214
    jal WordsExchange
     addiu $a1, $sp, 0x218
.L801D058C:
    lw $a0, 0x210($sp)
    lw $v1, 0x214($sp)
    nop
    sltu $v0, $v1, $a0
    beq $v0, $zero, .L801D05B4
     nop
    sw $v1, 0x0($s0)
    sw $a0, 0x100($s0)
    addiu $s0, $s0, 0x4
    addiu $s1, $s1, 0x1
.L801D05B4:
    lw $a0, 0x23C($sp)
    lw $v1, 0x218($sp)
    nop
    sltu $v0, $v1, $a0
    beq $v0, $zero, .L801D05E0
     sltiu $v0, $s1, 0x40
    sw $v1, 0x0($s0)
    sw $a0, 0x100($s0)
    addiu $s0, $s0, 0x4
    addiu $s1, $s1, 0x1
    sltiu $v0, $s1, 0x40
.L801D05E0:
    beq $v0, $zero, .L801D0400
     addiu $s1, $s1, -0x1
    addiu $v0, $zero, -0x1
    bne $s1, $v0, .L801D041C
     addiu $s0, $s0, -0x4
    ori $v0, $zero, 0x1
.L801D05F8:
    lw $ra, 0x230($sp)
    lw $s3, 0x22C($sp)
    lw $s2, 0x228($sp)
    lw $s1, 0x224($sp)
    lw $s0, 0x220($sp)
    addiu $sp, $sp, 0x238
    jr $ra
     nop
