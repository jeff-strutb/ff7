# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_jibasiri 801B0180 DrawJibasiriWhirl
# WHAT IT DOES: Draws one whirl at the ground.
# HOW: A model that turns round its upright axis, grows and gets darker for 30 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawJibasiriWhirl, "ax", @progbits
.globl DrawJibasiriWhirl
DrawJibasiriWhirl:
    addiu $sp, $sp, -0x68
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x58($sp)
    addiu $s0, $sp, 0x38
    sw $ra, 0x60($sp)
    sw $s1, 0x5C($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0x2($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    sll $v0, $v0, 6
    jal RotMatrixYXZ
     sh $v0, 0x12($sp)
    lh $v0, 0x2($s1)
    lui $a1, %hi(jibasiri_whirl_scale)
    addiu $a1, $a1, %lo(jibasiri_whirl_scale)
    sll $v0, $v0, 8
    addiu $v0, $v0, 0x3000
    lui $at, %hi(D_801C18E8)
    sw $v0, %lo(D_801C18E8)($at)
    sw $v0, 0x0($a1)
    lh $v0, 0x2($s1)
    nop
    sll $v0, $v0, 8
    addiu $v0, $v0, 0x2000
    lui $at, %hi(D_801C18E4)
    sw $v0, %lo(D_801C18E4)($at)
    jal ScaleMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addu $a1, $s0, $zero
    sw $v0, 0x4C($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x18
    sw $v0, 0x50($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x54($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $t0, %hi(D_801C18A6)
    addiu $t0, $t0, %lo(D_801C18A6)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    ori $v0, $zero, 0x80
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v1, 0x2($s1)
    lui $a3, %hi(jibasiri_packet_pointer)
    lw $a3, %lo(jibasiri_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    jal DrawEffectModel
     sh $v0, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(jibasiri_packet_pointer)
    sw $v0, %lo(jibasiri_packet_pointer)($at)
    bne $v1, $zero, .L801B02C4
     ori $v1, $zero, 0x1E
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B02C4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B02C4:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop
