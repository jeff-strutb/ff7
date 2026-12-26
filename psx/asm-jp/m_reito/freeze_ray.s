# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_reito 801B1158 SortFreezeIcePieces
# WHAT IT DOES: Puts the pieces of the block of ice in the order in which they come loose.
# HOW: Clears how far each piece has moved. Then it looks 80 times for the piece whose first corner lies lowest among those not yet taken.
# Entry: nothing. Exit: the order of the pieces; no piece is loose or has moved.
.section .text.SortFreezeIcePieces, "ax", @progbits
.globl SortFreezeIcePieces
SortFreezeIcePieces:
    addiu $sp, $sp, -0x8
    addu $a2, $zero, $zero
    lui $a3, %hi(freeze_ice_loose)
    addiu $a3, $a3, %lo(freeze_ice_loose)
    lui $a1, %hi(freeze_ice_shifts)
    addiu $a1, $a1, %lo(freeze_ice_shifts)
    sll $v1, $a2, 16
.L801B1174:
    addiu $a0, $a2, 0x1
    addu $a2, $a0, $zero
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $a3
    sll $v1, $v1, 3
    sh $zero, 0x0($v0)
    addu $v0, $v1, $a1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    slti $a0, $a0, 0x50
    sh $zero, 0x4($v0)
    sh $zero, 0x2($v0)
    lui $at, %hi(freeze_ice_shifts)
    addiu $at, $at, %lo(freeze_ice_shifts)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    bne $a0, $zero, .L801B1174
     sll $v1, $a2, 16
    addu $a2, $zero, $zero
    lui $t2, %hi(freeze_ice_loose)
    addiu $t2, $t2, %lo(freeze_ice_loose)
    lui $v0, %hi(freeze_ice_corners_length)
    lw $v0, %lo(freeze_ice_corners_length)($v0)
    lui $t3, %hi(freeze_ice_corners)
    addiu $t3, $t3, %lo(freeze_ice_corners)
    addu $t0, $v0, $t3
    addiu $t0, $t0, 0x4
.L801B11E4:
    addiu $a3, $zero, -0x8000
    addu $a1, $zero, $zero
    sll $v0, $a1, 16
.L801B11F0:
    sra $v1, $v0, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $t2
    lh $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L801B1244
     addiu $v0, $a1, 0x1
    sll $v0, $v1, 4
    addu $v0, $v0, $t0
    lh $v0, 0x0($v0)
    nop
    addu $v0, $t3, $v0
    lh $v1, 0x2($v0)
    sll $v0, $a3, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B1240
     addu $a0, $v1, $zero
    addu $a3, $a0, $zero
    addu $t1, $a1, $zero
.L801B1240:
    addiu $v0, $a1, 0x1
.L801B1244:
    addu $a1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x50
    bne $v0, $zero, .L801B11F0
     sll $v0, $a1, 16
    sll $v0, $a2, 16
    addiu $a0, $a2, 0x1
    addu $a2, $a0, $zero
    sra $v0, $v0, 15
    lui $at, %hi(freeze_ice_order)
    addiu $at, $at, %lo(freeze_ice_order)
    addu $at, $at, $v0
    sh $t1, 0x0($at)
    sll $v0, $t1, 16
    sra $v0, $v0, 15
    addu $v0, $v0, $t2
    ori $v1, $zero, 0x1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    slti $a0, $a0, 0x50
    bne $a0, $zero, .L801B11E4
     sh $v1, 0x0($v0)
    addu $a2, $zero, $zero
    lui $v1, %hi(freeze_ice_loose)
    addiu $v1, $v1, %lo(freeze_ice_loose)
    sll $v0, $a2, 16
.L801B12B0:
    sra $v0, $v0, 15
    addu $v0, $v0, $v1
    sh $zero, 0x0($v0)
    addiu $v0, $a2, 0x1
    addu $a2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x50
    bne $v0, $zero, .L801B12B0
     sll $v0, $a2, 16
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine m_reito 801B149C DrawFreezeSteam
# WHAT IT DOES: Draws one cloud of steam and moves it on.
# HOW: It circles round its place and rises by 50 a frame. One picture for each frame; it ends with its animation.
# Entry: nothing; the running task holds the place, the angle in valueD and the circle's size in stepD. Exit: the packet pointer moves on.
.section .text.DrawFreezeSteam, "ax", @progbits
.globl DrawFreezeSteam
DrawFreezeSteam:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a0, 0x18($s0)
    jal rcos
     nop
    lh $v1, 0x1A($s0)
    nop
    mult $v0, $v1
    lhu $v1, 0x4($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x10($sp)
    lh $a0, 0x18($s0)
    jal rsin
     nop
    lh $v1, 0x1A($s0)
    nop
    mult $v0, $v1
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x2000
    lhu $v1, 0x8($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x14($sp)
    lhu $v0, 0x6($s0)
    addu $a2, $zero, $zero
    jal PlaceScaledBillboard
     sh $v0, 0x12($sp)
    lui $v1, %hi(D_801D4AFC)
    addiu $v1, $v1, %lo(D_801D4AFC)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(freeze_ray_packets)
    lw $a3, %lo(freeze_ray_packets)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(freeze_ray_packets)
    sw $v0, %lo(freeze_ray_packets)($at)
    bne $v1, $zero, .L801B15B8
     nop
    lhu $v0, 0x6($s0)
    lhu $v1, 0x18($s0)
    addiu $v0, $v0, -0x32
    sh $v0, 0x6($s0)
    lhu $v0, 0x2($s0)
    addiu $v1, $v1, 0x100
    sh $v1, 0x18($s0)
    lui $v1, %hi(freeze_steam_frames)
    lw $v1, %lo(freeze_steam_frames)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B15B8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B15B8:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_reito 801B1684 DrawFreezeRayIceBlock
# WHAT IT DOES: Draws the block of ice round the target.
# HOW: It grows through eight models in 16 frames. From frame 30 on it is drawn piece by piece: four more pieces come loose in every frame, the
#      lowest first; a loose piece falls by 20 a frame and gets darker. The task ends after 60 frames.
# Entry: nothing; the running task holds the place. Exit: the pieces that are loose and how far they fell; the packet pointer moves on.
.section .text.DrawFreezeRayIceBlock, "ax", @progbits
.globl DrawFreezeRayIceBlock
DrawFreezeRayIceBlock:
    addiu $sp, $sp, -0x80
    sw $s0, 0x70($sp)
    lui $s0, %hi(freeze_ice_turn)
    addiu $s0, $s0, %lo(freeze_ice_turn)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x78($sp)
    sw $s1, 0x74($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s1, $v0, $v1
    lui $a1, %hi(freeze_ice_scale)
    addiu $a1, $a1, %lo(freeze_ice_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x20
    lh $v0, 0x4($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x34($sp)
    lh $v0, 0x6($s1)
    addiu $a1, $sp, 0x20
    sw $v0, 0x38($sp)
    lh $v0, 0x8($s1)
    addu $a2, $a1, $zero
    jal CompMatrix
     sw $v0, 0x3C($sp)
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x1E
    beq $v0, $zero, .L801B179C
     addu $a0, $s0, $zero
    jal SetRotMatrix
     addiu $a0, $sp, 0x20
    jal SetTransMatrix
     addiu $a0, $sp, 0x20
    lhu $v0, 0x2($s1)
    lui $a0, %hi(freeze_ice_models)
    addiu $a0, $a0, %lo(freeze_ice_models)
    sll $v1, $v0, 16
    sra $v0, $v1, 16
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L801B175C
     sra $v0, $v1, 17
    sll $v0, $v0, 2
    j .L801B1760
     addu $v0, $v0, $a0
.L801B175C:
    addiu $v0, $a0, 0x1C
.L801B1760:
    lui $a0, %hi(freeze_ice_request)
    addiu $a0, $a0, %lo(freeze_ice_request)
    ori $a2, $zero, 0xC
    lui $a3, %hi(freeze_ray_packets)
    lw $a3, %lo(freeze_ray_packets)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lw $v0, 0x0($v0)
    nop
    lui $at, %hi(freeze_ice_request)
    sw $v0, %lo(freeze_ice_request)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    j .L801B17E4
     nop
.L801B179C:
    addiu $s0, $sp, 0x40
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    lui $a0, %hi(freeze_ice_request)
    addiu $a0, $a0, %lo(freeze_ice_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(freeze_ray_packets)
    lw $a3, %lo(freeze_ray_packets)($a3)
    lui $v0, %hi(freeze_ice_shifts)
    addiu $v0, $v0, %lo(freeze_ice_shifts)
    sw $v0, 0x10($sp)
    addiu $v0, $sp, 0x20
    sw $v0, 0x14($sp)
    sw $s0, 0x18($sp)
    jal DrawFreezeIcePieces
     addiu $a1, $a1, 0x70
.L801B17E4:
    lui $at, %hi(freeze_ray_packets)
    sw $v0, %lo(freeze_ray_packets)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1950
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B192C
     ori $v0, $zero, 0x50
    lui $v1, %hi(freeze_ice_loose_count)
    lh $v1, %lo(freeze_ice_loose_count)($v1)
    nop
    beq $v1, $v0, .L801B1880
     addu $a1, $zero, $zero
    lui $t0, %hi(freeze_ice_order)
    addiu $t0, $t0, %lo(freeze_ice_order)
    lui $a3, %hi(freeze_ice_loose)
    addiu $a3, $a3, %lo(freeze_ice_loose)
    ori $a2, $zero, 0x1
.L801B183C:
    addiu $v1, $a1, 0x1
    addu $a1, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $a0, %hi(freeze_ice_loose_count)
    lh $a0, %lo(freeze_ice_loose_count)($a0)
    slti $v1, $v1, 0x4
    sll $v0, $a0, 1
    addu $v0, $v0, $t0
    lh $v0, 0x0($v0)
    addiu $a0, $a0, 0x1
    lui $at, %hi(freeze_ice_loose_count)
    sh $a0, %lo(freeze_ice_loose_count)($at)
    sll $v0, $v0, 1
    addu $v0, $v0, $a3
    bne $v1, $zero, .L801B183C
     sh $a2, 0x0($v0)
.L801B1880:
    lui $a2, %hi(D_801D3FE8)
    addiu $a2, $a2, %lo(D_801D3FE8)
    addu $a1, $zero, $zero
    lui $t0, %hi(freeze_ice_loose)
    addiu $t0, $t0, %lo(freeze_ice_loose)
    lui $v0, %hi(freeze_ice_corners_length)
    lw $v0, %lo(freeze_ice_corners_length)($v0)
    ori $a3, $zero, 0x1
    addu $a2, $v0, $a2
    sll $v0, $a1, 16
.L801B18A8:
    sra $a0, $v0, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $t0
    lh $v0, 0x0($v0)
    nop
    bne $v0, $a3, .L801B1914
     addiu $v0, $a1, 0x1
    sll $v1, $a0, 3
    lui $at, %hi(D_801ECD9E)
    addiu $at, $at, %lo(D_801ECD9E)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x14
    lui $at, %hi(D_801ECD9E)
    addiu $at, $at, %lo(D_801ECD9E)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    sll $v0, $a0, 4
    addu $a0, $v0, $a2
    lh $v0, 0x6($a0)
    nop
    beq $v0, $zero, .L801B1910
     addu $v1, $v0, $zero
    addiu $v0, $v1, -0x10
    sh $v0, 0x6($a0)
.L801B1910:
    addiu $v0, $a1, 0x1
.L801B1914:
    addu $a1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x50
    bne $v0, $zero, .L801B18A8
     sll $v0, $a1, 16
.L801B192C:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x3C
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1950
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1950:
    lw $ra, 0x78($sp)
    lw $s1, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine m_reito 801B1968 DrawFreezeMist
# WHAT IT DOES: Draws the mist that comes down over the target and starts its steam.
# HOW: One model drawn twice, turning against each other, with different widths that swell and sink with half a sine wave. It comes down by 190 a
#      frame. Three clouds of steam start in every frame. The task ends after 15 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawFreezeMist, "ax", @progbits
.globl DrawFreezeMist
DrawFreezeMist:
    addiu $sp, $sp, -0x80
    sw $s3, 0x74($sp)
    addiu $s3, $sp, 0x50
    addu $a0, $s3, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x7C($sp)
    sw $s4, 0x78($sp)
    sw $s2, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sh $zero, 0x54($sp)
    sh $zero, 0x50($sp)
    sll $v1, $v1, 5
    addu $s4, $v1, $v0
    lhu $v0, 0x2($s4)
    addiu $a1, $sp, 0x10
    sll $v0, $v0, 8
    jal RotMatrixYXZ
     sh $v0, 0x52($sp)
    ori $v0, $zero, 0x3000
    sw $v0, 0x5C($sp)
    lh $a0, 0x2($s4)
    jal rsin
     sll $a0, $a0, 7
    addiu $a0, $sp, 0x10
    addiu $s0, $sp, 0x58
    addu $a1, $s0, $zero
    sll $v0, $v0, 14
    addiu $v0, $v0, 0x2000
    sra $v0, $v0, 12
    sw $v0, 0x60($sp)
    jal ScaleMatrix
     sw $v0, 0x58($sp)
    lui $s2, %hi(battle_camera_matrix)
    addiu $s2, $s2, %lo(battle_camera_matrix)
    lh $v0, 0x4($s4)
    addu $a0, $s2, $zero
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s4)
    addiu $a1, $sp, 0x10
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s4)
    addu $a2, $a1, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $s1, %hi(freeze_mist_request)
    addiu $s1, $s1, %lo(freeze_mist_request)
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(freeze_ray_packets)
    lw $a3, %lo(freeze_ray_packets)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s3, $zero
    sh $zero, 0x54($sp)
    sh $zero, 0x50($sp)
    lhu $v1, 0x2($s4)
    addiu $a1, $sp, 0x10
    lui $at, %hi(freeze_ray_packets)
    sw $v0, %lo(freeze_ray_packets)($at)
    subu $v1, $zero, $v1
    sll $v1, $v1, 8
    jal RotMatrixYXZ
     sh $v1, 0x52($sp)
    lh $a0, 0x2($s4)
    jal rsin
     sll $a0, $a0, 7
    addiu $a0, $sp, 0x10
    addu $a1, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 12
    addiu $v1, $v1, 0x2000
    sra $v1, $v1, 12
    sw $v1, 0x60($sp)
    jal ScaleMatrix
     sw $v1, 0x58($sp)
    lh $v0, 0x4($s4)
    addu $a0, $s2, $zero
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s4)
    addiu $a1, $sp, 0x10
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s4)
    addu $a2, $a1, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(freeze_ray_packets)
    lw $a3, %lo(freeze_ray_packets)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(freeze_ray_packets)
    sw $v0, %lo(freeze_ray_packets)($at)
    bne $v1, $zero, .L801B1C08
     addu $s1, $zero, $zero
    lhu $v0, 0x6($s4)
    nop
    addiu $v0, $v0, 0xBE
    sh $v0, 0x6($s4)
.L801B1B40:
    lui $a0, %hi(DrawFreezeSteam)
    addiu $a0, $a0, %lo(DrawFreezeSteam)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s4)
    addu $s0, $v0, $v1
    sh $a0, 0x4($s0)
    lhu $v0, 0x8($s4)
    nop
    sh $v0, 0x8($s0)
    lhu $v0, 0x6($s4)
    jal func_80042BE0
     sh $v0, 0x6($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1B94
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B1B94:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x18($s0)
    lh $a0, 0x2($s4)
    jal rsin
     sll $a0, $a0, 7
    addiu $a0, $s1, 0x1
    addu $s1, $a0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 5
    addiu $v1, $v1, 0x190
    sra $v1, $v1, 12
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    slti $a0, $a0, 0x3
    bne $a0, $zero, .L801B1B40
     sh $v1, 0x1A($s0)
    lhu $v0, 0x2($s4)
    ori $v1, $zero, 0xF
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1C08
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B1C08:
    lw $ra, 0x7C($sp)
    lw $s4, 0x78($sp)
    lw $s3, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine m_reito 801B1D74 RunFreezeRayEffect
# WHAT IT DOES: Runs Freeze Ray at one target.
# HOW: Frame 0 puts the start 200 in front of the attacker and makes the shine there. In frames 0 to 14 three pieces of ice a frame leave from a
#      turning ring and reach the target in 8 frames; in frames 9 to 17 mist appears round the target. Frame 13 starts the block of ice, the mist
#      above it and the sound. The target is hit in frame 65. After 70 frames the stage gets light and the task ends.
# Entry: nothing; the running task holds the start, the target's place (step) and the target. Exit: nothing.
.section .text.RunFreezeRayEffect, "ax", @progbits
.globl RunFreezeRayEffect
RunFreezeRayEffect:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x70
    sw $s2, 0x60($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s3, 0x64($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B21FC
     addu $s1, $v0, $s2
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B1E64
     slti $v0, $v0, 0xF
    ori $v0, $zero, 0xC8
    sh $zero, 0x28($sp)
    sh $zero, 0x2A($sp)
    sh $v0, 0x2C($sp)
    lh $v0, 0x4($s1)
    lui $s0, %hi(D_801ED1B0)
    addiu $s0, $s0, %lo(D_801ED1B0)
    sw $v0, 0x0($s0)
    lh $v0, 0x6($s1)
    addiu $s0, $s0, -0x14
    lui $at, %hi(D_801ED1B4)
    sw $v0, %lo(D_801ED1B4)($at)
    lh $v0, 0x8($s1)
    nop
    lui $at, %hi(D_801ED1B8)
    sw $v0, %lo(D_801ED1B8)($at)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x28
    addiu $a1, $s1, 0x4
    jal RotTransSV
     addiu $a2, $sp, 0x50
    lui $a0, %hi(DrawFreezeMuzzleLight)
    addiu $a0, $a0, %lo(DrawFreezeMuzzleLight)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $s2, $v0, $s2
    sh $v1, 0x4($s2)
    lhu $v0, 0x6($s1)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s1)
    nop
    sh $v0, 0x8($s2)
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xF
.L801B1E64:
    beq $v0, $zero, .L801B2024
     nop
    lh $v0, 0x4($s1)
    lui $s0, %hi(D_801ED1B0)
    addiu $s0, $s0, %lo(D_801ED1B0)
    sw $v0, 0x0($s0)
    lh $v0, 0x6($s1)
    addiu $s0, $s0, -0x14
    lui $at, %hi(D_801ED1B4)
    sw $v0, %lo(D_801ED1B4)($at)
    lh $v0, 0x8($s1)
    nop
    lui $at, %hi(D_801ED1B8)
    sw $v0, %lo(D_801ED1B8)($at)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $v1, 0xC($s1)
    lh $v0, 0x4($s1)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B1EC8
     nop
    addiu $v0, $v0, 0x7
.L801B1EC8:
    sra $v0, $v0, 3
    sh $v0, 0x20($sp)
    lh $v1, 0xE($s1)
    lh $v0, 0x6($s1)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B1EEC
     nop
    addiu $v0, $v0, 0x7
.L801B1EEC:
    sra $v0, $v0, 3
    sh $v0, 0x22($sp)
    lh $v1, 0x10($s1)
    lh $v0, 0x8($s1)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B1F10
     addu $s3, $zero, $zero
    addiu $v0, $v0, 0x7
.L801B1F10:
    sra $v0, $v0, 3
    sh $v0, 0x24($sp)
.L801B1F18:
    lui $a0, %hi(DrawFreezeSplinter)
    addiu $a0, $a0, %lo(DrawFreezeSplinter)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s2, $v0, $v1
    sll $v0, $s3, 16
    sra $v0, $v0, 16
    sll $s0, $v0, 2
    addu $s0, $s0, $v0
    sll $s0, $s0, 2
    addu $s0, $s0, $v0
    sll $v0, $s0, 6
    lh $a0, 0x2($s1)
    addu $s0, $s0, $v0
    sll $a0, $a0, 9
    jal rcos
     addu $a0, $a0, $s0
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 8
    sh $v1, 0x18($sp)
    lh $a0, 0x2($s1)
    nop
    sll $a0, $a0, 9
    jal rsin
     addu $a0, $a0, $s0
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 8
    jal func_80042BE0
     sh $v1, 0x1A($sp)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    addiu $a0, $sp, 0x18
    addiu $a1, $s2, 0x4
    addiu $a2, $sp, 0x50
    sra $v1, $v0, 31
    mfhi $a3
    sra $a3, $a3, 5
    subu $a3, $a3, $v1
    sll $v1, $a3, 1
    addu $v1, $v1, $a3
    sll $v1, $v1, 3
    addu $v1, $v1, $a3
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x32
    jal RotTransSV
     sh $v0, 0x1C($sp)
    lhu $v0, 0x20($sp)
    nop
    sh $v0, 0xC($s2)
    lhu $v0, 0x22($sp)
    nop
    sh $v0, 0xE($s2)
    addiu $v0, $s3, 0x1
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lhu $v1, 0x24($sp)
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L801B1F18
     sh $v1, 0x10($s2)
.L801B2024:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x9
    sltiu $v0, $v0, 0x9
    beq $v0, $zero, .L801B2120
     nop
    lui $a0, %hi(DrawFreezeHitBurst)
    addiu $a0, $a0, %lo(DrawFreezeHitBurst)
    jal StartEffectTask
     lui $s0, 0x51EB
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s2, $v0, $v1
    ori $s0, $s0, 0x851F
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    lhu $a0, 0xC($s1)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x190
    jal func_80042BE0
     sh $a0, 0x4($s2)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    lhu $a0, 0xE($s1)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x190
    jal func_80042BE0
     sh $a0, 0x6($s2)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    lhu $a0, 0x10($s1)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x190
    sh $a0, 0x8($s2)
.L801B2120:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0xD
    bne $v1, $v0, .L801B21B8
     ori $v0, $zero, 0x41
    lui $a0, %hi(DrawFreezeRayIceBlock)
    addiu $a0, $a0, %lo(DrawFreezeRayIceBlock)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    lhu $v1, 0xC($s1)
    addu $s2, $v0, $s0
    sh $v1, 0x4($s2)
    lhu $v0, 0xE($s1)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x10($s1)
    lui $a0, %hi(DrawFreezeMist)
    addiu $a0, $a0, %lo(DrawFreezeMist)
    jal StartEffectTask
     sh $v0, 0x8($s2)
    sll $v0, $v0, 5
    lhu $v1, 0xC($s1)
    addu $s2, $v0, $s0
    sh $v1, 0x4($s2)
    lhu $v0, 0xE($s1)
    nop
    addiu $v0, $v0, -0x578
    sh $v0, 0x6($s2)
    lhu $v0, 0x10($s1)
    ori $a0, $zero, 0x187
    sh $v0, 0x8($s2)
    lh $a1, 0x1C($s1)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x41
.L801B21B8:
    bne $v1, $v0, .L801B21CC
     nop
    lh $a0, 0x1C($s1)
    jal ShowTargetHit
     nop
.L801B21CC:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x46
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B21FC
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B21FC:
    lw $ra, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_reito 801B2354 StartFreezeRayOnTargets
# WHAT IT DOES: Starts Freeze Ray at all targets.
# HOW: Starts the task that changes the packet buffer, loads the textures, starts the ray at one target after the other, plays the sound, sorts the
#      pieces of the ice and makes the stage a dark blue.
# Entry: targets, attacker. Exit: the order of the pieces, the stage's colour.
.section .text.StartFreezeRayOnTargets, "ax", @progbits
.globl StartFreezeRayOnTargets
StartFreezeRayOnTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(FreezeRayPacketBufferTask)
    addiu $a0, $a0, %lo(FreezeRayPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(freeze_ray_textures)
    addiu $a0, $a0, %lo(freeze_ray_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartFreezeRayOnTarget)
    addiu $a3, $a3, %lo(StartFreezeRayOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x65
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    jal SortFreezeIcePieces
     nop
    ori $a0, $zero, 0xB00
    ori $v0, $zero, 0x40
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_blue)
    sb $v0, %lo(stage_colour_blue)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
