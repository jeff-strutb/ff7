# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hades 801B4600 DarkenHadesStage
# WHAT IT DOES: A task that darkens the stage.
# HOW: Gives the stage the far colour in the first frame and brings it three thirty-seconds nearer to it each time. A
#      second value of the battle gets the same number.
# Entry: nothing; the running task. Exit: the task ends once the stage is three quarters there or more.
.section .text.DarkenHadesStage, "ax", @progbits
.globl DarkenHadesStage
DarkenHadesStage:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B46A8
     nop
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $a2, $v0, $v1
    lh $v0, 0x2($a2)
    nop
    bne $v0, $zero, .L801B466C
     sll $v1, $v0, 1
    lui $a1, %hi(stage_colour)
    addiu $a1, $a1, %lo(stage_colour)
    lui $a0, %hi(stage_colour_red)
    addiu $a0, $a0, %lo(stage_colour_red)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    nop
    swl $v0, 0x3($a0)
    swr $v0, 0x0($a0)
    lh $v0, 0x2($a2)
    nop
    sll $v1, $v0, 1
.L801B466C:
    addu $v1, $v1, $v0
    sll $v1, $v1, 7
    lui $at, %hi(stage_fade_level)
    sh $v1, %lo(stage_fade_level)($at)
    lh $v0, 0x2($a2)
    lui $at, %hi(model_faces_drawn)
    sh $v1, %lo(model_faces_drawn)($at)
    slti $v0, $v0, 0x7
    bne $v0, $zero, .L801B4698
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($a2)
.L801B4698:
    lhu $v0, 0x2($a2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($a2)
.L801B46A8:
    jr $ra
     nop

# @routine m_hades 801B46B0 LightenHadesStage
# WHAT IT DOES: A task that lights the stage again and gives Hades his place meanwhile.
# HOW: The view of the summon's space and of Hades himself follow the camera also while the game is paused. The stage goes
#      back the way it came; at the end its far colour is black.
# Entry: nothing; the running task. Exit: the task ends after eight frames.
.section .text.LightenHadesStage, "ax", @progbits
.globl LightenHadesStage
LightenHadesStage:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, %hi(summon_space)
    addiu $a1, $a1, %lo(summon_space)
    sw $s0, 0x10($sp)
    lui $s0, %hi(summon_view)
    addiu $s0, $s0, %lo(summon_view)
    sw $ra, 0x14($sp)
    jal CompMatrix
     addu $a2, $s0, $zero
    lui $a1, %hi(hades_matrix)
    addiu $a1, $a1, %lo(hades_matrix)
    lui $a2, %hi(hades_view)
    addiu $a2, $a2, %lo(hades_view)
    jal CompMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B4784
     nop
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $a0, $v0, $v1
    lh $v0, 0x2($a0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 7
    ori $v0, $zero, 0xC00
    subu $v0, $v0, $v1
    lui $at, %hi(stage_fade_level)
    sh $v0, %lo(stage_fade_level)($at)
    lh $v0, 0x2($a0)
    nop
    slti $v0, $v0, 0x7
    bne $v0, $zero, .L801B4774
     addiu $v0, $zero, -0x1
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    sh $v0, 0x0($a0)
.L801B4774:
    lhu $v0, 0x2($a0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($a0)
.L801B4784:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
