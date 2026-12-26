# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_pink 801B04EC RunPinkRings
# WHAT IT DOES: Runs the stream of rings.
# HOW: Draws all rings. From the second frame to the 25th four new ones start in each frame, at any angle and distance from the middle.
#      Every ring turns about the middle and is gone after 25 frames; the stream gets wider all the time.
# Entry: nothing; the running task has the start, the step and the direction. Exit: nothing; it ends when no ring is left.
.section .text.RunPinkRings, "ax", @progbits
.globl RunPinkRings
RunPinkRings:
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
    addu $s2, $v0, $v1
    jal DrawPinkRings
     addu $a0, $s2, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B06B8
     nop
    lhu $v0, 0x1A($s2)
    lhu $v1, 0x2($s2)
    addiu $v0, $v0, 0xA
    addiu $v1, $v1, -0x1
    sltiu $v1, $v1, 0x18
    beq $v1, $zero, .L801B05D0
     sh $v0, 0x1A($s2)
    addu $s1, $zero, $zero
.L801B0554:
    jal TakePinkRing
     nop
    addu $s0, $v0, $zero
    beq $s0, $zero, .L801B05B8
     addiu $v0, $s1, 0x1
    jal func_80042BE0
     nop
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x2($s0)
    andi $v0, $v0, 0xFFF
    sh $v0, 0x4($s0)
    addiu $v0, $s1, 0x1
.L801B05B8:
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L801B0554
     nop
.L801B05D0:
    addu $s1, $zero, $zero
    addu $a1, $zero, $zero
    lui $a3, %hi(pink_rings)
    addiu $a3, $a3, %lo(pink_rings)
    ori $a2, $zero, 0x19
    sll $v0, $s1, 16
.L801B05E8:
    sra $a0, $v0, 13
    lui $at, %hi(pink_rings)
    addiu $at, $at, %lo(pink_rings)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B0670
     addiu $v0, $s1, 0x1
    lui $at, %hi(D_801E1BDC)
    addiu $at, $at, %lo(D_801E1BDC)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x80
    lui $at, %hi(D_801E1BDC)
    addiu $at, $at, %lo(D_801E1BDC)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_801E1BDE)
    addiu $at, $at, %lo(D_801E1BDE)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addu $v1, $a0, $a3
    addiu $v0, $v0, 0x1
    sh $v0, 0x6($v1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $a2, .L801B066C
     addiu $a1, $a1, 0x1
    lui $at, %hi(pink_rings)
    addiu $at, $at, %lo(pink_rings)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
.L801B066C:
    addiu $v0, $s1, 0x1
.L801B0670:
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC8
    bne $v0, $zero, .L801B05E8
     sll $v0, $s1, 16
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1A
    bne $v0, $zero, .L801B06B8
     sll $v0, $a1, 16
    bne $v0, $zero, .L801B06B8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B06B8:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_pink 801B06D4 DrawPinkSwirl
# WHAT IT DOES: Draws the swirl round the stream, for 45 frames.
# HOW: The model lies along the stream and reaches to the targets. It turns, gets wider, and its light comes in 8 frames and goes in the last
#      seven.
# Entry: nothing; the running task has the place, the direction and the length. Exit: the program's packet pointer moves on.
.section .text.DrawPinkSwirl, "ax", @progbits
.globl DrawPinkSwirl
DrawPinkSwirl:
    addiu $sp, $sp, -0x60
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    addiu $a0, $s1, 0xC
    subu $v0, $zero, $v0
    sll $v0, $v0, 7
    jal RotMatrixYXZ
     sh $v0, 0xC($s1)
    addiu $a0, $sp, 0x10
    lh $v0, 0x18($s1)
    lui $a2, %hi(D_801C9B70)
    addiu $a2, $a2, %lo(D_801C9B70)
    sw $v0, 0x0($a2)
    lh $v1, 0x1A($s1)
    addiu $a1, $a2, -0x4
    addiu $v1, $v1, 0x100
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(D_801C9B74)
    sw $v0, %lo(D_801C9B74)($at)
    jal ScaleMatrix
     sw $v0, -0x4($a2)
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
    lui $v1, %hi(D_801C9B86)
    addiu $v1, $v1, %lo(D_801C9B86)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(pink_swirl_light)
    lhu $v0, %lo(pink_swirl_light)($v0)
    lui $a3, %hi(pink_hearts_packet_pointer)
    lw $a3, %lo(pink_hearts_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 4
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(pink_hearts_packet_pointer)
    sw $v0, %lo(pink_hearts_packet_pointer)($at)
    bne $v1, $zero, .L801B086C
     nop
    lhu $v0, 0x1A($s1)
    lh $v1, 0x2($s1)
    addiu $v0, $v0, 0xA
    slti $v1, $v1, 0x8
    beq $v1, $zero, .L801B081C
     sh $v0, 0x1A($s1)
    lui $v0, %hi(pink_swirl_light)
    lhu $v0, %lo(pink_swirl_light)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(pink_swirl_light)
    sh $v0, %lo(pink_swirl_light)($at)
.L801B081C:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x26
    bne $v0, $zero, .L801B0848
     ori $v1, $zero, 0x2D
    lui $v0, %hi(pink_swirl_light)
    lhu $v0, %lo(pink_swirl_light)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(pink_swirl_light)
    sh $v0, %lo(pink_swirl_light)($at)
.L801B0848:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B086C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B086C:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop
