# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_toybox 801B075C DropToyBoxModelTask
# WHAT IT DOES: Drops one thing on the targets and shows the hit on each of them.
# HOW: It falls for six frames, makes its sound on the ground, shows the hits in frame 16 and ends in frame 26. The request for its model is made in
#      the fast RAM.
# Entry: nothing; the running task holds the thing, a global its model. Exit: the packet pointer moves on.
.section .text.DropToyBoxModelTask, "ax", @progbits
.globl DropToyBoxModelTask
DropToyBoxModelTask:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0xC($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    lh $v1, 0x16($s1)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x12($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x1F80
    ori $v0, $zero, 0x180
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $v0, %hi(toy_box_falling_model)
    lw $v0, %lo(toy_box_falling_model)($v0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(toy_box_packet)
    lw $a3, %lo(toy_box_packet)($a3)
    ori $a2, $zero, 0xC
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(toy_box_packet)
    sw $v0, %lo(toy_box_packet)($at)
    slti $v1, $v1, 0x1A
    bne $v1, $zero, .L801B0888
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0888:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0944
     ori $v0, $zero, 0x10
    lh $v1, 0x2($s1)
    nop
    bne $v1, $v0, .L801B08E4
     nop
    addu $s0, $zero, $zero
    ori $s2, $zero, 0x1
.L801B08B4:
    lui $v1, %hi(toy_box_targets)
    lw $v1, %lo(toy_box_targets)($v1)
    sllv $v0, $s2, $s0
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B08D4
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B08D4:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B08B4
     nop
.L801B08E4:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x6
    beq $v0, $zero, .L801B090C
     nop
    lhu $v0, 0x16($s1)
    lhu $v1, 0x18($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x16($s1)
.L801B090C:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x6
    bne $v1, $v0, .L801B0934
     nop
    jal GetSoundPan
     addiu $a0, $s1, 0x4
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0xA6
.L801B0934:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0944:
    lw $ra, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_toybox 801B0A40 DrawToyBoxDropPuffTask
# WHAT IT DOES: Draws one puff of dust that a fallen thing threw up, and moves it.
# HOW: An animated sprite of twelve pictures that faces the camera.
# Entry: nothing; the running task holds the puff. Exit: the packet pointer moves on.
.section .text.DrawToyBoxDropPuffTask, "ax", @progbits
.globl DrawToyBoxDropPuffTask
DrawToyBoxDropPuffTask:
    addiu $sp, $sp, -0x20
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    lui $s0, %hi(D_801C1A2C)
    addiu $s0, $s0, %lo(D_801C1A2C)
    sh $v0, 0x0($s0)
    lh $a1, 0x12($s1)
    jal PlaceScaledBillboard
     addiu $a0, $s1, 0x4
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(toy_box_packet)
    lw $a3, %lo(toy_box_packet)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(toy_box_packet)
    sw $v0, %lo(toy_box_packet)($at)
    slti $v1, $v1, 0xB
    bne $v1, $zero, .L801B0AC4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0AC4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0B04
     nop
    lhu $a0, 0x2($s1)
    lhu $v0, 0x4($s1)
    lhu $a1, 0x16($s1)
    lhu $v1, 0x8($s1)
    lhu $a2, 0x18($s1)
    addiu $a0, $a0, 0x1
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0x4($s1)
    sh $v1, 0x8($s1)
    sh $a0, 0x2($s1)
.L801B0B04:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_toybox 801B0D30 StartToyBoxDropPuffsTask
# WHAT IT DOES: Throws up dust when a thing has fallen.
# HOW: Frames 6 to 9 each start twelve puffs in random level directions, between two rings round the middle of the targets, that drift
#      outwards. The task ends in frame 26.
# Entry: nothing; the running task holds the rings, the size and the speed. Exit: nothing.
.section .text.StartToyBoxDropPuffsTask, "ax", @progbits
.globl StartToyBoxDropPuffsTask
StartToyBoxDropPuffsTask:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0F24
     addu $s0, $v0, $v1
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, -0x6
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L801B0EFC
     nop
    addu $s2, $zero, $zero
.L801B0D84:
    lui $a0, %hi(DrawToyBoxDropPuffTask)
    addiu $a0, $a0, %lo(DrawToyBoxDropPuffTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s1, $v0, $v1
    addu $v1, $v0, $zero
    bgez $v1, .L801B0DBC
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B0DBC:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    sw $v0, 0x10($sp)
    jal func_80042DA8
     sw $zero, 0x14($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0DE4
     addiu $a0, $sp, 0x10
    addiu $v0, $v1, 0xFFF
.L801B0DE4:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    addu $a1, $a0, $zero
    jal func_8003A08C
     sw $v0, 0x18($sp)
    jal func_80042DA8
     nop
    lh $a0, 0xE($s0)
    lh $v1, 0xC($s0)
    nop
    subu $v1, $v1, $a0
    addiu $v1, $v1, 0x64
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0E2C
     nop
    break 7
.L801B0E2C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0E44
     lui $at, 0x8000
    bne $v0, $at, .L801B0E44
     nop
    break 6
.L801B0E44:
    mfhi $v1
    lw $v0, 0x10($sp)
    addu $a0, $a0, $v1
    mult $a0, $v0
    lhu $v1, 0x4($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0x6($s1)
    lw $v0, 0x18($sp)
    nop
    mult $a0, $v0
    lhu $v1, 0x8($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x8($s1)
    lhu $v0, 0x12($s0)
    jal func_80042DA8
     sh $v0, 0x12($s1)
    lh $a0, 0x14($s0)
    bgez $v0, .L801B0EB0
     addu $v1, $v0, $zero
    addiu $v1, $v0, 0x1F
.L801B0EB0:
    sra $v1, $v1, 5
    sll $v1, $v1, 5
    subu $v1, $v0, $v1
    lw $v0, 0x10($sp)
    addu $v1, $a0, $v1
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x16($s1)
    lw $v0, 0x18($sp)
    nop
    mult $v1, $v0
    addiu $s2, $s2, 0x1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x18($s1)
    slti $v0, $s2, 0xC
    bne $v0, $zero, .L801B0D84
     nop
.L801B0EFC:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x1A
    bne $v0, $zero, .L801B0F14
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0F14:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0F24:
    lw $ra, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_toybox 801B111C SetUpToyBoxQuestionTask
# WHAT IT DOES: Drops the question mark on the middle of the targets, with its dust and its sound.
# HOW: It is turned at random. The task ends itself.
# Entry: nothing; the targets are kept. Exit: nothing.
.section .text.SetUpToyBoxQuestionTask, "ax", @progbits
.globl SetUpToyBoxQuestionTask
SetUpToyBoxQuestionTask:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(toy_box_targets)
    lw $a0, %lo(toy_box_targets)($a0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal GetTargetsCentre
     addiu $a1, $sp, 0x10
    lui $a0, %hi(DropToyBoxModelTask)
    addiu $a0, $a0, %lo(DropToyBoxModelTask)
    jal StartEffectTask
     sh $zero, 0x12($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $s1
    lwl $v0, 0x13($sp)
    lwr $v0, 0x10($sp)
    lwl $v1, 0x17($sp)
    lwr $v1, 0x14($sp)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B11B4
     nop
    addiu $v0, $v1, 0xFFF
.L801B11B4:
    lui $a0, %hi(StartToyBoxDropPuffsTask)
    addiu $a0, $a0, %lo(StartToyBoxDropPuffsTask)
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0xC($s0)
    ori $v0, $zero, 0x19E7
    sh $v0, 0x12($s0)
    addiu $v0, $zero, -0xDAC
    sh $v0, 0x16($s0)
    ori $v0, $zero, 0x247
    sh $v0, 0x18($s0)
    lui $v0, %hi(toy_box_question_model)
    addiu $v0, $v0, %lo(toy_box_question_model)
    lui $at, %hi(toy_box_falling_model)
    sw $v0, %lo(toy_box_falling_model)($at)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s1
    lwl $v0, 0x13($sp)
    lwr $v0, 0x10($sp)
    lwl $v1, 0x17($sp)
    lwr $v1, 0x14($sp)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    lui $a0, %hi(toy_box_targets)
    lw $a0, %lo(toy_box_targets)($a0)
    ori $v0, $zero, 0xA28
    sh $v0, 0xC($s0)
    ori $v0, $zero, 0x6A4
    sh $v0, 0xE($s0)
    ori $v0, $zero, 0x39DF
    sh $v0, 0x12($s0)
    ori $v0, $zero, 0xD3
    jal GetTargetsSoundPan
     sh $v0, 0x14($s0)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x85
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_toybox 801B1278 SetUpToyBoxFatChocoboTask
# WHAT IT DOES: Drops the fat chocobo on the middle of the targets, with its dust and its sound.
# HOW: It is turned at random. The task ends itself.
# Entry: nothing; the targets are kept. Exit: nothing.
.section .text.SetUpToyBoxFatChocoboTask, "ax", @progbits
.globl SetUpToyBoxFatChocoboTask
SetUpToyBoxFatChocoboTask:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(toy_box_targets)
    lw $a0, %lo(toy_box_targets)($a0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal GetTargetsCentre
     addiu $a1, $sp, 0x10
    lui $a0, %hi(DropToyBoxModelTask)
    addiu $a0, $a0, %lo(DropToyBoxModelTask)
    jal StartEffectTask
     sh $zero, 0x12($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $s1
    lwl $v0, 0x13($sp)
    lwr $v0, 0x10($sp)
    lwl $v1, 0x17($sp)
    lwr $v1, 0x14($sp)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B1310
     nop
    addiu $v0, $v1, 0xFFF
.L801B1310:
    lui $a0, %hi(StartToyBoxDropPuffsTask)
    addiu $a0, $a0, %lo(StartToyBoxDropPuffsTask)
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0xC($s0)
    ori $v0, $zero, 0x1124
    sh $v0, 0x12($s0)
    addiu $v0, $zero, -0xDAC
    sh $v0, 0x16($s0)
    ori $v0, $zero, 0x247
    sh $v0, 0x18($s0)
    lui $v0, %hi(toy_box_chocobo_model)
    addiu $v0, $v0, %lo(toy_box_chocobo_model)
    lui $at, %hi(toy_box_falling_model)
    sw $v0, %lo(toy_box_falling_model)($at)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s1
    lwl $v0, 0x13($sp)
    lwr $v0, 0x10($sp)
    lwl $v1, 0x17($sp)
    lwr $v1, 0x14($sp)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    lui $a0, %hi(toy_box_targets)
    lw $a0, %lo(toy_box_targets)($a0)
    ori $v0, $zero, 0x8FC
    sh $v0, 0xC($s0)
    ori $v0, $zero, 0x578
    sh $v0, 0xE($s0)
    ori $v0, $zero, 0x39DF
    sh $v0, 0x12($s0)
    ori $v0, $zero, 0xD3
    jal GetTargetsSoundPan
     sh $v0, 0x14($s0)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x85
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_toybox 801B13D4 SetUpToyBoxHellHouseTask
# WHAT IT DOES: Drops the Hell House on the middle of the targets, with its dust and its sound.
# HOW: It is turned at random. It is smaller than the others, and so is its dust. The task ends itself.
# Entry: nothing; the targets are kept. Exit: nothing.
.section .text.SetUpToyBoxHellHouseTask, "ax", @progbits
.globl SetUpToyBoxHellHouseTask
SetUpToyBoxHellHouseTask:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(toy_box_targets)
    lw $a0, %lo(toy_box_targets)($a0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal GetTargetsCentre
     addiu $a1, $sp, 0x10
    lui $a0, %hi(DropToyBoxModelTask)
    addiu $a0, $a0, %lo(DropToyBoxModelTask)
    jal StartEffectTask
     sh $zero, 0x12($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $s1
    lwl $v0, 0x13($sp)
    lwr $v0, 0x10($sp)
    lwl $v1, 0x17($sp)
    lwr $v1, 0x14($sp)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B146C
     nop
    addiu $v0, $v1, 0xFFF
.L801B146C:
    lui $a0, %hi(StartToyBoxDropPuffsTask)
    addiu $a0, $a0, %lo(StartToyBoxDropPuffsTask)
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0xC($s0)
    ori $v0, $zero, 0x1200
    sh $v0, 0x12($s0)
    addiu $v0, $zero, -0xDAC
    sh $v0, 0x16($s0)
    ori $v0, $zero, 0x247
    sh $v0, 0x18($s0)
    lui $v0, %hi(toy_box_house_model)
    addiu $v0, $v0, %lo(toy_box_house_model)
    lui $at, %hi(toy_box_falling_model)
    sw $v0, %lo(toy_box_falling_model)($at)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s1
    lwl $v0, 0x13($sp)
    lwr $v0, 0x10($sp)
    lwl $v1, 0x17($sp)
    lwr $v1, 0x14($sp)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    lui $a0, %hi(toy_box_targets)
    lw $a0, %lo(toy_box_targets)($a0)
    ori $v0, $zero, 0x578
    sh $v0, 0xC($s0)
    ori $v0, $zero, 0x384
    sh $v0, 0xE($s0)
    ori $v0, $zero, 0x2924
    sh $v0, 0x12($s0)
    ori $v0, $zero, 0x96
    jal GetTargetsSoundPan
     sh $v0, 0x14($s0)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x85
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
