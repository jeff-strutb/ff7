# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine itemmenu 801D0618 ItemWordsExchange
# WHAT IT DOES: Changes two words of the stock with each other.
# HOW: By a third place.
# Entry: the addresses of both. Exit: nothing.
.section .text.ItemWordsExchange, "ax", @progbits
.globl ItemWordsExchange
ItemWordsExchange:
    lhu $v0, 0x0($a1)
    lhu $v1, 0x0($a0)
    sh $v0, 0x0($a0)
    jr $ra
     sh $v1, 0x0($a1)

# @routine itemmenu 801D062C GetItemOrderSign
# WHAT IT DOES: Gives the sign of a difference.
# HOW: By two tests.
# Entry: the difference. Exit: -1, 0 or 1.
.section .text.GetItemOrderSign, "ax", @progbits
.globl GetItemOrderSign
GetItemOrderSign:
    beq $a0, $zero, .L801D0644
     nop
    bgez $a0, .L801D0648
     ori $v0, $zero, 0x1
    j .L801D0648
     addiu $v0, $zero, -0x1
.L801D0644:
    addu $v0, $zero, $zero
.L801D0648:
    jr $ra
     nop

# @routine itemmenu 801D0650 CompareItemsByType
# WHAT IT DOES: Compares two places of the stock by the number of the item.
# HOW: Usual items come first, then weapons, armor and accessories. An empty place has the highest number.
# Entry: the two places, the address of the list's address. Exit: below 0, 0 or above 0.
.section .text.CompareItemsByType, "ax", @progbits
.globl CompareItemsByType
CompareItemsByType:
    addiu $sp, $sp, -0x18
    sll $a0, $a0, 16
    sra $a0, $a0, 15
    sll $a1, $a1, 16
    sw $ra, 0x10($sp)
    lw $v0, 0x0($a2)
    sra $a1, $a1, 15
    addu $a0, $a0, $v0
    addu $a1, $a1, $v0
    lhu $v0, 0x0($a0)
    lhu $a0, 0x0($a1)
    andi $v0, $v0, 0x1FF
    andi $a0, $a0, 0x1FF
    jal GetItemOrderSign
     subu $a0, $v0, $a0
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine itemmenu 801D069C CompareItemsByMost
# WHAT IT DOES: Compares two places of the stock by the count, the largest first.
# HOW: An empty place counts as none.
# Entry: the two places, the address of the list's address. Exit: below 0, 0 or above 0.
.section .text.CompareItemsByMost, "ax", @progbits
.globl CompareItemsByMost
CompareItemsByMost:
    addiu $sp, $sp, -0x18
    sll $a0, $a0, 16
    sw $ra, 0x10($sp)
    lw $v0, 0x0($a2)
    sra $a0, $a0, 15
    addu $a0, $a0, $v0
    lhu $a0, 0x0($a0)
    ori $v0, $zero, 0xFFFF
    bne $a0, $v0, .L801D06C8
     srl $a3, $a0, 9
    addu $a3, $zero, $zero
.L801D06C8:
    sll $v0, $a1, 16
    lw $v1, 0x0($a2)
    sra $v0, $v0, 15
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    ori $v0, $zero, 0xFFFF
    bne $v1, $v0, .L801D06EC
     srl $a0, $v1, 9
    addu $a0, $zero, $zero
.L801D06EC:
    jal GetItemOrderSign
     subu $a0, $a0, $a3
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine itemmenu 801D0704 CompareItemsByLeast
# WHAT IT DOES: Compares two places of the stock by the count, the smallest first.
# HOW: An empty place counts as 20000.
# Entry: the two places, the address of the list's address. Exit: below 0, 0 or above 0.
.section .text.CompareItemsByLeast, "ax", @progbits
.globl CompareItemsByLeast
CompareItemsByLeast:
    addiu $sp, $sp, -0x18
    sll $a0, $a0, 16
    sw $ra, 0x10($sp)
    lw $v0, 0x0($a2)
    sra $a0, $a0, 15
    addu $a0, $a0, $v0
    lhu $a0, 0x0($a0)
    ori $v0, $zero, 0xFFFF
    bne $a0, $v0, .L801D0730
     srl $a0, $a0, 9
    ori $a0, $zero, 0x4E20
.L801D0730:
    sll $v0, $a1, 16
    lw $v1, 0x0($a2)
    sra $v0, $v0, 15
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    ori $v0, $zero, 0xFFFF
    bne $v1, $v0, .L801D0754
     srl $v0, $v1, 9
    ori $v0, $zero, 0x4E20
.L801D0754:
    jal GetItemOrderSign
     subu $a0, $a0, $v0
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine itemmenu 801D076C CompareItemsByName
# WHAT IT DOES: Compares two places of the stock by the name of the item.
# HOW: item_name_order holds the place of each name. An empty place counts as 20000.
# Entry: the two places, the address of the list's address. Exit: below 0, 0 or above 0.
.section .text.CompareItemsByName, "ax", @progbits
.globl CompareItemsByName
CompareItemsByName:
    addiu $sp, $sp, -0x18
    sll $a0, $a0, 16
    sw $ra, 0x10($sp)
    lw $v0, 0x0($a2)
    sra $a0, $a0, 15
    addu $a0, $a0, $v0
    lhu $a0, 0x0($a0)
    ori $v0, $zero, 0xFFFF
    andi $v1, $a0, 0xFFFF
    bne $v1, $v0, .L801D07A0
     andi $v0, $a0, 0x1FF
    j .L801D07B4
     ori $a3, $zero, 0x4E20
.L801D07A0:
    sll $v0, $v0, 1
    lui $at, %hi(item_name_order)
    addiu $at, $at, %lo(item_name_order)
    addu $at, $at, $v0
    lhu $a3, 0x0($at)
.L801D07B4:
    sll $v0, $a1, 16
    lw $v1, 0x0($a2)
    sra $v0, $v0, 15
    addu $v0, $v0, $v1
    lhu $a0, 0x0($v0)
    ori $v0, $zero, 0xFFFF
    andi $v1, $a0, 0xFFFF
    bne $v1, $v0, .L801D07E0
     andi $v0, $a0, 0x1FF
    j .L801D07F4
     ori $a0, $zero, 0x4E20
.L801D07E0:
    sll $v0, $v0, 1
    lui $at, %hi(item_name_order)
    addiu $at, $at, %lo(item_name_order)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
.L801D07F4:
    sll $v0, $a3, 16
    sra $v0, $v0, 16
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    jal GetItemOrderSign
     subu $a0, $v0, $a0
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine itemmenu 801D081C CompareItemsForField
# WHAT IT DOES: Compares two places of the stock: what can be used in the menu comes first.
# HOW: Such an item counts as 2, another one as 1, an empty place as 0.
# Entry: the two places, the address of the list's address. Exit: below 0, 0 or above 0.
.section .text.CompareItemsForField, "ax", @progbits
.globl CompareItemsForField
CompareItemsForField:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a2, $zero
    sll $a0, $a0, 16
    sra $a0, $a0, 15
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    lw $v0, 0x0($s1)
    nop
    addu $a0, $a0, $v0
    lhu $a0, 0x0($a0)
    ori $v0, $zero, 0xFFFF
    andi $v1, $a0, 0xFFFF
    bne $v1, $v0, .L801D0864
     addu $s2, $a1, $zero
    j .L801D087C
     addu $s0, $zero, $zero
.L801D0864:
    jal GetItemRestrictions
     andi $a0, $a0, 0x1FF
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L801D087C
     ori $s0, $zero, 0x2
    ori $s0, $zero, 0x1
.L801D087C:
    sll $v0, $s2, 16
    lw $v1, 0x0($s1)
    sra $v0, $v0, 15
    addu $v0, $v0, $v1
    lhu $a0, 0x0($v0)
    ori $v0, $zero, 0xFFFF
    andi $v1, $a0, 0xFFFF
    bne $v1, $v0, .L801D08A8
     nop
    j .L801D08C0
     addu $a0, $zero, $zero
.L801D08A8:
    jal GetItemRestrictions
     andi $a0, $a0, 0x1FF
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L801D08C0
     ori $a0, $zero, 0x2
    ori $a0, $zero, 0x1
.L801D08C0:
    jal GetItemOrderSign
     subu $a0, $a0, $s0
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine itemmenu 801D08E4 CompareItemsForBattle
# WHAT IT DOES: Compares two places of the stock: what can be used in battle comes first.
# HOW: Such an item counts as 2, another one as 1, an empty place as 0.
# Entry: the two places, the address of the list's address. Exit: below 0, 0 or above 0.
.section .text.CompareItemsForBattle, "ax", @progbits
.globl CompareItemsForBattle
CompareItemsForBattle:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a2, $zero
    sll $a0, $a0, 16
    sra $a0, $a0, 15
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    lw $v0, 0x0($s1)
    nop
    addu $a0, $a0, $v0
    lhu $a0, 0x0($a0)
    ori $v0, $zero, 0xFFFF
    andi $v1, $a0, 0xFFFF
    bne $v1, $v0, .L801D092C
     addu $s2, $a1, $zero
    j .L801D0944
     addu $s0, $zero, $zero
.L801D092C:
    jal GetItemRestrictions
     andi $a0, $a0, 0x1FF
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L801D0944
     ori $s0, $zero, 0x2
    ori $s0, $zero, 0x1
.L801D0944:
    sll $v0, $s2, 16
    lw $v1, 0x0($s1)
    sra $v0, $v0, 15
    addu $v0, $v0, $v1
    lhu $a0, 0x0($v0)
    ori $v0, $zero, 0xFFFF
    andi $v1, $a0, 0xFFFF
    bne $v1, $v0, .L801D0970
     nop
    j .L801D0988
     addu $a0, $zero, $zero
.L801D0970:
    jal GetItemRestrictions
     andi $a0, $a0, 0x1FF
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L801D0988
     ori $a0, $zero, 0x2
    ori $a0, $zero, 0x1
.L801D0988:
    jal GetItemOrderSign
     subu $a0, $a0, $s0
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine itemmenu 801D09AC CompareItemsForThrow
# WHAT IT DOES: Compares two places of the stock: what can be thrown comes first.
# HOW: Such an item counts as 2, another one as 1, an empty place as 0.
# Entry: the two places, the address of the list's address. Exit: below 0, 0 or above 0.
.section .text.CompareItemsForThrow, "ax", @progbits
.globl CompareItemsForThrow
CompareItemsForThrow:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a2, $zero
    sll $a0, $a0, 16
    sra $a0, $a0, 15
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    lw $v0, 0x0($s1)
    nop
    addu $a0, $a0, $v0
    lhu $a0, 0x0($a0)
    ori $v0, $zero, 0xFFFF
    andi $v1, $a0, 0xFFFF
    bne $v1, $v0, .L801D09F4
     addu $s2, $a1, $zero
    j .L801D0A0C
     addu $s0, $zero, $zero
.L801D09F4:
    jal GetItemRestrictions
     andi $a0, $a0, 0x1FF
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801D0A0C
     ori $s0, $zero, 0x2
    ori $s0, $zero, 0x1
.L801D0A0C:
    sll $v0, $s2, 16
    lw $v1, 0x0($s1)
    sra $v0, $v0, 15
    addu $v0, $v0, $v1
    lhu $a0, 0x0($v0)
    ori $v0, $zero, 0xFFFF
    andi $v1, $a0, 0xFFFF
    bne $v1, $v0, .L801D0A38
     nop
    j .L801D0A50
     addu $a0, $zero, $zero
.L801D0A38:
    jal GetItemRestrictions
     andi $a0, $a0, 0x1FF
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801D0A50
     ori $a0, $zero, 0x2
    ori $a0, $zero, 0x1
.L801D0A50:
    jal GetItemOrderSign
     subu $a0, $a0, $s0
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine itemmenu 801D0A74 ItemPlacesExchange
# WHAT IT DOES: Changes two places of the stock with each other, for the sort.
# HOW: Works out both addresses.
# Entry: the two places, the address of the list's address. Exit: nothing.
.section .text.ItemPlacesExchange, "ax", @progbits
.globl ItemPlacesExchange
ItemPlacesExchange:
    addiu $sp, $sp, -0x18
    sll $a0, $a0, 16
    sra $a0, $a0, 15
    sll $a1, $a1, 16
    sw $ra, 0x10($sp)
    lw $v0, 0x0($a2)
    sra $a1, $a1, 15
    addu $a0, $v0, $a0
    jal ItemWordsExchange
     addu $a1, $v0, $a1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine itemmenu 801D0AAC SortItemStock
# WHAT IT DOES: Puts the stock of items into one of seven orders.
# HOW: Each order has its own routine that compares two places.
# Entry: the order, 1 to 7; 0 does nothing. Exit: nothing.
.section .text.SortItemStock, "ax", @progbits
.globl SortItemStock
SortItemStock:
    addiu $sp, $sp, -0x18
    sltiu $v0, $a0, 0x8
    beq $v0, $zero, .L801D0B90
     sw $ra, 0x10($sp)
    sll $v0, $a0, 2
    lui $at, %hi(D_801D0000)
    addiu $at, $at, %lo(D_801D0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D0ADC:
    lui $a0, %hi(item_stock)
    addiu $a0, $a0, %lo(item_stock)
    lui $a2, %hi(CompareItemsForField)
    addiu $a2, $a2, %lo(CompareItemsForField)
    j .L801D0B80
     ori $a1, $zero, 0x140
.L801D0AF4:
    lui $a0, %hi(item_stock)
    addiu $a0, $a0, %lo(item_stock)
    lui $a2, %hi(CompareItemsForBattle)
    addiu $a2, $a2, %lo(CompareItemsForBattle)
    j .L801D0B80
     ori $a1, $zero, 0x140
.L801D0B0C:
    lui $a0, %hi(item_stock)
    addiu $a0, $a0, %lo(item_stock)
    lui $a2, %hi(CompareItemsForThrow)
    addiu $a2, $a2, %lo(CompareItemsForThrow)
    j .L801D0B80
     ori $a1, $zero, 0x140
.L801D0B24:
    lui $a0, %hi(item_stock)
    addiu $a0, $a0, %lo(item_stock)
    lui $a2, %hi(CompareItemsByType)
    addiu $a2, $a2, %lo(CompareItemsByType)
    j .L801D0B80
     ori $a1, $zero, 0x140
.L801D0B3C:
    lui $a0, %hi(item_stock)
    addiu $a0, $a0, %lo(item_stock)
    lui $a2, %hi(CompareItemsByName)
    addiu $a2, $a2, %lo(CompareItemsByName)
    j .L801D0B80
     ori $a1, $zero, 0x140
.L801D0B54:
    lui $a0, %hi(item_stock)
    addiu $a0, $a0, %lo(item_stock)
    lui $a2, %hi(CompareItemsByMost)
    addiu $a2, $a2, %lo(CompareItemsByMost)
    j .L801D0B80
     ori $a1, $zero, 0x140
.L801D0B6C:
    lui $a0, %hi(item_stock)
    addiu $a0, $a0, %lo(item_stock)
    ori $a1, $zero, 0x140
    lui $a2, %hi(CompareItemsByLeast)
    addiu $a2, $a2, %lo(CompareItemsByLeast)
.L801D0B80:
    lui $a3, %hi(ItemPlacesExchange)
    addiu $a3, $a3, %lo(ItemPlacesExchange)
    jal QuickSortItems
     nop
.L801D0B90:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table itemmenu 801D0000 D_801D0000
.section .rodata.D_801D0000, "a", @progbits
.globl D_801D0000
D_801D0000:
    .word .L801D0B90
    .word .L801D0ADC
    .word .L801D0AF4
    .word .L801D0B0C
    .word .L801D0B24
    .word .L801D0B3C
    .word .L801D0B54
    .word .L801D0B6C
