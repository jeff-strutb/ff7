# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tbreath 801B0E8C DrawElectricBlastStone
# WHAT IT DOES: Draws one stone that flies up from the ground and moves it on.
# HOW: It goes 400 up and turns by a sixteenth in each frame, and gets darker. It ends after 15 frames.
# Entry: nothing; the running task holds the place, the turn in valueC and which model it is in stepC. Exit: the packet pointer moves on.
.section .text.DrawElectricBlastStone, "ax", @progbits
.globl DrawElectricBlastStone
DrawElectricBlastStone:
    addiu $sp, $sp, -0x68
    addiu $a0, $sp, 0x50
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sh $zero, 0x52($sp)
    sh $zero, 0x50($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0x14($s1)
    addiu $a1, $sp, 0x10
    jal RotMatrix
     sh $v0, 0x54($sp)
    addiu $a0, $sp, 0x10
    lui $a1, %hi(electric_blast_stone_scale)
    addiu $a1, $a1, %lo(electric_blast_stone_scale)
    ori $v0, $zero, 0x1000
    lui $at, %hi(D_801D72B8)
    sw $v0, %lo(D_801D72B8)($at)
    lui $at, %hi(D_801D72B4)
    sw $v0, %lo(D_801D72B4)($at)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $t0, %hi(D_801D7252)
    addiu $t0, $t0, %lo(D_801D7252)
    addiu $a0, $t0, -0xA
    ori $v0, $zero, 0x80
    ori $a2, $zero, 0xC
    lh $v1, 0x2($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    sh $v0, 0x0($t0)
    lh $v0, 0x16($s1)
    lui $a3, %hi(electric_blast_packet_pointer)
    lw $a3, %lo(electric_blast_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(electric_blast_stone_models)
    addiu $at, $at, %lo(electric_blast_stone_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, -0xA($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(electric_blast_packet_pointer)
    sw $v0, %lo(electric_blast_packet_pointer)($at)
    bne $v1, $zero, .L801B0FE4
     nop
    lhu $v0, 0x6($s1)
    lhu $v1, 0x14($s1)
    addiu $v0, $v0, -0x190
    sh $v0, 0x6($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x100
    sh $v1, 0x14($s1)
    ori $v1, $zero, 0xF
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0FE4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0FE4:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop
