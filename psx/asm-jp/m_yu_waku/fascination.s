# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_yu_waku 801B00B0 DrawFascinationHitMark
# WHAT IT DOES: Draws one mark that flies off the target.
# HOW: A sprite in its normal size that faces the camera. It loses an eighth of its speed in each frame and ends after its last picture. Nothing
#      moves while the battle is paused.
# Entry: nothing; the running task is the mark. Exit: the packet pointer moves on.
.section .text.DrawFascinationHitMark, "ax", @progbits
.globl DrawFascinationHitMark
DrawFascinationHitMark:
    addiu $sp, $sp, -0x30
    ori $a1, $zero, 0x1000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s0, 0x28($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801D0714)
    addiu $v1, $v1, %lo(D_801D0714)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(fascination_packet_pointer)
    lw $a3, %lo(fascination_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(fascination_packet_pointer)
    sw $v0, %lo(fascination_packet_pointer)($at)
    bne $v1, $zero, .L801B01D8
     nop
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lh $a2, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x8($s0)
    addu $v1, $a2, $zero
    bgez $a2, .L801B016C
     sh $v0, 0x6($s0)
    addiu $a2, $a2, 0x7
.L801B016C:
    sra $v0, $a2, 3
    lh $a0, 0xE($s0)
    subu $v0, $v1, $v0
    sh $v0, 0xC($s0)
    bgez $a0, .L801B0188
     addu $a1, $a0, $zero
    addiu $a0, $a0, 0x7
.L801B0188:
    sra $v0, $a0, 3
    lh $v1, 0x10($s0)
    subu $v0, $a1, $v0
    sh $v0, 0xE($s0)
    bgez $v1, .L801B01A4
     addu $a0, $v1, $zero
    addiu $v1, $v1, 0x7
.L801B01A4:
    sra $v0, $v1, 3
    lhu $v1, 0x2($s0)
    subu $v0, $a0, $v0
    sh $v0, 0x10($s0)
    lui $v0, %hi(fascination_hit_mark_frames)
    lw $v0, %lo(fascination_hit_mark_frames)($v0)
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    bne $v1, $v0, .L801B01D8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B01D8:
    lw $ra, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_yu_waku 801B01EC DrawFascinationGlitter
# WHAT IT DOES: Draws one piece of glitter that floats behind the heart.
# HOW: A sprite of one of four kinds that faces the camera at twice its size. It bobs up and down by up to 50 units a frame and ends when its
#      pictures have run twice. Nothing moves while the battle is paused.
# Entry: nothing; the running task has the kind in stepC and the place on the wave in stepD. Exit: the packet pointer moves on.
.section .text.DrawFascinationGlitter, "ax", @progbits
.globl DrawFascinationGlitter
DrawFascinationGlitter:
    addiu $sp, $sp, -0x30
    ori $a1, $zero, 0x2000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lh $v0, 0x16($s0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(fascination_glitter_animations)
    addiu $at, $at, %lo(fascination_glitter_animations)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    lh $v0, 0x2($s0)
    lw $v1, 0x4($v1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B025C
     nop
    break 7
.L801B025C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0274
     lui $at, 0x8000
    bne $v0, $at, .L801B0274
     nop
    break 6
.L801B0274:
    mfhi $a1
    ori $a2, $zero, 0xC
    lui $a3, %hi(fascination_packet_pointer)
    lw $a3, %lo(fascination_packet_pointer)($a3)
    lui $v1, %hi(D_801D0720)
    addiu $v1, $v1, %lo(D_801D0720)
    addiu $a0, $v1, -0x8
    sh $a1, 0x0($v1)
    lh $v0, 0x16($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sll $v0, $v0, 2
    lui $at, %hi(fascination_glitter_animations)
    addiu $at, $at, %lo(fascination_glitter_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $at, %hi(fascination_packet_pointer)
    sw $v0, %lo(fascination_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(fascination_glitter_animations)
    addiu $s1, $s1, %lo(fascination_glitter_animations)
    bne $v0, $zero, .L801B0358
     nop
    lhu $v0, 0x1A($s0)
    nop
    addiu $v0, $v0, 0x1
    sll $a0, $v0, 16
    sra $a0, $a0, 7
    jal rsin
     sh $v0, 0x1A($s0)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    lhu $v0, 0x6($s0)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    lhu $v1, 0x2($s0)
    sh $v0, 0x6($s0)
    lh $v0, 0x16($s0)
    addiu $v1, $v1, 0x1
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    sh $v1, 0x2($s0)
    lw $v0, 0x0($v0)
    sll $v1, $v1, 16
    lw $v0, 0x4($v0)
    sra $v1, $v1, 16
    sll $v0, $v0, 1
    bne $v1, $v0, .L801B0358
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0358:
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_yu_waku 801B0370 DrawFascinationFallingGlitter
# WHAT IT DOES: Draws one piece of glitter that falls from the heart.
# HOW: A sprite of one of four kinds that faces the camera at twice its size. It falls by 180 a frame and ends after its last picture. Nothing moves
#      while the battle is paused.
# Entry: nothing; the running task has the kind in stepC. Exit: the packet pointer moves on.
.section .text.DrawFascinationFallingGlitter, "ax", @progbits
.globl DrawFascinationFallingGlitter
DrawFascinationFallingGlitter:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x2000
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
    lui $v1, %hi(D_801D073C)
    addiu $v1, $v1, %lo(D_801D073C)
    addiu $a0, $v1, -0x8
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    lh $v0, 0x16($s0)
    lui $a3, %hi(fascination_packet_pointer)
    lw $a3, %lo(fascination_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(fascination_falling_glitter_animations)
    addiu $at, $at, %lo(fascination_falling_glitter_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $at, %hi(fascination_packet_pointer)
    sw $v0, %lo(fascination_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(fascination_falling_glitter_animations)
    addiu $s1, $s1, %lo(fascination_falling_glitter_animations)
    bne $v0, $zero, .L801B0454
     nop
    lhu $v0, 0x6($s0)
    lh $v1, 0x16($s0)
    addiu $v0, $v0, 0xB4
    sll $v1, $v1, 2
    sh $v0, 0x6($s0)
    lhu $v0, 0x2($s0)
    addu $v1, $v1, $s1
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0454
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0454:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_yu_waku 801B046C RunFascinationHeart
# WHAT IT DOES: Moves and draws the heart with its halo and strews the glitter.
# HOW: The halo is 2.25 times the size of the heart. The heart takes the next of its seven forms in each frame. For 20 frames it flies to the place
#      above the target, sways once from side to side by 1024 units and turns by 128 a frame, and strews two pieces of glitter a frame around
#      itself. Then for 20 frames it spins by 512 a frame, sinks by 40, shrinks by 200 of 4096 and lets two pieces of glitter a frame fall from its
#      edge. It ends after 40 frames. Nothing moves while the battle is paused.
# Entry: nothing; the running task has the turn in stepC, the size in valueD and the place on the way in stepD. Exit: the packet pointer moves on.
.section .text.RunFascinationHeart, "ax", @progbits
.globl RunFascinationHeart
RunFascinationHeart:
    addiu $sp, $sp, -0x90
    sw $s6, 0x80($sp)
    addiu $s6, $sp, 0x60
    addu $a0, $s6, $zero
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x88($sp)
    sw $s7, 0x84($sp)
    sw $s5, 0x7C($sp)
    sw $s4, 0x78($sp)
    sw $s3, 0x74($sp)
    sw $s2, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sll $v0, $v0, 5
    addu $s7, $v0, $v1
    lh $v1, 0x18($s7)
    addiu $v0, $zero, -0x400
    sh $v0, 0x60($sp)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sra $v0, $v0, 2
    sw $v0, 0x58($sp)
    sw $v0, 0x54($sp)
    sw $v0, 0x50($sp)
    lhu $v0, 0x16($s7)
    lui $s5, 0x6666
    sh $zero, 0x64($sp)
    jal RotMatrixYXZ
     sh $v0, 0x62($sp)
    addiu $a0, $sp, 0x10
    addiu $s4, $sp, 0x50
    jal ScaleMatrix
     addu $a1, $s4, $zero
    lh $v0, 0x1A($s7)
    ori $s5, $s5, 0x6667
    sll $v0, $v0, 12
    mult $v0, $s5
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 3
    jal rsin
     subu $a0, $a0, $v0
    lui $s2, %hi(battle_camera_matrix)
    addiu $s2, $s2, %lo(battle_camera_matrix)
    addu $a0, $s2, $zero
    sra $v0, $v0, 2
    lh $v1, 0x4($s7)
    addiu $a1, $sp, 0x10
    addu $v1, $v1, $v0
    sw $v1, 0x24($sp)
    lh $v0, 0x6($s7)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s7)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $s1, %hi(D_801D0754)
    addiu $s1, $s1, %lo(D_801D0754)
    addiu $s3, $s1, -0x4
    addu $a0, $s3, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(fascination_packet_pointer)
    lw $a3, %lo(fascination_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $v0, $zero, 0x88
    sw $v0, 0x0($s1)
    lui $v0, %hi(fascination_halo_model)
    addiu $v0, $v0, %lo(fascination_halo_model)
    sw $v0, -0x4($s1)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s6, $zero
    lh $v1, 0x18($s7)
    addiu $a1, $sp, 0x10
    lui $at, %hi(fascination_packet_pointer)
    sw $v0, %lo(fascination_packet_pointer)($at)
    sw $v1, 0x58($sp)
    sw $v1, 0x54($sp)
    jal RotMatrixYXZ
     sw $v1, 0x50($sp)
    addiu $a0, $sp, 0x10
    jal ScaleMatrix
     addu $a1, $s4, $zero
    lh $v0, 0x1A($s7)
    nop
    sll $v0, $v0, 12
    mult $v0, $s5
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 3
    jal rsin
     subu $a0, $a0, $v0
    addu $a0, $s2, $zero
    lh $v1, 0x4($s7)
    sra $v0, $v0, 2
    addu $v1, $v1, $v0
    sw $v1, 0x24($sp)
    lh $v0, 0x6($s7)
    addiu $a1, $sp, 0x10
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s7)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x9249
    ori $v0, $zero, 0x80
    sw $v0, 0x0($s1)
    lhu $v1, 0x2($s7)
    ori $a0, $a0, 0x2493
    sll $v1, $v1, 16
    sra $t0, $v1, 16
    mult $t0, $a0
    ori $a2, $zero, 0xC
    lui $a3, %hi(fascination_packet_pointer)
    lw $a3, %lo(fascination_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a0, $s3, $zero
    sra $v1, $v1, 31
    mfhi $v0
    addu $v0, $v0, $t0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    subu $t0, $t0, $v1
    sll $t0, $t0, 16
    sra $t0, $t0, 14
    lui $at, %hi(fascination_heart_models)
    addiu $at, $at, %lo(fascination_heart_models)
    addu $at, $at, $t0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, -0x4($s1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(fascination_packet_pointer)
    sw $v0, %lo(fascination_packet_pointer)($at)
    bne $v1, $zero, .L801B0A18
     nop
    lh $v0, 0x2($s7)
    nop
    slti $v0, $v0, 0x14
    beq $v0, $zero, .L801B0874
     addu $s1, $zero, $zero
    lui $s2, 0x51EB
    ori $s2, $s2, 0x851F
    lhu $v1, 0x1A($s7)
    lhu $v0, 0x16($s7)
    lhu $a0, 0xC($s7)
    lhu $a1, 0x10($s7)
    addiu $v0, $v0, 0x80
    sh $v0, 0x16($s7)
    lhu $v0, 0x4($s7)
    addiu $v1, $v1, 0x1
    sh $v1, 0x1A($s7)
    lhu $v1, 0x8($s7)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x4($s7)
    sh $v1, 0x8($s7)
.L801B073C:
    lui $a0, %hi(DrawFascinationGlitter)
    addiu $a0, $a0, %lo(DrawFascinationGlitter)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s0, $v0, $v1
    mult $v0, $s2
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    lhu $a0, 0x4($s7)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0xC8
    jal func_80042BE0
     sh $a0, 0x4($s0)
    mult $v0, $s2
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    lhu $a0, 0x6($s7)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0xC8
    jal func_80042BE0
     sh $a0, 0x6($s0)
    mult $v0, $s2
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    lhu $a0, 0x8($s7)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0xC8
    jal func_80042BE0
     sh $a0, 0x8($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0834
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B0834:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    jal func_80042BE0
     sh $v0, 0x16($s0)
    addiu $v1, $s1, 0x1
    addu $s1, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x2
    bne $v1, $zero, .L801B073C
     sh $v0, 0x1A($s0)
    lh $v0, 0x2($s7)
    nop
    slti $v0, $v0, 0x14
    bne $v0, $zero, .L801B09F4
     nop
.L801B0874:
    addu $s1, $zero, $zero
    lui $s2, 0x2AAA
    ori $s2, $s2, 0xAAAB
    lhu $v0, 0x16($s7)
    lhu $v1, 0x18($s7)
    addiu $v0, $v0, 0x200
    sh $v0, 0x16($s7)
    lhu $v0, 0x6($s7)
    addiu $v1, $v1, -0xC8
    sh $v1, 0x18($s7)
    addiu $v0, $v0, 0x28
    sh $v0, 0x6($s7)
.L801B08A4:
    lui $a0, %hi(DrawFascinationFallingGlitter)
    addiu $a0, $a0, %lo(DrawFascinationFallingGlitter)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s0, $v0, $v1
    addu $v1, $v0, $zero
    bgez $v1, .L801B08DC
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B08DC:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sll $a0, $v0, 16
    lui $at, %hi(fascination_glitter_angle)
    sh $v0, %lo(fascination_glitter_angle)($at)
    jal rsin
     sra $a0, $a0, 16
    lh $v1, 0x18($s7)
    nop
    mult $v0, $v1
    mflo $v1
    mult $v1, $s2
    lui $a0, %hi(fascination_glitter_angle)
    lh $a0, %lo(fascination_glitter_angle)($a0)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    lhu $v1, 0x4($s7)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x4($s0)
    lh $v1, 0x18($s7)
    nop
    mult $v0, $v1
    mflo $v1
    mult $v1, $s2
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    lhu $v1, 0x8($s7)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042BE0
     sh $v1, 0x8($s0)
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
    lhu $a0, 0x6($s7)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x64
    jal func_80042BE0
     sh $a0, 0x6($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B09CC
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B09CC:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    sh $v0, 0x16($s0)
    addiu $v0, $s1, 0x1
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801B08A4
     nop
.L801B09F4:
    lhu $v0, 0x2($s7)
    ori $v1, $zero, 0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s7)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0A18
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s7)
.L801B0A18:
    lw $ra, 0x88($sp)
    lw $s7, 0x84($sp)
    lw $s6, 0x80($sp)
    lw $s5, 0x7C($sp)
    lw $s4, 0x78($sp)
    lw $s3, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_yu_waku 801B0A48 RunFascination
# WHAT IT DOES: Runs the attack on one target: the heart, the hit and its marks.
# HOW: On the first frame the heart starts over the attacker, 1600 units above the ground, and is given a twentieth of the way to the target for a
#      frame. On frame 40 sixteen marks fly off the target in all directions, and the target shows its hit. A level goes up for 8 frames and down
#      again after frame 52, but nothing reads it. Ends on frame 60. Halts while the battle is paused.
# Entry: nothing; the running task has the middle of the attacker in place, that of the target in step and its number in target. Exit: nothing.
.section .text.RunFascination, "ax", @progbits
.globl RunFascination
RunFascination:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x60
    sw $s0, 0x48($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0CE8
     addu $s1, $v0, $s0
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B0B58
     nop
    lui $a0, %hi(RunFascinationHeart)
    addiu $a0, $a0, %lo(RunFascinationHeart)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $s0, $v0, $s0
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s1)
    nop
    sh $v0, 0x6($s0)
    lhu $v1, 0x8($s1)
    ori $v0, $zero, 0x1000
    sh $zero, 0x1A($s0)
    sh $zero, 0x16($s0)
    sh $v0, 0x18($s0)
    sh $v1, 0x8($s0)
    lh $v1, 0xC($s1)
    lh $a0, 0x4($s1)
    lh $v0, 0x10($s1)
    lh $a1, 0x8($s1)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    lui $a0, 0x6666
    sh $v0, 0x14($s0)
    addiu $v0, $zero, -0x640
    sh $v0, 0x6($s0)
    lh $v1, 0xC($s1)
    lh $v0, 0x4($s1)
    ori $a0, $a0, 0x6667
    subu $v1, $v1, $v0
    mult $v1, $a0
    sh $zero, 0xE($s0)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    lh $v1, 0x10($s1)
    lh $v0, 0x8($s1)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0x10($s0)
.L801B0B58:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x28
    bne $v1, $v0, .L801B0C6C
     nop
    addu $s2, $zero, $zero
    addiu $s3, $sp, 0x28
.L801B0B70:
    lui $a0, %hi(DrawFascinationHitMark)
    addiu $a0, $a0, %lo(DrawFascinationHitMark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lh $a0, 0x1C($s1)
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
    ori $v0, $zero, 0x50
    sh $v0, 0x24($sp)
    sll $v0, $s2, 16
    sra $v0, $v0, 8
    sh $zero, 0x20($sp)
    sh $zero, 0x22($sp)
    jal func_80042BE0
     sh $v0, 0x10($sp)
    addiu $a0, $sp, 0x10
    addu $a1, $s3, $zero
    sh $v0, 0x12($sp)
    jal RotMatrixYXZ
     sh $zero, 0x14($sp)
    addu $a0, $s3, $zero
    addiu $a1, $sp, 0x20
    jal ApplyMatrixSV
     addiu $a2, $s0, 0xC
    addiu $a0, $s2, 0x1
    addu $s2, $a0, $zero
    sll $a0, $a0, 16
    lh $v0, 0xC($s0)
    lhu $v1, 0x4($s0)
    sll $v0, $v0, 2
    addu $v1, $v1, $v0
    lh $v0, 0xE($s0)
    sra $a0, $a0, 16
    sh $v1, 0x4($s0)
    lhu $v1, 0x6($s0)
    sll $v0, $v0, 2
    addu $v1, $v1, $v0
    lh $v0, 0x10($s0)
    slti $a0, $a0, 0x10
    sh $v1, 0x6($s0)
    lhu $v1, 0x8($s0)
    sll $v0, $v0, 2
    addu $v1, $v1, $v0
    bne $a0, $zero, .L801B0B70
     sh $v1, 0x8($s0)
    lh $a0, 0x1C($s1)
    jal ShowTargetHit
     nop
.L801B0C6C:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L801B0C98
     nop
    lui $v0, %hi(fascination_unused_level)
    lhu $v0, %lo(fascination_unused_level)($v0)
    nop
    addiu $v0, $v0, 0x6
    lui $at, %hi(fascination_unused_level)
    sh $v0, %lo(fascination_unused_level)($at)
.L801B0C98:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x35
    bne $v0, $zero, .L801B0CC4
     ori $v1, $zero, 0x3C
    lui $v0, %hi(fascination_unused_level)
    lhu $v0, %lo(fascination_unused_level)($v0)
    nop
    addiu $v0, $v0, -0x6
    lui $at, %hi(fascination_unused_level)
    sh $v0, %lo(fascination_unused_level)($at)
.L801B0CC4:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0CE8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0CE8:
    lw $ra, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_yu_waku 801B0DC8 StartFascinationOnTargets
# WHAT IT DOES: Starts a heart for each target, with the sound, and makes the stage violet.
# HOW: A task that ends the effect starts first, and the textures are loaded. The targets follow each other after four frames. The stage goes to
#      violet over 10 frames.
# Entry: the mask of the targets, the actor that attacks. Exit: the colour of the stage is set.
.section .text.StartFascinationOnTargets, "ax", @progbits
.globl StartFascinationOnTargets
StartFascinationOnTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(EndFascinationEffect)
    addiu $a0, $a0, %lo(EndFascinationEffect)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(fascination_textures)
    addiu $a0, $a0, %lo(fascination_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartFascinationAtTarget)
    addiu $a3, $a3, %lo(StartFascinationAtTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x7D
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    ori $a0, $zero, 0x1000
    ori $v0, $zero, 0x40
    lui $at, %hi(stage_colour_red)
    sb $v0, %lo(stage_colour_red)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(stage_colour_green)
    sb $v0, %lo(stage_colour_green)($at)
    ori $v0, $zero, 0x60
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
