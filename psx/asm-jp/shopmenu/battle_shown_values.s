# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine shopmenu 801D00C4 DrawShopItemIconLow
# WHAT IT DOES: Draws the small picture for the kind of an item.
# HOW: Below 128 it is an item to use. Weapons get one of nine pictures by the character they are made for; then
#      come armour and accessories. The pictures stand two to a row in the window pictures.
# Entry: the place on the screen, the item, a value that is not used. Exit: nothing.
.section .text.DrawShopItemIconLow, "ax", @progbits
.globl DrawShopItemIconLow
DrawShopItemIconLow:
    addiu $sp, $sp, -0x28
    slti $v0, $a2, 0x80
    beq $v0, $zero, .L801D00DC
     sw $ra, 0x20($sp)
    j .L801D0164
     addu $a3, $zero, $zero
.L801D00DC:
    slti $v0, $a2, 0x100
    beq $v0, $zero, .L801D0158
     slti $v0, $a2, 0x120
    addiu $a2, $a2, -0x80
    slti $v0, $a2, 0x10
    bne $v0, $zero, .L801D0164
     ori $a3, $zero, 0x1
    slti $v0, $a2, 0x20
    bne $v0, $zero, .L801D0164
     ori $a3, $zero, 0x3
    slti $v0, $a2, 0x30
    bne $v0, $zero, .L801D0164
     ori $a3, $zero, 0x2
    slti $v0, $a2, 0x3E
    bne $v0, $zero, .L801D0164
     ori $a3, $zero, 0x5
    slti $v0, $a2, 0x49
    bne $v0, $zero, .L801D0164
     ori $a3, $zero, 0x4
    slti $v0, $a2, 0x57
    bne $v0, $zero, .L801D0164
     ori $a3, $zero, 0x9
    slti $v0, $a2, 0x65
    beq $v0, $zero, .L801D0148
     slti $v0, $a2, 0x72
    j .L801D0164
     ori $a3, $zero, 0x6
.L801D0148:
    beq $v0, $zero, .L801D0164
     ori $a3, $zero, 0x8
    j .L801D0164
     ori $a3, $zero, 0x7
.L801D0158:
    beq $v0, $zero, .L801D0164
     ori $a3, $zero, 0xB
    ori $a3, $zero, 0xA
.L801D0164:
    ori $v0, $zero, 0x10
    sw $v0, 0x10($sp)
    sw $v0, 0x14($sp)
    ori $v0, $zero, 0x1
    andi $a2, $a3, 0x1
    sll $a2, $a2, 4
    srl $a3, $a3, 1
    sll $a3, $a3, 4
    sll $a0, $a0, 16
    sll $a1, $a1, 16
    sra $a0, $a0, 16
    sra $a1, $a1, 16
    ori $a2, $a2, 0x60
    addiu $a3, $a3, 0x70
    sw $v0, 0x18($sp)
    jal DrawMenuSpriteLow
     sw $zero, 0x1C($sp)
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
