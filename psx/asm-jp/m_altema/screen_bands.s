# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_altema 801B0580 DrawUltimaWhiteBands
# WHAT IT DOES: Covers the screen with bands of one colour.
# HOW: They lie one below the other from the top. All are half clear, so the picture gets lighter with their colour.
# Entry: what to draw with, the frame, which is not used. Exit: the next free place for a packet.
.section .text.DrawUltimaWhiteBands, "ax", @progbits
.globl DrawUltimaWhiteBands
DrawUltimaWhiteBands:
    addiu $sp, $sp, -0x8
    addu $t1, $a0, $zero
    addu $t2, $zero, $zero
    ori $t0, $zero, 0x13F
    addu $t3, $zero, $zero
    lw $v0, 0x3C($t1)
    lw $a2, 0x8($t1)
    lw $t6, 0x40($t1)
    lw $a3, 0x44($t1)
    blez $t6, .L801B0640
     sll $t5, $v0, 16
    ori $t9, $zero, 0x8
    ori $t8, $zero, 0x3A
    lui $t4, 0xFF
    ori $t4, $t4, 0xFFFF
    lui $t7, 0xFF00
    addiu $a1, $a2, 0x7
.L801B05C4:
    sw $t2, 0x11($a1)
    addu $t2, $t2, $t5
    sw $t0, 0x19($a1)
    addu $t0, $t0, $t5
    sw $t2, 0x1($a1)
    sw $t0, 0x9($a1)
    sw $a3, 0x15($a1)
    sw $a3, 0xD($a1)
    sw $a3, 0x5($a1)
    sw $a3, -0x3($a1)
    sb $t9, -0x4($a1)
    sb $t8, 0x0($a1)
    addiu $a1, $a1, 0x24
    addiu $t3, $t3, 0x1
    lw $v0, 0x0($t1)
    lw $v1, 0x0($a2)
    lw $v0, 0x10($v0)
    and $v1, $v1, $t7
    and $v0, $v0, $t4
    or $v1, $v1, $v0
    sw $v1, 0x0($a2)
    lw $v1, 0x0($t1)
    and $a0, $a2, $t4
    lw $v0, 0x10($v1)
    nop
    and $v0, $v0, $t7
    or $v0, $v0, $a0
    sw $v0, 0x10($v1)
    slt $v0, $t3, $t6
    bne $v0, $zero, .L801B05C4
     addiu $a2, $a2, 0x24
.L801B0640:
    addu $v0, $a2, $zero
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine m_altema 801B0650 DrawUltimaOpeningBands
# WHAT IT DOES: Draws the white that goes up and down from the screen's middle and leaves a clear strip that widens.
# HOW: Once upwards and once downwards. The bands the strip has reached are passed over; from there the colour
#      grows from band to band until it is white.
# Entry: what to draw with, how many bands are clear on each side. Exit: the next free place for a packet.
.section .text.DrawUltimaOpeningBands, "ax", @progbits
.globl DrawUltimaOpeningBands
DrawUltimaOpeningBands:
    addiu $sp, $sp, -0x18
    addu $t5, $a0, $zero
    lui $t0, 0x5A
    lui $a3, 0x5A
    ori $a3, $a3, 0x13F
    addu $a2, $zero, $zero
    addu $t2, $zero, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    lw $t1, 0x8($t5)
    lw $t7, 0x44($t5)
    lw $v0, 0x3C($t5)
    lw $t6, 0x40($t5)
    nop
    blez $t6, .L801B075C
     sll $t3, $v0, 16
    sll $v0, $a1, 16
    sra $t9, $v0, 16
    lui $t4, 0xFF
    ori $t4, $t4, 0xFFFF
    lui $t8, 0xFF00
    addiu $a1, $t1, 0x7
    slt $v0, $t2, $t9
.L801B06AC:
    beq $v0, $zero, .L801B06C0
     nop
    subu $t0, $t0, $t3
    j .L801B0748
     subu $a3, $a3, $t3
.L801B06C0:
    sw $t0, 0x11($a1)
    subu $t0, $t0, $t3
    sw $a3, 0x19($a1)
    subu $a3, $a3, $t3
    sw $a2, 0x15($a1)
    sw $a2, 0xD($a1)
    addu $a2, $a2, $t7
    slt $v0, $t4, $a2
    sw $t0, 0x1($a1)
    beq $v0, $zero, .L801B06F4
     sw $a3, 0x9($a1)
    lui $a2, 0xFF
    ori $a2, $a2, 0xFFFF
.L801B06F4:
    ori $v0, $zero, 0x8
    sb $v0, -0x4($a1)
    ori $v0, $zero, 0x3A
    sw $a2, 0x5($a1)
    sw $a2, -0x3($a1)
    sb $v0, 0x0($a1)
    addiu $a1, $a1, 0x24
    lw $v0, 0x0($t5)
    lw $v1, 0x0($t1)
    lw $v0, 0x10($v0)
    and $v1, $v1, $t8
    and $v0, $v0, $t4
    or $v1, $v1, $v0
    sw $v1, 0x0($t1)
    lw $v1, 0x0($t5)
    and $a0, $t1, $t4
    lw $v0, 0x10($v1)
    addiu $t1, $t1, 0x24
    and $v0, $v0, $t8
    or $v0, $v0, $a0
    sw $v0, 0x10($v1)
.L801B0748:
    addiu $t2, $t2, 0x1
    slt $v0, $t2, $t6
    bne $v0, $zero, .L801B06AC
     slt $v0, $t2, $t9
    lui $t0, 0x5A
.L801B075C:
    lui $a3, 0x5A
    ori $a3, $a3, 0x13F
    addu $a2, $zero, $zero
    lw $t7, 0x44($t5)
    blez $t6, .L801B083C
     addu $t2, $zero, $zero
    sll $v0, $s0, 16
    sra $t9, $v0, 16
    lui $t4, 0xFF
    ori $t4, $t4, 0xFFFF
    lui $t8, 0xFF00
    addiu $a1, $t1, 0x7
    slt $v0, $t2, $t9
.L801B0790:
    beq $v0, $zero, .L801B07A4
     nop
    addu $t0, $t0, $t3
    j .L801B082C
     addu $a3, $a3, $t3
.L801B07A4:
    sw $t0, 0x1($a1)
    addu $t0, $t0, $t3
    sw $a3, 0x9($a1)
    addu $a3, $a3, $t3
    sw $a2, 0x5($a1)
    sw $a2, -0x3($a1)
    addu $a2, $a2, $t7
    slt $v0, $t4, $a2
    sw $t0, 0x11($a1)
    beq $v0, $zero, .L801B07D8
     sw $a3, 0x19($a1)
    lui $a2, 0xFF
    ori $a2, $a2, 0xFFFF
.L801B07D8:
    ori $v0, $zero, 0x8
    sb $v0, -0x4($a1)
    ori $v0, $zero, 0x3A
    sw $a2, 0x15($a1)
    sw $a2, 0xD($a1)
    sb $v0, 0x0($a1)
    addiu $a1, $a1, 0x24
    lw $v0, 0x0($t5)
    lw $v1, 0x0($t1)
    lw $v0, 0x10($v0)
    and $v1, $v1, $t8
    and $v0, $v0, $t4
    or $v1, $v1, $v0
    sw $v1, 0x0($t1)
    lw $v1, 0x0($t5)
    and $a0, $t1, $t4
    lw $v0, 0x10($v1)
    addiu $t1, $t1, 0x24
    and $v0, $v0, $t8
    or $v0, $v0, $a0
    sw $v0, 0x10($v1)
.L801B082C:
    addiu $t2, $t2, 0x1
    slt $v0, $t2, $t6
    bne $v0, $zero, .L801B0790
     slt $v0, $t2, $t9
.L801B083C:
    addu $v0, $t1, $zero
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
