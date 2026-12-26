# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 80026448 MenuCursorInit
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

# @routine main 800264A8 MenuCursorMove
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
    bne $v1, $zero, .L8002693C
     ori $v0, $zero, 0x1
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x1000
    beq $v0, $zero, .L80026564
     andi $v0, $v1, 0x4000
    lbu $v0, 0xB($a1)
    lb $v1, 0x11($a1)
    addiu $v0, $v0, -0x1
    beq $v1, $zero, .L80026508
     sb $v0, 0xB($a1)
    bltz $v1, .L800269B0
     slti $v0, $v1, 0x3
    beq $v0, $zero, .L800269B0
     nop
    j .L80026540
     nop
.L80026508:
    sll $v0, $v0, 24
    bgez $v0, .L8002692C
     nop
    lh $v0, 0x2($a1)
    sb $zero, 0xB($a1)
    blez $v0, .L800269B0
     addu $v1, $v0, $zero
    addiu $v0, $v1, -0x1
    ori $a0, $zero, 0x1
    sh $v0, 0x2($a1)
    addiu $v0, $zero, -0x3
    sb $v0, 0xF($a1)
    j .L800265E0
     ori $v0, $zero, 0x1
.L80026540:
    lb $v0, 0xB($a1)
    nop
    bgez $v0, .L8002692C
     nop
    lbu $v0, 0xD($a1)
    nop
    addiu $v0, $v0, -0x1
    j .L8002692C
     sb $v0, 0xB($a1)
.L80026564:
    beq $v0, $zero, .L80026610
     andi $v0, $v1, 0x8000
    lbu $v0, 0xB($a1)
    lb $v1, 0x11($a1)
    addiu $v0, $v0, 0x1
    beq $v1, $zero, .L80026598
     sb $v0, 0xB($a1)
    bltz $v1, .L800269B0
     slti $v0, $v1, 0x3
    beq $v0, $zero, .L800269B0
     nop
    j .L800265F0
     nop
.L80026598:
    sll $v0, $v0, 24
    lb $v1, 0xD($a1)
    sra $v0, $v0, 24
    slt $v0, $v0, $v1
    bne $v0, $zero, .L8002692C
     addu $a0, $v1, $zero
    addiu $v0, $a0, -0x1
    lh $v1, 0x6($a1)
    lb $a0, 0xD($a1)
    sb $v0, 0xB($a1)
    lh $v0, 0x2($a1)
    subu $v1, $v1, $a0
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800269B0
     ori $a0, $zero, 0x1
    addiu $v0, $zero, -0x1
    sb $v0, 0xF($a1)
    ori $v0, $zero, 0x2
.L800265E0:
    jal SoundPlayForCursor
     sh $v0, 0x8($a1)
    j .L800269B0
     nop
.L800265F0:
    lb $v0, 0xB($a1)
    lb $v1, 0xD($a1)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L8002692C
     nop
    j .L8002692C
     sb $zero, 0xB($a1)
.L80026610:
    beq $v0, $zero, .L80026730
     ori $v0, $zero, 0x1
    lb $v1, 0x10($a1)
    nop
    beq $v1, $v0, .L80026678
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L80026640
     nop
    beq $v1, $zero, .L80026654
     nop
    j .L800269B0
     nop
.L80026640:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800266A8
     nop
    j .L800269B0
     nop
.L80026654:
    lbu $v0, 0xA($a1)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, 0xA($a1)
    sll $v0, $v0, 24
    bgez $v0, .L8002692C
     nop
    j .L800269B0
     sb $zero, 0xA($a1)
.L80026678:
    lbu $v0, 0xA($a1)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, 0xA($a1)
    sll $v0, $v0, 24
    bgez $v0, .L8002692C
     nop
    lbu $v0, 0xC($a1)
    nop
    addiu $v0, $v0, -0x1
    j .L8002692C
     sb $v0, 0xA($a1)
.L800266A8:
    lhu $v0, 0xA($a1)
    nop
    bne $v0, $zero, .L800266C8
     nop
    lh $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800269B0
     nop
.L800266C8:
    lbu $v0, 0xA($a1)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, 0xA($a1)
    sll $v0, $v0, 24
    bgez $v0, .L8002692C
     nop
    lbu $v0, 0xC($a1)
    lbu $v1, 0xB($a1)
    addiu $v0, $v0, -0x1
    addiu $v1, $v1, -0x1
    sb $v1, 0xB($a1)
    sll $v1, $v1, 24
    bgez $v1, .L8002692C
     sb $v0, 0xA($a1)
    lh $v0, 0x2($a1)
    sb $zero, 0xB($a1)
    blez $v0, .L8002692C
     addu $v1, $v0, $zero
    addiu $v0, $v1, -0x1
    sh $v0, 0x2($a1)
    addiu $v0, $zero, -0x3
    sb $v0, 0xF($a1)
    ori $v0, $zero, 0x1
    j .L8002692C
     sh $v0, 0x8($a1)
.L80026730:
    andi $v0, $v1, 0x2000
    beq $v0, $zero, .L800268A8
     ori $v0, $zero, 0x1
    lb $v1, 0x10($a1)
    nop
    beq $v1, $v0, .L800267A8
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L80026764
     nop
    beq $v1, $zero, .L80026778
     nop
    j .L800269B0
     nop
.L80026764:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800267D4
     nop
    j .L800269B0
     nop
.L80026778:
    lbu $v0, 0xA($a1)
    lb $v1, 0xC($a1)
    addiu $v0, $v0, 0x1
    sb $v0, 0xA($a1)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    slt $v0, $v0, $v1
    bne $v0, $zero, .L8002692C
     addu $a0, $v1, $zero
    addiu $v0, $a0, -0x1
    j .L800269B0
     sb $v0, 0xA($a1)
.L800267A8:
    lbu $v0, 0xA($a1)
    lb $v1, 0xC($a1)
    addiu $v0, $v0, 0x1
    sb $v0, 0xA($a1)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    slt $v0, $v0, $v1
    bne $v0, $zero, .L8002692C
     nop
    j .L8002692C
     sb $zero, 0xA($a1)
.L800267D4:
    lb $v0, 0xC($a1)
    lb $v1, 0xA($a1)
    addiu $v0, $v0, -0x1
    bne $v1, $v0, .L80026810
     nop
    lb $a0, 0xD($a1)
    lb $v1, 0xB($a1)
    addiu $v0, $a0, -0x1
    bne $v1, $v0, .L80026810
     nop
    lh $v0, 0x6($a1)
    lh $v1, 0x2($a1)
    subu $v0, $v0, $a0
    beq $v1, $v0, .L800269B0
     nop
.L80026810:
    lbu $v0, 0xA($a1)
    lb $v1, 0xC($a1)
    addiu $v0, $v0, 0x1
    sb $v0, 0xA($a1)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    slt $v0, $v0, $v1
    bne $v0, $zero, .L8002692C
     nop
    lb $v0, 0xB($a1)
    lb $v1, 0xC($a1)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L80026850
     sb $zero, 0xA($a1)
    sb $zero, 0xA($a1)
.L80026850:
    lbu $v0, 0xB($a1)
    lb $v1, 0xD($a1)
    addiu $v0, $v0, 0x1
    sb $v0, 0xB($a1)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    slt $v0, $v0, $v1
    bne $v0, $zero, .L8002692C
     addu $a0, $v1, $zero
    addiu $v0, $a0, -0x1
    lh $v1, 0x6($a1)
    lb $a0, 0xD($a1)
    sb $v0, 0xB($a1)
    lh $v0, 0x2($a1)
    subu $v1, $v1, $a0
    slt $v0, $v0, $v1
    beq $v0, $zero, .L8002692C
     addiu $v0, $zero, -0x1
    sb $v0, 0xF($a1)
    ori $v0, $zero, 0x2
    j .L8002692C
     sh $v0, 0x8($a1)
.L800268A8:
    andi $v0, $v1, 0x8
    beq $v0, $zero, .L800268F8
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
    beq $v0, $zero, .L8002692C
     subu $v0, $a0, $a2
    j .L800269B0
     sh $v0, 0x2($a1)
.L800268F8:
    beq $v0, $zero, .L800269B0
     nop
    lbu $v0, 0xD($a1)
    lhu $v1, 0x2($a1)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    subu $v1, $v1, $v0
    sh $v1, 0x2($a1)
    sll $v1, $v1, 16
    bgez $v1, .L8002692C
     nop
    j .L800269B0
     sh $zero, 0x2($a1)
.L8002692C:
    jal SoundPlayForCursor
     ori $a0, $zero, 0x1
    j .L800269B0
     nop
.L8002693C:
    beq $v1, $v0, .L80026954
     ori $v0, $zero, 0x2
    beq $v1, $v0, .L8002697C
     addiu $v1, $zero, -0x4
    j .L800269B0
     nop
.L80026954:
    lbu $v0, 0xF($a1)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, 0xF($a1)
    sll $v0, $v0, 24
    bne $v0, $zero, .L800269B0
     nop
    sh $zero, 0x8($a1)
    j .L800269B0
     sb $zero, 0xF($a1)
.L8002697C:
    lbu $v0, 0xF($a1)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, 0xF($a1)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    bne $v0, $v1, .L800269B0
     nop
    lhu $v0, 0x2($a1)
    sh $zero, 0x8($a1)
    sb $zero, 0xF($a1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($a1)
.L800269B0:
    lw $ra, 0x40($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop
