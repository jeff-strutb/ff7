# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_search 801B022C DrawSearchBeam
# WHAT IT DOES: Draws one of the four beams.
# HOW: The beam sways round the line to the target, two beams to one side and two to the other. Beams 0 and 2 are thinner, have another model and
#      leave a light at their far end in every frame. All share one counter for the brightness: it rises for 8 frames and falls from frame 25 on.
# Entry: nothing; the running task holds the place, the beam's size in valueC, its number in stepC and the distance in valueE. Exit: the packet
#        pointer moves on. It is declared to return a number, but returns none.
.section .text.DrawSearchBeam, "ax", @progbits
.globl DrawSearchBeam
DrawSearchBeam:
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
    lhu $s0, 0x16($s1)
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
    lui $a0, %hi(search_beam_space)
    addiu $a0, $a0, %lo(search_beam_space)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lh $v0, 0x14($s1)
    nop
    sw $v0, 0x6C($sp)
    lhu $v0, 0x16($s1)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B0320
     ori $v1, $zero, 0x1E00
    ori $v1, $zero, 0x1400
.L801B0320:
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x68
    sw $v1, 0x70($sp)
    jal ScaleMatrix
     sw $v1, 0x68($sp)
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
    lui $v1, %hi(search_wide_beam_model)
    addiu $v1, $v1, %lo(search_wide_beam_model)
    lhu $v0, 0x16($s1)
    lui $a0, %hi(search_beam_request)
    addiu $a0, $a0, %lo(search_beam_request)
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B03A8
     addiu $a1, $a0, 0xA
    lui $v1, %hi(search_thin_beam_model)
    addiu $v1, $v1, %lo(search_thin_beam_model)
.L801B03A8:
    sw $v1, 0x0($a0)
    lhu $v0, 0x16($s1)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B03D8
     ori $v1, $zero, 0x1000
    lui $v0, %hi(search_beam_brightness)
    lh $v0, %lo(search_beam_brightness)($v0)
    nop
    sll $v0, $v0, 5
    j .L801B03F8
     subu $v0, $v1, $v0
.L801B03D8:
    lui $v0, %hi(search_beam_brightness)
    lh $v0, %lo(search_beam_brightness)($v0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
.L801B03F8:
    lui $a0, %hi(search_beam_request)
    addiu $a0, $a0, %lo(search_beam_request)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($a1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(search_packet_pointer)
    lw $a3, %lo(search_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(search_packet_pointer)
    sw $v0, %lo(search_packet_pointer)($at)
    bne $v1, $zero, .L801B0588
     nop
    lhu $v0, 0x16($s1)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B0508
     nop
    lui $a0, %hi(DrawSearchBeamSpark)
    addiu $a0, $a0, %lo(DrawSearchBeamSpark)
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
    lhu $v0, 0x1C($s1)
    addiu $a1, $sp, 0x10
    jal RotMatrixYXZ
     sh $v0, 0x64($sp)
    lui $a0, %hi(search_beam_space)
    addiu $a0, $a0, %lo(search_beam_space)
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
    sh $v0, 0xE($s0)
.L801B0508:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L801B0534
     nop
    lui $v0, %hi(search_beam_brightness)
    lhu $v0, %lo(search_beam_brightness)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(search_beam_brightness)
    sh $v0, %lo(search_beam_brightness)($at)
.L801B0534:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x19
    bne $v0, $zero, .L801B0560
     ori $v1, $zero, 0x20
    lui $v0, %hi(search_beam_brightness)
    lhu $v0, %lo(search_beam_brightness)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(search_beam_brightness)
    sh $v0, %lo(search_beam_brightness)($at)
.L801B0560:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0588
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0588:
    lw $ra, 0x88($sp)
    lw $s1, 0x84($sp)
    lw $s0, 0x80($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_search 801B05A0 RunSearchBeams
# WHAT IT DOES: Runs the attack at one target frame by frame.
# HOW: Frame 0 starts the four beams, with a size that fits the distance. Frame 16 lets the target react. Frame 40 brings the stage's light back and
#      ends it. 48 bytes of its stack are never used.
# Entry: nothing; the running task holds the place of the attacker, the target's place in stepX to stepZ and the target in valueD. Exit: nothing.
.section .text.RunSearchBeams, "ax", @progbits
.globl RunSearchBeams
RunSearchBeams:
    addiu $sp, $sp, -0x60
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0788
     addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B073C
     nop
    lhu $v1, 0xC($s1)
    lhu $v0, 0x4($s1)
    nop
    subu $v1, $v1, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    lui $at, %hi(search_beam_way)
    sh $v1, %lo(search_beam_way)($at)
    lhu $v1, 0xE($s1)
    lhu $v0, 0x6($s1)
    nop
    subu $v1, $v1, $v0
    mflo $a1
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    lui $at, %hi(D_801B5436)
    sh $v1, %lo(D_801B5436)($at)
    lhu $v1, 0x10($s1)
    lhu $v0, 0x8($s1)
    nop
    subu $v1, $v1, $v0
    mflo $a0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    addu $s2, $zero, $zero
    lui $at, %hi(D_801B5438)
    sh $v1, %lo(D_801B5438)($at)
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
.L801B06A0:
    lui $a0, %hi(DrawSearchBeam)
    addiu $a0, $a0, %lo(DrawSearchBeam)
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
    nop
    sh $v0, 0x8($s0)
    lh $v1, 0xC($s1)
    lh $a0, 0x4($s1)
    lh $v0, 0x10($s1)
    lh $a1, 0x8($s1)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    lui $v1, 0x5D9F
    ori $v1, $v1, 0x7391
    mult $s3, $v1
    addiu $v1, $s2, 0x1
    sh $s2, 0x16($s0)
    addu $s2, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x4
    sh $v0, 0xE($s0)
    sh $s5, 0x1C($s0)
    mfhi $v0
    sra $v0, $v0, 10
    subu $v0, $v0, $s4
    bne $v1, $zero, .L801B06A0
     sh $v0, 0x14($s0)
.L801B073C:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x10
    bne $v1, $v0, .L801B0758
     nop
    lh $a0, 0x18($s1)
    jal ShowTargetHit
     nop
.L801B0758:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0788
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
    addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
.L801B0788:
    lw $ra, 0x58($sp)
    lw $s5, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_search 801B07B0 StartSearchBeamOnTarget
# WHAT IT DOES: Starts the attack on one target.
# HOW: Notes the places of the attacker's part the beams come from and of the target's middle, and makes the matrix that points from one to
#      the other.
# Entry: the target, the attacker. Exit: nothing.
.section .text.StartSearchBeamOnTarget, "ax", @progbits
.globl StartSearchBeamOnTarget
StartSearchBeamOnTarget:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x18($sp)
    lui $a0, %hi(RunSearchBeams)
    addiu $a0, $a0, %lo(RunSearchBeams)
    sw $ra, 0x20($sp)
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
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lhu $v0, 0xE($s0)
    lhu $v1, 0x6($s0)
    addiu $a0, $sp, 0x10
    subu $v0, $v0, $v1
    sh $v0, 0x12($sp)
    lhu $v0, 0x10($s0)
    lhu $v1, 0x8($s0)
    lui $a1, %hi(search_beam_space)
    addiu $a1, $a1, %lo(search_beam_space)
    subu $v0, $v0, $v1
    jal BuildDirectionMatrix
     sh $v0, 0x14($sp)
    sh $s1, 0x18($s0)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_search 801B08B4 StartSearchBeamEffect
# WHAT IT DOES: Starts the whole effect. Nothing in this program calls it.
# HOW: The buffer for drawing commands, the textures, the beams at each target 4 frames after the last, a darker stage and the sound.
# Entry: the targets as bits, the attacker. Exit: nothing.
.section .text.StartSearchBeamEffect, "ax", @progbits
.globl StartSearchBeamEffect
StartSearchBeamEffect:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(SearchBeamPacketBufferTask)
    addiu $a0, $a0, %lo(SearchBeamPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(search_beam_textures)
    addiu $a0, $a0, %lo(search_beam_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartSearchBeamOnTarget)
    addiu $a3, $a3, %lo(StartSearchBeamOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x400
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
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
