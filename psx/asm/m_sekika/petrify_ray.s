# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sekika 801B12E8 DrawPetrifyGlimmer
# WHAT IT DOES: Draws one glimmer near the target.
# HOW: One of three animations. It goes straight on and ends after its last picture.
# Entry: nothing; the running task holds the place, the step and, in stepD, which animation. Exit: the packet pointer moves on.
.section .text.DrawPetrifyGlimmer, "ax", @progbits
.globl DrawPetrifyGlimmer
DrawPetrifyGlimmer:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x1800
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801CD78C)
    addiu $v1, $v1, %lo(D_801CD78C)
    addiu $a0, $v1, -0x8
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    lh $v0, 0x1A($s0)
    lui $a3, %hi(petrify_ray_packet_pointer)
    lw $a3, %lo(petrify_ray_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(petrify_glimmer_animations)
    addiu $at, $at, %lo(petrify_glimmer_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $at, %hi(petrify_ray_packet_pointer)
    sw $v0, %lo(petrify_ray_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(petrify_glimmer_animations)
    addiu $s1, $s1, %lo(petrify_glimmer_animations)
    bne $v0, $zero, .L801B13F0
     nop
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s0)
    lhu $v0, 0x2($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s0)
    lh $v1, 0x1A($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sh $v0, 0x2($s0)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B13F0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B13F0:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_sekika 801B1408 DrawPetrifyDust
# WHAT IT DOES: Draws one puff of the dust that circles the target.
# HOW: It goes round the task's place and rises by 50 in each frame. It ends after its last picture.
# Entry: nothing; the running task holds the place, the angle in stepC and the distance in valueD. Exit: the packet pointer moves on.
.section .text.DrawPetrifyDust, "ax", @progbits
.globl DrawPetrifyDust
DrawPetrifyDust:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a0, 0x16($s0)
    jal rcos
     nop
    lh $v1, 0x18($s0)
    nop
    mult $v0, $v1
    lhu $v1, 0x4($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x10($sp)
    lh $a0, 0x16($s0)
    jal rsin
     nop
    lh $v1, 0x18($s0)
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
    lui $v1, %hi(D_801CD7A4)
    addiu $v1, $v1, %lo(D_801CD7A4)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(petrify_ray_packet_pointer)
    lw $a3, %lo(petrify_ray_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(petrify_ray_packet_pointer)
    sw $v0, %lo(petrify_ray_packet_pointer)($at)
    bne $v1, $zero, .L801B1524
     nop
    lhu $v0, 0x6($s0)
    lhu $v1, 0x16($s0)
    addiu $v0, $v0, -0x32
    sh $v0, 0x6($s0)
    lhu $v0, 0x2($s0)
    addiu $v1, $v1, 0x100
    sh $v1, 0x16($s0)
    lui $v1, %hi(petrify_dust_frames)
    lw $v1, %lo(petrify_dust_frames)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1524
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B1524:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_sekika 801B1538 DrawPetrifySmoke
# WHAT IT DOES: Draws one puff of the smoke that comes out of the breaking stone.
# HOW: It flies on and falls faster and faster. It ends after its last picture.
# Entry: nothing; the running task holds the place and the step. Exit: the packet pointer moves on.
.section .text.DrawPetrifySmoke, "ax", @progbits
.globl DrawPetrifySmoke
DrawPetrifySmoke:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x3000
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
    lui $v1, %hi(D_801CD7B0)
    addiu $v1, $v1, %lo(D_801CD7B0)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(petrify_ray_packet_pointer)
    lw $a3, %lo(petrify_ray_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(petrify_ray_packet_pointer)
    sw $v0, %lo(petrify_ray_packet_pointer)($at)
    bne $v1, $zero, .L801B1618
     nop
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $v1
    lhu $v1, 0x8($s0)
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s0)
    lhu $v1, 0xE($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s0)
    lhu $v0, 0x2($s0)
    addiu $v1, $v1, 0x14
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sh $v1, 0xE($s0)
    lui $v1, %hi(petrify_dust_frames)
    lw $v1, %lo(petrify_dust_frames)($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1618
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B1618:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_sekika 801B17A4 RunPetrifyDust
# WHAT IT DOES: Leaves dust round the target from its top to its feet.
# HOW: Goes down by 190 in each of 15 frames and starts three puffs at random angles. The circle is narrow at both ends and wide between.
# Entry: nothing; the running task holds the place. Exit: nothing.
.section .text.RunPetrifyDust, "ax", @progbits
.globl RunPetrifyDust
RunPetrifyDust:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B18B4
     addu $s1, $v0, $v1
    lhu $v0, 0x6($s1)
    addu $s2, $zero, $zero
    addiu $v0, $v0, 0xBE
    sh $v0, 0x6($s1)
.L801B17EC:
    lui $a0, %hi(DrawPetrifyDust)
    addiu $a0, $a0, %lo(DrawPetrifyDust)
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
    jal func_80042DA8
     sh $v0, 0x8($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1840
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B1840:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x16($s0)
    lh $a0, 0x2($s1)
    jal rsin
     sll $a0, $a0, 7
    addiu $a0, $s2, 0x1
    addu $s2, $a0, $zero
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
    bne $a0, $zero, .L801B17EC
     sh $v1, 0x18($s0)
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0xF
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B18B4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B18B4:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_sekika 801B18D0 ResetPetrifyPieces
# WHAT IT DOES: Gets the pieces of the stone ready.
# HOW: All stand where the model has them. Each gets a random way out, up to 179 to the side and 100 to 199 upwards.
# Entry: nothing. Exit: the pieces' places and ways in the globals.
.section .text.ResetPetrifyPieces, "ax", @progbits
.globl ResetPetrifyPieces
ResetPetrifyPieces:
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $ra, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
.L801B18EC:
    jal func_80042DA8
     nop
    lui $v1, 0xB60B
    ori $v1, $v1, 0x60B7
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    jal func_80042DA8
     subu $s1, $v0, $v1
    bgez $v0, .L801B193C
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B193C:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    sll $s2, $s3, 16
    sra $s2, $s2, 13
    lui $v0, %hi(petrify_piece_places)
    addiu $v0, $v0, %lo(petrify_piece_places)
    addu $v0, $s2, $v0
    sh $zero, 0x4($v0)
    sh $zero, 0x2($v0)
    lui $at, %hi(petrify_piece_places)
    addiu $at, $at, %lo(petrify_piece_places)
    addu $at, $at, $s2
    sh $zero, 0x0($at)
    jal rcos
     addu $a0, $s0, $zero
    sll $s1, $s1, 16
    sra $s1, $s1, 16
    mult $v0, $s1
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(petrify_piece_ways)
    addiu $at, $at, %lo(petrify_piece_ways)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal rsin
     addu $a0, $s0, $zero
    mult $v0, $s1
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801E5C74)
    addiu $at, $at, %lo(D_801E5C74)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    subu $v0, $zero, $v0
    mult $v0, $v1
    addiu $a1, $s3, 0x1
    addu $s3, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x80
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x64
    lui $at, %hi(D_801E5C72)
    addiu $at, $at, %lo(D_801E5C72)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    bne $a1, $zero, .L801B18EC
     nop
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_sekika 801B1B98 DrawPetrifyStone
# WHAT IT DOES: Draws the stone round the target and lets it break.
# HOW: For 30 frames the stone grows through eight models. Then its triangles fly apart one by one, all turning about x and getting darker, and 24
#      puffs of smoke start. It ends after 45 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawPetrifyStone, "ax", @progbits
.globl DrawPetrifyStone
DrawPetrifyStone:
    addiu $sp, $sp, -0x80
    sw $s0, 0x60($sp)
    lui $s0, %hi(petrify_stone_turn)
    addiu $s0, $s0, %lo(petrify_stone_turn)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x78($sp)
    sw $s5, 0x74($sp)
    sw $s4, 0x70($sp)
    sw $s3, 0x6C($sp)
    sw $s2, 0x68($sp)
    sw $s1, 0x64($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s3, $v0, $v1
    lui $a1, %hi(petrify_stone_scale)
    addiu $a1, $a1, %lo(petrify_stone_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x20
    lh $v0, 0x4($s3)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x34($sp)
    lh $v0, 0x6($s3)
    addiu $a1, $sp, 0x20
    sw $v0, 0x38($sp)
    lh $v0, 0x8($s3)
    addu $a2, $a1, $zero
    jal CompMatrix
     sw $v0, 0x3C($sp)
    lh $v1, 0x2($s3)
    nop
    slti $v0, $v1, 0x1E
    beq $v0, $zero, .L801B1CB0
     addu $a0, $s0, $zero
    jal SetRotMatrix
     addiu $a0, $sp, 0x20
    jal SetTransMatrix
     addiu $a0, $sp, 0x20
    lhu $v0, 0x2($s3)
    lui $a0, %hi(petrify_stone_models)
    addiu $a0, $a0, %lo(petrify_stone_models)
    sll $v1, $v0, 16
    sra $v0, $v1, 16
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L801B1C70
     sra $v0, $v1, 17
    sll $v0, $v0, 2
    j .L801B1C74
     addu $v0, $v0, $a0
.L801B1C70:
    addiu $v0, $a0, 0x1C
.L801B1C74:
    lui $a0, %hi(petrify_stone_request)
    addiu $a0, $a0, %lo(petrify_stone_request)
    ori $a2, $zero, 0xC
    lui $a3, %hi(petrify_ray_packet_pointer)
    lw $a3, %lo(petrify_ray_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lw $v0, 0x0($v0)
    nop
    lui $at, %hi(petrify_stone_request)
    sw $v0, %lo(petrify_stone_request)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    j .L801B1D24
     nop
.L801B1CB0:
    addiu $s0, $sp, 0x40
    addu $a1, $s0, $zero
    lui $s1, %hi(D_801CD7EE)
    addiu $s1, $s1, %lo(D_801CD7EE)
    addiu $v1, $v1, -0x1E
    sll $v1, $v1, 3
    ori $v0, $zero, 0x80
    subu $v0, $v0, $v1
    jal RotMatrixYXZ
     sh $v0, 0x0($s1)
    lh $a0, 0x2($s3)
    addu $a1, $s0, $zero
    addiu $a0, $a0, -0x1E
    jal RotMatrixX
     sll $a0, $a0, 8
    addiu $a0, $s1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(petrify_ray_packet_pointer)
    lw $a3, %lo(petrify_ray_packet_pointer)($a3)
    lui $v0, %hi(petrify_piece_places)
    addiu $v0, $v0, %lo(petrify_piece_places)
    sw $v0, 0x10($sp)
    addiu $v0, $sp, 0x20
    sw $v0, 0x14($sp)
    sw $s0, 0x18($sp)
    jal DrawPetrifyStonePieces
     addiu $a1, $a1, 0x70
.L801B1D24:
    lui $at, %hi(petrify_ray_packet_pointer)
    sw $v0, %lo(petrify_ray_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1EB8
     ori $v0, $zero, 0x1E
    lh $v1, 0x2($s3)
    nop
    bne $v1, $v0, .L801B1E78
     nop
    addu $s5, $zero, $zero
    lui $s4, 0x51EB
    ori $s4, $s4, 0x851F
.L801B1D5C:
    lui $a0, %hi(DrawPetrifySmoke)
    addiu $a0, $a0, %lo(DrawPetrifySmoke)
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
    jal func_80042DA8
     sh $v0, 0x8($s2)
    bgez $v0, .L801B1DA8
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B1DA8:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    jal func_80042DA8
     subu $s0, $v0, $s0
    addu $s1, $v0, $zero
    mult $s1, $s4
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    sra $v0, $s1, 31
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    jal rcos
     subu $s1, $s1, $v0
    sll $s1, $s1, 16
    sra $s1, $s1, 16
    mult $v0, $s1
    addu $a0, $s0, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal rsin
     sh $v0, 0xC($s2)
    mult $v0, $s1
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x10($s2)
    subu $v0, $zero, $v0
    mult $v0, $s4
    addiu $a1, $s5, 0x1
    addu $s5, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x18
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    bne $a1, $zero, .L801B1D5C
     sh $v0, 0xE($s2)
.L801B1E78:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B1E94
     nop
    jal MovePetrifyPieces
     nop
.L801B1E94:
    lhu $v0, 0x2($s3)
    ori $v1, $zero, 0x2D
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1EB8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B1EB8:
    lw $ra, 0x78($sp)
    lw $s5, 0x74($sp)
    lw $s4, 0x70($sp)
    lw $s3, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine m_sekika 801B1EE0 DrawPetrifyRay
# WHAT IT DOES: Draws one of the four beams.
# HOW: The beam sways round the line to the target, two beams to one side and two to the other. Beams 0 and 2 have another model and leave a spark
#      at their far end in every frame. All share one counter for the brightness: it rises for 8 frames and falls from frame 25 on.
# Entry: nothing; the running task holds the place, the beam's size in valueC, the distance in valueD and its number in stepD. Exit: the packet
#        pointer moves on. It is declared to return a number, but returns none.
.section .text.DrawPetrifyRay, "ax", @progbits
.globl DrawPetrifyRay
DrawPetrifyRay:
    addiu $sp, $sp, -0x90
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x88($sp)
    sw $s1, 0x84($sp)
    sw $s0, 0x80($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $a0, 0x2($s1)
    lhu $s0, 0x1A($s1)
    sll $a0, $a0, 8
    sll $s0, $s0, 16
    sra $s0, $s0, 17
    sll $s0, $s0, 1
    jal rsin
     addiu $s0, $s0, -0x1
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v0, $v0, 31
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    mfhi $v1
    sra $v1, $v1, 4
    subu $v1, $v1, $v0
    mult $v1, $s0
    mflo $v0
    sh $v0, 0x50($sp)
    sh $v0, 0x58($sp)
    lh $a0, 0x2($s1)
    jal rsin
     sll $a0, $a0, 7
    sra $v0, $v0, 5
    mult $v0, $s0
    addiu $a0, $sp, 0x50
    lhu $v0, 0x50($sp)
    addiu $a1, $sp, 0x10
    sh $zero, 0x54($sp)
    sh $zero, 0x5C($sp)
    addiu $v0, $v0, -0x400
    sh $v0, 0x50($sp)
    mflo $v0
    sh $v0, 0x52($sp)
    jal RotMatrixYXZ
     sh $v0, 0x5A($sp)
    lui $a0, %hi(petrify_ray_space)
    addiu $a0, $a0, %lo(petrify_ray_space)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x68
    lh $v1, 0x14($s1)
    ori $v0, $zero, 0x3000
    sw $v0, 0x70($sp)
    sw $v0, 0x68($sp)
    jal ScaleMatrix
     sw $v1, 0x6C($sp)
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
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v1, %hi(petrify_ray_model_odd)
    addiu $v1, $v1, %lo(petrify_ray_model_odd)
    lhu $v0, 0x1A($s1)
    lui $a0, %hi(petrify_ray_request)
    addiu $a0, $a0, %lo(petrify_ray_request)
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B2044
     addiu $a1, $a0, 0xA
    lui $v1, %hi(petrify_ray_model_even)
    addiu $v1, $v1, %lo(petrify_ray_model_even)
.L801B2044:
    sw $v1, 0x0($a0)
    lhu $v0, 0x1A($s1)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B2074
     ori $v1, $zero, 0x1000
    lui $v0, %hi(petrify_ray_level)
    lh $v0, %lo(petrify_ray_level)($v0)
    nop
    sll $v0, $v0, 5
    j .L801B2094
     subu $v0, $v1, $v0
.L801B2074:
    lui $v0, %hi(petrify_ray_level)
    lh $v0, %lo(petrify_ray_level)($v0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
.L801B2094:
    lui $a0, %hi(petrify_ray_request)
    addiu $a0, $a0, %lo(petrify_ray_request)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($a1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(petrify_ray_packet_pointer)
    lw $a3, %lo(petrify_ray_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(petrify_ray_packet_pointer)
    sw $v0, %lo(petrify_ray_packet_pointer)($at)
    bne $v1, $zero, .L801B2228
     nop
    lhu $v0, 0x1A($s1)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B21A8
     nop
    lui $a0, %hi(DrawPetrifyRayHit)
    addiu $a0, $a0, %lo(DrawPetrifyRayHit)
    jal StartEffectTask
     nop
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    lhu $v1, 0x4($s1)
    addu $s0, $s0, $v0
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s1)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s1)
    addiu $a0, $sp, 0x58
    sh $v0, 0x8($s0)
    sh $zero, 0x60($sp)
    sh $zero, 0x62($sp)
    lhu $v0, 0x18($s1)
    addiu $a1, $sp, 0x10
    jal RotMatrixYXZ
     sh $v0, 0x64($sp)
    lui $a0, %hi(petrify_ray_space)
    addiu $a0, $a0, %lo(petrify_ray_space)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lh $v0, 0x4($s0)
    nop
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s0)
    nop
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s0)
    addiu $a0, $sp, 0x10
    jal SetRotMatrix
     sw $v0, 0x2C($sp)
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addiu $a0, $sp, 0x60
    addiu $a1, $s0, 0x4
    jal RotTransSV
     addiu $a2, $sp, 0x78
    sh $zero, 0xC($s0)
    lhu $v0, 0xE($s1)
    sh $zero, 0x10($s0)
    sh $zero, 0x1A($s0)
    sh $v0, 0xE($s0)
.L801B21A8:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L801B21D4
     nop
    lui $v0, %hi(petrify_ray_level)
    lhu $v0, %lo(petrify_ray_level)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(petrify_ray_level)
    sh $v0, %lo(petrify_ray_level)($at)
.L801B21D4:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x19
    bne $v0, $zero, .L801B2200
     ori $v1, $zero, 0x20
    lui $v0, %hi(petrify_ray_level)
    lhu $v0, %lo(petrify_ray_level)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(petrify_ray_level)
    sh $v0, %lo(petrify_ray_level)($at)
.L801B2200:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B2228
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B2228:
    lw $ra, 0x88($sp)
    lw $s1, 0x84($sp)
    lw $s0, 0x80($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_sekika 801B2240 RunPetrifyRayEffect
# WHAT IT DOES: Runs the ray at one target frame by frame.
# HOW: Frame 0 starts the four beams. In frame 45 the wave of light starts, and until 56 one glimmer a frame at a random place near the target, which
#      flies away level. Frame 55 starts the stone and the dust above it, 85 lets the target react, 100 brings the stage's light back and ends it.
# Entry: nothing; the running task holds the place of the ray, the target's place in step and the target. Exit: nothing.
.section .text.RunPetrifyRayEffect, "ax", @progbits
.globl RunPetrifyRayEffect
RunPetrifyRayEffect:
    addiu $sp, $sp, -0x68
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B27D4
     addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B23DC
     nop
    lhu $v1, 0xC($s2)
    lhu $v0, 0x4($s2)
    nop
    subu $v1, $v1, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    lui $at, %hi(petrify_ray_way)
    sh $v1, %lo(petrify_ray_way)($at)
    lhu $v1, 0xE($s2)
    lhu $v0, 0x6($s2)
    nop
    subu $v1, $v1, $v0
    mflo $a1
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    lui $at, %hi(D_801CD846)
    sh $v1, %lo(D_801CD846)($at)
    lhu $v1, 0x10($s2)
    lhu $v0, 0x8($s2)
    nop
    subu $v1, $v1, $v0
    mflo $a0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    addu $s0, $zero, $zero
    lui $at, %hi(D_801CD848)
    sh $v1, %lo(D_801CD848)($at)
    addu $a1, $a1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    addu $s5, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $s3, $v1, 8
    sra $s4, $s3, 31
.L801B2340:
    lui $a0, %hi(DrawPetrifyRay)
    addiu $a0, $a0, %lo(DrawPetrifyRay)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s2)
    addu $s1, $v0, $v1
    sh $a0, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s1)
    lh $v1, 0xC($s2)
    lh $a0, 0x4($s2)
    lh $v0, 0x10($s2)
    lh $a1, 0x8($s2)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    lui $v1, 0x5D9F
    ori $v1, $v1, 0x7391
    mult $s3, $v1
    addiu $v1, $s0, 0x1
    sh $s0, 0x1A($s1)
    addu $s0, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x4
    sh $v0, 0xE($s1)
    sh $s5, 0x18($s1)
    mfhi $v0
    sra $v0, $v0, 10
    subu $v0, $v0, $s4
    bne $v1, $zero, .L801B2340
     sh $v0, 0x14($s1)
.L801B23DC:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x2D
    bne $v1, $v0, .L801B2454
     nop
    lui $a0, %hi(DrawPetrifyLight)
    addiu $a0, $a0, %lo(DrawPetrifyLight)
    jal StartEffectTask
     nop
    lui $s1, %hi(D_8016297C)
    addiu $s1, $s1, %lo(D_8016297C)
    sll $v0, $v0, 5
    lh $a0, 0x1C($s2)
    addu $a2, $v0, $s1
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
     nop
    ori $a0, $zero, 0x188
    lh $a1, 0x1C($s2)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
.L801B2454:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x2D
    sltiu $v0, $v0, 0xC
    beq $v0, $zero, .L801B26A4
     nop
    lui $a0, %hi(DrawPetrifyGlimmer)
    addiu $a0, $a0, %lo(DrawPetrifyGlimmer)
    jal StartEffectTask
     lui $s0, 0x1B4E
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    addiu $a2, $s1, 0x4
    lh $a0, 0x1C($s2)
    nop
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
     ori $s0, $s0, 0x81B5
    jal func_80042DA8
     nop
    mult $v0, $s0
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
    jal func_80042DA8
     sh $a1, 0x4($s1)
    mult $v0, $s0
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
    jal func_80042DA8
     sh $a1, 0x6($s1)
    mult $v0, $s0
    lui $s0, 0x5555
    ori $s0, $s0, 0x5556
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
    jal func_80042DA8
     sh $a1, 0x8($s1)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x1A($s1)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    sll $v0, $v0, 11
    addiu $v0, $v0, 0x1000
    jal func_80042DA8
     sh $v0, 0x14($s1)
    bgez $v0, .L801B25F8
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B25F8:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal rsin
     sh $v1, 0x10($sp)
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    srl $v1, $v1, 10
    sh $v1, 0x12($sp)
    sh $zero, 0x14($sp)
    sh $zero, 0x1C($sp)
    jal func_80042DA8
     sh $zero, 0x18($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B265C
     addiu $a0, $sp, 0x18
    addiu $v0, $v1, 0xFFF
.L801B265C:
    addiu $s0, $sp, 0x20
    addu $a1, $s0, $zero
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal RotMatrixYXZ
     sh $v0, 0x1A($sp)
    addu $a0, $s0, $zero
    sw $zero, 0x3C($sp)
    sw $zero, 0x38($sp)
    jal SetRotMatrix
     sw $zero, 0x34($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x10
    addiu $a1, $s1, 0xC
    jal RotTransSV
     addiu $a2, $sp, 0x40
.L801B26A4:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x37
    bne $v1, $v0, .L801B2780
     ori $v0, $zero, 0x55
    lui $a0, %hi(DrawPetrifyStone)
    addiu $a0, $a0, %lo(DrawPetrifyStone)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    lh $a0, 0x1C($s2)
    addu $s1, $v0, $s0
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
    lui $a0, %hi(RunPetrifyDust)
    addiu $a0, $a0, %lo(RunPetrifyDust)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lh $a0, 0x1C($s2)
    addu $s1, $v0, $s0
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
    lhu $v0, 0x6($s1)
    ori $a0, $zero, 0x13C
    addiu $v0, $v0, -0x578
    sh $v0, 0x6($s1)
    lh $a1, 0x1C($s2)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x55
.L801B2780:
    bne $v1, $v0, .L801B27A4
     nop
    lh $a0, 0x1C($s2)
    jal ShowTargetHit
     nop
    ori $a0, $zero, 0x189
    lh $a1, 0x1C($s2)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
.L801B27A4:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x64
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B27D4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
    addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
.L801B27D4:
    lw $ra, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_sekika 801B27FC StartPetrifyRayOnTarget
# WHAT IT DOES: Starts the ray at one target.
# HOW: Notes the places of the attacker's part the ray comes from and of the target's middle, makes the matrix that points from one to the
#      other, and plays the ray's sound.
# Entry: the target, the attacker. Exit: nothing.
.section .text.StartPetrifyRayOnTarget, "ax", @progbits
.globl StartPetrifyRayOnTarget
StartPetrifyRayOnTarget:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x20($sp)
    addu $s2, $a1, $zero
    lui $a0, %hi(RunPetrifyRayEffect)
    addiu $a0, $a0, %lo(RunPetrifyRayEffect)
    sw $ra, 0x24($sp)
    jal StartEffectTask
     sw $s0, 0x18($sp)
    addu $a0, $s2, $zero
    sll $a1, $s2, 1
    addu $a1, $a1, $s2
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $s2
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(D_80151918)
    addiu $at, $at, %lo(D_80151918)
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
    lhu $v0, 0xC($s0)
    lhu $v1, 0x4($s0)
    sh $s1, 0x1C($s0)
    subu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lhu $v0, 0xE($s0)
    lhu $v1, 0x6($s0)
    addiu $a0, $sp, 0x10
    subu $v0, $v0, $v1
    sh $v0, 0x12($sp)
    lhu $v0, 0x10($s0)
    lhu $v1, 0x8($s0)
    lui $a1, %hi(petrify_ray_space)
    addiu $a1, $a1, %lo(petrify_ray_space)
    subu $v0, $v0, $v1
    jal BuildDirectionMatrix
     sh $v0, 0x14($sp)
    ori $a0, $zero, 0x62
    addu $a1, $s2, $zero
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_sekika 801B2914 StartPetrifyRayOnTargets
# WHAT IT DOES: Starts the whole effect.
# HOW: The buffer for drawing commands, the textures, the ray at each target 4 frames after the last, a dark stage, a sound and the
#      pieces of the stone.
# Entry: the targets as bits, the attacker. Exit: nothing.
.section .text.StartPetrifyRayOnTargets, "ax", @progbits
.globl StartPetrifyRayOnTargets
StartPetrifyRayOnTargets:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x1C($sp)
    lui $a0, %hi(PetrifyRayPacketBufferTask)
    addiu $a0, $a0, %lo(PetrifyRayPacketBufferTask)
    sw $ra, 0x20($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(petrify_ray_textures)
    addiu $a0, $a0, %lo(petrify_ray_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartPetrifyRayOnTarget)
    addiu $a3, $a3, %lo(StartPetrifyRayOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x1000
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    ori $a0, $zero, 0x62
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    jal ResetPetrifyPieces
     nop
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
