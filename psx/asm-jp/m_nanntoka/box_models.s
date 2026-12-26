# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_nanntoka 801B0E10 DrawPandorasBoxQuestionMark
# WHAT IT DOES: Draws the question mark that rises and goes away from the player.
# HOW: It moves in from the left until it is in the middle and turns for its first 60 frames. It ends after 135.
# Entry: nothing; the running task holds the place, the angle and its step in valueC and stepC, and the size in valueE. Exit: the packet pointer
#        moves on.
.section .text.DrawPandorasBoxQuestionMark, "ax", @progbits
.globl DrawPandorasBoxQuestionMark
DrawPandorasBoxQuestionMark:
    addiu $sp, $sp, -0x60
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    ori $v0, $zero, 0x400
    sh $v0, 0x10($sp)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x50($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0x14($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrixYXZ
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x1C($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x1F80
    lui $v0, %hi(pandoras_box_question_mark_model)
    addiu $v0, $v0, %lo(pandoras_box_question_mark_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x80
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(pandoras_box_packet_pointer)
    lw $a3, %lo(pandoras_box_packet_pointer)($a3)
    ori $a2, $zero, 0xC
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(pandoras_box_packet_pointer)
    sw $v0, %lo(pandoras_box_packet_pointer)($at)
    slti $v1, $v1, 0x87
    bne $v1, $zero, .L801B0F20
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0F20:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0F94
     nop
    lh $v0, 0x4($s1)
    nop
    bgez $v0, .L801B0F4C
     addu $v1, $v0, $zero
    addiu $v0, $v1, 0x2
    sh $v0, 0x4($s1)
.L801B0F4C:
    lhu $v0, 0x6($s1)
    lh $v1, 0x2($s1)
    addiu $v0, $v0, -0x3
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s1)
    slti $v1, $v1, 0x3C
    addiu $v0, $v0, 0x50
    beq $v1, $zero, .L801B0F84
     sh $v0, 0x8($s1)
    lhu $v0, 0x14($s1)
    lhu $v1, 0x16($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s1)
.L801B0F84:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0F94:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_nanntoka 801B0FAC DrawPandorasBoxMeteor
# WHAT IT DOES: Draws one of the three meteors and moves it on.
# HOW: It flies straight and turns about two axes. It ends after 65 frames.
# Entry: nothing; the running task holds place and step, two angles with their steps from valueC on, the size in valueE and the model in valueF.
# Exit: the packet pointer moves on.
.section .text.DrawPandorasBoxMeteor, "ax", @progbits
.globl DrawPandorasBoxMeteor
DrawPandorasBoxMeteor:
    addiu $sp, $sp, -0x58
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a0, $sp, 0x10
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x14($s1)
    addiu $s0, $sp, 0x18
    sh $v0, 0x10($sp)
    lhu $v0, 0x18($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x1C($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lh $v0, 0x1E($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(pandoras_box_packet_pointer)
    lw $a3, %lo(pandoras_box_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(pandoras_box_meteor_models)
    addiu $at, $at, %lo(pandoras_box_meteor_models)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $zero, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lui $at, %hi(D_1F800000)
    sw $v1, %lo(D_1F800000)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(pandoras_box_packet_pointer)
    sw $v0, %lo(pandoras_box_packet_pointer)($at)
    slti $v1, $v1, 0x41
    bne $v1, $zero, .L801B10CC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B10CC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B113C
     nop
    lhu $v0, 0x4($s1)
    lhu $a2, 0x2($s1)
    lhu $v1, 0xC($s1)
    lhu $a0, 0xE($s1)
    lhu $a1, 0x10($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s1)
    lhu $v1, 0x8($s1)
    addiu $a2, $a2, 0x1
    sh $a2, 0x2($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s1)
    lhu $v0, 0x14($s1)
    lhu $a0, 0x16($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s1)
    lhu $v1, 0x18($s1)
    lhu $a1, 0x1A($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x14($s1)
    sh $v1, 0x18($s1)
.L801B113C:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_nanntoka 801B1154 DrawPandorasBoxStars
# WHAT IT DOES: Draws one of the two layers of stars behind everything.
# HOW: A half clear model that turns about two axes for 201 frames. The first layer that ends starts the tiles of the breaking picture and has the
#      picture copied for them.
# Entry: nothing; the running task holds the place, the angle about the line of sight in stepX with its step in stepY, the one about the upright
#        axis in stepZ with its step in valueB, and the size in valueC. Exit: the packet pointer moves on.
.section .text.DrawPandorasBoxStars, "ax", @progbits
.globl DrawPandorasBoxStars
DrawPandorasBoxStars:
    addiu $sp, $sp, -0x58
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a0, $sp, 0x10
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sh $zero, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x10($s1)
    addiu $s0, $sp, 0x18
    sh $v0, 0x12($sp)
    lhu $v0, 0xC($s1)
    addu $a1, $s0, $zero
    jal RotMatrix
     sh $v0, 0x14($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x14($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x1F80
    lui $v0, %hi(pandoras_box_stars_model)
    addiu $v0, $v0, %lo(pandoras_box_stars_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x8
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x30
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    ori $v0, $zero, 0x20
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(pandoras_box_packet_pointer)
    lw $a3, %lo(pandoras_box_packet_pointer)($a3)
    ori $a2, $zero, 0xC
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(pandoras_box_packet_pointer)
    sw $v0, %lo(pandoras_box_packet_pointer)($at)
    slti $v1, $v1, 0xC9
    bne $v1, $zero, .L801B129C
     addiu $v0, $zero, -0x1
    lui $v1, %hi(pandoras_box_tiles_wait)
    lw $v1, %lo(pandoras_box_tiles_wait)($v1)
    nop
    beq $v1, $zero, .L801B129C
     sh $v0, 0x0($s1)
    lui $a0, %hi(RunPandorasBoxTiles)
    addiu $a0, $a0, %lo(RunPandorasBoxTiles)
    jal StartEffectTask
     nop
    lui $at, %hi(pandoras_box_tiles_wait)
    sw $zero, %lo(pandoras_box_tiles_wait)($at)
    jal CopyPandorasBoxPicture
     ori $a0, $zero, 0x6
.L801B129C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B12DC
     nop
    lhu $a0, 0x2($s1)
    lhu $v0, 0xC($s1)
    lhu $a1, 0xE($s1)
    lhu $v1, 0x10($s1)
    lhu $a2, 0x12($s1)
    addiu $a0, $a0, 0x1
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0xC($s1)
    sh $v1, 0x10($s1)
    sh $a0, 0x2($s1)
.L801B12DC:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_nanntoka 801B12F4 DrawPandorasBoxLight
# WHAT IT DOES: Draws the light that shines out of the opening box.
# HOW: Stands at a fixed place on the screen. It grows for 20 frames, stays until 30, and gets smaller to its end after 50.
# Entry: nothing; the running task holds the size in valueC and its step in stepC. Exit: the packet pointer moves on.
.section .text.DrawPandorasBoxLight, "ax", @progbits
.globl DrawPandorasBoxLight
DrawPandorasBoxLight:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s1, $v1, $v0
    addu $a0, $s0, $zero
    addiu $v0, $zero, -0xAA
    sw $v0, 0x2C($sp)
    addiu $v0, $zero, -0x82
    sw $v0, 0x30($sp)
    ori $v0, $zero, 0x200
    sw $v0, 0x34($sp)
    lh $v0, 0x14($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x1F80
    lui $v0, %hi(pandoras_box_light_model)
    addiu $v0, $v0, %lo(pandoras_box_light_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x88
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(pandoras_box_packet_pointer)
    lw $a3, %lo(pandoras_box_packet_pointer)($a3)
    ori $a2, $zero, 0xC
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(pandoras_box_packet_pointer)
    sw $v0, %lo(pandoras_box_packet_pointer)($at)
    slti $v1, $v1, 0x32
    bne $v1, $zero, .L801B13F4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B13F4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B14A0
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x14
    beq $v0, $zero, .L801B1430
     nop
    lhu $v0, 0x14($s1)
    lhu $v1, 0x16($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s1)
.L801B1430:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x1E
    bne $v1, $v0, .L801B1468
     lui $a0, 0x6666
    lhu $v1, 0x14($s1)
    ori $a0, $a0, 0x6667
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0x16($s1)
.L801B1468:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L801B1490
     nop
    lhu $v0, 0x14($s1)
    lhu $v1, 0x16($s1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x14($s1)
.L801B1490:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B14A0:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop
