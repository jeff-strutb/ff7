# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800A55BC ClearReservedItems
# WHAT IT DOES: Empties the table of items that are set aside.
# HOW: Sets all 16 entries to -1.
# Entry: nothing. Exit: nothing.
.section .text.ClearReservedItems, "ax", @progbits
.globl ClearReservedItems
ClearReservedItems:
    addiu $a0, $zero, -0x1
    addu $v1, $zero, $zero
.L800A55C4:
    lui $at, %hi(reservedItems)
    addu $at, $at, $v1
    sh $a0, %lo(reservedItems)($at)
    lui $at, %hi(D_800F3A42)
    addu $at, $at, $v1
    sh $a0, %lo(D_800F3A42)($at)
    addiu $v1, $v1, 0x4
    slti $v0, $v1, 0x40
    bne $v0, $zero, .L800A55C4
     nop
    jr $ra
     nop

# @routine battle 800A55F4 RemoveReservedItem
# WHAT IT DOES: Forgets an item that was set aside, because the action has used it.
# HOW: Frees the first entry with that unit and that item.
# Entry: the unit, the item. Exit: nothing.
.section .text.RemoveReservedItem, "ax", @progbits
.globl RemoveReservedItem
RemoveReservedItem:
    addu $a3, $zero, $zero
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    addiu $t0, $zero, -0x1
    lui $a2, %hi(D_800F3A42)
    addiu $a2, $a2, %lo(D_800F3A42)
    addiu $v1, $a2, -0x2
.L800A5618:
    lh $v0, 0x0($v1)
    nop
    bne $v0, $a0, .L800A5644
     nop
    lh $v0, 0x0($a2)
    nop
    bne $v0, $a1, .L800A5644
     nop
    sh $t0, 0x0($v1)
    j .L800A5658
     sh $t0, 0x0($a2)
.L800A5644:
    addiu $a2, $a2, 0x4
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x10
    bne $v0, $zero, .L800A5618
     addiu $v1, $v1, 0x4
.L800A5658:
    jr $ra
     nop

# @routine battle 800A5660 ReserveBattleItem
# WHAT IT DOES: Sets an item aside for a unit.
# HOW: Takes the first free entry.
# Entry: the unit, the item. Exit: nothing.
.section .text.ReserveBattleItem, "ax", @progbits
.globl ReserveBattleItem
ReserveBattleItem:
    addiu $t0, $zero, -0x1
    lui $v1, %hi(D_800F3A42)
    addiu $v1, $v1, %lo(D_800F3A42)
    addu $a2, $zero, $zero
    addiu $a3, $v1, 0x40
.L800A5674:
    lh $v0, 0x0($v1)
    nop
    bne $v0, $t0, .L800A5698
     nop
    lui $at, %hi(reservedItems)
    addu $at, $at, $a2
    sh $a0, %lo(reservedItems)($at)
    j .L800A56A8
     sh $a1, 0x0($v1)
.L800A5698:
    addiu $v1, $v1, 0x4
    slt $v0, $v1, $a3
    bne $v0, $zero, .L800A5674
     addiu $a2, $a2, 0x4
.L800A56A8:
    jr $ra
     nop

# @routine battle 800A56B0 ReturnReservedItems
# WHAT IT DOES: Gives back all items set aside for a unit.
# HOW: They go to a ring of 16 that is emptied into the bag with the next frame.
# Entry: the unit; 10 stands for items the party has won. Exit: nothing.
.section .text.ReturnReservedItems, "ax", @progbits
.globl ReturnReservedItems
ReturnReservedItems:
    addiu $sp, $sp, -0x8
    addu $t0, $zero, $zero
    addiu $t1, $zero, -0x1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    lui $t2, %hi(returnedItems)
    addiu $t2, $t2, %lo(returnedItems)
    lui $a1, %hi(D_800F3A42)
    addiu $a1, $a1, %lo(D_800F3A42)
    addiu $a2, $a1, -0x2
.L800A56D8:
    lh $v0, 0x0($a1)
    nop
    beq $v0, $t1, .L800A5730
     addu $a3, $v0, $zero
    lh $v0, 0x0($a2)
    nop
    bne $v0, $a0, .L800A5730
     nop
    lui $v0, %hi(returnedItemWrite)
    lw $v0, %lo(returnedItemWrite)($v0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 1
    addu $v0, $v0, $t2
    lui $at, %hi(returnedItemWrite)
    sw $v1, %lo(returnedItemWrite)($at)
    andi $v1, $v1, 0xF
    sh $a3, 0x0($v0)
    lui $at, %hi(returnedItemWrite)
    sw $v1, %lo(returnedItemWrite)($at)
    sh $t1, 0x0($a2)
    sh $t1, 0x0($a1)
.L800A5730:
    addiu $a1, $a1, 0x4
    addiu $t0, $t0, 0x1
    slti $v0, $t0, 0x10
    bne $v0, $zero, .L800A56D8
     addiu $a2, $a2, 0x4
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine battle 800A5750 PutBackReturnedItems
# WHAT IT DOES: Puts the items of the ring into the bag.
# HOW: A kind that is there already grows, up to 99. A new kind takes the first free line and gets its
#      targets and its locks from the table it belongs to: items, weapons, armor or accessories. The menu
#      is told to draw the bag again and how many rows of two it has.
# Entry: nothing. Exit: nothing.
.section .text.PutBackReturnedItems, "ax", @progbits
.globl PutBackReturnedItems
PutBackReturnedItems:
    lui $v1, %hi(returnedItemWrite)
    lw $v1, %lo(returnedItemWrite)($v1)
    lui $v0, %hi(returnedItemRead)
    lw $v0, %lo(returnedItemRead)($v0)
    nop
    beq $v1, $v0, .L800A5984
     addiu $sp, $sp, -0x8
    lui $t2, %hi(battleItems)
    addiu $t2, $t2, %lo(battleItems)
    ori $t3, $zero, 0xFFFF
    addiu $t1, $zero, -0x1
.L800A577C:
    lui $v0, %hi(returnedItemRead)
    lw $v0, %lo(returnedItemRead)($v0)
    addiu $a2, $zero, -0x1
    sll $v1, $v0, 1
    lui $at, %hi(returnedItems)
    addu $at, $at, $v1
    lh $v1, %lo(returnedItems)($at)
    addiu $v0, $v0, 0x1
    lui $at, %hi(returnedItemRead)
    sw $v0, %lo(returnedItemRead)($at)
    slti $v0, $v1, 0x180
    beq $v0, $zero, .L800A5960
     addu $t0, $v1, $zero
    addu $a3, $zero, $zero
    addu $a1, $zero, $zero
    addu $a0, $t2, $zero
.L800A57BC:
    lhu $v0, 0x0($a0)
    nop
    bne $v0, $v1, .L800A57E8
     nop
    lbu $v1, 0x2($a0)
    nop
    sltiu $v0, $v1, 0x63
    beq $v0, $zero, .L800A580C
     addiu $v0, $v1, 0x1
    j .L800A580C
     sb $v0, 0x2($a0)
.L800A57E8:
    bne $v0, $t3, .L800A57FC
     nop
    bne $a2, $t1, .L800A57FC
     nop
    addu $a2, $a1, $zero
.L800A57FC:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x140
    bne $v0, $zero, .L800A57BC
     addiu $a0, $a0, 0x6
.L800A580C:
    ori $v0, $zero, 0x140
    bne $a1, $v0, .L800A5938
     nop
    beq $a2, $t1, .L800A5938
     sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $v0, $v0, 1
    addu $a0, $v0, $t2
    ori $v0, $zero, 0x1
    sb $v0, 0x2($a0)
    ori $v0, $zero, 0x3
    sb $v0, 0x3($a0)
    sll $v0, $t0, 16
    sra $v1, $v0, 16
    slti $v0, $v1, 0x80
    beq $v0, $zero, .L800A5884
     sh $t0, 0x0($a0)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800722D8)
    addu $at, $at, $v0
    lbu $v1, %lo(D_800722D8)($at)
    nop
    sb $v1, 0x3($a0)
    lui $at, %hi(item_restrictions)
    addu $at, $at, $v0
    lhu $v0, %lo(item_restrictions)($at)
    j .L800A591C
     sb $v0, 0x4($a0)
.L800A5884:
    slti $v0, $v1, 0x100
    beq $v0, $zero, .L800A58D0
     slti $v0, $v1, 0x120
    addiu $v1, $v1, -0x80
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(weaponTable)
    addu $at, $at, $v0
    lbu $v1, %lo(weaponTable)($at)
    nop
    sb $v1, 0x3($a0)
    lui $at, %hi(D_800738CA)
    addu $at, $at, $v0
    lhu $v0, %lo(D_800738CA)($at)
    j .L800A591C
     sb $v0, 0x4($a0)
.L800A58D0:
    beq $v0, $zero, .L800A58F8
     addiu $v0, $v1, -0x100
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_80071E64)
    addu $at, $at, $v1
    lhu $v0, %lo(D_80071E64)($at)
    j .L800A591C
     sb $v0, 0x4($a0)
.L800A58F8:
    slti $v0, $v1, 0x140
    beq $v0, $zero, .L800A591C
     addiu $v0, $v1, -0x120
    sll $v0, $v0, 4
    lui $at, %hi(D_80071C32)
    addu $at, $at, $v0
    lhu $v0, %lo(D_80071C32)($at)
    nop
    sb $v0, 0x4($a0)
.L800A591C:
    addiu $v0, $a2, 0x1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    lbu $v1, 0x4($a0)
    sra $a3, $v0, 1
    andi $v1, $v1, 0xB
    sb $v1, 0x4($a0)
.L800A5938:
    lui $v1, %hi(battleItemRows)
    lbu $v1, %lo(battleItemRows)($v1)
    ori $v0, $zero, 0xFF
    lui $at, %hi(battleItemsChanged)
    sb $v0, %lo(battleItemsChanged)($at)
    slt $v1, $v1, $a3
    beq $v1, $zero, .L800A5960
     nop
    lui $at, %hi(battleItemRows)
    sb $a3, %lo(battleItemRows)($at)
.L800A5960:
    lui $v0, %hi(returnedItemRead)
    lw $v0, %lo(returnedItemRead)($v0)
    lui $v1, %hi(returnedItemWrite)
    lw $v1, %lo(returnedItemWrite)($v1)
    andi $v0, $v0, 0xF
    lui $at, %hi(returnedItemRead)
    sw $v0, %lo(returnedItemRead)($at)
    bne $v1, $v0, .L800A577C
     nop
.L800A5984:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine battle 800A5990 PickRandomSpareWeapon
# WHAT IT DOES: Chooses a weapon to throw at random.
# HOW: Draws one of the bag's lines that may be thrown. When it is no weapon nothing is thrown.
# Entry: nothing. Exit: the weapon's item number, or 0xFFFF; the menu takes it from the bag.
.section .text.PickRandomSpareWeapon, "ax", @progbits
.globl PickRandomSpareWeapon
PickRandomSpareWeapon:
    addiu $sp, $sp, -0x2A0
    sw $s1, 0x294($sp)
    ori $s1, $zero, 0xFFFF
    addu $a0, $zero, $zero
    addu $a3, $zero, $zero
    ori $t0, $zero, 0xFFFF
    addu $a1, $zero, $zero
    addiu $a2, $sp, 0x10
    sw $ra, 0x298($sp)
    sw $s0, 0x290($sp)
.L800A59B8:
    lui $at, %hi(battleItems)
    addu $at, $at, $a1
    lhu $v1, %lo(battleItems)($at)
    lui $at, %hi(D_801671BC)
    addu $at, $at, $a1
    lbu $v0, %lo(D_801671BC)($at)
    beq $v1, $t0, .L800A59EC
     andi $v0, $v0, 0x9
    bne $v0, $zero, .L800A59EC
     nop
    sh $v1, 0x0($a2)
    addiu $a2, $a2, 0x2
    addiu $a0, $a0, 0x1
.L800A59EC:
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x140
    bne $v0, $zero, .L800A59B8
     addiu $a1, $a1, 0x6
    beq $a0, $zero, .L800A5A44
     addu $v0, $s1, $zero
    jal BattleRandomBelow
     nop
    sll $v0, $v0, 1
    addu $v0, $sp, $v0
    lhu $s0, 0x10($v0)
    nop
    addiu $v0, $s0, -0x80
    sltiu $v0, $v0, 0x80
    beq $v0, $zero, .L800A5A40
     addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x10
    jal QueueBattleEvent
     addu $a3, $s0, $zero
    addu $s1, $s0, $zero
.L800A5A40:
    addu $v0, $s1, $zero
.L800A5A44:
    lw $ra, 0x298($sp)
    lw $s1, 0x294($sp)
    lw $s0, 0x290($sp)
    addiu $sp, $sp, 0x2A0
    jr $ra
     nop
