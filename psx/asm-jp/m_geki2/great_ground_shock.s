# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_geki2 801B04C8 DrawGreatGroundShockDome
# WHAT IT DOES: Draws the dome of the shock.
# HOW: It grows in each frame and gets darker along a cosine. Two of four models that follow each other are drawn, the next one weaker, so that they
#      run into each other. It ends after 15 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawGreatGroundShockDome, "ax", @progbits
.globl DrawGreatGroundShockDome
DrawGreatGroundShockDome:
    addiu $sp, $sp, -0x70
    addiu $a0, $sp, 0x50
    addiu $a1, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x6C($sp)
    sw $s2, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sh $zero, 0x54($sp)
    sh $zero, 0x50($sp)
    sh $zero, 0x52($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s1, $v1, $v0
    addiu $a0, $sp, 0x10
    lh $v1, 0x2($s1)
    lui $a1, %hi(great_ground_shock_dome_size)
    addiu $a1, $a1, %lo(great_ground_shock_dome_size)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 7
    lui $at, %hi(D_801D3AEC)
    sw $v0, %lo(D_801D3AEC)($at)
    lui $at, %hi(D_801D3AE8)
    sw $v0, %lo(D_801D3AE8)($at)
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
    lh $v1, 0x2($s1)
    lui $s2, %hi(great_ground_shock_dome_model)
    addiu $s2, $s2, %lo(great_ground_shock_dome_model)
    bgez $v1, .L801B0598
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x3
.L801B0598:
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    sll $v0, $v0, 16
    sra $v0, $v0, 14
    lui $at, %hi(great_ground_shock_dome_models)
    addiu $at, $at, %lo(great_ground_shock_dome_models)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    ori $v0, $zero, 0x28
    lui $at, %hi(D_801D39D0)
    sw $v0, %lo(D_801D39D0)($at)
    sw $v1, 0x0($s2)
    lh $v0, 0x2($s1)
    nop
    sll $a0, $v0, 4
    addu $a0, $a0, $v0
    jal rcos
     sll $a0, $a0, 2
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(great_ground_shock_packets)
    lw $a3, %lo(great_ground_shock_packets)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    srl $v0, $v0, 5
    lui $at, %hi(D_801D39D6)
    sh $v0, %lo(D_801D39D6)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $a0, 0x2($s1)
    lui $s0, %hi(great_ground_shock_dome_models)
    addiu $s0, $s0, %lo(great_ground_shock_dome_models)
    lui $at, %hi(great_ground_shock_packets)
    sw $v0, %lo(great_ground_shock_packets)($at)
    addiu $v1, $a0, 0x1
    bgez $v1, .L801B0634
     addu $v0, $v1, $zero
    addiu $v0, $a0, 0x4
.L801B0634:
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    lw $v0, 0x0($v0)
    nop
    sw $v0, 0x0($s2)
    lh $v0, 0x2($s1)
    nop
    sll $a0, $v0, 4
    addu $a0, $a0, $v0
    jal rcos
     sll $a0, $a0, 2
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lui $a3, %hi(great_ground_shock_packets)
    lw $a3, %lo(great_ground_shock_packets)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    srl $v1, $v1, 7
    lui $at, %hi(D_801D39D6)
    sh $v1, %lo(D_801D39D6)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(great_ground_shock_packets)
    sw $v0, %lo(great_ground_shock_packets)($at)
    bne $v1, $zero, .L801B06DC
     ori $v1, $zero, 0xF
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B06DC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B06DC:
    lw $ra, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_geki2 801B06F8 GreatGroundShockDustRise
# WHAT IT DOES: Draws one puff of dust that rises, and moves it on.
# HOW: An animated sprite that faces the camera; it loses a quarter of its speed in each frame. It ends after its last picture.
# Entry: nothing; the running task holds the place and the step. Exit: the packet pointer moves on.
.section .text.GreatGroundShockDustRise, "ax", @progbits
.globl GreatGroundShockDustRise
GreatGroundShockDustRise:
    addiu $sp, $sp, -0x20
    ori $a1, $zero, 0x1800
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801D39F4)
    addiu $v1, $v1, %lo(D_801D39F4)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(great_ground_shock_packets)
    lw $a3, %lo(great_ground_shock_packets)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(great_ground_shock_packets)
    sw $v0, %lo(great_ground_shock_packets)($at)
    bne $v1, $zero, .L801B07C8
     nop
    lh $a0, 0xE($s0)
    nop
    bgez $a0, .L801B0788
     addu $v0, $a0, $zero
    addiu $a0, $a0, 0x3
.L801B0788:
    sra $a0, $a0, 2
    subu $a0, $v0, $a0
    lhu $v1, 0x6($s0)
    lhu $v0, 0x2($s0)
    sh $a0, 0xE($s0)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sh $v1, 0x6($s0)
    lui $v1, %hi(great_ground_shock_dust_frames)
    lw $v1, %lo(great_ground_shock_dust_frames)($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B07C8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B07C8:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_geki2 801B07DC GreatGroundShockDustArc
# WHAT IT DOES: Draws one puff of dust that is thrown over in an arc from a target, and moves it on.
# HOW: The puff stands at the end of an arm that turns about a point; the turn loses a quarter of its speed in each frame. Every picture is shown for
#      two frames. The point's place goes into the matrix only after the matrix was handed over, so the numbers that were
#      left there are added instead.
# Entry: nothing; the running task holds the point, the turn in step, the turn's speed in valueC and the arm's length in stepD. Exit: the packet
#        pointer moves on.
.section .text.GreatGroundShockDustArc, "ax", @progbits
.globl GreatGroundShockDustArc
GreatGroundShockDustArc:
    addiu $sp, $sp, -0x50
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s0, 0x40($sp)
    lui $s0, %hi(D_801D3A06)
    addiu $s0, $s0, %lo(D_801D3A06)
    sw $ra, 0x48($sp)
    sw $s1, 0x44($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x1A($s1)
    addiu $a0, $s1, 0xC
    jal RotMatrixYXZ
     sh $v0, 0x0($s0)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addiu $a0, $s0, -0x2
    lh $v0, 0x4($s1)
    lui $s0, %hi(great_ground_shock_arc_place)
    addiu $s0, $s0, %lo(great_ground_shock_arc_place)
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addu $a1, $s0, $zero
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addiu $a2, $sp, 0x30
    jal RotTransSV
     sw $v0, 0x2C($sp)
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x1200
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801D3A00)
    addiu $v1, $v1, %lo(D_801D3A00)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x2($s1)
    lui $a3, %hi(great_ground_shock_packets)
    lw $a3, %lo(great_ground_shock_packets)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(great_ground_shock_packets)
    sw $v0, %lo(great_ground_shock_packets)($at)
    bne $v1, $zero, .L801B0918
     nop
    lhu $v0, 0xC($s1)
    lhu $v1, 0x14($s1)
    lh $a0, 0x14($s1)
    addu $v0, $v0, $v1
    addu $a1, $a0, $zero
    bgez $a0, .L801B08E0
     sh $v0, 0xC($s1)
    addiu $a0, $a0, 0x3
.L801B08E0:
    sra $v0, $a0, 2
    lhu $v1, 0x2($s1)
    subu $v0, $a1, $v0
    sh $v0, 0x14($s1)
    lui $v0, %hi(great_ground_shock_dust_frames)
    lw $v0, %lo(great_ground_shock_dust_frames)($v0)
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s1)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v0, 1
    bne $v1, $v0, .L801B0918
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0918:
    lw $ra, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_geki2 801B0930 GreatGroundShockExplosion
# WHAT IT DOES: Draws one explosion at a target.
# HOW: An animated sprite that faces the camera, one picture for each frame.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.GreatGroundShockExplosion, "ax", @progbits
.globl GreatGroundShockExplosion
GreatGroundShockExplosion:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x2800
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801D3A14)
    addiu $v1, $v1, %lo(D_801D3A14)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(great_ground_shock_packets)
    lw $a3, %lo(great_ground_shock_packets)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(great_ground_shock_packets)
    sw $v0, %lo(great_ground_shock_packets)($at)
    bne $v1, $zero, .L801B09D4
     nop
    lhu $v0, 0x2($s0)
    lui $v1, %hi(great_ground_shock_explosion_frames)
    lw $v1, %lo(great_ground_shock_explosion_frames)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B09D4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B09D4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_geki2 801B09E8 GreatGroundShockWall
# WHAT IT DOES: Draws one wall of light that runs outwards over the ground.
# HOW: A model whose width grows along a sine while its height and its light fall along a cosine. It ends after 15 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.GreatGroundShockWall, "ax", @progbits
.globl GreatGroundShockWall
GreatGroundShockWall:
    addiu $sp, $sp, -0x60
    lui $a0, %hi(great_ground_shock_wall_turn)
    addiu $a0, $a0, %lo(great_ground_shock_wall_turn)
    sw $s1, 0x54($sp)
    addiu $s1, $sp, 0x30
    addu $a1, $s1, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    sll $a0, $v0, 4
    addu $a0, $a0, $v0
    jal rsin
     sll $a0, $a0, 2
    sll $v0, $v0, 15
    sra $v0, $v0, 12
    lui $s0, %hi(great_ground_shock_wall_size)
    addiu $s0, $s0, %lo(great_ground_shock_wall_size)
    lui $at, %hi(D_801D3B04)
    sw $v0, %lo(D_801D3B04)($at)
    sw $v0, 0x0($s0)
    lh $v0, 0x2($s2)
    nop
    sll $a0, $v0, 4
    addu $a0, $a0, $v0
    jal rcos
     sll $a0, $a0, 2
    addu $a0, $s1, $zero
    sll $v0, $v0, 11
    sra $v0, $v0, 12
    lui $at, %hi(D_801D3B00)
    sw $v0, %lo(D_801D3B00)($at)
    jal ScaleMatrix
     addu $a1, $s0, $zero
    lh $v0, 0x4($s2)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x44($sp)
    lh $v0, 0x6($s2)
    addu $a1, $s1, $zero
    sw $v0, 0x48($sp)
    lh $v0, 0x8($s2)
    addiu $a2, $sp, 0x10
    jal CompMatrix
     sw $v0, 0x4C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lh $v0, 0x2($s2)
    nop
    sll $a0, $v0, 4
    addu $a0, $a0, $v0
    jal rcos
     sll $a0, $a0, 2
    lui $v1, %hi(D_801D3A2A)
    addiu $v1, $v1, %lo(D_801D3A2A)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(great_ground_shock_packets)
    lw $a3, %lo(great_ground_shock_packets)($a3)
    srl $v0, $v0, 5
    sh $v0, 0x0($v1)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(great_ground_shock_packets)
    sw $v0, %lo(great_ground_shock_packets)($at)
    bne $v1, $zero, .L801B0B50
     ori $v1, $zero, 0xF
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0B50
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0B50:
    lw $ra, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_geki2 801B0B6C GreatGroundShockRing
# WHAT IT DOES: Draws one of the rings that lie one above the other and grow.
# HOW: Growth loses a sixteenth in each frame. The ring fades to black along a sine and ends after 20 frames.
# Entry: nothing; the running task holds the place, the width in valueD and its growth in stepD. Exit: the packet pointer moves on.
.section .text.GreatGroundShockRing, "ax", @progbits
.globl GreatGroundShockRing
GreatGroundShockRing:
    addiu $sp, $sp, -0x68
    lui $a0, %hi(great_ground_shock_ring_turn)
    addiu $a0, $a0, %lo(great_ground_shock_ring_turn)
    sw $s0, 0x58($sp)
    addiu $s0, $sp, 0x30
    addu $a1, $s0, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s1, 0x5C($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s1, $v0, $v1
    addu $a0, $s0, $zero
    lh $v0, 0x18($s1)
    lui $a1, %hi(great_ground_shock_ring_size)
    addiu $a1, $a1, %lo(great_ground_shock_ring_size)
    lui $at, %hi(D_801D3A38)
    sw $v0, %lo(D_801D3A38)($at)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
    lh $v0, 0x4($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x44($sp)
    lh $v0, 0x6($s1)
    addu $a1, $s0, $zero
    sw $v0, 0x48($sp)
    lh $v0, 0x8($s1)
    addiu $a2, $sp, 0x10
    jal CompMatrix
     sw $v0, 0x4C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lh $v0, 0x2($s1)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $v0, $a0, 4
    jal rsin
     addu $a0, $a0, $v0
    lui $v1, %hi(D_801D3A52)
    addiu $v1, $v1, %lo(D_801D3A52)
    addiu $a0, $v1, -0xA
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(great_ground_shock_packets)
    lw $a3, %lo(great_ground_shock_packets)($a3)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(great_ground_shock_packets)
    sw $v0, %lo(great_ground_shock_packets)($at)
    bne $v1, $zero, .L801B0CC4
     nop
    lh $a0, 0x1A($s1)
    nop
    bgez $a0, .L801B0C88
     addu $v0, $a0, $zero
    addiu $a0, $a0, 0xF
.L801B0C88:
    sra $a0, $a0, 4
    subu $a0, $v0, $a0
    lhu $v1, 0x18($s1)
    lhu $v0, 0x2($s1)
    sh $a0, 0x1A($s1)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x18($s1)
    ori $v1, $zero, 0x14
    bne $v0, $v1, .L801B0CC4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0CC4:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_geki2 801B0CDC GreatGroundShockDisc
# WHAT IT DOES: Draws the disc on the ground under the dome.
# HOW: It grows in each frame and gets darker; four models follow each other. It ends after 15 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.GreatGroundShockDisc, "ax", @progbits
.globl GreatGroundShockDisc
GreatGroundShockDisc:
    addiu $sp, $sp, -0x60
    lui $a0, %hi(great_ground_shock_disc_turn)
    addiu $a0, $a0, %lo(great_ground_shock_disc_turn)
    sw $s0, 0x50($sp)
    addiu $s0, $sp, 0x30
    addu $a1, $s0, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s1, $v0, $v1
    addu $a0, $s0, $zero
    lh $v0, 0x2($s1)
    lui $a1, %hi(great_ground_shock_disc_size)
    addiu $a1, $a1, %lo(great_ground_shock_disc_size)
    sll $v0, $v0, 9
    lui $at, %hi(D_801D3A60)
    sw $v0, %lo(D_801D3A60)($at)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
    lh $v0, 0x4($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x44($sp)
    lh $v0, 0x6($s1)
    addu $a1, $s0, $zero
    sw $v0, 0x48($sp)
    lh $v0, 0x8($s1)
    addiu $a2, $sp, 0x10
    jal CompMatrix
     sw $v0, 0x4C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lh $v0, 0x2($s1)
    lui $t0, %hi(D_801D3A72)
    addiu $t0, $t0, %lo(D_801D3A72)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    ori $v0, $zero, 0x80
    subu $v0, $v0, $v1
    sh $v0, 0x0($t0)
    lh $v1, 0x2($s1)
    addiu $a0, $t0, -0xA
    bgez $v1, .L801B0DB0
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x3
.L801B0DB0:
    ori $a2, $zero, 0xC
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    sll $v0, $v0, 16
    sra $v0, $v0, 14
    lui $at, %hi(great_ground_shock_disc_models)
    addiu $at, $at, %lo(great_ground_shock_disc_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(great_ground_shock_packets)
    lw $a3, %lo(great_ground_shock_packets)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, -0xA($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(great_ground_shock_packets)
    sw $v0, %lo(great_ground_shock_packets)($at)
    bne $v1, $zero, .L801B0E30
     ori $v1, $zero, 0xF
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0E30
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0E30:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_geki2 801B0E48 GreatGroundShockRubble
# WHAT IT DOES: Draws one piece of rubble that shoots up from the ground, and moves it on.
# HOW: One picture of a sprite that faces the camera. It rises 300 a frame, gets darker along a cosine and ends after 16 frames.
# Entry: nothing; the running drawing task holds the place and, in stepC, the picture. Exit: the packet pointer moves on.
.section .text.GreatGroundShockRubble, "ax", @progbits
.globl GreatGroundShockRubble
GreatGroundShockRubble:
    addiu $sp, $sp, -0x20
    ori $a1, $zero, 0x2000
    addu $a2, $zero, $zero
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s1, 0x4
    lhu $v0, 0x16($s1)
    lui $s0, %hi(D_801D3A98)
    addiu $s0, $s0, %lo(D_801D3A98)
    sh $v0, 0x0($s0)
    lh $a0, 0x2($s1)
    jal rcos
     sll $a0, $a0, 6
    srl $v0, $v0, 5
    addiu $a0, $s0, -0x8
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801D3A96)
    sb $v0, %lo(D_801D3A96)($at)
    lui $at, %hi(D_801D3A95)
    sb $v0, %lo(D_801D3A95)($at)
    lui $at, %hi(D_801D3A94)
    sb $v0, %lo(D_801D3A94)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0F20
     nop
    lhu $v0, 0x6($s1)
    lhu $v1, 0x2($s1)
    addiu $v0, $v0, -0x12C
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s1)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sh $v0, 0x6($s1)
    ori $v0, $zero, 0x10
    bne $v1, $v0, .L801B0F20
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0F20:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_geki2 801B0F38 GreatGroundShockPillar
# WHAT IT DOES: Draws one pillar of light that shoots up under a target.
# HOW: It gets wider in each frame while its height and its light fall along a cosine. It ends after 15 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.GreatGroundShockPillar, "ax", @progbits
.globl GreatGroundShockPillar
GreatGroundShockPillar:
    addiu $sp, $sp, -0x60
    lui $a0, %hi(great_ground_shock_pillar_turn)
    addiu $a0, $a0, %lo(great_ground_shock_pillar_turn)
    sw $s1, 0x54($sp)
    addiu $s1, $sp, 0x30
    addu $a1, $s1, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s2, $v0, $v1
    lh $v1, 0x2($s2)
    lui $s0, %hi(great_ground_shock_pillar_size)
    addiu $s0, $s0, %lo(great_ground_shock_pillar_size)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x800
    lui $at, %hi(D_801D3AA4)
    sw $v0, %lo(D_801D3AA4)($at)
    sw $v0, 0x0($s0)
    lh $v0, 0x2($s2)
    nop
    sll $a0, $v0, 4
    addu $a0, $a0, $v0
    jal rcos
     sll $a0, $a0, 2
    addu $a0, $s1, $zero
    sll $v0, $v0, 10
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x400
    lui $at, %hi(D_801D3AA0)
    sw $v0, %lo(D_801D3AA0)($at)
    jal ScaleMatrix
     addu $a1, $s0, $zero
    lh $v0, 0x4($s2)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x44($sp)
    lh $v0, 0x6($s2)
    addu $a1, $s1, $zero
    sw $v0, 0x48($sp)
    lh $v0, 0x8($s2)
    addiu $a2, $sp, 0x10
    jal CompMatrix
     sw $v0, 0x4C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lh $v0, 0x2($s2)
    nop
    sll $a0, $v0, 4
    addu $a0, $a0, $v0
    jal rcos
     sll $a0, $a0, 2
    lui $v1, %hi(D_801D3AB6)
    addiu $v1, $v1, %lo(D_801D3AB6)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(great_ground_shock_packets)
    lw $a3, %lo(great_ground_shock_packets)($a3)
    srl $v0, $v0, 5
    sh $v0, 0x0($v1)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(great_ground_shock_packets)
    sw $v0, %lo(great_ground_shock_packets)($at)
    bne $v1, $zero, .L801B10A0
     ori $v1, $zero, 0xF
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B10A0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B10A0:
    lw $ra, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_geki2 801B10BC RunGreatGroundShock
# WHAT IT DOES: Runs Great Ground Shock.
# HOW: Frame 5 starts the dome, the disc and seven rings at their heights. Frames 5 to 19 send out a wall of light every third frame, and rubble and
#      dust on a circle that grows. From frame 25 on pillars, explosions and dust appear at each target. The targets are hit in frame 26. The camera
#      shakes up and down until frame 47, the stage gets its light back from frame 39 on, and the task ends after 55 frames. It stands still while
#      the battle is paused.
# Entry: nothing; the running task counts the frames, the targets are in a global. Exit: nothing.
.section .text.RunGreatGroundShock, "ax", @progbits
.globl RunGreatGroundShock
RunGreatGroundShock:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x60
    sw $s0, 0x40($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x5C($sp)
    sw $s6, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B18B0
     addu $s6, $v0, $s0
    lh $v1, 0x2($s6)
    ori $v0, $zero, 0x5
    bne $v1, $v0, .L801B11F0
     nop
    lui $a0, %hi(DrawGreatGroundShockDome)
    addiu $a0, $a0, %lo(DrawGreatGroundShockDome)
    jal StartEffectTask
     addu $s2, $zero, $zero
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    lui $a0, %hi(GreatGroundShockDisc)
    addiu $a0, $a0, %lo(GreatGroundShockDisc)
    sh $zero, 0x4($s1)
    sh $zero, 0x6($s1)
    jal StartEffectTask
     sh $zero, 0x8($s1)
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    lui $s0, %hi(great_ground_shock_ring_heights)
    addiu $s0, $s0, %lo(great_ground_shock_ring_heights)
    sh $zero, 0x4($s1)
    sh $zero, 0x6($s1)
    sh $zero, 0x8($s1)
.L801B1160:
    lui $a0, %hi(GreatGroundShockRing)
    addiu $a0, $a0, %lo(GreatGroundShockRing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    sll $v1, $s2, 16
    sra $v1, $v1, 15
    addu $v0, $v1, $s0
    sh $zero, 0x4($s1)
    lhu $v0, 0x0($v0)
    sh $zero, 0x8($s1)
    sh $v0, 0x6($s1)
    lui $v0, %hi(great_ground_shock_ring_sizes)
    addiu $v0, $v0, %lo(great_ground_shock_ring_sizes)
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    lui $a1, 0x5555
    sh $v0, 0x18($s1)
    lhu $a0, 0x0($v1)
    ori $a1, $a1, 0x5556
    sll $a0, $a0, 16
    sra $v0, $a0, 16
    mult $v0, $a1
    addiu $v1, $s2, 0x1
    addu $s2, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x7
    sra $a0, $a0, 31
    mfhi $v0
    subu $v0, $v0, $a0
    bne $v1, $zero, .L801B1160
     sh $v0, 0x1A($s1)
.L801B11F0:
    lhu $a0, 0x2($s6)
    ori $s0, $zero, 0xFFFB
    addu $v0, $a0, $s0
    andi $v0, $v0, 0xFFFF
    sltiu $v0, $v0, 0xF
    beq $v0, $zero, .L801B1418
     lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    sll $v0, $a0, 16
    sra $a0, $v0, 16
    mult $a0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    bne $a0, $zero, .L801B126C
     nop
    lui $a0, %hi(GreatGroundShockWall)
    addiu $a0, $a0, %lo(GreatGroundShockWall)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    sh $zero, 0x4($s1)
    sh $zero, 0x6($s1)
    sh $zero, 0x8($s1)
.L801B126C:
    lhu $v1, 0x2($s6)
    nop
    addu $v0, $v1, $s0
    andi $v0, $v0, 0xFFFF
    sltiu $v0, $v0, 0xF
    beq $v0, $zero, .L801B1418
     sll $v0, $v1, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $s4, $v0, 3
    addu $s2, $zero, $zero
    sll $v0, $v0, 19
    sra $s3, $v0, 16
.L801B12AC:
    lui $a0, %hi(GreatGroundShockRubble)
    addiu $a0, $a0, %lo(GreatGroundShockRubble)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    jal func_80042BE0
     addu $s1, $v0, $v1
    bgez $v0, .L801B12DC
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B12DC:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    mult $v0, $s3
    addu $a0, $s0, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal rsin
     sh $v0, 0x4($s1)
    mult $v0, $s3
    sh $zero, 0x6($s1)
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042BE0
     sh $v0, 0x8($s1)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    addiu $a1, $s2, 0x1
    addu $s2, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x2
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    bne $a1, $zero, .L801B12AC
     sh $v0, 0x16($s1)
    addu $s2, $zero, $zero
    sll $v0, $s4, 16
    sra $s3, $v0, 16
.L801B1378:
    lui $a0, %hi(GreatGroundShockDustRise)
    addiu $a0, $a0, %lo(GreatGroundShockDustRise)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s1, $v0, $v1
    bgez $v0, .L801B13A8
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B13A8:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    mult $v0, $s3
    addu $a0, $s0, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal rsin
     sh $v0, 0x4($s1)
    mult $v0, $s3
    addiu $v1, $s2, 0x1
    addu $s2, $v1, $zero
    addiu $v0, $zero, -0xC8
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x8
    sh $zero, 0x6($s1)
    sh $zero, 0xC($s1)
    sh $v0, 0xE($s1)
    sh $zero, 0x10($s1)
    mflo $v0
    sra $v0, $v0, 12
    bne $v1, $zero, .L801B1378
     sh $v0, 0x8($s1)
.L801B1418:
    lh $v1, 0x2($s6)
    ori $v0, $zero, 0x19
    bne $v1, $v0, .L801B1434
     ori $a0, $zero, 0xFA
    addiu $a1, $zero, -0x1
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B1434:
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, -0x19
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L801B14FC
     nop
    lhu $v0, 0x2($s6)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B14FC
     nop
    addu $s2, $zero, $zero
.L801B1464:
    lui $v1, %hi(great_ground_shock_targets)
    lh $v1, %lo(great_ground_shock_targets)($v1)
    sll $v0, $s2, 16
    sra $s0, $v0, 16
    srav $v1, $v1, $s0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B14E4
     addiu $v0, $s2, 0x1
    lui $a0, %hi(GreatGroundShockPillar)
    addiu $a0, $a0, %lo(GreatGroundShockPillar)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    addu $a0, $s0, $zero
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
     addiu $a2, $s1, 0x4
    sh $zero, 0x6($s1)
    addiu $v0, $s2, 0x1
.L801B14E4:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B1464
     nop
.L801B14FC:
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, -0x1A
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L801B1698
     nop
    addu $s2, $zero, $zero
    lui $s4, 0x1B4E
    ori $s4, $s4, 0x81B5
.L801B1520:
    addu $s3, $zero, $zero
    sll $v0, $s2, 16
    sra $s0, $v0, 16
    sll $v0, $s0, 1
    addu $s5, $v0, $s0
.L801B1534:
    lui $v0, %hi(great_ground_shock_targets)
    lh $v0, %lo(great_ground_shock_targets)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B1668
     addiu $v0, $s3, 0x1
    lui $a0, %hi(GreatGroundShockExplosion)
    addiu $a0, $a0, %lo(GreatGroundShockExplosion)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    addu $a0, $s0, $zero
    sll $v0, $s5, 5
    subu $v0, $v0, $s5
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    jal func_80042BE0
     nop
    mult $v0, $s4
    lhu $a1, 0x4($s1)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x258
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s1)
    mult $v0, $s4
    lhu $a1, 0x6($s1)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x258
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s1)
    mult $v0, $s4
    lhu $a1, 0x8($s1)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x258
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    sh $a1, 0x8($s1)
    addiu $v0, $s3, 0x1
.L801B1668:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801B1534
     addiu $v0, $s2, 0x1
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B1520
     nop
.L801B1698:
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, -0x1A
    sltiu $v0, $v0, 0xB
    beq $v0, $zero, .L801B17D0
     nop
    addu $s2, $zero, $zero
.L801B16B4:
    lui $v1, %hi(great_ground_shock_targets)
    lh $v1, %lo(great_ground_shock_targets)($v1)
    sll $v0, $s2, 16
    sra $a0, $v0, 16
    srav $v1, $v1, $a0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B17B8
     addiu $v0, $s2, 0x1
    addu $s3, $zero, $zero
    addu $s0, $a0, $zero
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $s4, $v0, 2
.L801B16F8:
    lui $a0, %hi(GreatGroundShockDustArc)
    addiu $a0, $a0, %lo(GreatGroundShockDustArc)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    addu $a0, $s0, $zero
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s4
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    jal func_80042BE0
     nop
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    ori $v1, $zero, 0x140
    sh $v1, 0x14($s1)
    sra $v1, $v0, 31
    sh $zero, 0xC($s1)
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1F4
    sh $v0, 0x1A($s1)
    subu $v0, $zero, $v0
    addiu $v0, $v0, -0xC8
    jal func_80042BE0
     sh $v0, 0x6($s1)
    addiu $v1, $s3, 0x1
    addu $s3, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x2
    sh $v0, 0xE($s1)
    bne $v1, $zero, .L801B16F8
     sh $zero, 0x10($s1)
    addiu $v0, $s2, 0x1
.L801B17B8:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B16B4
     nop
.L801B17D0:
    lh $v1, 0x2($s6)
    ori $v0, $zero, 0x1A
    bne $v1, $v0, .L801B1828
     nop
    addu $s2, $zero, $zero
.L801B17E4:
    lui $v1, %hi(great_ground_shock_targets)
    lh $v1, %lo(great_ground_shock_targets)($v1)
    sll $v0, $s2, 16
    sra $a0, $v0, 16
    srav $v1, $v1, $a0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B1810
     addiu $v0, $s2, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s2, 0x1
.L801B1810:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B17E4
     nop
.L801B1828:
    lhu $v0, 0x2($s6)
    nop
    sll $a2, $v0, 16
    sra $a1, $a2, 16
    slti $v0, $a1, 0x30
    beq $v0, $zero, .L801B1874
     srl $v0, $a2, 31
    lui $a0, %hi(D_801035E6)
    addiu $a0, $a0, %lo(D_801035E6)
    addu $v0, $a1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v0, $a1, $v0
    sll $v0, $v0, 16
    lhu $v1, 0x0($a0)
    sra $v0, $v0, 10
    addiu $v1, $v1, 0x20
    subu $v1, $v1, $v0
    sh $v1, 0x0($a0)
.L801B1874:
    lh $v1, 0x2($s6)
    ori $v0, $zero, 0x27
    bne $v1, $v0, .L801B188C
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x10
.L801B188C:
    lhu $v0, 0x2($s6)
    ori $v1, $zero, 0x37
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s6)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B18B0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s6)
.L801B18B0:
    lw $ra, 0x5C($sp)
    lw $s6, 0x58($sp)
    lw $s5, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_geki2 801B18DC StartGreatGroundShock
# WHAT IT DOES: Starts the attack Great Ground Shock.
# HOW: Starts the task for the packet buffers and the one that runs the attack, sends the textures to video RAM, plays the sounds and darkens the
#      stage over 16 frames.
# Entry: targets as bits, attacker. Exit: the targets are kept in a global.
.section .text.StartGreatGroundShock, "ax", @progbits
.globl StartGreatGroundShock
StartGreatGroundShock:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(GreatGroundShockPacketBufferTask)
    addiu $a0, $a0, %lo(GreatGroundShockPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    lui $a0, %hi(great_ground_shock_textures)
    addiu $a0, $a0, %lo(great_ground_shock_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(RunGreatGroundShock)
    addiu $a0, $a0, %lo(RunGreatGroundShock)
    lui $at, %hi(great_ground_shock_targets)
    sh $s1, %lo(great_ground_shock_targets)($at)
    jal StartEffectTask
     nop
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
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s1, $zero
    jal GetTargetsCentre
     addiu $a1, $s0, 0xC
    ori $v0, $zero, 0x21
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x173
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    ori $v0, $zero, 0x7C
    lui $at, %hi(sound_third_value)
    sw $v0, %lo(sound_third_value)($at)
    jal RunSoundCommand
     nop
    ori $a0, $zero, 0x1000
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0x10
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
