# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine highway 800A00D0 RunChase
# WHAT IT DOES: plays the chase. The program that loads it jumps to its first instruction.
# HOW: takes the kind of chase and the high score from the saved variables, sets everything up and
#      then makes one frame after another: camera and road, riders, fade, the road's picture, sky, effects, then
#      the arcade's scores or the story's gauges. Each frame waits for the last one's drawing, stops the processor
#      that draws, clears the picture and draws the three orders: far things, the main one, and what lies on top.
# Entry: the saved variables 371 (kind of chase), 621 and 622 (high score). Exit: the arcade leaves score and high
#        score in 619 to 622, the story what strength the five have left in 372 to 381.
.section .text.RunChase, "ax", @progbits
.globl RunChase
RunChase:
    lui $v1, %hi(D_8009CA4B)
    lbu $v1, %lo(D_8009CA4B)($v1)
    ori $v0, $zero, 0x1
    lui $at, %hi(chase_begun)
    sw $v0, %lo(chase_begun)($at)
    lui $v0, %hi(saved_chase_record_high)
    lbu $v0, %lo(saved_chase_record_high)($v0)
    addiu $sp, $sp, -0x70
    sw $ra, 0x6C($sp)
    sw $s0, 0x68($sp)
    lui $at, %hi(chase_score)
    sw $zero, %lo(chase_score)($at)
    lui $at, %hi(chase_high_score)
    sw $zero, %lo(chase_high_score)($at)
    lui $at, %hi(chase_in_arcade)
    sb $v1, %lo(chase_in_arcade)($at)
    lui $v1, %hi(saved_chase_record_low)
    lbu $v1, %lo(saved_chase_record_low)($v1)
    sll $v0, $v0, 8
    lui $at, %hi(chase_high_score)
    sw $v0, %lo(chase_high_score)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(chase_high_score)
    sw $v1, %lo(chase_high_score)($at)
    jal LoadChaseFiles
     ori $s0, $zero, 0x174
    jal SetUpChaseFrames
     nop
    jal SetUpChase
     nop
    jal StartHighwayMusic
     nop
    ori $a0, $zero, 0xB3
    ori $a1, $zero, 0x4
    jal PlayHighwaySound
     addu $a2, $zero, $zero
    ori $a0, $zero, 0x12B
    ori $a1, $zero, 0x3
    jal PlayHighwaySound
     addu $a2, $zero, $zero
    lui $v0, %hi(chase_over)
    lbu $v0, %lo(chase_over)($v0)
    nop
    bne $v0, $zero, .L800A0394
     nop
.L800A0184:
    lui $v0, %hi(rider_order_shift)
    lw $v0, %lo(rider_order_shift)($v0)
    lui $v1, %hi(chase_frame)
    lw $v1, %lo(chase_frame)($v1)
    sll $v0, $v0, 2
    addiu $v0, $v0, 0x1C4
    addu $v0, $v0, $v1
    lui $at, %hi(model_ot)
    sw $v0, %lo(model_ot)($at)
    jal ReadHighwayButtons
     nop
    jal RunHighwayEvents
     nop
    jal AdvanceHighwayRoad
     nop
    lui $a0, %hi(chase_place)
    lw $a0, %lo(chase_place)($a0)
    lui $a1, %hi(chase_frame)
    lw $a1, %lo(chase_frame)($a1)
    jal RunHighwayActors
     nop
    lui $a1, %hi(chase_fade)
    lbu $a1, %lo(chase_fade)($a1)
    nop
    beq $a1, $zero, .L800A0204
     nop
    lui $a0, %hi(chase_frame)
    lw $a0, %lo(chase_frame)($a0)
    jal FadeChasePicture
     nop
    lui $at, %hi(chase_fade)
    sb $v0, %lo(chase_fade)($at)
.L800A0204:
    lui $a0, %hi(chase_frame)
    lw $a0, %lo(chase_frame)($a0)
    jal DrawChaseRoad
     nop
    lui $a0, %hi(chase_frame)
    lw $a0, %lo(chase_frame)($a0)
    jal DrawChaseBackdrop
     nop
    lui $a0, %hi(chase_frame)
    lw $a0, %lo(chase_frame)($a0)
    jal RunHighwayEffects
     nop
    lui $v1, %hi(chase_in_arcade)
    lbu $v1, %lo(chase_in_arcade)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A0260
     nop
    lui $a0, %hi(chase_frame)
    lw $a0, %lo(chase_frame)($a0)
    jal DrawChaseArcadeScore
     nop
    j .L800A0270
     nop
.L800A0260:
    lui $a0, %hi(chase_frame)
    lw $a0, %lo(chase_frame)($a0)
    jal DrawStrengthGauges
     nop
.L800A0270:
    lui $a0, %hi(chase_place)
    lw $a0, %lo(chase_place)($a0)
    jal AimHighwayCamera
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    jal VSync
     ori $a0, $zero, 0x2
    jal ResetGraph
     ori $a0, $zero, 0x1
    lui $a0, %hi(chase_frame)
    lw $a0, %lo(chase_frame)($a0)
    jal PutDrawEnv
     nop
    lui $a0, %hi(chase_frame)
    lw $a0, %lo(chase_frame)($a0)
    jal PutDispEnv
     addiu $a0, $a0, 0x5C
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $a0, %hi(chase_frame)
    lw $a0, %lo(chase_frame)($a0)
    jal ClearImage
     addu $a3, $zero, $zero
    lui $a0, %hi(chase_frame)
    lw $a0, %lo(chase_frame)($a0)
    jal DrawOTag
     addiu $a0, $a0, 0x5084
    lui $a0, %hi(chase_frame)
    lw $a0, %lo(chase_frame)($a0)
    jal DrawOTag
     addiu $a0, $a0, 0x4094
    lui $a0, %hi(chase_frame)
    lw $a0, %lo(chase_frame)($a0)
    jal DrawOTag
     addiu $a0, $a0, 0x94
    lui $a2, %hi(chase_frames)
    addiu $a2, $a2, %lo(chase_frames)
    lui $v1, %hi(chase_frame_parity)
    addiu $v1, $v1, %lo(chase_frame_parity)
    lbu $v0, 0x0($v1)
    lui $a0, %hi(chase_frame)
    lw $a0, %lo(chase_frame)($a0)
    xori $v0, $v0, 0x1
    bne $a0, $a2, .L800A0334
     sb $v0, 0x0($v1)
    lui $v0, 0x2
    ori $v0, $v0, 0x4360
    addu $a2, $a2, $v0
.L800A0334:
    addiu $a0, $a2, 0x98
    lui $at, %hi(chase_frame)
    sw $a2, %lo(chase_frame)($at)
    jal ClearOTagR
     ori $a1, $zero, 0x1000
    lui $a0, %hi(chase_frame)
    lw $a0, %lo(chase_frame)($a0)
    ori $a1, $zero, 0x14
    jal ClearOTagR
     addiu $a0, $a0, 0x5038
    lui $a0, %hi(chase_frame)
    lw $a0, %lo(chase_frame)($a0)
    ori $a1, $zero, 0xA
    jal ClearOTagR
     addiu $a0, $a0, 0x70
    lui $a0, %hi(chase_frame)
    lw $a0, %lo(chase_frame)($a0)
    jal FreeChasePolygons
     addiu $a0, $a0, 0x5088
    lui $v0, %hi(chase_over)
    lbu $v0, %lo(chase_over)($v0)
    nop
    beq $v0, $zero, .L800A0184
     nop
.L800A0394:
    lui $v1, %hi(chase_in_arcade)
    lbu $v1, %lo(chase_in_arcade)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A0414
     nop
    lui $a2, %hi(chase_score)
    lw $a2, %lo(chase_score)($a2)
    lui $v0, %hi(chase_high_score)
    lw $v0, %lo(chase_high_score)($v0)
    nop
    sltu $v0, $v0, $a2
    beq $v0, $zero, .L800A03D0
     nop
    lui $at, %hi(chase_high_score)
    sw $a2, %lo(chase_high_score)($at)
.L800A03D0:
    lui $v1, %hi(D_80110B91)
    lbu $v1, %lo(D_80110B91)($v1)
    lui $a0, %hi(chase_high_score)
    lbu $a0, %lo(chase_high_score)($a0)
    lui $a1, %hi(chase_score)
    lbu $a1, %lo(chase_score)($a1)
    srl $v0, $a2, 8
    lui $at, %hi(saved_chase_score_high)
    sb $v0, %lo(saved_chase_score_high)($at)
    lui $at, %hi(saved_chase_record_high)
    sb $v1, %lo(saved_chase_record_high)($at)
    lui $at, %hi(saved_chase_record_low)
    sb $a0, %lo(saved_chase_record_low)($at)
    lui $at, %hi(saved_chase_score_low)
    sb $a1, %lo(saved_chase_score_low)($at)
    j .L800A0540
     nop
.L800A0414:
    lui $v1, %hi(D_80110046)
    addiu $v1, $v1, %lo(D_80110046)
    lbu $v0, 0x0($v1)
    nop
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lhu $v0, 0x0($v1)
    addiu $s0, $s0, 0x1
    srl $v0, $v0, 8
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lui $v0, %hi(D_80110050)
    lbu $v0, %lo(D_80110050)($v0)
    addiu $s0, $s0, 0x1
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lui $v0, %hi(D_80110050)
    lhu $v0, %lo(D_80110050)($v0)
    addiu $s0, $s0, 0x1
    srl $v0, $v0, 8
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lui $v0, %hi(D_80110064)
    lbu $v0, %lo(D_80110064)($v0)
    addiu $s0, $s0, 0x1
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lui $v0, %hi(D_80110064)
    lhu $v0, %lo(D_80110064)($v0)
    addiu $s0, $s0, 0x1
    srl $v0, $v0, 8
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lui $v0, %hi(D_8011005A)
    lbu $v0, %lo(D_8011005A)($v0)
    addiu $s0, $s0, 0x1
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lui $v0, %hi(D_8011005A)
    lhu $v0, %lo(D_8011005A)($v0)
    addiu $s0, $s0, 0x1
    srl $v0, $v0, 8
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lui $v0, %hi(D_8011006E)
    lbu $v0, %lo(D_8011006E)($v0)
    addiu $s0, $s0, 0x1
    lui $at, %hi(savedVars)
    addiu $at, $at, %lo(savedVars)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lui $v0, %hi(D_8011006E)
    lhu $v0, %lo(D_8011006E)($v0)
    nop
    srl $v0, $v0, 8
    lui $at, %hi(savedVarsHigh)
    addiu $at, $at, %lo(savedVarsHigh)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
.L800A0540:
    lw $ra, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine highway 800A0554 MeasureChaseFrameTime
# WHAT IT DOES: notes how many lines the screen has drawn since the last frame, a measure of the work done.
#               Nothing is known to call it.
# HOW: asks the library.
# Entry: nothing. Exit: chase_frame_lines.
.section .text.MeasureChaseFrameTime, "ax", @progbits
.globl MeasureChaseFrameTime
MeasureChaseFrameTime:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal VSync
     ori $a0, $zero, 0x1
    lui $at, %hi(chase_frame_lines)
    sw $v0, %lo(chase_frame_lines)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
