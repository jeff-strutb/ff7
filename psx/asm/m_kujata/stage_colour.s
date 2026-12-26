# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kujata 801B3C60 RunKjataStageColour
# WHAT IT DOES: Moves the stage's colour from one to another.
# HOW: Mixes the two a step further in each frame.
# Entry: nothing. Exit: the stage's colour; the task ends when the new one is reached.
.section .text.RunKjataStageColour, "ax", @progbits
.globl RunKjataStageColour
RunKjataStageColour:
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
    bne $a0, $zero, .L801B3D0C
     addu $s0, $v0, $v1
    lhu $v0, 0xC($s0)
    lhu $v1, 0xE($s0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1000
    bne $v0, $zero, .L801B3CC4
     ori $v0, $zero, 0x1000
    sh $v0, 0xC($s0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B3CC4:
    lbu $a0, 0x8($s0)
    lbu $a1, 0x9($s0)
    lbu $a2, 0xA($s0)
    jal SetFarColor
     nop
    addiu $a0, $s0, 0x4
    lh $a1, 0xC($s0)
    jal DpqColor
     addiu $a2, $sp, 0x10
    lbu $v0, 0x10($sp)
    lbu $v1, 0x11($sp)
    lbu $a0, 0x12($sp)
    lui $at, %hi(stage_colour_red)
    sb $v0, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_green)
    sb $v1, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $a0, %lo(stage_colour_blue)($at)
.L801B3D0C:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_kujata 801B3D20 StartKjataStageColour
# WHAT IT DOES: Starts the change of the stage's colour to another.
# HOW: Starts a task that begins at the colour the stage has now. Its step is 0x1000, the whole way, divided by the
#      number of frames.
# Entry: the new colour, the number of frames it takes. Exit: nothing.
.section .text.StartKjataStageColour, "ax", @progbits
.globl StartKjataStageColour
StartKjataStageColour:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunKjataStageColour)
    addiu $a0, $a0, %lo(RunKjataStageColour)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    ori $a1, $zero, 0x1000
    div $zero, $a1, $s0
    bne $s0, $zero, .L801B3D58
     nop
    break 7
.L801B3D58:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B3D70
     lui $at, 0x8000
    bne $a1, $at, .L801B3D70
     nop
    break 6
.L801B3D70:
    mflo $a1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $a0, %hi(stage_colour_red)
    lbu $a0, %lo(stage_colour_red)($a0)
    addu $v0, $v0, $v1
    sb $a0, 0x4($v0)
    lui $v1, %hi(stage_colour_green)
    lbu $v1, %lo(stage_colour_green)($v1)
    nop
    sb $v1, 0x5($v0)
    lui $v1, %hi(stage_colour_blue)
    lbu $v1, %lo(stage_colour_blue)($v1)
    nop
    sb $v1, 0x6($v0)
    lwl $v1, 0x3($s1)
    lwr $v1, 0x0($s1)
    nop
    swl $v1, 0xB($v0)
    swr $v1, 0x8($v0)
    sh $zero, 0xC($v0)
    sh $a1, 0xE($v0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
