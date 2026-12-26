# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sekika 801B1A5C MovePetrifyPieces
# WHAT IT DOES: Moves the pieces of the stone on by one frame.
# HOW: They fall, faster by 20 in each frame, and jump up again from the height they burst at.
# Entry: nothing. Exit: the places and the steps of the pieces.
.section .text.MovePetrifyPieces, "ax", @progbits
.globl MovePetrifyPieces
MovePetrifyPieces:
    addu $a3, $zero, $zero
.L801B1A60:
    sll $v0, $a3, 16
    sra $a2, $v0, 13
    lui $at, %hi(petrify_piece_places)
    addiu $at, $at, %lo(petrify_piece_places)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    lui $at, %hi(petrify_piece_ways)
    addiu $at, $at, %lo(petrify_piece_ways)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801E5C72)
    addiu $at, $at, %lo(D_801E5C72)
    addu $at, $at, $a2
    lhu $a0, 0x0($at)
    lui $at, %hi(D_801E5C74)
    addiu $at, $at, %lo(D_801E5C74)
    addu $at, $at, $a2
    lhu $a1, 0x0($at)
    addu $v0, $v0, $v1
    lui $at, %hi(petrify_piece_places)
    addiu $at, $at, %lo(petrify_piece_places)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    lui $at, %hi(D_801E5872)
    addiu $at, $at, %lo(D_801E5872)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801E5874)
    addiu $at, $at, %lo(D_801E5874)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    addu $v0, $v0, $a0
    lui $at, %hi(D_801E5872)
    addiu $at, $at, %lo(D_801E5872)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    lui $at, %hi(D_801E5C72)
    addiu $at, $at, %lo(D_801E5C72)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    addu $v1, $v1, $a1
    lui $at, %hi(D_801E5874)
    addiu $at, $at, %lo(D_801E5874)
    addu $at, $at, $a2
    sh $v1, 0x0($at)
    lui $at, %hi(D_801E5872)
    addiu $at, $at, %lo(D_801E5872)
    addu $at, $at, $a2
    lh $v1, 0x0($at)
    addiu $v0, $v0, 0x14
    lui $at, %hi(D_801E5C72)
    addiu $at, $at, %lo(D_801E5C72)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    blez $v1, .L801B1B78
     addiu $v0, $a3, 0x1
    lui $at, %hi(D_801E5C72)
    addiu $at, $at, %lo(D_801E5C72)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801E5872)
    addiu $at, $at, %lo(D_801E5872)
    addu $at, $at, $a2
    sh $zero, 0x0($at)
    subu $v0, $zero, $v0
    lui $at, %hi(D_801E5C72)
    addiu $at, $at, %lo(D_801E5C72)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    addiu $v0, $a3, 0x1
.L801B1B78:
    addu $a3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x80
    bne $v0, $zero, .L801B1A60
     nop
    jr $ra
     nop
