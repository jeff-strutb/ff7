# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_odin2 801B4434 ToggleOdinSwordTargetsHeld
# WHAT IT DOES: Makes the bodies of all targets stand still, or lets them move again.
# HOW: Turns the flag for it round.
# Entry: nothing. Exit: the flags of the targets' looks.
.section .text.ToggleOdinSwordTargetsHeld, "ax", @progbits
.globl ToggleOdinSwordTargetsHeld
ToggleOdinSwordTargetsHeld:
    addu $a0, $zero, $zero
    lui $a1, %hi(odin_sword_targets)
    lw $a1, %lo(odin_sword_targets)($a1)
    lui $v1, %hi(D_8015120C)
    addiu $v1, $v1, %lo(D_8015120C)
.L801B4448:
    srav $v0, $a1, $a0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B4468
     addiu $a0, $a0, 0x1
    lhu $v0, 0x0($v1)
    nop
    xori $v0, $v0, 0x2
    sh $v0, 0x0($v1)
.L801B4468:
    slti $v0, $a0, 0xA
    bne $v0, $zero, .L801B4448
     addiu $v1, $v1, 0x74
    jr $ra
     nop

# @routine m_odin2 801B4B98 InvertOdinSwordPalettes
# WHAT IT DOES: Turns the palettes kept from the video RAM into grey ones, with light and dark changed over.
# HOW: The grey of a colour is three eighths of red, four of green and one of blue. A colour that gets no grey stays black, or becomes white when
#      it is half clear.
# Entry: nothing. Exit: the kept palettes.
.section .text.InvertOdinSwordPalettes, "ax", @progbits
.globl InvertOdinSwordPalettes
InvertOdinSwordPalettes:
    lui $a2, %hi(odin_sword_kept_palettes)
    addiu $a2, $a2, %lo(odin_sword_kept_palettes)
    addiu $t0, $a2, 0x1000
.L801B4BA4:
    lhu $v0, 0x0($a2)
    lhu $a0, 0x0($a2)
    andi $a3, $v0, 0x8000
    srl $a1, $a0, 10
    andi $v0, $v0, 0x1F
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    srl $a0, $a0, 3
    andi $a0, $a0, 0x7C
    addu $v1, $v1, $a0
    andi $a1, $a1, 0x1F
    addu $v1, $v1, $a1
    addiu $v0, $v1, 0x4
    bgez $v0, .L801B4BE4
     nop
    addiu $v0, $v1, 0xB
.L801B4BE4:
    sra $v1, $v0, 3
    addu $a0, $v1, $zero
    beq $a0, $zero, .L801B4BFC
     ori $v0, $zero, 0x1F
    j .L801B4C08
     subu $a0, $v0, $v1
.L801B4BFC:
    beq $a3, $zero, .L801B4C0C
     sll $v0, $a0, 10
    ori $a0, $zero, 0x1F
.L801B4C08:
    sll $v0, $a0, 10
.L801B4C0C:
    or $v0, $a3, $v0
    sll $v1, $a0, 5
    or $v0, $v0, $v1
    or $v0, $a0, $v0
    sh $v0, 0x0($a2)
    addiu $a2, $a2, 0x2
    slt $v0, $a2, $t0
    bne $v0, $zero, .L801B4BA4
     nop
    jr $ra
     nop

# @routine m_odin2 801B4C38 FlashOdinSwordStroke
# WHAT IT DOES: The flash of one stroke, six frames long.
# HOW: The stage goes to a grey and the video RAM gets the grey palettes in the place of the actors' ones; after six frames the stage is half dark
#      again and the right palettes come back.
# Entry: nothing; the running task counts the frames. Exit: the colour of the stage, a command behind all else.
.section .text.FlashOdinSwordStroke, "ax", @progbits
.globl FlashOdinSwordStroke
FlashOdinSwordStroke:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B4DBC
     addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    bne $v1, $zero, .L801B4D14
     ori $v0, $zero, 0x6
    lui $s0, %hi(odin_sword_palette_move)
    addiu $s0, $s0, %lo(odin_sword_palette_move)
    ori $v0, $zero, 0x80
    lui $at, %hi(stage_colour_red)
    sb $v0, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_green)
    sb $v0, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $v0, %lo(stage_colour_blue)($at)
    ori $v0, $zero, 0x1000
    lui $at, %hi(stage_fade_level)
    sh $v0, %lo(stage_fade_level)($at)
    jal SetPictureMove
     addu $a0, $s0, $zero
    addu $a1, $s0, $zero
    ori $v0, $zero, 0x140
    lui $at, %hi(D_801F6220)
    sh $v0, %lo(D_801F6220)($at)
    ori $v0, $zero, 0x1F8
    lui $at, %hi(D_801F6222)
    sh $v0, %lo(D_801F6222)($at)
    ori $v0, $zero, 0x100
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    ori $v1, $zero, 0x8
    lui $at, %hi(D_801F6224)
    sh $v0, %lo(D_801F6224)($at)
    ori $v0, $zero, 0x300
    lui $at, %hi(D_801F6226)
    sh $v1, %lo(D_801F6226)($at)
    lui $at, %hi(D_801F621C)
    sh $v0, %lo(D_801F621C)($at)
    lui $at, %hi(D_801F621E)
    sh $v1, %lo(D_801F621E)($at)
    jal AddPrim
     addiu $a0, $a0, 0x4084
    j .L801B4DAC
     nop
.L801B4D14:
    bne $v1, $v0, .L801B4DAC
     ori $v0, $zero, 0x800
    lui $s0, %hi(odin_sword_palette_move)
    addiu $s0, $s0, %lo(odin_sword_palette_move)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_fade_level)
    sh $v0, %lo(stage_fade_level)($at)
    jal SetPictureMove
     addu $a0, $s0, $zero
    addu $a1, $s0, $zero
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    ori $v0, $zero, 0x140
    lui $at, %hi(D_801F6220)
    sh $v0, %lo(D_801F6220)($at)
    ori $v0, $zero, 0x1F8
    lui $at, %hi(D_801F6222)
    sh $v0, %lo(D_801F6222)($at)
    ori $v0, $zero, 0x100
    lui $at, %hi(D_801F6224)
    sh $v0, %lo(D_801F6224)($at)
    ori $v0, $zero, 0x8
    lui $at, %hi(D_801F6226)
    sh $v0, %lo(D_801F6226)($at)
    ori $v0, $zero, 0x300
    lui $at, %hi(D_801F621C)
    sh $v0, %lo(D_801F621C)($at)
    lui $at, %hi(D_801F621E)
    sh $zero, %lo(D_801F621E)($at)
    jal AddPrim
     addiu $a0, $a0, 0x4084
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B4DAC:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B4DBC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_odin2 801B4DD4 RunOdinSwordScene
# WHAT IT DOES: The timetable of the summon: starts every part of it at its frame.
# HOW: The frames are counted in sections, each taking its length from the count. The stage goes dark and a copy of the actors' palettes is made.
#      Clouds and the moon are seen, then the rock with its mist. The stage comes back, and the palettes and their grey form are sent into the
#      video RAM. Three strokes of the sword follow, each with a flash in which the targets stand still, and then the targets are cut one by one.
#      In every frame it also works out the view of the summon's own space.
# Entry: nothing; the running task counts the frames. Exit: the matrix odin_sword_view_matrix, the tasks it starts.
.section .text.RunOdinSwordScene, "ax", @progbits
.globl RunOdinSwordScene
RunOdinSwordScene:
    addiu $sp, $sp, -0x28
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, %hi(odin_sword_summon_matrix)
    addiu $a1, $a1, %lo(odin_sword_summon_matrix)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a2, %hi(odin_sword_view_matrix)
    addiu $a2, $a2, %lo(odin_sword_view_matrix)
    sw $s1, 0x1C($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    jal CompMatrix
     addu $s2, $v0, $s1
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B5248
     nop
    lh $s0, 0x2($s2)
    nop
    slti $v0, $s0, 0xA
    beq $v0, $zero, .L801B4EB4
     nop
    bne $s0, $zero, .L801B4E8C
     ori $v0, $zero, 0x9
    ori $a0, $zero, 0x1000
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    lui $a0, %hi(odin_sword_palette_source)
    addiu $a0, $a0, %lo(odin_sword_palette_source)
    lui $a1, %hi(odin_sword_kept_palettes)
    addiu $a1, $a1, %lo(odin_sword_kept_palettes)
    jal ImageQueueStore
     nop
    ori $v0, $zero, 0x9
.L801B4E8C:
    bne $s0, $v0, .L801B5238
     nop
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    nop
    ori $v0, $v0, 0xF
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
    j .L801B5238
     nop
.L801B4EB4:
    addiu $s0, $s0, -0xA
    slti $v0, $s0, 0x32
    beq $v0, $zero, .L801B4F34
     nop
    bne $s0, $zero, .L801B5238
     nop
    lui $a0, %hi(DrawOdinSwordSky)
    addiu $a0, $a0, %lo(DrawOdinSwordSky)
    jal StartEffectTask
     addiu $s0, $zero, -0x1388
    sll $v0, $v0, 5
    addu $v1, $v0, $s1
    lui $a0, %hi(DrawOdinSwordMoon)
    addiu $a0, $a0, %lo(DrawOdinSwordMoon)
    sh $zero, 0x4($v1)
    sh $zero, 0x6($v1)
    jal StartEffectTask
     sh $s0, 0x8($v1)
    sll $v0, $v0, 5
    addu $v1, $v0, $s1
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x239
    ori $a3, $zero, 0x23A
    ori $v0, $zero, 0x23B
    sh $zero, 0x4($v1)
    sh $zero, 0x6($v1)
    sh $s0, 0x8($v1)
    jal PlayEffectSound
     sw $v0, 0x10($sp)
    j .L801B5238
     nop
.L801B4F34:
    addiu $s0, $s0, -0x32
    slti $v0, $s0, 0x19
    bne $v0, $zero, .L801B5238
     addiu $s0, $s0, -0x19
    slti $v0, $s0, 0x28
    beq $v0, $zero, .L801B4F98
     nop
    bne $s0, $zero, .L801B5238
     nop
    lui $a0, %hi(DrawOdinSwordRock)
    addiu $a0, $a0, %lo(DrawOdinSwordRock)
    jal StartEffectTask
     nop
    lui $a0, %hi(DrawOdinSwordMist)
    addiu $a0, $a0, %lo(DrawOdinSwordMist)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $v1, $v0, $s1
    addiu $v0, $zero, -0x46
    sh $v0, 0x6($v1)
    addiu $v0, $zero, -0x388
    sh $zero, 0x4($v1)
    j .L801B5238
     sh $v0, 0x8($v1)
.L801B4F98:
    addiu $s0, $s0, -0x28
    slti $v0, $s0, 0x14
    bne $v0, $zero, .L801B5238
     addiu $s0, $s0, -0x14
    slti $v0, $s0, 0x19
    beq $v0, $zero, .L801B4FDC
     nop
    bne $s0, $zero, .L801B5238
     ori $v0, $zero, 0x23E
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x23C
    jal PlayEffectSound
     ori $a3, $zero, 0x23D
    j .L801B5238
     nop
.L801B4FDC:
    addiu $s0, $s0, -0x19
    slti $v0, $s0, 0x23
    beq $v0, $zero, .L801B5078
     nop
    bne $s0, $zero, .L801B5034
     ori $v0, $zero, 0x5
    addu $a0, $zero, $zero
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    nop
    andi $v0, $v0, 0xF0
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0x23
    lui $a0, %hi(odin_sword_palette_target)
    addiu $a0, $a0, %lo(odin_sword_palette_target)
    lui $a1, %hi(odin_sword_kept_palettes)
    addiu $a1, $a1, %lo(odin_sword_kept_palettes)
    jal ImageQueueLoad
     nop
    ori $v0, $zero, 0x5
.L801B5034:
    bne $s0, $v0, .L801B5238
     nop
    jal InvertOdinSwordPalettes
     nop
    lui $v0, %hi(D_801F1DB6)
    addiu $v0, $v0, %lo(D_801F1DB6)
    addiu $a0, $v0, -0x2
    lhu $v1, 0x0($v0)
    lui $a2, %hi(D_801F1DBA)
    lhu $a2, %lo(D_801F1DBA)($a2)
    lui $a1, %hi(odin_sword_kept_palettes)
    addiu $a1, $a1, %lo(odin_sword_kept_palettes)
    addu $v1, $v1, $a2
    jal ImageQueueLoad
     sh $v1, 0x0($v0)
    j .L801B5238
     nop
.L801B5078:
    addiu $s0, $s0, -0x23
    slti $v0, $s0, 0x19
    beq $v0, $zero, .L801B50D0
     ori $v0, $zero, 0x12
    bne $s0, $v0, .L801B50AC
     ori $v0, $zero, 0x18
    lui $a0, %hi(FlashOdinSwordStroke)
    addiu $a0, $a0, %lo(FlashOdinSwordStroke)
    jal StartEffectTask
     nop
    jal ToggleOdinSwordTargetsHeld
     nop
    ori $v0, $zero, 0x18
.L801B50AC:
    bne $s0, $v0, .L801B50C0
     ori $v0, $zero, 0xA
    jal ToggleOdinSwordTargetsHeld
     nop
    ori $v0, $zero, 0xA
.L801B50C0:
    bne $s0, $v0, .L801B5238
     ori $v0, $zero, 0x249
    j .L801B519C
     nop
.L801B50D0:
    addiu $s0, $s0, -0x19
    slti $v0, $s0, 0xF
    beq $v0, $zero, .L801B5114
     ori $v0, $zero, 0x8
    bne $s0, $v0, .L801B5104
     ori $v0, $zero, 0xE
    lui $a0, %hi(FlashOdinSwordStroke)
    addiu $a0, $a0, %lo(FlashOdinSwordStroke)
    jal StartEffectTask
     nop
    jal ToggleOdinSwordTargetsHeld
     nop
    ori $v0, $zero, 0xE
.L801B5104:
    beq $s0, $v0, .L801B518C
     nop
    j .L801B5194
     nop
.L801B5114:
    addiu $s0, $s0, -0xF
    slti $v0, $s0, 0xF
    beq $v0, $zero, .L801B51BC
     ori $v0, $zero, 0x8
    bne $s0, $v0, .L801B5148
     ori $v0, $zero, 0xE
    lui $a0, %hi(FlashOdinSwordStroke)
    addiu $a0, $a0, %lo(FlashOdinSwordStroke)
    jal StartEffectTask
     nop
    jal ToggleOdinSwordTargetsHeld
     nop
    ori $v0, $zero, 0xE
.L801B5148:
    bne $s0, $v0, .L801B5194
     ori $v0, $zero, 0x800
    lui $a0, %hi(CutOdinSwordTargets)
    addiu $a0, $a0, %lo(CutOdinSwordTargets)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_fade_level)
    sh $v0, %lo(stage_fade_level)($at)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $v1, $v0, $s1
    sh $zero, 0x0($v1)
.L801B518C:
    jal ToggleOdinSwordTargetsHeld
     nop
.L801B5194:
    bne $s0, $zero, .L801B5238
     ori $v0, $zero, 0x249
.L801B519C:
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x247
    jal PlayEffectSound
     ori $a3, $zero, 0x248
    j .L801B5238
     nop
.L801B51BC:
    addiu $s0, $s0, -0xF
    bltz $s0, .L801B5238
     nop
    lui $v1, %hi(odin_sword_cut_frames)
    lh $v1, %lo(odin_sword_cut_frames)($v1)
    nop
    slt $v0, $s0, $v1
    beq $v0, $zero, .L801B51F8
     addiu $v0, $v1, -0x1
    bne $s0, $v0, .L801B5238
     nop
    lui $at, %hi(stage_fade_level)
    sh $zero, %lo(stage_fade_level)($at)
    j .L801B5238
     nop
.L801B51F8:
    subu $s0, $s0, $v1
    slti $v0, $s0, 0xF
    beq $v0, $zero, .L801B5230
     nop
    bne $s0, $zero, .L801B5238
     ori $v0, $zero, 0x24C
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x24A
    jal PlayEffectSound
     ori $a3, $zero, 0x24B
    j .L801B5238
     nop
.L801B5230:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B5238:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B5248:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_odin2 801B5264 StartOdinSwordScene
# WHAT IT DOES: Starts the summon Odin who cuts all enemies with his sword.
# HOW: Each target gets 15 frames for its cut. The summon's space is laid 5000 before the middle of the targets, on the side of the actor who calls
#      him. The timetable and the rider start, and one of two camera scripts is taken by chance.
# Entry: the targets as a set of bits, the actor who summons. Exit: nothing.
.section .text.StartOdinSwordScene, "ax", @progbits
.globl StartOdinSwordScene
StartOdinSwordScene:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(odin_sword_textures)
    addiu $a0, $a0, %lo(odin_sword_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x20($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    jal CountTargets
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    lui $at, %hi(odin_sword_cut_frames)
    sh $v1, %lo(odin_sword_cut_frames)($at)
    lui $at, %hi(odin_sword_script_frames)
    sh $v1, %lo(odin_sword_script_frames)($at)
    lui $at, %hi(odin_sword_targets)
    sw $a0, %lo(odin_sword_targets)($at)
    jal GetTargetsCentre
     addiu $a1, $sp, 0x10
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lh $v1, 0x14($sp)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B5318
     addiu $v0, $v1, -0x1388
    ori $v0, $zero, 0x800
    lui $at, %hi(D_801DCCCA)
    sh $v0, %lo(D_801DCCCA)($at)
    addiu $v0, $v1, 0x1388
.L801B5318:
    lui $at, %hi(D_801DCCC4)
    sw $v0, %lo(D_801DCCC4)($at)
    lui $a0, %hi(odin_sword_summon_turn)
    addiu $a0, $a0, %lo(odin_sword_summon_turn)
    lui $s0, %hi(odin_sword_summon_matrix)
    addiu $s0, $s0, %lo(odin_sword_summon_matrix)
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    lui $a0, %hi(RunOdinSwordScene)
    addiu $a0, $a0, %lo(RunOdinSwordScene)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $a0, %hi(MoveOdinSwordRider)
    addiu $a0, $a0, %lo(MoveOdinSwordRider)
    jal StartEffectTask
     nop
    jal func_80042DA8
     nop
    andi $v0, $v0, 0x100
    lui $a0, %hi(odin_sword_camera_script_2)
    addiu $a0, $a0, %lo(odin_sword_camera_script_2)
    beq $v0, $zero, .L801B5390
     addu $a1, $s0, $zero
    lui $a0, %hi(odin_sword_camera_script_1)
    addiu $a0, $a0, %lo(odin_sword_camera_script_1)
.L801B5390:
    jal StartOdinSwordCamera
     addu $a2, $s1, $zero
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
