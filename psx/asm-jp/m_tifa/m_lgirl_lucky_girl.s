# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tifa 801B11D8 AddTifaTrailRecordPoint
# WHAT IT DOES: Puts a place at the head of a trail's ring.
# HOW: The head goes round the ring. When the ring is full, the oldest place is given up.
# Entry: the ring, the place. Exit: the ring with the place in it.
.section .text.AddTifaTrailRecordPoint, "ax", @progbits
.globl AddTifaTrailRecordPoint
AddTifaTrailRecordPoint:
    addu $a2, $a0, $zero
    lw $t1, 0x4($a2)
    lw $a0, 0x0($a2)
    lw $t0, 0x8($a2)
    lw $v1, 0x10($a2)
    addu $a3, $a0, $zero
    sll $v0, $a3, 2
    addiu $a3, $a3, 0x1
    sw $v1, 0x14($a2)
    lw $v1, 0xC($a2)
    addu $v0, $v0, $a2
    sw $a0, 0x10($a2)
    sw $a1, 0x18($v0)
    slt $v0, $a3, $v1
    bne $v0, $zero, .L801B121C
     addiu $t0, $t0, 0x1
    addu $a3, $zero, $zero
.L801B121C:
    slt $v0, $t0, $v1
    bne $v0, $zero, .L801B122C
     nop
    addu $t0, $v1, $zero
.L801B122C:
    bne $a3, $t1, .L801B1248
     sw $a3, 0x0($a2)
    addiu $t1, $t1, 0x1
    slt $v0, $t1, $v1
    bne $v0, $zero, .L801B1248
     addiu $t0, $t0, -0x1
    addu $t1, $zero, $zero
.L801B1248:
    sw $t1, 0x4($a2)
    sw $t0, 0x8($a2)
    jr $ra
     sw $v1, 0xC($a2)
