# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_atomic 801B0020 AtomicPacketBufferTask
# WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
# HOW: A task that changes between two buffers, as the other one is still being drawn. It ends itself when fewer than two effects' tasks are
#      left. The matrix that DrawAtomicGround starts from lies in front of it.
# Entry: nothing. Exit: the buffer's address in the effect's global.
.section .text.AtomicPacketBufferTask, "ax", @progbits
.globl AtomicPacketBufferTask
AtomicPacketBufferTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $a0, $v0, $v1
    lh $v1, 0x2($a0)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 14
    lui $v1, %hi(atomic_packet_buffers)
    addiu $v1, $v1, %lo(atomic_packet_buffers)
    addu $v0, $v0, $v1
    lui $at, %hi(atomic_packet)
    sw $v0, %lo(atomic_packet)($at)
    lhu $v0, 0x2($a0)
    lui $v1, %hi(effect_task_count)
    lh $v1, %lo(effect_task_count)($v1)
    xori $v0, $v0, 0x1
    slti $v1, $v1, 0x2
    beq $v1, $zero, .L801B0084
     sh $v0, 0x2($a0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($a0)
.L801B0084:
    jr $ra
     nop

# @routine m_atomic 801B008C SetAtomicPictureMatrix
# WHAT IT DOES: Sets the matrix for a picture that has a turn and a size of its own but always faces the camera. Nothing in the program calls it.
# HOW: Only the place goes through the camera's matrix. The turn is multiplied by a matrix that holds nothing but the size.
# Entry: the place, the turn, the size. Exit: the geometry processor holds the matrix.
.section .text.SetAtomicPictureMatrix, "ax", @progbits
.globl SetAtomicPictureMatrix
SetAtomicPictureMatrix:
    addiu $sp, $sp, -0x80
    sw $s2, 0x70($sp)
    addu $s2, $a0, $zero
    sw $s3, 0x74($sp)
    addu $s3, $a1, $zero
    sw $s1, 0x6C($sp)
    addu $s1, $a2, $zero
    addu $a0, $zero, $zero
    addiu $a1, $sp, 0x10
    sw $ra, 0x78($sp)
    sw $s0, 0x68($sp)
.L801B00B8:
    sll $v0, $a0, 16
    addiu $v1, $a0, 0x1
    addu $a0, $v1, $zero
    sra $v0, $v0, 15
    addu $v0, $v0, $a1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x3
    sh $zero, 0x2C($v0)
    sh $zero, 0x26($v0)
    bne $v1, $zero, .L801B00B8
     sh $zero, 0x20($v0)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s2, $zero
    addiu $a1, $sp, 0x44
    jal RotTrans
     addiu $a2, $sp, 0x60
    addu $a0, $s3, $zero
    addiu $a1, $sp, 0x10
    sh $s1, 0x40($sp)
    sh $s1, 0x38($sp)
    jal RotMatrixYXZ
     sh $s1, 0x30($sp)
    addiu $s0, $sp, 0x30
    addu $a0, $s0, $zero
    jal MulMatrix
     addiu $a1, $sp, 0x10
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lw $ra, 0x78($sp)
    lw $s3, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop
