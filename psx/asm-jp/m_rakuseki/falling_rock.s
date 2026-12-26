# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_rakuseki 801B00AC PlaceTurnedRockSprite
# WHAT IT DOES: Prepares the drawing of a flat sprite that lies in space with a turn of its own.
# HOW: The place goes through the camera's matrix. The sprite's size is multiplied with the camera's turn and then with its own.
# Entry: place, turn, size. Exit: the turn's matrix with the place as the camera sees it; the geometry processor holds the matrix to draw with.
.section .text.PlaceTurnedRockSprite, "ax", @progbits
.globl PlaceTurnedRockSprite
PlaceTurnedRockSprite:
    addiu $sp, $sp, -0x50
    sw $s1, 0x3C($sp)
    addu $s1, $a0, $zero
    sw $s3, 0x44($sp)
    addu $s3, $a1, $zero
    sw $ra, 0x48($sp)
    sw $s2, 0x40($sp)
    sw $s0, 0x38($sp)
    lui $a1, %hi(D_801B0000)
    addiu $a1, $a1, %lo(D_801B0000)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x10($sp)
    sw $v1, 0x14($sp)
    sw $a0, 0x18($sp)
    lw $v0, 0xC($a1)
    lw $v1, 0x10($a1)
    lw $a0, 0x14($a1)
    sw $v0, 0x1C($sp)
    sw $v1, 0x20($sp)
    sw $a0, 0x24($sp)
    lw $v0, 0x18($a1)
    lw $v1, 0x1C($a1)
    sw $v0, 0x28($sp)
    sw $v1, 0x2C($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    jal SetRotMatrix
     addu $s2, $a2, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s1, $zero
    addiu $a1, $sp, 0x24
    jal RotTrans
     addiu $a2, $sp, 0x30
    addiu $s1, $sp, 0x10
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    sh $s2, 0x20($sp)
    sh $s2, 0x18($sp)
    jal MulMatrix
     sh $s2, 0x10($sp)
    addu $a0, $s3, $zero
    lui $s0, %hi(rock_sprite_matrix)
    addiu $s0, $s0, %lo(rock_sprite_matrix)
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    jal MulMatrix
     addu $a1, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lw $v1, 0x24($sp)
    lw $a0, 0x28($sp)
    lw $a1, 0x2C($sp)
    addu $v0, $s0, $zero
    lui $at, %hi(D_801C2A2C)
    sw $v1, %lo(D_801C2A2C)($at)
    lui $at, %hi(D_801C2A30)
    sw $a0, %lo(D_801C2A30)($at)
    lui $at, %hi(D_801C2A34)
    sw $a1, %lo(D_801C2A34)($at)
    lw $ra, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_rakuseki 801B01D4 DrawRockSplinter
# WHAT IT DOES: Draws one splinter and moves it on.
# HOW: A sprite that spins. It falls and bounces off the ground. It ends after 15 frames.
# Entry: nothing; the running task holds place, step and the picture in valueC. Exit: the packet pointer moves on.
.section .text.DrawRockSplinter, "ax", @progbits
.globl DrawRockSplinter
DrawRockSplinter:
    addiu $sp, $sp, -0x28
    addiu $a1, $sp, 0x10
    ori $a2, $zero, 0x1800
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s0, 0x20($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s0, $v1, $v0
    lhu $v0, 0x2($s0)
    addiu $a0, $s0, 0x4
    sll $v0, $v0, 8
    jal PlaceTurnedRockSprite
     sh $v0, 0x14($sp)
    lui $v1, %hi(D_801C297C)
    addiu $v1, $v1, %lo(D_801C297C)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x14($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(falling_rock_packets)
    lw $a3, %lo(falling_rock_packets)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(falling_rock_packets)
    sw $v0, %lo(falling_rock_packets)($at)
    bne $v1, $zero, .L801B02E4
     nop
    lhu $v0, 0xE($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    addiu $v0, $v0, 0x28
    sh $v0, 0xE($s0)
    lhu $v0, 0x4($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s0)
    lhu $v0, 0x8($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0x10($s0)
    lh $a0, 0x6($s0)
    addu $v0, $v0, $v1
    addu $v1, $a0, $zero
    blez $a0, .L801B02C0
     sh $v0, 0x8($s0)
    lhu $v0, 0xE($s0)
    subu $v1, $zero, $v1
    sh $v1, 0x6($s0)
    subu $v0, $zero, $v0
    sh $v0, 0xE($s0)
.L801B02C0:
    lhu $v0, 0x2($s0)
    ori $v1, $zero, 0xF
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B02E4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B02E4:
    lw $ra, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_rakuseki 801B02F8 ThrowRockSplinters
# WHAT IT DOES: Throws six splinters out of a breaking rock.
# HOW: Each gets a random direction on the ground, a random speed and one of 16 pictures.
# Entry: the rock, the step in height. Exit: nothing.
.section .text.ThrowRockSplinters, "ax", @progbits
.globl ThrowRockSplinters
ThrowRockSplinters:
    addiu $sp, $sp, -0x30
    sw $s3, 0x1C($sp)
    addu $s3, $a0, $zero
    sw $s5, 0x24($sp)
    addu $s5, $a1, $zero
    sw $s4, 0x20($sp)
    addu $s4, $zero, $zero
    sw $ra, 0x28($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
.L801B0324:
    lui $a0, %hi(DrawRockSplinter)
    addiu $a0, $a0, %lo(DrawRockSplinter)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s3)
    addu $s2, $v0, $v1
    sh $a0, 0x4($s2)
    lhu $v0, 0x6($s3)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s3)
    jal func_80042BE0
     sh $v0, 0x8($s2)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    jal func_80042BE0
     addiu $s1, $v0, 0x64
    bgez $v0, .L801B03AC
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B03AC:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    sll $s1, $s1, 16
    sra $s1, $s1, 16
    mult $v0, $s1
    addu $a0, $s0, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal rsin
     sh $v0, 0xC($s2)
    mult $v0, $s1
    sh $s5, 0xE($s2)
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042BE0
     sh $v0, 0x10($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0414
     sra $v0, $v0, 4
    addiu $v0, $v1, 0xF
    sra $v0, $v0, 4
.L801B0414:
    sll $v0, $v0, 4
    subu $v0, $v1, $v0
    sh $v0, 0x14($s2)
    addiu $v0, $s4, 0x1
    addu $s4, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L801B0324
     nop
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

# @routine m_rakuseki 801B0520 DrawRockQuarter
# WHAT IT DOES: Draws a quarter of the rock with its shadow and moves it on.
# HOW: From frame 12 on it is half clear and fades. The shadow is a sprite flat on the ground, the lighter the higher the piece is, and is left out
#      when it lies behind the camera. The piece falls, bounces 100 above the ground, spins, and ends after 20 frames.
# Entry: nothing; the running task holds place, step, the model in valueC, the turn in stepC and the spin in valueD. Exit: the packet pointer moves
#      on.
.section .text.DrawRockQuarter, "ax", @progbits
.globl DrawRockQuarter
DrawRockQuarter:
    addiu $sp, $sp, -0x80
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x7C($sp)
    sw $s2, 0x78($sp)
    sw $s1, 0x74($sp)
    sw $s0, 0x70($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0xC
    bne $v0, $zero, .L801B056C
     ori $s1, $zero, 0x8
    ori $v0, $zero, 0x14
    subu $s1, $v0, $v1
.L801B056C:
    addiu $a0, $sp, 0x50
    sh $zero, 0x52($sp)
    sh $zero, 0x50($sp)
    lhu $v0, 0x16($s0)
    addiu $a1, $sp, 0x10
    jal RotMatrixYXZ
     sh $v0, 0x54($sp)
    lui $a1, %hi(rock_quarter_scale)
    addiu $a1, $a1, %lo(rock_quarter_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    lh $v0, 0x4($s0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s0)
    addiu $a1, $sp, 0x10
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s0)
    addu $a2, $a1, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(D_801C29A0)
    addiu $a0, $a0, %lo(D_801C29A0)
    sll $v0, $s1, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x8
    beq $v0, $v1, .L801B05F8
     nop
    j .L801B05FC
     sw $v1, 0x0($a0)
.L801B05F8:
    sw $zero, 0x0($a0)
.L801B05FC:
    lui $v1, %hi(D_801C29A6)
    addiu $v1, $v1, %lo(D_801C29A6)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    sll $v0, $s1, 4
    sh $v0, 0x0($v1)
    lh $v0, 0x14($s0)
    lui $a3, %hi(falling_rock_packets)
    lw $a3, %lo(falling_rock_packets)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sll $v0, $v0, 2
    lui $at, %hi(rock_quarter_models)
    addiu $at, $at, %lo(rock_quarter_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, -0xA($v1)
    lh $v1, 0x6($s0)
    lui $at, %hi(falling_rock_packets)
    sw $v0, %lo(falling_rock_packets)($at)
    ori $v0, $zero, 0x80
    subu $v1, $zero, $v1
    sra $v1, $v1, 4
    subu $s2, $v0, $v1
    blez $s2, .L801B0720
     addiu $a0, $sp, 0x58
    ori $v0, $zero, 0x400
    sh $v0, 0x50($sp)
    sh $zero, 0x54($sp)
    sh $zero, 0x52($sp)
    lhu $v0, 0x4($s0)
    addiu $a1, $sp, 0x50
    sh $v0, 0x58($sp)
    lhu $v0, 0x8($s0)
    ori $a2, $zero, 0x2000
    sh $zero, 0x5A($sp)
    jal PlaceTurnedRockSprite
     sh $v0, 0x5C($sp)
    lw $v0, 0x1C($v0)
    nop
    blez $v0, .L801B0720
     sra $v0, $v0, 4
    lui $v1, %hi(battle_frame)
    lw $v1, %lo(battle_frame)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $a0, 0x70($v0)
    jal ChangeTexturePage
     ori $a1, $zero, 0x20
    sll $v0, $s1, 16
    sra $v0, $v0, 16
    mult $s2, $v0
    lui $v1, %hi(D_801C29C0)
    addiu $v1, $v1, %lo(D_801C29C0)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(falling_rock_packets)
    lw $a3, %lo(falling_rock_packets)($a3)
    addiu $a1, $a1, 0x70
    mflo $v0
    srl $v0, $v0, 3
    lui $at, %hi(D_801C29C2)
    sb $v0, %lo(D_801C29C2)($at)
    lui $at, %hi(D_801C29C1)
    sb $v0, %lo(D_801C29C1)($at)
    jal DrawEffectSpriteFrame
     sb $v0, 0x0($v1)
    lui $at, %hi(falling_rock_packets)
    sw $v0, %lo(falling_rock_packets)($at)
.L801B0720:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B07C8
     nop
    lhu $v0, 0xE($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    addiu $v0, $v0, 0x50
    sh $v0, 0xE($s0)
    lhu $v0, 0x4($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s0)
    lhu $v0, 0x8($s0)
    lhu $a0, 0x10($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lh $v1, 0x6($s0)
    addu $v0, $v0, $a0
    slti $v1, $v1, -0x63
    bne $v1, $zero, .L801B0790
     sh $v0, 0x8($s0)
    lhu $v0, 0xE($s0)
    addiu $v1, $zero, -0x64
    sh $v1, 0x6($s0)
    subu $v0, $zero, $v0
    sh $v0, 0xE($s0)
.L801B0790:
    lhu $v0, 0x16($s0)
    lhu $a0, 0x18($s0)
    lh $v1, 0x2($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x16($s0)
    addu $v0, $v1, $zero
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x14
    bne $v0, $v1, .L801B07C8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B07C8:
    lw $ra, 0x7C($sp)
    lw $s2, 0x78($sp)
    lw $s1, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine m_rakuseki 801B07E4 DrawRockHalf
# WHAT IT DOES: Draws half the rock and moves it on.
# HOW: It falls slowly and spins. After 10 frames it breaks into two quarters that go apart, and into splinters.
# Entry: nothing; the running task holds place, step, the model in valueC, the turn in stepC and the spin in valueD. Exit: the packet pointer moves
#      on.
.section .text.DrawRockHalf, "ax", @progbits
.globl DrawRockHalf
DrawRockHalf:
    addiu $sp, $sp, -0x68
    addiu $a0, $sp, 0x50
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sh $zero, 0x52($sp)
    sh $zero, 0x50($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0x16($s1)
    addiu $a1, $sp, 0x10
    jal RotMatrixYXZ
     sh $v0, 0x54($sp)
    lui $a1, %hi(rock_half_scale)
    addiu $a1, $a1, %lo(rock_half_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    lh $v0, 0x4($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $a1, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(rock_half_request)
    addiu $a0, $a0, %lo(rock_half_request)
    ori $a2, $zero, 0xC
    lh $v0, 0x14($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(falling_rock_packets)
    lw $a3, %lo(falling_rock_packets)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(rock_half_models)
    addiu $at, $at, %lo(rock_half_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, 0x0($a0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(falling_rock_packets)
    sw $v0, %lo(falling_rock_packets)($at)
    bne $v1, $zero, .L801B0A38
     nop
    lhu $v0, 0xE($s1)
    lhu $v1, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $a1, 0x18($s1)
    addiu $v0, $v0, 0xA
    sh $v0, 0xE($s1)
    lhu $v0, 0x8($s1)
    addu $v1, $v1, $a0
    sh $v1, 0x4($s1)
    lhu $v1, 0x16($s1)
    lhu $a0, 0x10($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x16($s1)
    lhu $v1, 0x6($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x8($s1)
    lhu $v0, 0x2($s1)
    lhu $a0, 0xE($s1)
    addiu $v0, $v0, 0x1
    addu $v1, $v1, $a0
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x6($s1)
    ori $v1, $zero, 0xA
    bne $v0, $v1, .L801B0A38
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
    addu $s2, $zero, $zero
.L801B0944:
    lui $a0, %hi(DrawRockQuarter)
    addiu $a0, $a0, %lo(DrawRockQuarter)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s1)
    addu $s0, $v0, $v1
    sh $a0, 0x4($s0)
    lhu $v0, 0x6($s1)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s1)
    nop
    sh $v0, 0x8($s0)
    sll $v0, $s2, 16
    lh $v1, 0xC($s1)
    bne $v0, $zero, .L801B0998
     addiu $v0, $v1, -0x28
    addiu $v0, $v1, 0x28
.L801B0998:
    sh $v0, 0xC($s0)
    lhu $v0, 0xE($s1)
    jal func_80042BE0
     sh $v0, 0xE($s0)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x64
    sh $v0, 0x10($s0)
    lhu $v0, 0x16($s1)
    nop
    sh $v0, 0x16($s0)
    sll $v0, $s2, 16
    bne $v0, $zero, .L801B0A00
     addiu $v0, $zero, -0x64
    ori $v0, $zero, 0x64
.L801B0A00:
    sh $v0, 0x18($s0)
    lh $v1, 0x14($s1)
    addiu $v0, $s2, 0x1
    sll $v1, $v1, 1
    addu $v1, $s2, $v1
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801B0944
     sh $v1, 0x14($s0)
    lh $a1, 0xE($s1)
    jal ThrowRockSplinters
     addu $a0, $s1, $zero
.L801B0A38:
    lw $ra, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_rakuseki 801B0A54 DrawFallingRock
# WHAT IT DOES: Draws the whole rock and lets it fall.
# HOW: It falls faster and faster. After 5 frames it breaks into two halves that go apart, and into splinters.
# Entry: nothing; the running task holds the place and the fall in step.vy. Exit: the packet pointer moves on.
.section .text.DrawFallingRock, "ax", @progbits
.globl DrawFallingRock
DrawFallingRock:
    addiu $sp, $sp, -0x68
    addiu $a0, $sp, 0x50
    addiu $a1, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sh $zero, 0x54($sp)
    sh $zero, 0x52($sp)
    sh $zero, 0x50($sp)
    sll $v1, $v1, 5
    jal RotMatrixYXZ
     addu $s1, $v1, $v0
    lui $a1, %hi(falling_rock_scale)
    addiu $a1, $a1, %lo(falling_rock_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    lh $v0, 0x4($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $a1, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(falling_rock_request)
    addiu $a0, $a0, %lo(falling_rock_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(falling_rock_packets)
    lw $a3, %lo(falling_rock_packets)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(falling_rock_packets)
    sw $v0, %lo(falling_rock_packets)($at)
    bne $v1, $zero, .L801B0C3C
     nop
    lhu $a0, 0xE($s1)
    lhu $v1, 0x6($s1)
    lhu $v0, 0x2($s1)
    addiu $a0, $a0, 0x1E
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x6($s1)
    ori $v1, $zero, 0x5
    bne $v0, $v1, .L801B0C3C
     sh $a0, 0xE($s1)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
    addu $s2, $zero, $zero
.L801B0B60:
    lui $a0, %hi(DrawRockHalf)
    addiu $a0, $a0, %lo(DrawRockHalf)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s1)
    addu $s0, $v0, $v1
    sh $a0, 0x4($s0)
    lhu $v0, 0x6($s1)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s1)
    nop
    sh $v0, 0x8($s0)
    sll $v0, $s2, 16
    bne $v0, $zero, .L801B0BB0
     addiu $v0, $zero, -0x32
    ori $v0, $zero, 0x32
.L801B0BB0:
    sh $v0, 0xC($s0)
    addiu $v0, $zero, -0x8C
    jal func_80042BE0
     sh $v0, 0xE($s0)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    sh $zero, 0x16($s0)
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x64
    sh $v0, 0x10($s0)
    sll $v0, $s2, 16
    bne $v0, $zero, .L801B0C10
     addiu $v0, $zero, -0x64
    ori $v0, $zero, 0x64
.L801B0C10:
    sh $v0, 0x18($s0)
    sh $s2, 0x14($s0)
    addiu $v0, $s2, 0x1
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801B0B60
     addu $a0, $s1, $zero
    jal ThrowRockSplinters
     addiu $a1, $zero, -0x8C
.L801B0C3C:
    lw $ra, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_rakuseki 801B0C58 ShakeCameraForFallingRock
# WHAT IT DOES: Shakes the camera for six frames.
# HOW: What it looks at goes down and up in turn, by 5 less each frame.
# Entry: nothing; the running task counts the frames. Exit: the height the camera looks at.
.section .text.ShakeCameraForFallingRock, "ax", @progbits
.globl ShakeCameraForFallingRock
ShakeCameraForFallingRock:
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0CFC
     addu $a3, $v0, $v1
    ori $a2, $zero, 0x6
    lhu $v0, 0x2($a3)
    ori $v1, $zero, 0x1
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    subu $a1, $a2, $a0
    srl $v0, $v0, 31
    addu $v0, $a0, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    sra $a0, $a0, 15
    subu $v1, $v1, $a0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    mult $a1, $v0
    lui $a0, %hi(D_801035E6)
    addiu $a0, $a0, %lo(D_801035E6)
    lhu $v0, 0x0($a0)
    mflo $v1
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lhu $v0, 0x2($a3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($a3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $a2, .L801B0CFC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($a3)
.L801B0CFC:
    jr $ra
     nop

# @routine m_rakuseki 801B0D04 RunFallingRockEffect
# WHAT IT DOES: Runs Falling Rock at one target.
# HOW: Frame 0 starts the rock 2000 above the ground, frame 4 five clouds round the target. The target is hit in frame 5. The camera shakes from
#      frames 5 and 20 on. The task ends after 50 frames.
# Entry: nothing; the running task holds the target's number in stepD. Exit: nothing.
.section .text.RunFallingRockEffect, "ax", @progbits
.globl RunFallingRockEffect
RunFallingRockEffect:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x68
    sw $s0, 0x50($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0F68
     addu $s1, $v0, $s0
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B0DB0
     nop
    lui $a0, %hi(DrawFallingRock)
    addiu $a0, $a0, %lo(DrawFallingRock)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lh $a0, 0x1A($s1)
    addu $s0, $v0, $s0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addiu $v0, $zero, -0x7D0
    sh $v0, 0x6($s0)
    ori $v0, $zero, 0x64
    sh $v0, 0xE($s0)
.L801B0DB0:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L801B0F08
     ori $v0, $zero, 0x5
    addu $s3, $zero, $zero
    lui $s2, 0x51EB
    ori $s2, $s2, 0x851F
.L801B0DCC:
    lui $a0, %hi(DrawFallingRockSpark)
    addiu $a0, $a0, %lo(DrawFallingRockSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lh $a0, 0x1A($s1)
    addu $s0, $v0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    jal func_80042BE0
     nop
    mult $v0, $s2
    lhu $a1, 0x4($s0)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x190
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s0)
    mult $v0, $s2
    lhu $a1, 0x6($s0)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x320
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s0)
    mult $v0, $s2
    addiu $a1, $s3, 0x1
    addu $s3, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    lhu $a2, 0x8($s0)
    slti $a1, $a1, 0x5
    addiu $a2, $a2, -0x190
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    bne $a1, $zero, .L801B0DCC
     sh $a2, 0x8($s0)
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x5
.L801B0F08:
    beq $v1, $v0, .L801B0F18
     ori $v0, $zero, 0x14
    bne $v1, $v0, .L801B0F28
     nop
.L801B0F18:
    lui $a0, %hi(ShakeCameraForFallingRock)
    addiu $a0, $a0, %lo(ShakeCameraForFallingRock)
    jal StartEffectTask
     nop
.L801B0F28:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x5
    bne $v1, $v0, .L801B0F44
     nop
    lh $a0, 0x1A($s1)
    jal ShowTargetHit
     nop
.L801B0F44:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x32
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0F68
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0F68:
    lw $ra, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_rakuseki 801B0F88 StartFallingRockOnTarget
# WHAT IT DOES: Starts Falling Rock at one target.
# HOW: Starts the task that runs it, with a place on the attacker, the middle of the target and the target's number.
# Entry: target, attacker. Exit: nothing.
.section .text.StartFallingRockOnTarget, "ax", @progbits
.globl StartFallingRockOnTarget
StartFallingRockOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunFallingRockEffect)
    addiu $a0, $a0, %lo(RunFallingRockEffect)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    addu $a0, $s0, $zero
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(D_80151D10)
    addiu $at, $at, %lo(D_80151D10)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s1, $zero
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0xC
    sh $s1, 0x1A($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_rakuseki 801B1048 StartFallingRockOnTargets
# WHAT IT DOES: Starts Falling Rock at all targets.
# HOW: Starts the task that changes the packet buffer, loads the textures, starts the rock at one target after the other and plays the sound.
# Entry: targets, attacker. Exit: nothing.
.section .text.StartFallingRockOnTargets, "ax", @progbits
.globl StartFallingRockOnTargets
StartFallingRockOnTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(FallingRockPacketBufferTask)
    addiu $a0, $a0, %lo(FallingRockPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(falling_rock_textures)
    addiu $a0, $a0, %lo(falling_rock_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartFallingRockOnTarget)
    addiu $a3, $a3, %lo(StartFallingRockOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0xD6
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
