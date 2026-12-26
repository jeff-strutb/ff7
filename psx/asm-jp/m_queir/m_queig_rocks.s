# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_queir 801B1894 DrawQuake2Stone
# WHAT IT DOES: Draws one stone that flies up from the ground.
# HOW: A picture that always faces the camera. Its speed changes by the task's pull. From the fifth of its eight frames on it gets darker.
# Entry: nothing; the running task holds place, picture, size, speed and pull. Exit: the packet pointer moves on.
.section .text.DrawQuake2Stone, "ax", @progbits
.globl DrawQuake2Stone
DrawQuake2Stone:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lbu $v0, 0x12($s1)
    lui $s2, %hi(D_801C4474)
    addiu $s2, $s2, %lo(D_801C4474)
    sb $v0, 0x0($s2)
    lhu $v0, 0x14($s1)
    lui $s0, %hi(quake2_stone_matrix)
    addiu $s0, $s0, %lo(quake2_stone_matrix)
    sh $v0, 0x0($s0)
    lhu $v0, 0x14($s1)
    addu $a2, $s0, $zero
    lui $at, %hi(D_801C4488)
    sh $v0, %lo(D_801C4488)($at)
    lhu $a1, 0x14($s1)
    addiu $a0, $s1, 0x4
    sll $a1, $a1, 16
    sra $a1, $a1, 20
    jal PlaceBillboard
     subu $a1, $zero, $a1
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x4
    bne $v0, $zero, .L801B1958
     ori $a2, $zero, 0xC
    lui $a0, 0x2E80
    ori $a0, $a0, 0x8080
    addiu $v1, $v1, -0x4
    sll $v0, $v1, 8
    addu $v0, $v0, $v1
    sll $v0, $v0, 8
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    subu $a0, $a0, $v0
    lui $at, %hi(D_801C4478)
    sw $a0, %lo(D_801C4478)($at)
.L801B1958:
    addiu $a0, $s2, -0x4
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(quake2_packet)
    lw $a3, %lo(quake2_packet)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(quake2_packet)
    sw $v0, %lo(quake2_packet)($at)
    bne $v1, $zero, .L801B19D0
     nop
    lhu $v0, 0x6($s1)
    lhu $v1, 0x16($s1)
    lhu $a0, 0x18($s1)
    addu $v0, $v0, $v1
    lhu $v1, 0x16($s1)
    sh $v0, 0x6($s1)
    lhu $v0, 0x2($s1)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L801B19D0
     sh $v1, 0x16($s1)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B19D0:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
