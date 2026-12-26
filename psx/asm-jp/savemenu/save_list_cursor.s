# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine savemenu 801D2F54 MoveSaveListCursor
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
    bne $v1, $zero, .L801D33E8
     ori $v0, $zero, 0x1
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x1000
    beq $v0, $zero, .L801D3010
     andi $v0, $v1, 0x4000
    lbu $v0, 0xB($a1)
    lb $v1, 0x11($a1)
    addiu $v0, $v0, -0x1
    beq $v1, $zero, .L801D2FB4
     sb $v0, 0xB($a1)
    bltz $v1, .L801D345C
     slti $v0, $v1, 0x3
    beq $v0, $zero, .L801D345C
     nop
    j .L801D2FEC
     nop
.L801D2FB4:
    sll $v0, $v0, 24
    bgez $v0, .L801D33D8
     nop
    lh $v0, 0x2($a1)
    sb $zero, 0xB($a1)
    blez $v0, .L801D345C
     addu $v1, $v0, $zero
    addiu $v0, $v1, -0x1
    ori $a0, $zero, 0x1
    sh $v0, 0x2($a1)
    addiu $v0, $zero, -0x7
    sb $v0, 0xF($a1)
    j .L801D308C
     ori $v0, $zero, 0x1
.L801D2FEC:
    lb $v0, 0xB($a1)
    nop
    bgez $v0, .L801D33D8
     nop
    lbu $v0, 0xD($a1)
    nop
    addiu $v0, $v0, -0x1
    j .L801D33D8
     sb $v0, 0xB($a1)
.L801D3010:
    beq $v0, $zero, .L801D30BC
     andi $v0, $v1, 0x8000
    lbu $v0, 0xB($a1)
    lb $v1, 0x11($a1)
    addiu $v0, $v0, 0x1
    beq $v1, $zero, .L801D3044
     sb $v0, 0xB($a1)
    bltz $v1, .L801D345C
     slti $v0, $v1, 0x3
    beq $v0, $zero, .L801D345C
     nop
    j .L801D309C
     nop
.L801D3044:
    sll $v0, $v0, 24
    lb $v1, 0xD($a1)
    sra $v0, $v0, 24
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801D33D8
     addu $a0, $v1, $zero
    addiu $v0, $a0, -0x1
    lh $v1, 0x6($a1)
    lb $a0, 0xD($a1)
    sb $v0, 0xB($a1)
    lh $v0, 0x2($a1)
    subu $v1, $v1, $a0
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801D345C
     ori $a0, $zero, 0x1
    addiu $v0, $zero, -0x1
    sb $v0, 0xF($a1)
    ori $v0, $zero, 0x2
.L801D308C:
    jal PlayLoadMenuSound
     sh $v0, 0x8($a1)
    j .L801D345C
     nop
.L801D309C:
    lb $v0, 0xB($a1)
    lb $v1, 0xD($a1)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801D33D8
     nop
    j .L801D33D8
     sb $zero, 0xB($a1)
.L801D30BC:
    beq $v0, $zero, .L801D31DC
     ori $v0, $zero, 0x1
    lb $v1, 0x10($a1)
    nop
    beq $v1, $v0, .L801D3124
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D30EC
     nop
    beq $v1, $zero, .L801D3100
     nop
    j .L801D345C
     nop
.L801D30EC:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D3154
     nop
    j .L801D345C
     nop
.L801D3100:
    lbu $v0, 0xA($a1)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, 0xA($a1)
    sll $v0, $v0, 24
    bgez $v0, .L801D33D8
     nop
    j .L801D345C
     sb $zero, 0xA($a1)
.L801D3124:
    lbu $v0, 0xA($a1)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, 0xA($a1)
    sll $v0, $v0, 24
    bgez $v0, .L801D33D8
     nop
    lbu $v0, 0xC($a1)
    nop
    addiu $v0, $v0, -0x1
    j .L801D33D8
     sb $v0, 0xA($a1)
.L801D3154:
    lhu $v0, 0xA($a1)
    nop
    bne $v0, $zero, .L801D3174
     nop
    lh $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L801D345C
     nop
.L801D3174:
    lbu $v0, 0xA($a1)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, 0xA($a1)
    sll $v0, $v0, 24
    bgez $v0, .L801D33D8
     nop
    lbu $v0, 0xC($a1)
    lbu $v1, 0xB($a1)
    addiu $v0, $v0, -0x1
    addiu $v1, $v1, -0x1
    sb $v1, 0xB($a1)
    sll $v1, $v1, 24
    bgez $v1, .L801D33D8
     sb $v0, 0xA($a1)
    lh $v0, 0x2($a1)
    sb $zero, 0xB($a1)
    blez $v0, .L801D33D8
     addu $v1, $v0, $zero
    addiu $v0, $v1, -0x1
    sh $v0, 0x2($a1)
    addiu $v0, $zero, -0x7
    sb $v0, 0xF($a1)
    ori $v0, $zero, 0x1
    j .L801D33D8
     sh $v0, 0x8($a1)
.L801D31DC:
    andi $v0, $v1, 0x2000
    beq $v0, $zero, .L801D3354
     ori $v0, $zero, 0x1
    lb $v1, 0x10($a1)
    nop
    beq $v1, $v0, .L801D3254
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D3210
     nop
    beq $v1, $zero, .L801D3224
     nop
    j .L801D345C
     nop
.L801D3210:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D3280
     nop
    j .L801D345C
     nop
.L801D3224:
    lbu $v0, 0xA($a1)
    lb $v1, 0xC($a1)
    addiu $v0, $v0, 0x1
    sb $v0, 0xA($a1)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801D33D8
     addu $a0, $v1, $zero
    addiu $v0, $a0, -0x1
    j .L801D345C
     sb $v0, 0xA($a1)
.L801D3254:
    lbu $v0, 0xA($a1)
    lb $v1, 0xC($a1)
    addiu $v0, $v0, 0x1
    sb $v0, 0xA($a1)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801D33D8
     nop
    j .L801D33D8
     sb $zero, 0xA($a1)
.L801D3280:
    lb $v0, 0xC($a1)
    lb $v1, 0xA($a1)
    addiu $v0, $v0, -0x1
    bne $v1, $v0, .L801D32BC
     nop
    lb $a0, 0xD($a1)
    lb $v1, 0xB($a1)
    addiu $v0, $a0, -0x1
    bne $v1, $v0, .L801D32BC
     nop
    lh $v0, 0x6($a1)
    lh $v1, 0x2($a1)
    subu $v0, $v0, $a0
    beq $v1, $v0, .L801D345C
     nop
.L801D32BC:
    lbu $v0, 0xA($a1)
    lb $v1, 0xC($a1)
    addiu $v0, $v0, 0x1
    sb $v0, 0xA($a1)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801D33D8
     nop
    lb $v0, 0xB($a1)
    lb $v1, 0xC($a1)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801D32FC
     sb $zero, 0xA($a1)
    sb $zero, 0xA($a1)
.L801D32FC:
    lbu $v0, 0xB($a1)
    lb $v1, 0xD($a1)
    addiu $v0, $v0, 0x1
    sb $v0, 0xB($a1)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801D33D8
     addu $a0, $v1, $zero
    addiu $v0, $a0, -0x1
    lh $v1, 0x6($a1)
    lb $a0, 0xD($a1)
    sb $v0, 0xB($a1)
    lh $v0, 0x2($a1)
    subu $v1, $v1, $a0
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801D33D8
     addiu $v0, $zero, -0x1
    sb $v0, 0xF($a1)
    ori $v0, $zero, 0x2
    j .L801D33D8
     sh $v0, 0x8($a1)
.L801D3354:
    andi $v0, $v1, 0x8
    beq $v0, $zero, .L801D33A4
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
    beq $v0, $zero, .L801D33D8
     subu $v0, $a0, $a2
    j .L801D345C
     sh $v0, 0x2($a1)
.L801D33A4:
    beq $v0, $zero, .L801D345C
     nop
    lbu $v0, 0xD($a1)
    lhu $v1, 0x2($a1)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    subu $v1, $v1, $v0
    sh $v1, 0x2($a1)
    sll $v1, $v1, 16
    bgez $v1, .L801D33D8
     nop
    j .L801D345C
     sh $zero, 0x2($a1)
.L801D33D8:
    jal PlayLoadMenuSound
     ori $a0, $zero, 0x1
    j .L801D345C
     nop
.L801D33E8:
    beq $v1, $v0, .L801D3400
     ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D3428
     addiu $v1, $zero, -0x8
    j .L801D345C
     nop
.L801D3400:
    lbu $v0, 0xF($a1)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, 0xF($a1)
    sll $v0, $v0, 24
    bne $v0, $zero, .L801D345C
     nop
    sh $zero, 0x8($a1)
    j .L801D345C
     sb $zero, 0xF($a1)
.L801D3428:
    lbu $v0, 0xF($a1)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, 0xF($a1)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    bne $v0, $v1, .L801D345C
     nop
    lhu $v0, 0x2($a1)
    sh $zero, 0x8($a1)
    sb $zero, 0xF($a1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($a1)
.L801D345C:
    lw $ra, 0x40($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop
