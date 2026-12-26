# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 800263F4 MenuCursorInit
# WHAT IT DOES: Fills the record of a menu cursor.
# HOW: Writes the values one after the other.
# Entry: the cursor and its values. Exit: nothing.
.section .text.MenuCursorInit, "ax", @progbits
.globl MenuCursorInit
MenuCursorInit:
    lw $v0, 0x10($sp)
    lw $v1, 0x14($sp)
    lw $t0, 0x18($sp)
    lw $t1, 0x1C($sp)
    lw $t2, 0x20($sp)
    lw $t3, 0x24($sp)
    lw $t4, 0x28($sp)
    lw $t5, 0x2C($sp)
    lw $t6, 0x30($sp)
    lhu $t7, 0x34($sp)
    sb $a1, 0xA($a0)
    sb $a2, 0xB($a0)
    sb $a3, 0xC($a0)
    sb $v0, 0xD($a0)
    sh $v1, 0x0($a0)
    sh $t0, 0x2($a0)
    sh $t1, 0x4($a0)
    sh $t2, 0x6($a0)
    sb $t3, 0xE($a0)
    sb $t4, 0xF($a0)
    sb $t5, 0x10($a0)
    sb $t6, 0x11($a0)
    jr $ra
     sh $t7, 0x8($a0)

# @routine main 80026454 MenuCursorMove
# WHAT IT DOES: Moves a menu cursor by the buttons and scrolls its list.
# HOW: At the end of the window the cursor stops, goes round, or goes on in the next row, as its record
# says, and the list scrolls by one row in a few pictures. L1 and R1 turn a whole window. While the list
# scrolls the buttons do nothing.
# Entry: the cursor. Exit: nothing.
.section .text.MenuCursorMove, "ax", @progbits
.globl MenuCursorMove
MenuCursorMove:
    addiu $sp, $sp, -0x48
    addu $a1, $a0, $zero
    sw $ra, 0x40($sp)
    lh $v1, 0x8($a1)
    nop
    bne $v1, $zero, .L800268E8
     ori $v0, $zero, 0x1
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x1000
    beq $v0, $zero, .L80026510
     andi $v0, $v1, 0x4000
    lbu $v0, 0xB($a1)
    lb $v1, 0x11($a1)
    addiu $v0, $v0, -0x1
    beq $v1, $zero, .L800264B4
     sb $v0, 0xB($a1)
    bltz $v1, .L8002695C
     slti $v0, $v1, 0x3
    beq $v0, $zero, .L8002695C
     nop
    j .L800264EC
     nop
.L800264B4:
    sll $v0, $v0, 24
    bgez $v0, .L800268D8
     nop
    lh $v0, 0x2($a1)
    sb $zero, 0xB($a1)
    blez $v0, .L8002695C
     addu $v1, $v0, $zero
    addiu $v0, $v1, -0x1
    ori $a0, $zero, 0x1
    sh $v0, 0x2($a1)
    addiu $v0, $zero, -0x3
    sb $v0, 0xF($a1)
    j .L8002658C
     ori $v0, $zero, 0x1
.L800264EC:
    lb $v0, 0xB($a1)
    nop
    bgez $v0, .L800268D8
     nop
    lbu $v0, 0xD($a1)
    nop
    addiu $v0, $v0, -0x1
    j .L800268D8
     sb $v0, 0xB($a1)
.L80026510:
    beq $v0, $zero, .L800265BC
     andi $v0, $v1, 0x8000
    lbu $v0, 0xB($a1)
    lb $v1, 0x11($a1)
    addiu $v0, $v0, 0x1
    beq $v1, $zero, .L80026544
     sb $v0, 0xB($a1)
    bltz $v1, .L8002695C
     slti $v0, $v1, 0x3
    beq $v0, $zero, .L8002695C
     nop
    j .L8002659C
     nop
.L80026544:
    sll $v0, $v0, 24
    lb $v1, 0xD($a1)
    sra $v0, $v0, 24
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800268D8
     addu $a0, $v1, $zero
    addiu $v0, $a0, -0x1
    lh $v1, 0x6($a1)
    lb $a0, 0xD($a1)
    sb $v0, 0xB($a1)
    lh $v0, 0x2($a1)
    subu $v1, $v1, $a0
    slt $v0, $v0, $v1
    beq $v0, $zero, .L8002695C
     ori $a0, $zero, 0x1
    addiu $v0, $zero, -0x1
    sb $v0, 0xF($a1)
    ori $v0, $zero, 0x2
.L8002658C:
    jal SoundPlayForCursor
     sh $v0, 0x8($a1)
    j .L8002695C
     nop
.L8002659C:
    lb $v0, 0xB($a1)
    lb $v1, 0xD($a1)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800268D8
     nop
    j .L800268D8
     sb $zero, 0xB($a1)
.L800265BC:
    beq $v0, $zero, .L800266DC
     ori $v0, $zero, 0x1
    lb $v1, 0x10($a1)
    nop
    beq $v1, $v0, .L80026624
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800265EC
     nop
    beq $v1, $zero, .L80026600
     nop
    j .L8002695C
     nop
.L800265EC:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L80026654
     nop
    j .L8002695C
     nop
.L80026600:
    lbu $v0, 0xA($a1)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, 0xA($a1)
    sll $v0, $v0, 24
    bgez $v0, .L800268D8
     nop
    j .L8002695C
     sb $zero, 0xA($a1)
.L80026624:
    lbu $v0, 0xA($a1)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, 0xA($a1)
    sll $v0, $v0, 24
    bgez $v0, .L800268D8
     nop
    lbu $v0, 0xC($a1)
    nop
    addiu $v0, $v0, -0x1
    j .L800268D8
     sb $v0, 0xA($a1)
.L80026654:
    lhu $v0, 0xA($a1)
    nop
    bne $v0, $zero, .L80026674
     nop
    lh $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L8002695C
     nop
.L80026674:
    lbu $v0, 0xA($a1)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, 0xA($a1)
    sll $v0, $v0, 24
    bgez $v0, .L800268D8
     nop
    lbu $v0, 0xC($a1)
    lbu $v1, 0xB($a1)
    addiu $v0, $v0, -0x1
    addiu $v1, $v1, -0x1
    sb $v1, 0xB($a1)
    sll $v1, $v1, 24
    bgez $v1, .L800268D8
     sb $v0, 0xA($a1)
    lh $v0, 0x2($a1)
    sb $zero, 0xB($a1)
    blez $v0, .L800268D8
     addu $v1, $v0, $zero
    addiu $v0, $v1, -0x1
    sh $v0, 0x2($a1)
    addiu $v0, $zero, -0x3
    sb $v0, 0xF($a1)
    ori $v0, $zero, 0x1
    j .L800268D8
     sh $v0, 0x8($a1)
.L800266DC:
    andi $v0, $v1, 0x2000
    beq $v0, $zero, .L80026854
     ori $v0, $zero, 0x1
    lb $v1, 0x10($a1)
    nop
    beq $v1, $v0, .L80026754
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L80026710
     nop
    beq $v1, $zero, .L80026724
     nop
    j .L8002695C
     nop
.L80026710:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L80026780
     nop
    j .L8002695C
     nop
.L80026724:
    lbu $v0, 0xA($a1)
    lb $v1, 0xC($a1)
    addiu $v0, $v0, 0x1
    sb $v0, 0xA($a1)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800268D8
     addu $a0, $v1, $zero
    addiu $v0, $a0, -0x1
    j .L8002695C
     sb $v0, 0xA($a1)
.L80026754:
    lbu $v0, 0xA($a1)
    lb $v1, 0xC($a1)
    addiu $v0, $v0, 0x1
    sb $v0, 0xA($a1)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800268D8
     nop
    j .L800268D8
     sb $zero, 0xA($a1)
.L80026780:
    lb $v0, 0xC($a1)
    lb $v1, 0xA($a1)
    addiu $v0, $v0, -0x1
    bne $v1, $v0, .L800267BC
     nop
    lb $a0, 0xD($a1)
    lb $v1, 0xB($a1)
    addiu $v0, $a0, -0x1
    bne $v1, $v0, .L800267BC
     nop
    lh $v0, 0x6($a1)
    lh $v1, 0x2($a1)
    subu $v0, $v0, $a0
    beq $v1, $v0, .L8002695C
     nop
.L800267BC:
    lbu $v0, 0xA($a1)
    lb $v1, 0xC($a1)
    addiu $v0, $v0, 0x1
    sb $v0, 0xA($a1)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800268D8
     nop
    lb $v0, 0xB($a1)
    lb $v1, 0xC($a1)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800267FC
     sb $zero, 0xA($a1)
    sb $zero, 0xA($a1)
.L800267FC:
    lbu $v0, 0xB($a1)
    lb $v1, 0xD($a1)
    addiu $v0, $v0, 0x1
    sb $v0, 0xB($a1)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800268D8
     addu $a0, $v1, $zero
    addiu $v0, $a0, -0x1
    lh $v1, 0x6($a1)
    lb $a0, 0xD($a1)
    sb $v0, 0xB($a1)
    lh $v0, 0x2($a1)
    subu $v1, $v1, $a0
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800268D8
     addiu $v0, $zero, -0x1
    sb $v0, 0xF($a1)
    ori $v0, $zero, 0x2
    j .L800268D8
     sh $v0, 0x8($a1)
.L80026854:
    andi $v0, $v1, 0x8
    beq $v0, $zero, .L800268A4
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
    beq $v0, $zero, .L800268D8
     subu $v0, $a0, $a2
    j .L8002695C
     sh $v0, 0x2($a1)
.L800268A4:
    beq $v0, $zero, .L8002695C
     nop
    lbu $v0, 0xD($a1)
    lhu $v1, 0x2($a1)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    subu $v1, $v1, $v0
    sh $v1, 0x2($a1)
    sll $v1, $v1, 16
    bgez $v1, .L800268D8
     nop
    j .L8002695C
     sh $zero, 0x2($a1)
.L800268D8:
    jal SoundPlayForCursor
     ori $a0, $zero, 0x1
    j .L8002695C
     nop
.L800268E8:
    beq $v1, $v0, .L80026900
     ori $v0, $zero, 0x2
    beq $v1, $v0, .L80026928
     addiu $v1, $zero, -0x4
    j .L8002695C
     nop
.L80026900:
    lbu $v0, 0xF($a1)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, 0xF($a1)
    sll $v0, $v0, 24
    bne $v0, $zero, .L8002695C
     nop
    sh $zero, 0x8($a1)
    j .L8002695C
     sb $zero, 0xF($a1)
.L80026928:
    lbu $v0, 0xF($a1)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, 0xF($a1)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    bne $v0, $v1, .L8002695C
     nop
    lhu $v0, 0x2($a1)
    sh $zero, 0x8($a1)
    sb $zero, 0xF($a1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($a1)
.L8002695C:
    lw $ra, 0x40($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop
