# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_blaver 801B0028 DrawBraverSwordShine
# WHAT IT DOES: Draws the shine that runs over the sword.
# HOW: A sprite at a fixed point of the weapon, four times as large as life. Ends after its last picture.
# Entry: nothing; the running task holds the attacker. Exit: the packet pointer moves on.
.section .text.DrawBraverSwordShine, "ax", @progbits
.globl DrawBraverSwordShine
DrawBraverSwordShine:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s2, 0x20($sp)
    lui $s2, %hi(D_801BE97C)
    addiu $s2, $s2, %lo(D_801BE97C)
    sw $ra, 0x24($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    lui $v1, %hi(braver_shine_pictures)
    lw $v1, %lo(braver_shine_pictures)($v1)
    sll $v0, $v0, 16
    sra $v0, $v0, 24
    sh $v0, 0x0($s2)
    andi $v0, $v0, 0xFFFF
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B008C
     addiu $v0, $zero, -0x1
    j .L801B0130
     sh $v0, 0x0($s1)
.L801B008C:
    lh $a0, 0x6($s1)
    lui $s0, %hi(actorWeapons)
    addiu $s0, $s0, %lo(actorWeapons)
    sll $a0, $a0, 6
    jal SetRotMatrix
     addu $a0, $a0, $s0
    lh $a0, 0x6($s1)
    nop
    sll $a0, $a0, 6
    jal SetTransMatrix
     addu $a0, $a0, $s0
    lui $a0, %hi(braver_shine_point)
    addiu $a0, $a0, %lo(braver_shine_point)
    lui $s0, %hi(D_801BE99C)
    addiu $s0, $s0, %lo(D_801BE99C)
    addu $a1, $s0, $zero
    jal RotTrans
     addiu $a2, $sp, 0x10
    addiu $s0, $s0, -0x14
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s2, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(braver_next_packet)
    lw $a3, %lo(braver_next_packet)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(braver_next_packet)
    sw $v0, %lo(braver_next_packet)($at)
    bne $v1, $zero, .L801B0130
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x100
    sh $v0, 0x2($s1)
.L801B0130:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_blaver 801B014C DrawBraverSwordTrail
# WHAT IT DOES: Draws the trail of the sword.
# HOW: Each frame it keeps where hilt and tip of the weapon are, in a ring of 16 pairs, and draws a textured face between this pair and the one
#      before. Ends at 20.
# Entry: nothing; the running task holds the attacker. Exit: the packet pointer moves on.
.section .text.DrawBraverSwordTrail, "ax", @progbits
.globl DrawBraverSwordTrail
DrawBraverSwordTrail:
    addiu $sp, $sp, -0x80
    sw $s5, 0x74($sp)
    lui $s5, %hi(battle_camera_matrix)
    addiu $s5, $s5, %lo(battle_camera_matrix)
    addu $a0, $s5, $zero
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a2, $sp, 0x28
    sw $ra, 0x78($sp)
    sw $s4, 0x70($sp)
    sw $s3, 0x6C($sp)
    sw $s2, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $a1, 0x6($s3)
    lui $v0, %hi(actorWeapons)
    addiu $v0, $v0, %lo(actorWeapons)
    sll $a1, $a1, 6
    jal MakeMatrixRelative
     addu $a1, $a1, $v0
    jal SetRotMatrix
     addiu $a0, $sp, 0x28
    jal SetTransMatrix
     addiu $a0, $sp, 0x28
    lui $a0, %hi(braver_sword_tip)
    addiu $a0, $a0, %lo(braver_sword_tip)
    addiu $a1, $sp, 0x48
    lui $v0, %hi(braver_trail_index)
    lw $v0, %lo(braver_trail_index)($v0)
    lhu $v1, 0x3C($sp)
    sll $v0, $v0, 4
    lui $at, %hi(braver_trail_edges)
    addiu $at, $at, %lo(braver_trail_edges)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lhu $v1, 0x40($sp)
    addiu $s4, $sp, 0x58
    lui $at, %hi(D_801BE9D6)
    addiu $at, $at, %lo(D_801BE9D6)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lhu $v1, 0x44($sp)
    nop
    lui $at, %hi(D_801BE9D8)
    addiu $at, $at, %lo(D_801BE9D8)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal RotTrans
     addu $a2, $s4, $zero
    lui $s1, %hi(braver_trail_index)
    lw $s1, %lo(braver_trail_index)($s1)
    lhu $v0, 0x48($sp)
    sll $v1, $s1, 4
    lui $at, %hi(D_801BE9DC)
    addiu $at, $at, %lo(D_801BE9DC)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lhu $v0, 0x4C($sp)
    nop
    lui $at, %hi(D_801BE9DE)
    addiu $at, $at, %lo(D_801BE9DE)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lhu $v0, 0x50($sp)
    nop
    lui $at, %hi(D_801BE9E0)
    addiu $at, $at, %lo(D_801BE9E0)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lh $v1, 0x2($s3)
    nop
    slti $v0, $v1, 0x14
    beq $v0, $zero, .L801B038C
     nop
    blez $v1, .L801B0394
     addu $a0, $s5, $zero
    andi $s0, $s1, 0xF
    addiu $s1, $s1, -0x1
    lui $s2, %hi(braver_next_packet)
    lw $s2, %lo(braver_next_packet)($s2)
    jal SetRotMatrix
     andi $s1, $s1, 0xF
    jal SetTransMatrix
     addu $a0, $s5, $zero
    sll $s0, $s0, 4
    lui $a2, %hi(braver_trail_edges)
    addiu $a2, $a2, %lo(braver_trail_edges)
    addu $a0, $s0, $a2
    addiu $a3, $a2, 0x8
    addu $a1, $s0, $a3
    sll $s1, $s1, 4
    addu $a2, $s1, $a2
    addiu $v0, $sp, 0x5C
    addu $a3, $s1, $a3
    sw $v0, 0x20($sp)
    sw $s4, 0x24($sp)
    addiu $v0, $s2, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $s2, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s2, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s2, 0x20
    jal RotAverage4
     sw $v0, 0x1C($sp)
    addu $a0, $v0, $zero
    lw $v0, 0x58($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B0394
     lui $v1, 0x2E80
    ori $v1, $v1, 0x8080
    addu $a1, $s2, $zero
    lui $v0, 0x900
    sw $v0, 0x0($s2)
    ori $v0, $zero, 0x5080
    sh $v0, 0xC($s2)
    ori $v0, $zero, 0x50C0
    sh $v0, 0x14($s2)
    ori $v0, $zero, 0x80
    sh $v0, 0x1C($s2)
    ori $v0, $zero, 0xC0
    sh $v0, 0x24($s2)
    ori $v0, $zero, 0x7888
    sh $v0, 0xE($s2)
    ori $v0, $zero, 0x2D
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    sw $v1, 0x4($s2)
    sh $v0, 0x16($s2)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s2, 0x28
    lui $at, %hi(braver_next_packet)
    sw $v0, %lo(braver_next_packet)($at)
    j .L801B0394
     nop
.L801B038C:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0394:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B03CC
     nop
    lhu $v1, 0x2($s3)
    lui $v0, %hi(braver_trail_index)
    lw $v0, %lo(braver_trail_index)($v0)
    addiu $v1, $v1, 0x1
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0xF
    lui $at, %hi(braver_trail_index)
    sw $v0, %lo(braver_trail_index)($at)
    sh $v1, 0x2($s3)
.L801B03CC:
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

# @routine m_blaver 801B03F4 DrawBraverImpact
# WHAT IT DOES: Draws the impact of the sword on the target.
# HOW: A sprite that stands before the target's body. Ends after its last picture.
# Entry: nothing; the running task holds the place and how far it stands before it. Exit: the packet pointer moves on.
.section .text.DrawBraverImpact, "ax", @progbits
.globl DrawBraverImpact
DrawBraverImpact:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lhu $v0, 0x2($s0)
    lui $v1, %hi(D_801BE8C8)
    lw $v1, %lo(D_801BE8C8)($v1)
    sll $v0, $v0, 16
    sra $v0, $v0, 24
    slt $v1, $v0, $v1
    beq $v1, $zero, .L801B0448
     addiu $a0, $s0, 0x8
    lui $at, %hi(D_801BE9D0)
    sh $v0, %lo(D_801BE9D0)($at)
    j .L801B0454
     nop
.L801B0448:
    addiu $v0, $zero, -0x1
    j .L801B04AC
     sh $v0, 0x0($s0)
.L801B0454:
    lh $a2, 0x10($s0)
    jal PlaceScaledBillboard
     ori $a1, $zero, 0x1000
    lui $a0, %hi(braver_impact_request)
    addiu $a0, $a0, %lo(braver_impact_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(braver_next_packet)
    lw $a3, %lo(braver_next_packet)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(braver_next_packet)
    sw $v0, %lo(braver_next_packet)($at)
    bne $v1, $zero, .L801B04AC
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x100
    sh $v0, 0x2($s0)
.L801B04AC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_blaver 801B04C0 RunBraver
# WHAT IT DOES: Runs the limit break at one target.
# HOW: Frame 10 starts the shine, 17 the trail. At 26 the sword hits: impact, sound, the battle is told, and the screen goes white for one frame.
# Entry: nothing; the running task holds target and attacker. Exit: nothing.
.section .text.RunBraver, "ax", @progbits
.globl RunBraver
RunBraver:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0660
     addu $s1, $v0, $s0
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L801B0530
     ori $v0, $zero, 0x11
    lui $a0, %hi(DrawBraverSwordShine)
    addiu $a0, $a0, %lo(DrawBraverSwordShine)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x6($s1)
    addu $s2, $v0, $s0
    sh $v1, 0x6($s2)
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x11
.L801B0530:
    bne $v1, $v0, .L801B0558
     nop
    lui $a0, %hi(DrawBraverSwordTrail)
    addiu $a0, $a0, %lo(DrawBraverSwordTrail)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x6($s1)
    addu $s2, $v0, $s0
    sh $v1, 0x6($s2)
.L801B0558:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x1A
    bne $v1, $v0, .L801B0624
     nop
    lui $a0, %hi(DrawBraverImpact)
    addiu $a0, $a0, %lo(DrawBraverImpact)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s2, $v0, $s0
    lh $a0, 0x4($s1)
    addiu $s0, $s2, 0x8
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
     addu $a2, $s0, $zero
    lh $a0, 0x4($s1)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addu $a0, $s0, $zero
    subu $v0, $zero, $v0
    jal GetSoundPan
     sh $v0, 0x10($s2)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1B
    lh $a0, 0x4($s1)
    jal ShowTargetHit
     nop
    jal FadeScreenToWhite
     ori $a0, $zero, 0x1
.L801B0624:
    lh $s0, 0x2($s1)
    ori $v0, $zero, 0x1B
    bne $s0, $v0, .L801B0650
     nop
    jal FadeScreenFromWhite
     ori $a0, $zero, 0x1
    lh $v0, 0x2($s1)
    nop
    bne $v0, $s0, .L801B0650
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0650:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0660:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_blaver 801B067C StartBraverOnTarget
# WHAT IT DOES: Starts the limit break at one target.
# HOW: The task gets the numbers of both actors.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.StartBraverOnTarget, "ax", @progbits
.globl StartBraverOnTarget
StartBraverOnTarget:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(RunBraver)
    addiu $a0, $a0, %lo(RunBraver)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sh $s0, 0x4($v0)
    sh $s1, 0x6($v0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_blaver 801B0730 StartBraver
# WHAT IT DOES: Starts the limit break.
# HOW: Loads the textures, starts the task that gives out the packet buffers, and has the battle start it at every target.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartBraver, "ax", @progbits
.globl StartBraver
StartBraver:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(braver_textures)
    addiu $a0, $a0, %lo(braver_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(BraverPacketBufferTask)
    addiu $a0, $a0, %lo(BraverPacketBufferTask)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartBraverOnTarget)
    addiu $a3, $a3, %lo(StartBraverOnTarget)
    jal ForEachTarget
     addu $a2, $zero, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
