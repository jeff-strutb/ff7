# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine batini 801B1CB0 LoadBattleItems
# WHAT IT DOES: Copies the bag to the battle's item list, with what each item can be aimed at and used for.
# HOW: The rules come from the table of the item's kind. Armour and accessories are only thrown at one
#      enemy. The rows of the window go down to the last filled place, two items in each, three at least.
# Entry: nothing. Exit: nothing.
.section .text.LoadBattleItems, "ax", @progbits
.globl LoadBattleItems
LoadBattleItems:
    addu $t0, $zero, $zero
    addu $a3, $zero, $zero
    addu $t1, $zero, $zero
.L801B1CBC:
    sll $v0, $a3, 1
    lui $at, %hi(item_stock)
    addu $at, $at, $v0
    lhu $a0, %lo(item_stock)($at)
    addu $t2, $zero, $zero
    addu $a1, $zero, $zero
    lui $v0, %hi(battleItems)
    addiu $v0, $v0, %lo(battleItems)
    addu $a2, $t1, $v0
    ori $v0, $zero, 0xFFFF
    beq $a0, $v0, .L801B1DBC
     ori $v1, $zero, 0xB
    srl $t2, $a0, 9
    andi $a0, $a0, 0x1FF
    slti $v0, $a0, 0x80
    beq $v0, $zero, .L801B1D28
     sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(item_restrictions)
    addu $at, $at, $v0
    lhu $v1, %lo(item_restrictions)($at)
    lui $at, %hi(D_80072140)
    addu $at, $at, $v0
    lbu $a1, %lo(D_80072140)($at)
    j .L801B1DB8
     andi $v1, $v1, 0xB
.L801B1D28:
    slti $v0, $a0, 0x100
    beq $v0, $zero, .L801B1D68
     addiu $v0, $a0, -0x80
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_80073732)
    addu $at, $at, $v1
    lhu $v0, %lo(D_80073732)($at)
    lui $at, %hi(weaponTable)
    addu $at, $at, $v1
    lbu $a1, %lo(weaponTable)($at)
    j .L801B1DB8
     andi $v1, $v0, 0xB
.L801B1D68:
    slti $v0, $a0, 0x120
    beq $v0, $zero, .L801B1D94
     addiu $v0, $a0, -0x100
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_80071CCC)
    addu $at, $at, $v1
    lhu $v0, %lo(D_80071CCC)($at)
    j .L801B1DB4
     ori $a1, $zero, 0x3
.L801B1D94:
    slti $v0, $a0, 0x140
    beq $v0, $zero, .L801B1DB8
     addiu $v0, $a0, -0x120
    sll $v0, $v0, 4
    lui $at, %hi(D_80071A9A)
    addu $at, $at, $v0
    lhu $v0, %lo(D_80071A9A)($at)
    ori $a1, $zero, 0x3
.L801B1DB4:
    andi $v1, $v0, 0xB
.L801B1DB8:
    addiu $t0, $a3, 0x1
.L801B1DBC:
    addiu $t1, $t1, 0x6
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x140
    sh $a0, 0x0($a2)
    sb $t2, 0x2($a2)
    sb $a1, 0x3($a2)
    bne $v0, $zero, .L801B1CBC
     sb $v1, 0x4($a2)
    addiu $v0, $t0, 0x1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v1, $v0, 1
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L801B1DFC
     nop
    ori $v1, $zero, 0x3
.L801B1DFC:
    lui $at, %hi(battleItemRows)
    sb $v1, %lo(battleItemRows)($at)
    jr $ra
     nop
