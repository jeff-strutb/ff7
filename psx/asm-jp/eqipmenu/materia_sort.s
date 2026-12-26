# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine eqipmenu 801D2948 WordsExchange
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

# @routine eqipmenu 801D295C QuickSortMateria
# WHAT IT DOES: Sorts any list whose entries can be compared and changed over.
# HOW: Quicksort without recursion. The first entry of a part divides it. The parts still to do lie in
#      two tables of 64 places, the smaller one is done first. The two routines get the address of
#      the parameter that holds the list.
# Entry: the list, its length, the routine that compares two entries and the one that changes them over.
# Exit: 1, or 0 if the tables were too small.
.section .text.QuickSortMateria, "ax", @progbits
.globl QuickSortMateria
QuickSortMateria:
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
    beq $v0, $zero, .L801D299C
     sw $a1, 0x23C($sp)
    j .L801D2B8C
     ori $v0, $zero, 0x1
.L801D2994:
    j .L801D2B8C
     addu $v0, $zero, $zero
.L801D299C:
    addu $s1, $zero, $zero
    addiu $s0, $sp, 0x10
    addiu $v0, $a1, -0x1
    sw $zero, 0x10($sp)
    sw $v0, 0x110($sp)
.L801D29B0:
    lw $v0, 0x0($s0)
    nop
    sw $v0, 0x214($sp)
    lw $v1, 0x100($s0)
    addiu $v0, $v0, 0x1
    sw $v0, 0x218($sp)
    sltu $v0, $v0, $v1
    sw $v1, 0x210($sp)
    beq $v0, $zero, .L801D2A98
     sw $v1, 0x23C($sp)
.L801D29D8:
    lw $a0, 0x218($sp)
    lw $a1, 0x214($sp)
    jalr $s2
     addiu $a2, $sp, 0x238
    bgtz $v0, .L801D2A0C
     nop
    lw $v0, 0x218($sp)
    lw $v1, 0x210($sp)
    addiu $v0, $v0, 0x1
    sw $v0, 0x218($sp)
    sltu $v0, $v0, $v1
    bne $v0, $zero, .L801D29D8
     nop
.L801D2A0C:
    lw $a1, 0x210($sp)
    lw $v0, 0x218($sp)
    nop
    sltu $v0, $a1, $v0
    bne $v0, $zero, .L801D2A58
     nop
.L801D2A24:
    lw $a0, 0x214($sp)
    jalr $s2
     addiu $a2, $sp, 0x238
    bgtz $v0, .L801D2A54
     nop
    lw $v0, 0x210($sp)
    lw $v1, 0x218($sp)
    addiu $v0, $v0, -0x1
    addu $a1, $v0, $zero
    sltu $v1, $v0, $v1
    beq $v1, $zero, .L801D2A24
     sw $a1, 0x210($sp)
.L801D2A54:
    lw $a1, 0x210($sp)
.L801D2A58:
    lw $a0, 0x218($sp)
    nop
    sltu $v0, $a0, $a1
    beq $v0, $zero, .L801D2A98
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
    bne $v0, $zero, .L801D29D8
     nop
.L801D2A98:
    lw $a0, 0x214($sp)
    lw $a1, 0x210($sp)
    jalr $s2
     addiu $a2, $sp, 0x238
    blez $v0, .L801D2AC0
     nop
    lw $a0, 0x214($sp)
    lw $a1, 0x210($sp)
    jalr $s3
     addiu $a2, $sp, 0x238
.L801D2AC0:
    lw $v1, 0x210($sp)
    lw $a2, 0x214($sp)
    nop
    sltu $v0, $a2, $v1
    beq $v0, $zero, .L801D2B48
     addiu $a0, $v1, -0x1
    sltu $v0, $a2, $a0
    beq $v0, $zero, .L801D2B48
     sw $a0, 0x210($sp)
    lw $v1, 0x23C($sp)
    lw $a1, 0x218($sp)
    nop
    sltu $v0, $a1, $v1
    beq $v0, $zero, .L801D2B20
     subu $v0, $a0, $a2
    subu $v1, $v1, $a1
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L801D2B20
     addiu $a0, $sp, 0x210
    jal WordsExchange
     addiu $a1, $sp, 0x23C
    addiu $a0, $sp, 0x214
    jal WordsExchange
     addiu $a1, $sp, 0x218
.L801D2B20:
    lw $a0, 0x210($sp)
    lw $v1, 0x214($sp)
    nop
    sltu $v0, $v1, $a0
    beq $v0, $zero, .L801D2B48
     nop
    sw $v1, 0x0($s0)
    sw $a0, 0x100($s0)
    addiu $s0, $s0, 0x4
    addiu $s1, $s1, 0x1
.L801D2B48:
    lw $a0, 0x23C($sp)
    lw $v1, 0x218($sp)
    nop
    sltu $v0, $v1, $a0
    beq $v0, $zero, .L801D2B74
     sltiu $v0, $s1, 0x40
    sw $v1, 0x0($s0)
    sw $a0, 0x100($s0)
    addiu $s0, $s0, 0x4
    addiu $s1, $s1, 0x1
    sltiu $v0, $s1, 0x40
.L801D2B74:
    beq $v0, $zero, .L801D2994
     addiu $s1, $s1, -0x1
    addiu $v0, $zero, -0x1
    bne $s1, $v0, .L801D29B0
     addiu $s0, $s0, -0x4
    ori $v0, $zero, 0x1
.L801D2B8C:
    lw $ra, 0x230($sp)
    lw $s3, 0x22C($sp)
    lw $s2, 0x228($sp)
    lw $s1, 0x224($sp)
    lw $s0, 0x220($sp)
    addiu $sp, $sp, 0x238
    jr $ra
     nop

# @routine eqipmenu 801D2BAC MateriaExchange
# WHAT IT DOES: Changes two materia over.
# HOW: Through a local.
# Entry: the two words. Exit: nothing.
.section .text.MateriaExchange, "ax", @progbits
.globl MateriaExchange
MateriaExchange:
    lw $v0, 0x0($a1)
    lw $v1, 0x0($a0)
    sw $v0, 0x0($a0)
    jr $ra
     sw $v1, 0x0($a1)

# @routine eqipmenu 801D2BC0 MateriaCompareKeys
# WHAT IT DOES: Tells which of two materia comes first.
# HOW: The kind decides, the lower one first. Within a kind the higher key comes first.
# Entry: the kinds and the keys. Exit: 0 alike, 1 the right one first, -1 the left one first.
.section .text.MateriaCompareKeys, "ax", @progbits
.globl MateriaCompareKeys
MateriaCompareKeys:
    andi $a0, $a0, 0xFF
    andi $v1, $a1, 0xFF
    bne $a0, $v1, .L801D2BF0
     nop
    bne $a2, $a3, .L801D2BE0
     sltu $v1, $a3, $a2
    j .L801D2C00
     addu $v0, $zero, $zero
.L801D2BE0:
    beq $v1, $zero, .L801D2C00
     ori $v0, $zero, 0x1
    j .L801D2C00
     addiu $v0, $zero, -0x1
.L801D2BF0:
    sltu $v1, $v1, $a0
    bne $v1, $zero, .L801D2C00
     ori $v0, $zero, 0x1
    addiu $v0, $zero, -0x1
.L801D2C00:
    jr $ra
     nop

# @routine eqipmenu 801D2C08 CompareMateria
# WHAT IT DOES: Compares two places of the stock of materia.
# HOW: The kind is the colour of the materia. The key has the number of the materia on top and the AP
#      below. Empty places go to the end.
# Entry: the two places, the address of the list. Exit: above 0 if they stand in the wrong order.
.section .text.CompareMateria, "ax", @progbits
.globl CompareMateria
CompareMateria:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a2, $zero
    sw $s4, 0x20($sp)
    andi $a0, $a0, 0xFFFF
    sw $ra, 0x24($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    lw $v0, 0x0($s0)
    sll $s1, $a0, 2
    addu $v0, $s1, $v0
    lw $a0, 0x0($v0)
    addiu $v0, $zero, -0x1
    bne $a0, $v0, .L801D2C54
     addu $s4, $a1, $zero
    ori $s3, $zero, 0x80
    j .L801D2C7C
     addu $s2, $zero, $zero
.L801D2C54:
    jal GetMateriaColour
     nop
    lw $v1, 0x0($s0)
    nop
    addu $v1, $s1, $v1
    lw $v1, 0x0($v1)
    addu $s3, $v0, $zero
    srl $v0, $v1, 8
    sll $v1, $v1, 24
    addu $s2, $v0, $v1
.L801D2C7C:
    andi $v0, $s4, 0xFFFF
    lw $v1, 0x0($s0)
    sll $s1, $v0, 2
    addu $v1, $s1, $v1
    lw $a0, 0x0($v1)
    addiu $v0, $zero, -0x1
    bne $a0, $v0, .L801D2CA4
     ori $a1, $zero, 0x80
    j .L801D2CCC
     addu $a3, $zero, $zero
.L801D2CA4:
    jal GetMateriaColour
     nop
    lw $v1, 0x0($s0)
    nop
    addu $v1, $s1, $v1
    lw $v1, 0x0($v1)
    addu $a1, $v0, $zero
    srl $v0, $v1, 8
    sll $v1, $v1, 24
    addu $a3, $v0, $v1
.L801D2CCC:
    andi $a0, $s3, 0xFF
    andi $a1, $a1, 0xFF
    jal MateriaCompareKeys
     addu $a2, $s2, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine eqipmenu 801D2D08 MateriaExchangePlaces
# WHAT IT DOES: Changes two places of the stock of materia over.
# HOW: It hands their addresses on.
# Entry: the two places, the address of the list. Exit: nothing.
.section .text.MateriaExchangePlaces, "ax", @progbits
.globl MateriaExchangePlaces
MateriaExchangePlaces:
    addiu $sp, $sp, -0x18
    sll $a0, $a0, 16
    sra $a0, $a0, 14
    sll $a1, $a1, 16
    sw $ra, 0x10($sp)
    lw $v0, 0x0($a2)
    sra $a1, $a1, 14
    addu $a0, $v0, $a0
    jal MateriaExchange
     addu $a1, $v0, $a1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine eqipmenu 801D2D40 SortMateriaStock
# WHAT IT DOES: Sorts the stock of materia, for Arrange.
# HOW: There is only one order, by kind, number and AP.
# Entry: 0 for that order. Exit: nothing.
.section .text.SortMateriaStock, "ax", @progbits
.globl SortMateriaStock
SortMateriaStock:
    addiu $sp, $sp, -0x18
    bne $a0, $zero, .L801D2D6C
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_8009C4B0)
    addiu $a0, $a0, %lo(D_8009C4B0)
    lui $a2, %hi(CompareMateria)
    addiu $a2, $a2, %lo(CompareMateria)
    lui $a3, %hi(MateriaExchangePlaces)
    addiu $a3, $a3, %lo(MateriaExchangePlaces)
    jal QuickSortMateria
     ori $a1, $zero, 0xC8
.L801D2D6C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
