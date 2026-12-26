# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tupon 801B1E40 TakeTyphonPiece
# WHAT IT DOES: Starts a piece.
# HOW: Takes the first free place, gives it the routine and sets its state and frame to 0.
# Entry: the routine that runs it. Exit: its record, or 0 when the list is full.
.section .text.TakeTyphonPiece, "ax", @progbits
.globl TakeTyphonPiece
TakeTyphonPiece:
    addu $a2, $zero, $zero
    lui $a3, %hi(typhon_pieces)
    addiu $a3, $a3, %lo(typhon_pieces)
    addu $a1, $zero, $zero
    lui $v1, %hi(typhon_piece_routines)
    addiu $v1, $v1, %lo(typhon_piece_routines)
.L801B1E58:
    lw $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L801B1E94
     addu $v0, $a3, $zero
    sw $a0, 0x0($v1)
    lui $at, %hi(typhon_pieces)
    addiu $at, $at, %lo(typhon_pieces)
    addu $at, $at, $a1
    sh $zero, 0x0($at)
    lui $at, %hi(D_801EDE46)
    addiu $at, $at, %lo(D_801EDE46)
    addu $at, $at, $a1
    sh $zero, 0x0($at)
    j .L801B1EB0
     nop
.L801B1E94:
    addiu $a3, $a3, 0x1C
    addiu $a1, $a1, 0x1C
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x12C
    bne $v0, $zero, .L801B1E58
     addiu $v1, $v1, 0x4
    addu $v0, $zero, $zero
.L801B1EB0:
    jr $ra
     nop

# @routine m_tupon 801B1EB8 RunTyphonPieces
# WHAT IT DOES: Runs all pieces, once in each frame.
# HOW: A piece whose state has become -1 is taken out. The task ends when no piece is left and no other task runs.
# Entry: nothing. Exit: nothing.
.section .text.RunTyphonPieces, "ax", @progbits
.globl RunTyphonPieces
RunTyphonPieces:
    addiu $sp, $sp, -0x30
    sw $s4, 0x20($sp)
    addu $s4, $zero, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $s0, 0x10($sp)
    lui $s0, %hi(typhon_piece_routines)
    addiu $s0, $s0, %lo(typhon_piece_routines)
    sw $s2, 0x18($sp)
    lui $s2, %hi(typhon_pieces)
    addiu $s2, $s2, %lo(typhon_pieces)
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sll $v0, $v0, 5
    addu $s5, $v0, $v1
.L801B1F0C:
    lw $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L801B1F4C
     nop
    jalr $v0
     addu $a0, $s2, $zero
    lui $at, %hi(typhon_pieces)
    addiu $at, $at, %lo(typhon_pieces)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L801B1F48
     nop
    j .L801B1F4C
     sw $zero, 0x0($s0)
.L801B1F48:
    addiu $s4, $s4, 0x1
.L801B1F4C:
    addiu $s0, $s0, 0x4
    addiu $s2, $s2, 0x1C
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x12C
    bne $v0, $zero, .L801B1F0C
     addiu $s1, $s1, 0x1C
    bne $s4, $zero, .L801B1F88
     nop
    lui $v0, %hi(effect_task_count)
    lh $v0, %lo(effect_task_count)($v0)
    nop
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L801B1F88
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B1F88:
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
