# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tupon 801B22B4 CycleTyphonStageColour
# WHAT IT DOES: Takes the stage through six colours, one after the other and round again.
# HOW: Mixes the colour at hand with the next in sixteen steps. It ends after 405 frames.
# Entry: nothing; the running task counts the frames. Exit: the stage's colour.
.section .text.CycleTyphonStageColour, "ax", @progbits
.globl CycleTyphonStageColour
CycleTyphonStageColour:
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B2458
     addu $a3, $v0, $v1
    lh $v1, 0x2($a3)
    nop
    bgez $v1, .L801B22EC
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0xF
.L801B22EC:
    sra $a0, $v0, 4
    sll $v0, $a0, 4
    subu $v0, $v1, $v0
    sll $v0, $v0, 16
    sra $v0, $v0, 4
    bgez $v0, .L801B230C
     lui $a1, 0x2AAA
    addiu $v0, $v0, 0xF
.L801B230C:
    sra $a2, $v0, 4
    ori $a1, $a1, 0xAAAB
    sll $v0, $a0, 16
    sra $a0, $v0, 16
    mult $a0, $a1
    sra $v0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addiu $v1, $a0, 0x1
    mult $v1, $a1
    sra $a1, $v1, 31
    sll $a0, $a0, 2
    mfhi $v0
    subu $a1, $v0, $a1
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 1
    subu $a1, $v1, $v0
    sll $a1, $a1, 2
    lui $at, %hi(typhon_stage_colours)
    addiu $at, $at, %lo(typhon_stage_colours)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    lui $at, %hi(typhon_stage_colours)
    addiu $at, $at, %lo(typhon_stage_colours)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    subu $v0, $v0, $v1
    mult $v0, $a2
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(stage_colour_red)
    sb $v1, %lo(stage_colour_red)($at)
    lui $at, %hi(D_801EDAB5)
    addiu $at, $at, %lo(D_801EDAB5)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    lui $at, %hi(D_801EDAB5)
    addiu $at, $at, %lo(D_801EDAB5)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    subu $v0, $v0, $v1
    mult $v0, $a2
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(stage_colour_green)
    sb $v1, %lo(stage_colour_green)($at)
    lui $at, %hi(D_801EDAB6)
    addiu $at, $at, %lo(D_801EDAB6)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    lui $at, %hi(D_801EDAB6)
    addiu $at, $at, %lo(D_801EDAB6)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    subu $v0, $v0, $v1
    mult $v0, $a2
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(stage_colour_blue)
    sb $v1, %lo(stage_colour_blue)($at)
    lhu $v0, 0x2($a3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($a3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x195
    bne $v0, $zero, .L801B2458
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($a3)
.L801B2458:
    jr $ra
     nop
