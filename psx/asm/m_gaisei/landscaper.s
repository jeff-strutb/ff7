# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_gaisei 801B1AF0 UpdateLandscaperBurst
# WHAT IT DOES: Draws one burst and moves it on.
# HOW: A sprite at twice its size, one of two animations. Its speed drops by a sixteenth in every frame. It ends after the last picture.
# Entry: nothing; the running task holds the place, the step and in stepD which animation it is. Exit: the packet pointer moves on.
.section .text.UpdateLandscaperBurst, "ax", @progbits
.globl UpdateLandscaperBurst
UpdateLandscaperBurst:
    addiu $sp, $sp, -0x40
    ori $a1, $zero, 0x2000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $a0, %hi(landscaper_burst_request)
    addiu $a0, $a0, %lo(landscaper_burst_request)
    lh $v0, 0x1A($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(landscaper_packets)
    lw $a3, %lo(landscaper_packets)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(landscaper_burst_animations)
    addiu $at, $at, %lo(landscaper_burst_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    ori $a2, $zero, 0xC
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($s0)
    nop
    lui $at, %hi(D_801BED94)
    sh $v0, %lo(D_801BED94)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(landscaper_packets)
    sw $v0, %lo(landscaper_packets)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(landscaper_burst_animations)
    addiu $s1, $s1, %lo(landscaper_burst_animations)
    bne $v0, $zero, .L801B1C58
     nop
    lh $v0, 0xC($s0)
    nop
    bgez $v0, .L801B1BAC
     addu $v1, $v0, $zero
    addiu $v0, $v0, 0xF
.L801B1BAC:
    sra $v0, $v0, 4
    lh $a0, 0xE($s0)
    subu $v0, $v1, $v0
    sh $v0, 0xC($s0)
    bgez $a0, .L801B1BC8
     addu $a1, $a0, $zero
    addiu $a0, $a0, 0xF
.L801B1BC8:
    sra $v0, $a0, 4
    lh $v1, 0x10($s0)
    subu $v0, $a1, $v0
    sh $v0, 0xE($s0)
    bgez $v1, .L801B1BE4
     addu $a1, $v1, $zero
    addiu $v1, $v1, 0xF
.L801B1BE4:
    sra $v0, $v1, 4
    lhu $v1, 0x4($s0)
    lhu $a0, 0xC($s0)
    subu $v0, $a1, $v0
    sh $v0, 0x10($s0)
    lhu $v0, 0x6($s0)
    lhu $a1, 0x10($s0)
    addu $v1, $v1, $a0
    lhu $a0, 0xE($s0)
    sh $v1, 0x4($s0)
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
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B1C58
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B1C58:
    lw $ra, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_gaisei 801B1C70 UpdateLandscaperShot
# WHAT IT DOES: Moves the shot towards the targets.
# HOW: Each of its 10 frames leaves two bursts where it is, one that stands and one that rises, and throws up a piece from the ground below in a
#      random direction.
# Entry: nothing; the running task holds the place and the step. Exit: nothing.
.section .text.UpdateLandscaperShot, "ax", @progbits
.globl UpdateLandscaperShot
UpdateLandscaperShot:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1E80
     addu $s2, $v0, $s3
    lui $s0, %hi(UpdateLandscaperBurst)
    addiu $s0, $s0, %lo(UpdateLandscaperBurst)
    addu $a0, $s0, $zero
    lhu $v0, 0x4($s2)
    lhu $v1, 0xC($s2)
    lhu $a1, 0xE($s2)
    lhu $a2, 0x10($s2)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s2)
    lhu $v0, 0x6($s2)
    lhu $v1, 0x8($s2)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0x6($s2)
    jal StartEffectTask
     sh $v1, 0x8($s2)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s3
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    addu $a0, $s0, $zero
    sh $zero, 0xC($s1)
    sh $zero, 0xE($s1)
    sh $zero, 0x10($s1)
    sh $zero, 0x1A($s1)
    jal StartEffectTask
     sh $v0, 0x8($s1)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s3
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    lui $a0, %hi(UpdateLandscaperRock)
    addiu $a0, $a0, %lo(UpdateLandscaperRock)
    sh $v0, 0x6($s1)
    lhu $v1, 0x8($s2)
    addiu $v0, $zero, -0x32
    sh $v0, 0xE($s1)
    ori $v0, $zero, 0x1
    sh $zero, 0xC($s1)
    sh $zero, 0x10($s1)
    sh $v0, 0x1A($s1)
    jal StartEffectTask
     sh $v1, 0x8($s1)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s3
    sh $v1, 0x4($s1)
    lhu $v0, 0x8($s2)
    sh $zero, 0x6($s1)
    jal func_80042DA8
     sh $v0, 0x8($s1)
    bgez $v0, .L801B1D98
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B1D98:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal rsin
     sh $v1, 0xC($s1)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal func_80042DA8
     sh $v1, 0x10($s1)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    subu $v0, $zero, $v0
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
    jal func_80042DA8
     sh $v0, 0xE($s1)
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    sh $v0, 0x1A($s1)
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0xA
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1E80
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1E80:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_gaisei 801B1EA0 DrawLandscaperGrowingBlast
# WHAT IT DOES: Draws the part of the blast that grows.
# HOW: A model that starts from nothing and fades out in 15 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawLandscaperGrowingBlast, "ax", @progbits
.globl DrawLandscaperGrowingBlast
DrawLandscaperGrowingBlast:
    addiu $sp, $sp, -0x70
    lui $a0, %hi(landscaper_growing_blast_turn)
    addiu $a0, $a0, %lo(landscaper_growing_blast_turn)
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    jal RotMatrix
     addu $s1, $v0, $v1
    addiu $a0, $sp, 0x10
    lh $v1, 0x2($s1)
    addiu $a1, $sp, 0x50
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    sw $v0, 0x58($sp)
    sw $v0, 0x54($sp)
    jal ScaleMatrix
     sw $v0, 0x50($sp)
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
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801BEDB2)
    addiu $v1, $v1, %lo(D_801BEDB2)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v0, 0x2($s1)
    lui $a3, %hi(landscaper_packets)
    lw $a3, %lo(landscaper_packets)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 8
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(landscaper_packets)
    sw $v0, %lo(landscaper_packets)($at)
    bne $v1, $zero, .L801B1FC8
     ori $v1, $zero, 0xF
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1FC8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1FC8:
    lw $ra, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_gaisei 801B1FE0 DrawLandscaperShrinkingBlast
# WHAT IT DOES: Draws the part of the blast that shrinks.
# HOW: A model that starts at four times its size and fades out in 15 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawLandscaperShrinkingBlast, "ax", @progbits
.globl DrawLandscaperShrinkingBlast
DrawLandscaperShrinkingBlast:
    addiu $sp, $sp, -0x70
    lui $a0, %hi(landscaper_shrinking_blast_turn)
    addiu $a0, $a0, %lo(landscaper_shrinking_blast_turn)
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    jal RotMatrix
     addu $s1, $v0, $v1
    addiu $a0, $sp, 0x10
    lh $v1, 0x2($s1)
    addiu $a1, $sp, 0x50
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    ori $v1, $zero, 0x4000
    subu $v1, $v1, $v0
    sw $v1, 0x58($sp)
    sw $v1, 0x54($sp)
    jal ScaleMatrix
     sw $v1, 0x50($sp)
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
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801BEDCA)
    addiu $v1, $v1, %lo(D_801BEDCA)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v0, 0x2($s1)
    lui $a3, %hi(landscaper_packets)
    lw $a3, %lo(landscaper_packets)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 8
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(landscaper_packets)
    sw $v0, %lo(landscaper_packets)($at)
    bne $v1, $zero, .L801B2110
     ori $v1, $zero, 0xF
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B2110
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B2110:
    lw $ra, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_gaisei 801B2128 DropActorFromLandscaper
# WHAT IT DOES: Lets one actor fall when the ground under it is gone.
# HOW: It flies up a little first. Where it stood at the start it lands, and if it is a target the battle is told of the hit.
# Entry: nothing; the running task holds the actor's number as its target, and the speed in step. Exit: nothing.
.section .text.DropActorFromLandscaper, "ax", @progbits
.globl DropActorFromLandscaper
DropActorFromLandscaper:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B2258
     addu $s0, $v0, $v1
    lh $a0, 0x1C($s0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lhu $a0, 0xE($s0)
    nop
    addu $v1, $v1, $a0
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lhu $v0, 0xE($s0)
    lh $a0, 0x1C($s0)
    addiu $v0, $v0, 0xA
    sll $a1, $a0, 3
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, 0xE($s0)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $a2, $v0, 2
    lui $at, %hi(D_801D6F06)
    addiu $at, $at, %lo(D_801D6F06)
    addu $at, $at, $a1
    lh $v1, 0x0($at)
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $a2
    lh $v0, 0x0($at)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B2258
     addu $a0, $v1, $zero
    lui $v0, %hi(landscaper_targets)
    lh $v0, %lo(landscaper_targets)($v0)
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $a2
    sh $a0, 0x0($at)
    lh $a0, 0x1C($s0)
    nop
    srav $v0, $v0, $a0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B2254
     addiu $v0, $zero, -0x1
    jal ShowTargetHit
     nop
    ori $a0, $zero, 0x149
    lh $a1, 0x1C($s0)
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    addiu $v0, $zero, -0x1
.L801B2254:
    sh $v0, 0x0($s0)
.L801B2258:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_gaisei 801B226C FindLandscaperGroundPoints
# WHAT IT DOES: Notes where the actors stand, and finds for each the point of the ground's mesh that is nearest to it.
# HOW: Compares the squares of the distances along x and z.
# Entry: nothing. Exit: the actors' places and the numbers of their points.
.section .text.FindLandscaperGroundPoints, "ax", @progbits
.globl FindLandscaperGroundPoints
FindLandscaperGroundPoints:
    addiu $sp, $sp, -0x38
    lui $v1, %hi(landscaper_ground_mesh)
    addiu $v1, $v1, %lo(landscaper_ground_mesh)
    sw $s0, 0x30($sp)
    lh $v0, 0x0($v1)
    nop
    bgez $v0, .L801B2290
     addiu $t6, $v1, 0x4
    addiu $v0, $v0, 0x7
.L801B2290:
    sra $v0, $v0, 3
    addu $t8, $v0, $zero
    addu $t0, $zero, $zero
    lui $s0, %hi(landscaper_actor_places)
    addiu $s0, $s0, %lo(landscaper_actor_places)
    lui $t9, %hi(D_80151A4C)
    addiu $t9, $t9, %lo(D_80151A4C)
    lui $t5, %hi(landscaper_center)
    addiu $t5, $t5, %lo(landscaper_center)
    slt $t7, $zero, $v0
    sll $a0, $t0, 16
.L801B22BC:
    sra $a0, $a0, 16
    sll $a1, $a0, 3
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $t9
    lhu $v0, 0x0($v1)
    addu $a1, $a1, $s0
    sh $v0, 0x0($a1)
    lhu $v0, 0x2($v1)
    nop
    sh $v0, 0x2($a1)
    lhu $v0, 0x4($v1)
    nop
    sh $v0, 0x4($a1)
    lh $a1, 0x0($v1)
    addiu $a3, $zero, -0x1
    sw $a1, 0x0($sp)
    lh $v0, 0x2($v1)
    addu $t4, $zero, $zero
    sw $v0, 0x4($sp)
    lh $v1, 0x4($v1)
    lh $v0, 0x0($t5)
    lh $a0, 0x4($t5)
    addu $a2, $zero, $zero
    sw $zero, 0x4($sp)
    subu $a1, $a1, $v0
    sw $v1, 0x8($sp)
    subu $v1, $v1, $a0
    sw $a1, 0x0($sp)
    beq $t7, $zero, .L801B23DC
     sw $v1, 0x8($sp)
    addu $t3, $a1, $zero
    addu $t2, $v1, $zero
    addu $t1, $t8, $zero
    sll $v1, $a2, 16
.L801B235C:
    sra $v1, $v1, 13
    addu $v1, $t6, $v1
    lh $v0, 0x0($v1)
    nop
    subu $a0, $v0, $t3
    mult $a0, $a0
    sw $v0, 0x10($sp)
    lh $v0, 0x2($v1)
    nop
    sw $v0, 0x14($sp)
    lh $v1, 0x4($v1)
    mflo $a1
    subu $v0, $v1, $t2
    mult $v0, $v0
    sw $a0, 0x10($sp)
    sw $v1, 0x18($sp)
    sw $v0, 0x18($sp)
    sw $a1, 0x20($sp)
    mflo $v0
    addu $a1, $a1, $v0
    sw $v0, 0x28($sp)
    sltu $v0, $a1, $a3
    beq $v0, $zero, .L801B23C4
     addiu $v0, $a2, 0x1
    addu $a3, $a1, $zero
    addu $t4, $a2, $zero
.L801B23C4:
    addu $a2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $t1
    bne $v0, $zero, .L801B235C
     sll $v1, $a2, 16
.L801B23DC:
    sll $v0, $t0, 16
    sra $v0, $v0, 15
    lui $at, %hi(landscaper_actor_points)
    addiu $at, $at, %lo(landscaper_actor_points)
    addu $at, $at, $v0
    sh $t4, 0x0($at)
    addiu $v0, $t0, 0x1
    addu $t0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B22BC
     sll $a0, $t0, 16
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_gaisei 801B2420 ClearLandscaperPieces
# WHAT IT DOES: Puts all pieces of the ground in their places and gives each its speed.
# HOW: The speed is 200 to 400 up and a little to a random side.
# Entry: nothing. Exit: nothing.
.section .text.ClearLandscaperPieces, "ax", @progbits
.globl ClearLandscaperPieces
ClearLandscaperPieces:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $s2, 0x18($sp)
    lui $s2, %hi(landscaper_piece_offsets)
    addiu $s2, $s2, %lo(landscaper_piece_offsets)
    sw $s1, 0x14($sp)
    lui $s1, %hi(landscaper_piece_speeds)
    addiu $s1, $s1, %lo(landscaper_piece_speeds)
    sw $ra, 0x1C($sp)
    sll $a2, $s0, 16
.L801B244C:
    sra $a2, $a2, 13
    addu $v0, $a2, $s2
    addiu $a0, $zero, -0x12C
    ori $a1, $zero, 0x64
    sh $zero, 0x4($v0)
    sh $zero, 0x2($v0)
    lui $at, %hi(landscaper_piece_offsets)
    addiu $at, $at, %lo(landscaper_piece_offsets)
    addu $at, $at, $a2
    sh $zero, 0x0($at)
    jal RandomPointOnSphere
     addu $a2, $a2, $s1
    addiu $v0, $s0, 0x1
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x70
    bne $v0, $zero, .L801B244C
     sll $a2, $s0, 16
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_gaisei 801B24B4 MoveLandscaperPieces
# WHAT IT DOES: Moves the pieces of the broken ground.
# HOW: Each falls faster by 20 a frame and bounces when it comes below its first height.
# Entry: nothing. Exit: nothing.
.section .text.MoveLandscaperPieces, "ax", @progbits
.globl MoveLandscaperPieces
MoveLandscaperPieces:
    addu $a3, $zero, $zero
.L801B24B8:
    sll $v0, $a3, 16
    sra $a2, $v0, 13
    lui $at, %hi(landscaper_piece_offsets)
    addiu $at, $at, %lo(landscaper_piece_offsets)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    lui $at, %hi(landscaper_piece_speeds)
    addiu $at, $at, %lo(landscaper_piece_speeds)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801D72D6)
    addiu $at, $at, %lo(D_801D72D6)
    addu $at, $at, $a2
    lhu $a0, 0x0($at)
    lui $at, %hi(D_801D72D8)
    addiu $at, $at, %lo(D_801D72D8)
    addu $at, $at, $a2
    lhu $a1, 0x0($at)
    addu $v0, $v0, $v1
    lui $at, %hi(landscaper_piece_offsets)
    addiu $at, $at, %lo(landscaper_piece_offsets)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    lui $at, %hi(D_801D6F56)
    addiu $at, $at, %lo(D_801D6F56)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801D6F58)
    addiu $at, $at, %lo(D_801D6F58)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    addu $v0, $v0, $a0
    lui $at, %hi(D_801D6F56)
    addiu $at, $at, %lo(D_801D6F56)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    lui $at, %hi(D_801D72D6)
    addiu $at, $at, %lo(D_801D72D6)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    addu $v1, $v1, $a1
    lui $at, %hi(D_801D6F58)
    addiu $at, $at, %lo(D_801D6F58)
    addu $at, $at, $a2
    sh $v1, 0x0($at)
    lui $at, %hi(D_801D6F56)
    addiu $at, $at, %lo(D_801D6F56)
    addu $at, $at, $a2
    lh $v1, 0x0($at)
    addiu $v0, $v0, 0x14
    lui $at, %hi(D_801D72D6)
    addiu $at, $at, %lo(D_801D72D6)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    blez $v1, .L801B25D0
     addiu $v0, $a3, 0x1
    lui $at, %hi(D_801D72D6)
    addiu $at, $at, %lo(D_801D72D6)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801D6F56)
    addiu $at, $at, %lo(D_801D6F56)
    addu $at, $at, $a2
    sh $zero, 0x0($at)
    subu $v0, $zero, $v0
    lui $at, %hi(D_801D72D6)
    addiu $at, $at, %lo(D_801D72D6)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    addiu $v0, $a3, 0x1
.L801B25D0:
    addu $a3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x70
    bne $v0, $zero, .L801B24B8
     nop
    jr $ra
     nop

# @routine m_gaisei 801B25F0 UpdateLandscaperEruption
# WHAT IT DOES: Draws the eruption where the ground breaks.
# HOW: A model for 30 frames, half clear and fading in the last 7. In the first 8 frames eight bursts a frame fly up and outwards from it.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.UpdateLandscaperEruption, "ax", @progbits
.globl UpdateLandscaperEruption
UpdateLandscaperEruption:
    addiu $sp, $sp, -0x90
    lui $a0, %hi(landscaper_eruption_turn)
    addiu $a0, $a0, %lo(landscaper_eruption_turn)
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x8C($sp)
    sw $s6, 0x88($sp)
    sw $s5, 0x84($sp)
    sw $s4, 0x80($sp)
    sw $s3, 0x7C($sp)
    sw $s2, 0x78($sp)
    sw $s1, 0x74($sp)
    sw $s0, 0x70($sp)
    sll $v0, $v0, 5
    jal RotMatrix
     addu $s2, $v0, $v1
    lui $a1, %hi(landscaper_eruption_scale)
    addiu $a1, $a1, %lo(landscaper_eruption_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s2)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s2)
    addiu $s0, $sp, 0x50
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s2)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x17
    bne $v0, $zero, .L801B26C8
     ori $a2, $zero, 0xC
    ori $v0, $zero, 0x1E
    subu $v0, $v0, $v1
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    ori $v0, $zero, 0x8
    lui $at, %hi(D_801BEDF2)
    sh $v1, %lo(D_801BEDF2)($at)
    lui $at, %hi(D_801BEDEC)
    sw $v0, %lo(D_801BEDEC)($at)
.L801B26C8:
    lui $a0, %hi(landscaper_eruption_request)
    addiu $a0, $a0, %lo(landscaper_eruption_request)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(landscaper_packets)
    lw $a3, %lo(landscaper_packets)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(landscaper_packets)
    sw $v0, %lo(landscaper_packets)($at)
    bne $v1, $zero, .L801B28B0
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L801B288C
     nop
    addu $s4, $zero, $zero
    lui $s1, %hi(landscaper_burst_offset)
    addiu $s1, $s1, %lo(landscaper_burst_offset)
    addiu $s6, $s1, 0x2
    addiu $s5, $s1, 0x4
    lui $s3, %hi(landscaper_burst_turn)
    addiu $s3, $s3, %lo(landscaper_burst_turn)
.L801B2730:
    lui $a0, %hi(UpdateLandscaperBurst)
    addiu $a0, $a0, %lo(UpdateLandscaperBurst)
    jal StartEffectTask
     nop
    addiu $v1, $zero, -0x3E8
    sll $v0, $v0, 5
    sh $v1, 0x2($s1)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    sh $zero, 0x0($s1)
    jal func_80042DA8
     sh $zero, 0x4($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B2778
     sra $v0, $v0, 10
    addiu $v0, $v1, 0x3FF
    sra $v0, $v0, 10
.L801B2778:
    sll $v0, $v0, 10
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0x0($s3)
    addu $v1, $v0, $zero
    bgez $v1, .L801B2798
     addu $a0, $s3, $zero
    addiu $v0, $v1, 0xFFF
.L801B2798:
    addiu $a1, $sp, 0x10
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x2($s3)
    jal RotMatrixYXZ
     sh $zero, 0x4($s3)
    addiu $a0, $sp, 0x10
    addu $a1, $s1, $zero
    jal ApplyMatrixSV
     addu $a2, $s1, $zero
    lhu $v0, 0x4($s2)
    nop
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s0)
    lhu $v0, 0x4($s0)
    lhu $v1, 0x0($s1)
    addiu $a0, $s4, 0x1
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x0($s6)
    addu $s4, $a0, $zero
    addu $v0, $v0, $v1
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s0)
    lhu $v1, 0x0($s5)
    sll $a0, $a0, 16
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    lhu $v0, 0x0($s1)
    sra $a0, $a0, 16
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    sh $v1, 0xC($s0)
    lhu $v1, 0x0($s6)
    slti $a0, $a0, 0x8
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    srl $v1, $v1, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    sh $v0, 0xE($s0)
    lhu $v1, 0x0($s5)
    ori $v0, $zero, 0x1
    sh $v0, 0x1A($s0)
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    srl $v1, $v1, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    bne $a0, $zero, .L801B2730
     sh $v0, 0x10($s0)
.L801B288C:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x1E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B28B0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B28B0:
    lw $ra, 0x8C($sp)
    lw $s6, 0x88($sp)
    lw $s5, 0x84($sp)
    lw $s4, 0x80($sp)
    lw $s3, 0x7C($sp)
    lw $s2, 0x78($sp)
    lw $s1, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_gaisei 801B28DC UpdateLandscaperGround
# WHAT IT DOES: Lifts the ground under the targets and breaks it.
# HOW: For 30 frames each point of the mesh goes from its first place to its last, the actors stand on their points, and three bursts a frame
#      come out of random points. Then the mesh is drawn as loose pieces that fly up, turn and fade, and the actors fall. Ends at 50.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.UpdateLandscaperGround, "ax", @progbits
.globl UpdateLandscaperGround
UpdateLandscaperGround:
    addiu $sp, $sp, -0xB8
    sw $s0, 0x98($sp)
    lui $s0, %hi(landscaper_ground_turn)
    addiu $s0, $s0, %lo(landscaper_ground_turn)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0xB0($sp)
    sw $s5, 0xAC($sp)
    sw $s4, 0xA8($sp)
    sw $s3, 0xA4($sp)
    sw $s2, 0xA0($sp)
    sw $s1, 0x9C($sp)
    sll $v0, $v0, 5
    jal RotMatrix
     addu $s2, $v0, $v1
    lui $a1, %hi(landscaper_ground_scale)
    addiu $a1, $a1, %lo(landscaper_ground_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x20
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s2)
    addiu $a1, $sp, 0x20
    sw $v0, 0x34($sp)
    lh $v0, 0x6($s2)
    addiu $s3, $sp, 0x60
    sw $v0, 0x38($sp)
    lh $v0, 0x8($s2)
    addu $a2, $s3, $zero
    jal CompMatrix
     sw $v0, 0x3C($sp)
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x1E
    beq $v0, $zero, .L801B29B8
     addu $a0, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s3, $zero
    jal SetTransMatrix
     addu $a0, $s3, $zero
    lui $a0, %hi(landscaper_ground_request)
    addiu $a0, $a0, %lo(landscaper_ground_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(landscaper_packets)
    lw $a3, %lo(landscaper_packets)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    j .L801B2A68
     nop
.L801B29B8:
    addiu $s0, $sp, 0x40
    lui $s1, %hi(D_801BEE18)
    addiu $s1, $s1, %lo(D_801BEE18)
    ori $v0, $zero, 0x28
    sw $v0, 0x0($s1)
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x32
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $at, %hi(D_801BEE1E)
    sh $v0, %lo(D_801BEE1E)($at)
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    lh $v0, 0x2($s2)
    addu $a1, $s0, $zero
    addiu $v0, $v0, -0x1E
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    addu $a0, $a0, $v0
    jal RotMatrixX
     sll $a0, $a0, 4
    lh $v0, 0x2($s2)
    addu $a1, $s0, $zero
    addiu $v0, $v0, -0x1E
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    addu $a0, $a0, $v0
    jal RotMatrixZ
     sll $a0, $a0, 3
    addiu $a0, $s1, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(landscaper_packets)
    lw $a3, %lo(landscaper_packets)($a3)
    lui $v0, %hi(landscaper_piece_offsets)
    addiu $v0, $v0, %lo(landscaper_piece_offsets)
    sw $v0, 0x10($sp)
    sw $s3, 0x14($sp)
    sw $s0, 0x18($sp)
    jal DrawLandscaperPieces
     addiu $a1, $a1, 0x70
.L801B2A68:
    lui $at, %hi(landscaper_packets)
    sw $v0, %lo(landscaper_packets)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    andi $a0, $v0, 0xFF
    bne $a0, $zero, .L801B2DD4
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x1E
    beq $v0, $zero, .L801B2D00
     nop
    lui $v0, %hi(landscaper_ground_mesh)
    lh $v0, %lo(landscaper_ground_mesh)($v0)
    lui $t5, %hi(landscaper_ground_start)
    addiu $t5, $t5, %lo(landscaper_ground_start)
    lui $t4, %hi(landscaper_ground_end)
    addiu $t4, $t4, %lo(landscaper_ground_end)
    lui $s5, %hi(D_801BC8A0)
    addiu $s5, $s5, %lo(D_801BC8A0)
    bgez $v0, .L801B2AC8
     addu $s1, $zero, $zero
    addiu $v0, $v0, 0x7
.L801B2AC8:
    sra $v0, $v0, 3
    addu $t3, $v0, $zero
    addu $v1, $v0, $zero
    slt $v0, $a0, $v1
    beq $v0, $zero, .L801B2BBC
     lui $t1, 0x8888
    ori $t1, $t1, 0x8889
    addu $t2, $v1, $zero
.L801B2AE8:
    sll $a0, $s1, 16
    sra $a0, $a0, 13
    addu $a3, $t5, $a0
    addu $a2, $t4, $a0
    lh $v0, 0x0($a2)
    lh $a1, 0x0($a3)
    lh $v1, 0x2($s2)
    subu $v0, $v0, $a1
    mult $v0, $v1
    mflo $v1
    mult $v1, $t1
    addu $t0, $s5, $a0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    sh $a1, 0x0($t0)
    lh $v0, 0x2($a2)
    lh $a0, 0x2($a3)
    lh $v1, 0x2($s2)
    subu $v0, $v0, $a0
    mult $v0, $v1
    mflo $v1
    mult $v1, $t1
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    sh $a0, 0x2($t0)
    lh $v0, 0x4($a2)
    lh $a1, 0x4($a3)
    lh $v1, 0x2($s2)
    subu $v0, $v0, $a1
    mult $v0, $v1
    mflo $a0
    mult $a0, $t1
    addiu $v1, $s1, 0x1
    addu $s1, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slt $v1, $v1, $t2
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 4
    sra $a0, $a0, 31
    subu $v0, $v0, $a0
    addu $a1, $a1, $v0
    bne $v1, $zero, .L801B2AE8
     sh $a1, 0x4($t0)
.L801B2BBC:
    addu $s1, $zero, $zero
    addu $s3, $t3, $zero
    lui $s4, %hi(landscaper_center)
    addiu $s4, $s4, %lo(landscaper_center)
.L801B2BCC:
    lui $a0, %hi(UpdateLandscaperBurst)
    addiu $a0, $a0, %lo(UpdateLandscaperBurst)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $v0, $v1
    div $zero, $v0, $s3
    bne $s3, $zero, .L801B2C00
     nop
    break 7
.L801B2C00:
    addiu $at, $zero, -0x1
    bne $s3, $at, .L801B2C18
     lui $at, 0x8000
    bne $v0, $at, .L801B2C18
     nop
    break 6
.L801B2C18:
    mfhi $v1
    nop
    sll $v1, $v1, 3
    addu $t0, $s5, $v1
    lhu $v0, 0x0($t0)
    lhu $v1, 0x0($s4)
    nop
    addu $v0, $v0, $v1
    addiu $v1, $s1, 0x1
    addu $s1, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sh $v0, 0x4($s0)
    lhu $v0, 0x2($t0)
    lhu $a0, 0x2($s4)
    slti $v1, $v1, 0x3
    addu $v0, $v0, $a0
    addiu $v0, $v0, -0x190
    sh $v0, 0x6($s0)
    lhu $a0, 0x4($t0)
    lhu $a1, 0x4($s4)
    ori $v0, $zero, 0x1
    sh $v0, 0x1A($s0)
    addiu $v0, $zero, -0xC8
    sh $v0, 0xE($s0)
    addu $a0, $a0, $a1
    bne $v1, $zero, .L801B2BCC
     sh $a0, 0x8($s0)
    addu $s1, $zero, $zero
    lui $a2, %hi(landscaper_actor_points)
    addiu $a2, $a2, %lo(landscaper_actor_points)
    sll $a1, $s1, 16
.L801B2C98:
    sra $a1, $a1, 16
    sll $a0, $a1, 1
    addu $v0, $a0, $a2
    addiu $v1, $s1, 0x1
    addu $s1, $v1, $zero
    addu $a0, $a0, $a1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lh $v0, 0x0($v0)
    slti $v1, $v1, 0xA
    sll $v0, $v0, 3
    addu $t0, $s5, $v0
    sll $v0, $a0, 5
    subu $v0, $v0, $a0
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    lhu $a0, 0x2($t0)
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    sh $a0, 0x0($at)
    bne $v1, $zero, .L801B2C98
     sll $a1, $s1, 16
    j .L801B2D08
     nop
.L801B2D00:
    jal MoveLandscaperPieces
     nop
.L801B2D08:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x1E
    bne $v1, $v0, .L801B2DB0
     nop
    addu $s1, $zero, $zero
    lui $s4, %hi(effect_tasks)
    addiu $s4, $s4, %lo(effect_tasks)
    addiu $s3, $zero, -0x28
.L801B2D28:
    lui $a0, %hi(DropActorFromLandscaper)
    addiu $a0, $a0, %lo(DropActorFromLandscaper)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s4
    addiu $v0, $s1, 0x1
    sh $s1, 0x1C($s0)
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B2D28
     sh $s3, 0xE($s0)
    ori $a0, $zero, 0x152
    addiu $a1, $zero, -0x1
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lui $a0, %hi(UpdateLandscaperEruption)
    addiu $a0, $a0, %lo(UpdateLandscaperEruption)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s2)
    addu $s0, $v0, $v1
    sh $a0, 0x4($s0)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s0)
.L801B2DB0:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x32
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B2DD4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B2DD4:
    lw $ra, 0xB0($sp)
    lw $s5, 0xAC($sp)
    lw $s4, 0xA8($sp)
    lw $s3, 0xA4($sp)
    lw $s2, 0xA0($sp)
    lw $s1, 0x9C($sp)
    lw $s0, 0x98($sp)
    addiu $sp, $sp, 0xB8
    jr $ra
     nop

# @routine m_gaisei 801B2DFC ShakeForLandscaperBlast
# WHAT IT DOES: Lights the whole picture up and shakes the camera when the blast comes.
# HOW: The light goes down by 64 a frame from what the program starts with. The point the camera looks at goes up and down by 32 for 40 frames.
# Entry: nothing. Exit: the battle's packet pointer moves on.
.section .text.ShakeForLandscaperBlast, "ax", @progbits
.globl ShakeForLandscaperBlast
ShakeForLandscaperBlast:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(landscaper_flash_level)
    lh $a0, %lo(landscaper_flash_level)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    blez $a0, .L801B2E40
     addu $s0, $v0, $v1
    addu $a1, $a0, $zero
    jal AddScreenColour
     addu $a2, $a0, $zero
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B2E40:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2ED8
     nop
    lui $v0, %hi(landscaper_flash_level)
    lh $v0, %lo(landscaper_flash_level)($v0)
    nop
    blez $v0, .L801B2E74
     addu $v1, $v0, $zero
    addiu $v0, $v1, -0x40
    lui $at, %hi(landscaper_flash_level)
    sh $v0, %lo(landscaper_flash_level)($at)
.L801B2E74:
    lui $a1, %hi(D_801031EA)
    addiu $a1, $a1, %lo(D_801031EA)
    lhu $a0, 0x0($a1)
    lhu $v0, 0x2($s0)
    addiu $a0, $a0, 0x20
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    sll $v1, $v1, 16
    sra $v1, $v1, 10
    subu $a0, $a0, $v1
    sh $a0, 0x0($a1)
    lhu $v0, 0x2($s0)
    ori $v1, $zero, 0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B2ED8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B2ED8:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_gaisei 801B2EEC ShakeForLandscaperBlow
# WHAT IT DOES: Shakes the camera when the shot is fired.
# HOW: The point the camera looks at goes up and down, 60 at first and less in each of the 6 frames.
# Entry: nothing. Exit: nothing.
.section .text.ShakeForLandscaperBlow, "ax", @progbits
.globl ShakeForLandscaperBlow
ShakeForLandscaperBlow:
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B2F94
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
    sll $v0, $v0, 1
    mult $a1, $v0
    lui $a0, %hi(D_801031EA)
    addiu $a0, $a0, %lo(D_801031EA)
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
    bne $v0, $a2, .L801B2F94
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($a3)
.L801B2F94:
    jr $ra
     nop

# @routine m_gaisei 801B2F9C RunLandscaper
# WHAT IT DOES: Runs the limit break frame by frame.
# HOW: Frame 32 fires the shot, 42 starts the blast with its light, 56 makes the picture of the ground and 57 lifts the ground. Ends at 112.
# Entry: nothing; the running task holds the place the shot comes from, and the attacker. Exit: nothing.
.section .text.RunLandscaper, "ax", @progbits
.globl RunLandscaper
RunLandscaper:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x40
    sw $s2, 0x38($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x3C($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B3210
     addu $s1, $v0, $s2
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x20
    bne $v1, $v0, .L801B30C8
     ori $v0, $zero, 0x2A
    lui $a0, %hi(UpdateLandscaperShot)
    addiu $a0, $a0, %lo(UpdateLandscaperShot)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $a3, $v0, $s2
    sh $v1, 0x4($a3)
    lhu $v0, 0x6($s1)
    nop
    sh $v0, 0x6($a3)
    lhu $v0, 0x8($s1)
    lui $a0, 0x6666
    sh $v0, 0x8($a3)
    lui $v1, %hi(landscaper_center)
    lh $v1, %lo(landscaper_center)($v1)
    lh $v0, 0x4($s1)
    ori $a0, $a0, 0x6667
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0xC($a3)
    lui $v1, %hi(D_801D6EFE)
    lh $v1, %lo(D_801D6EFE)($v1)
    lh $v0, 0x6($s1)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0xE($a3)
    lui $v1, %hi(D_801D6F00)
    lh $v1, %lo(D_801D6F00)($v1)
    lh $v0, 0x8($s1)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    ori $a2, $zero, 0x40
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0x10($a3)
    lh $a1, 0x1E($s1)
    jal PlayBattleSoundAtActor
     ori $a0, $zero, 0x175
    lui $a0, %hi(ShakeForLandscaperBlow)
    addiu $a0, $a0, %lo(ShakeForLandscaperBlow)
    jal StartEffectTask
     nop
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x2A
.L801B30C8:
    bne $v1, $v0, .L801B3168
     nop
    lui $a0, %hi(DrawLandscaperGrowingBlast)
    addiu $a0, $a0, %lo(DrawLandscaperGrowingBlast)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $s0, %hi(landscaper_center)
    addiu $s0, $s0, %lo(landscaper_center)
    lhu $v1, 0x0($s0)
    addu $a3, $v0, $s2
    sh $v1, 0x4($a3)
    lui $v0, %hi(D_801D6EFE)
    lhu $v0, %lo(D_801D6EFE)($v0)
    nop
    sh $v0, 0x6($a3)
    lui $v0, %hi(D_801D6F00)
    lhu $v0, %lo(D_801D6F00)($v0)
    lui $a0, %hi(DrawLandscaperShrinkingBlast)
    addiu $a0, $a0, %lo(DrawLandscaperShrinkingBlast)
    jal StartEffectTask
     sh $v0, 0x8($a3)
    sll $v0, $v0, 5
    lhu $v1, 0x0($s0)
    addu $a3, $v0, $s2
    sh $v1, 0x4($a3)
    lui $v0, %hi(D_801D6EFE)
    lhu $v0, %lo(D_801D6EFE)($v0)
    nop
    sh $v0, 0x6($a3)
    lui $v0, %hi(D_801D6F00)
    lhu $v0, %lo(D_801D6F00)($v0)
    lui $a0, %hi(ShakeForLandscaperBlast)
    addiu $a0, $a0, %lo(ShakeForLandscaperBlast)
    jal StartEffectTask
     sh $v0, 0x8($a3)
    ori $a0, $zero, 0xFA
    addiu $a1, $zero, -0x1
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B3168:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x38
    bne $v1, $v0, .L801B3198
     ori $v0, $zero, 0x39
    lui $a0, %hi(landscaper_stage_eye)
    addiu $a0, $a0, %lo(landscaper_stage_eye)
    lui $a1, %hi(landscaper_stage_area)
    addiu $a1, $a1, %lo(landscaper_stage_area)
    jal CopyStageForLandscaper
     nop
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x39
.L801B3198:
    bne $v1, $v0, .L801B31EC
     nop
    lui $a0, %hi(UpdateLandscaperGround)
    addiu $a0, $a0, %lo(UpdateLandscaperGround)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a3, $v0, $s2
    lui $v0, %hi(landscaper_center)
    lhu $v0, %lo(landscaper_center)($v0)
    ori $a0, $zero, 0x1AC
    sh $v0, 0x4($a3)
    lui $v0, %hi(D_801D6EFE)
    lhu $v0, %lo(D_801D6EFE)($v0)
    addiu $a1, $zero, -0x1
    sh $v0, 0x6($a3)
    lui $v0, %hi(D_801D6F00)
    lhu $v0, %lo(D_801D6F00)($v0)
    ori $a2, $zero, 0x40
    jal PlayBattleSoundAtActor
     sh $v0, 0x8($a3)
.L801B31EC:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x70
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B3210
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B3210:
    lw $ra, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_gaisei 801B322C StartLandscaperTasks
# WHAT IT DOES: Starts the whole limit break.
# HOW: The buffer for drawing commands, the textures, two pixels of the ground's texture, the task that runs it all, the places of the attacker
#      and of the targets' middle, whose x is set to 0, and the state of the ground.
# Entry: the targets as bits, the attacker. Exit: nothing.
.section .text.StartLandscaperTasks, "ax", @progbits
.globl StartLandscaperTasks
StartLandscaperTasks:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(LandscaperPacketBufferTask)
    addiu $a0, $a0, %lo(LandscaperPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    lui $a0, %hi(landscaper_textures)
    addiu $a0, $a0, %lo(landscaper_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(landscaper_targets)
    sh $s1, %lo(landscaper_targets)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(landscaper_texture_patch_area)
    addiu $a0, $a0, %lo(landscaper_texture_patch_area)
    lui $a1, %hi(landscaper_texture_patch)
    addiu $a1, $a1, %lo(landscaper_texture_patch)
    jal ImageQueueLoad
     nop
    lui $a0, %hi(RunLandscaper)
    addiu $a0, $a0, %lo(RunLandscaper)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    sh $a0, 0x1E($v0)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $v0, 0x4
    addu $a0, $s1, $zero
    lui $s0, %hi(landscaper_center)
    addiu $s0, $s0, %lo(landscaper_center)
    jal GetTargetsCentre
     addu $a1, $s0, $zero
    lui $v0, %hi(D_801D6EFE)
    lh $v0, %lo(D_801D6EFE)($v0)
    lui $v1, %hi(D_801D6F00)
    lh $v1, %lo(D_801D6F00)($v1)
    sh $zero, 0x0($s0)
    lui $at, %hi(landscaper_stage_center)
    sw $zero, %lo(landscaper_stage_center)($at)
    lui $at, %hi(D_801D6EF4)
    sw $v0, %lo(D_801D6EF4)($at)
    lui $at, %hi(D_801D6EF8)
    sw $v1, %lo(D_801D6EF8)($at)
    jal FindLandscaperGroundPoints
     nop
    jal ClearLandscaperPieces
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
