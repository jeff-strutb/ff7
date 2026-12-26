# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine savemenu 801D2DA8 MoveSaveListCursor
# WHAT IT DOES: Moves the cursor of the list by the buttons.
# HOW: Up, down, left and right go one place on, L1 and R1 a whole window. At the window's edge the list
#      goes on by one row, in eight steps. While it does, the buttons are not looked at.
# Entry: the cursor. Exit: the cursor.
.section .text.MoveSaveListCursor, "ax", @progbits
.globl MoveSaveListCursor
MoveSaveListCursor:
    addiu $sp, $sp, -0x48
    addu $a1, $a0, $zero
    sw $ra, 0x40($sp)
    lh $v1, 0x8($a1)
    nop
    bne $v1, $zero, .L801D323C
     ori $v0, $zero, 0x1
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x1000
    beq $v0, $zero, .L801D2E64
     andi $v0, $v1, 0x4000
    lbu $v0, 0xB($a1)
    lb $v1, 0x11($a1)
    addiu $v0, $v0, -0x1
    beq $v1, $zero, .L801D2E08
     sb $v0, 0xB($a1)
    bltz $v1, .L801D32B0
     slti $v0, $v1, 0x3
    beq $v0, $zero, .L801D32B0
     nop
    j .L801D2E40
     nop
.L801D2E08:
    sll $v0, $v0, 24
    bgez $v0, .L801D322C
     nop
    lh $v0, 0x2($a1)
    sb $zero, 0xB($a1)
    blez $v0, .L801D32B0
     addu $v1, $v0, $zero
    addiu $v0, $v1, -0x1
    ori $a0, $zero, 0x1
    sh $v0, 0x2($a1)
    addiu $v0, $zero, -0x7
    sb $v0, 0xF($a1)
    j .L801D2EE0
     ori $v0, $zero, 0x1
.L801D2E40:
    lb $v0, 0xB($a1)
    nop
    bgez $v0, .L801D322C
     nop
    lbu $v0, 0xD($a1)
    nop
    addiu $v0, $v0, -0x1
    j .L801D322C
     sb $v0, 0xB($a1)
.L801D2E64:
    beq $v0, $zero, .L801D2F10
     andi $v0, $v1, 0x8000
    lbu $v0, 0xB($a1)
    lb $v1, 0x11($a1)
    addiu $v0, $v0, 0x1
    beq $v1, $zero, .L801D2E98
     sb $v0, 0xB($a1)
    bltz $v1, .L801D32B0
     slti $v0, $v1, 0x3
    beq $v0, $zero, .L801D32B0
     nop
    j .L801D2EF0
     nop
.L801D2E98:
    sll $v0, $v0, 24
    lb $v1, 0xD($a1)
    sra $v0, $v0, 24
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801D322C
     addu $a0, $v1, $zero
    addiu $v0, $a0, -0x1
    lh $v1, 0x6($a1)
    lb $a0, 0xD($a1)
    sb $v0, 0xB($a1)
    lh $v0, 0x2($a1)
    subu $v1, $v1, $a0
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801D32B0
     ori $a0, $zero, 0x1
    addiu $v0, $zero, -0x1
    sb $v0, 0xF($a1)
    ori $v0, $zero, 0x2
.L801D2EE0:
    jal PlayLoadMenuSound
     sh $v0, 0x8($a1)
    j .L801D32B0
     nop
.L801D2EF0:
    lb $v0, 0xB($a1)
    lb $v1, 0xD($a1)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801D322C
     nop
    j .L801D322C
     sb $zero, 0xB($a1)
.L801D2F10:
    beq $v0, $zero, .L801D3030
     ori $v0, $zero, 0x1
    lb $v1, 0x10($a1)
    nop
    beq $v1, $v0, .L801D2F78
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D2F40
     nop
    beq $v1, $zero, .L801D2F54
     nop
    j .L801D32B0
     nop
.L801D2F40:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D2FA8
     nop
    j .L801D32B0
     nop
.L801D2F54:
    lbu $v0, 0xA($a1)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, 0xA($a1)
    sll $v0, $v0, 24
    bgez $v0, .L801D322C
     nop
    j .L801D32B0
     sb $zero, 0xA($a1)
.L801D2F78:
    lbu $v0, 0xA($a1)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, 0xA($a1)
    sll $v0, $v0, 24
    bgez $v0, .L801D322C
     nop
    lbu $v0, 0xC($a1)
    nop
    addiu $v0, $v0, -0x1
    j .L801D322C
     sb $v0, 0xA($a1)
.L801D2FA8:
    lhu $v0, 0xA($a1)
    nop
    bne $v0, $zero, .L801D2FC8
     nop
    lh $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L801D32B0
     nop
.L801D2FC8:
    lbu $v0, 0xA($a1)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, 0xA($a1)
    sll $v0, $v0, 24
    bgez $v0, .L801D322C
     nop
    lbu $v0, 0xC($a1)
    lbu $v1, 0xB($a1)
    addiu $v0, $v0, -0x1
    addiu $v1, $v1, -0x1
    sb $v1, 0xB($a1)
    sll $v1, $v1, 24
    bgez $v1, .L801D322C
     sb $v0, 0xA($a1)
    lh $v0, 0x2($a1)
    sb $zero, 0xB($a1)
    blez $v0, .L801D322C
     addu $v1, $v0, $zero
    addiu $v0, $v1, -0x1
    sh $v0, 0x2($a1)
    addiu $v0, $zero, -0x7
    sb $v0, 0xF($a1)
    ori $v0, $zero, 0x1
    j .L801D322C
     sh $v0, 0x8($a1)
.L801D3030:
    andi $v0, $v1, 0x2000
    beq $v0, $zero, .L801D31A8
     ori $v0, $zero, 0x1
    lb $v1, 0x10($a1)
    nop
    beq $v1, $v0, .L801D30A8
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D3064
     nop
    beq $v1, $zero, .L801D3078
     nop
    j .L801D32B0
     nop
.L801D3064:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D30D4
     nop
    j .L801D32B0
     nop
.L801D3078:
    lbu $v0, 0xA($a1)
    lb $v1, 0xC($a1)
    addiu $v0, $v0, 0x1
    sb $v0, 0xA($a1)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801D322C
     addu $a0, $v1, $zero
    addiu $v0, $a0, -0x1
    j .L801D32B0
     sb $v0, 0xA($a1)
.L801D30A8:
    lbu $v0, 0xA($a1)
    lb $v1, 0xC($a1)
    addiu $v0, $v0, 0x1
    sb $v0, 0xA($a1)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801D322C
     nop
    j .L801D322C
     sb $zero, 0xA($a1)
.L801D30D4:
    lb $v0, 0xC($a1)
    lb $v1, 0xA($a1)
    addiu $v0, $v0, -0x1
    bne $v1, $v0, .L801D3110
     nop
    lb $a0, 0xD($a1)
    lb $v1, 0xB($a1)
    addiu $v0, $a0, -0x1
    bne $v1, $v0, .L801D3110
     nop
    lh $v0, 0x6($a1)
    lh $v1, 0x2($a1)
    subu $v0, $v0, $a0
    beq $v1, $v0, .L801D32B0
     nop
.L801D3110:
    lbu $v0, 0xA($a1)
    lb $v1, 0xC($a1)
    addiu $v0, $v0, 0x1
    sb $v0, 0xA($a1)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801D322C
     nop
    lb $v0, 0xB($a1)
    lb $v1, 0xC($a1)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801D3150
     sb $zero, 0xA($a1)
    sb $zero, 0xA($a1)
.L801D3150:
    lbu $v0, 0xB($a1)
    lb $v1, 0xD($a1)
    addiu $v0, $v0, 0x1
    sb $v0, 0xB($a1)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801D322C
     addu $a0, $v1, $zero
    addiu $v0, $a0, -0x1
    lh $v1, 0x6($a1)
    lb $a0, 0xD($a1)
    sb $v0, 0xB($a1)
    lh $v0, 0x2($a1)
    subu $v1, $v1, $a0
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801D322C
     addiu $v0, $zero, -0x1
    sb $v0, 0xF($a1)
    ori $v0, $zero, 0x2
    j .L801D322C
     sh $v0, 0x8($a1)
.L801D31A8:
    andi $v0, $v1, 0x8
    beq $v0, $zero, .L801D31F8
     andi $v0, $v1, 0x4
    lbu $v0, 0xD($a1)
    lhu $v1, 0x2($a1)
    lb $a2, 0xD($a1)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    addu $v1, $v1, $v0
    sh $v1, 0x2($a1)
    sll $v1, $v1, 16
    lh $v0, 0x6($a1)
    sra $v1, $v1, 16
    addu $a0, $v0, $zero
    subu $v0, $v0, $a2
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801D322C
     subu $v0, $a0, $a2
    j .L801D32B0
     sh $v0, 0x2($a1)
.L801D31F8:
    beq $v0, $zero, .L801D32B0
     nop
    lbu $v0, 0xD($a1)
    lhu $v1, 0x2($a1)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    subu $v1, $v1, $v0
    sh $v1, 0x2($a1)
    sll $v1, $v1, 16
    bgez $v1, .L801D322C
     nop
    j .L801D32B0
     sh $zero, 0x2($a1)
.L801D322C:
    jal PlayLoadMenuSound
     ori $a0, $zero, 0x1
    j .L801D32B0
     nop
.L801D323C:
    beq $v1, $v0, .L801D3254
     ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D327C
     addiu $v1, $zero, -0x8
    j .L801D32B0
     nop
.L801D3254:
    lbu $v0, 0xF($a1)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, 0xF($a1)
    sll $v0, $v0, 24
    bne $v0, $zero, .L801D32B0
     nop
    sh $zero, 0x8($a1)
    j .L801D32B0
     sb $zero, 0xF($a1)
.L801D327C:
    lbu $v0, 0xF($a1)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, 0xF($a1)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    bne $v0, $v1, .L801D32B0
     nop
    lhu $v0, 0x2($a1)
    sh $zero, 0x8($a1)
    sb $zero, 0xF($a1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($a1)
.L801D32B0:
    lw $ra, 0x40($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop
