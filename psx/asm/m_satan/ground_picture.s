# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_satan 801B5388 CopyStageForSatanSlam
# WHAT IT DOES: Draws the stage's ground, seen from above, into a piece of the texture memory.
# HOW: The view looks straight down on the place of the effect, the right way round for the attacker's side. The commands go in front
#      of an order list, so they run in the opposite order: the area and its corner are set, a rectangle clears it, the ground is drawn
#      in the stage's colour with the middle of the area as its centre, a quad with a texture goes over it, and the normal drawing
#      settings come back.
# Entry: the area. Exit: the packet pointer moves on.
.section .text.CopyStageForSatanSlam, "ax", @progbits
.globl CopyStageForSatanSlam
CopyStageForSatanSlam:
    lui $v0, %hi(satan_turned_round)
    lw $v0, %lo(satan_turned_round)($v0)
    addiu $sp, $sp, -0x68
    sw $s3, 0x5C($sp)
    addu $s3, $a0, $zero
    sw $s2, 0x58($sp)
    ori $s2, $zero, 0x17
    sw $s0, 0x50($sp)
    ori $s0, $zero, 0x1C
    sw $ra, 0x60($sp)
    beq $v0, $zero, .L801B5450
     sw $s1, 0x54($sp)
    lui $a0, %hi(D_801E0838)
    lw $a0, %lo(D_801E0838)($a0)
    nop
    div $zero, $a0, $s2
    bne $s2, $zero, .L801B53D4
     nop
    break 7
.L801B53D4:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B53EC
     lui $at, 0x8000
    bne $a0, $at, .L801B53EC
     nop
    break 6
.L801B53EC:
    mflo $a0
    lui $v0, %hi(D_801E0840)
    lw $v0, %lo(D_801E0840)($v0)
    nop
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B540C
     nop
    break 7
.L801B540C:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B5424
     lui $at, 0x8000
    bne $v0, $at, .L801B5424
     nop
    break 6
.L801B5424:
    mflo $v0
    sh $zero, 0x14($sp)
    ori $v1, $zero, 0x400
    sh $v1, 0x10($sp)
    ori $v1, $zero, 0x800
    sh $v1, 0x12($sp)
    sw $a0, 0x2C($sp)
    subu $v0, $zero, $v0
    addiu $v0, $v0, -0x5
    j .L801B54E0
     sw $v0, 0x30($sp)
.L801B5450:
    lui $v1, %hi(D_801E0838)
    lw $v1, %lo(D_801E0838)($v1)
    nop
    div $zero, $v1, $s2
    bne $s2, $zero, .L801B546C
     nop
    break 7
.L801B546C:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B5484
     lui $at, 0x8000
    bne $v1, $at, .L801B5484
     nop
    break 6
.L801B5484:
    mflo $v1
    lui $a0, %hi(D_801E0840)
    lw $a0, %lo(D_801E0840)($a0)
    nop
    div $zero, $a0, $s0
    bne $s0, $zero, .L801B54A4
     nop
    break 7
.L801B54A4:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B54BC
     lui $at, 0x8000
    bne $a0, $at, .L801B54BC
     nop
    break 6
.L801B54BC:
    mflo $a0
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    ori $v0, $zero, 0x400
    sh $v0, 0x10($sp)
    subu $v1, $zero, $v1
    addiu $a0, $a0, -0x5
    sw $v1, 0x2C($sp)
    sw $a0, 0x30($sp)
.L801B54E0:
    addiu $a0, $sp, 0x10
    addiu $s1, $sp, 0x18
    addu $a1, $s1, $zero
    ori $v0, $zero, 0x200
    jal RotMatrix
     sw $v0, 0x34($sp)
    ori $v0, $zero, 0x1000
    div $zero, $v0, $s2
    bne $s2, $zero, .L801B550C
     nop
    break 7
.L801B550C:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B5524
     lui $at, 0x8000
    bne $v0, $at, .L801B5524
     nop
    break 6
.L801B5524:
    mflo $v1
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B5538
     nop
    break 7
.L801B5538:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B5550
     lui $at, 0x8000
    bne $v0, $at, .L801B5550
     nop
    break 6
.L801B5550:
    mflo $v0
    addu $a0, $s1, $zero
    addiu $a1, $sp, 0x38
    ori $s2, $zero, 0x1
    sw $s2, 0x3C($sp)
    sw $v1, 0x38($sp)
    jal ScaleMatrix
     sw $v0, 0x40($sp)
    lui $s0, %hi(satan_draw_settings)
    addiu $s0, $s0, %lo(satan_draw_settings)
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    addu $a0, $s0, $zero
    xori $v0, $v0, 0x1
    sll $a1, $v0, 6
    addu $a1, $a1, $v0
    sll $a1, $a1, 4
    subu $a1, $a1, $v0
    sll $a1, $a1, 2
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    lui $v0, %hi(battle_frames)
    addiu $v0, $v0, %lo(battle_frames)
    jal SetDrawEnv
     addu $a1, $a1, $v0
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addu $a1, $s0, $zero
    jal AddPrim
     addiu $a0, $a0, 0x4084
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $a1, %hi(satan_ground_cover)
    addiu $a1, $a1, %lo(satan_ground_cover)
    jal AddPrim
     addiu $a0, $a0, 0x4084
    addiu $a0, $sp, 0x48
    jal ReadGeomOffset
     addiu $a1, $sp, 0x4C
    lhu $v0, 0x4($s3)
    nop
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    srl $v0, $v0, 31
    addu $a0, $a0, $v0
    lhu $v0, 0x6($s3)
    sra $a0, $a0, 1
    sll $v0, $v0, 16
    sra $a1, $v0, 16
    srl $v0, $v0, 31
    addu $a1, $a1, $v0
    jal SetGeomOffset
     sra $a1, $a1, 1
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $v0, %hi(stage_ground_model)
    lw $v0, %lo(stage_ground_model)($v0)
    lui $a0, %hi(stage_colour_red)
    lbu $a0, %lo(stage_colour_red)($a0)
    lui $a1, %hi(stage_colour_green)
    lbu $a1, %lo(stage_colour_green)($a1)
    lui $v1, %hi(satan_packet_pointer)
    lw $v1, %lo(satan_packet_pointer)($v1)
    lui $a2, %hi(stage_colour_blue)
    lbu $a2, %lo(stage_colour_blue)($a2)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $at, %hi(D_1F800008)
    sw $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F800010)
    sw $s2, %lo(D_1F800010)($at)
    lui $at, %hi(D_1F80000C)
    sw $v1, %lo(D_1F80000C)($at)
    addiu $v0, $v0, 0x4084
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    jal SetFarColor
     nop
    lui $a0, 0x1F80
    jal DrawSatanSlamGround
     ori $a1, $zero, 0x200
    lw $a0, 0x48($sp)
    lw $a1, 0x4C($sp)
    lui $at, %hi(satan_packet_pointer)
    sw $v0, %lo(satan_packet_pointer)($at)
    jal SetGeomOffset
     nop
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $a1, %hi(satan_ground_clear)
    addiu $a1, $a1, %lo(satan_ground_clear)
    jal AddPrim
     addiu $a0, $a0, 0x4084
    lui $s0, %hi(satan_draw_area)
    addiu $s0, $s0, %lo(satan_draw_area)
    addu $a0, $s0, $zero
    jal SetDrawArea
     addu $a1, $s3, $zero
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addu $a1, $s0, $zero
    jal AddPrim
     addiu $a0, $a0, 0x4084
    lui $s0, %hi(satan_draw_offset)
    addiu $s0, $s0, %lo(satan_draw_offset)
    lhu $v0, 0x0($s3)
    lui $a1, %hi(satan_draw_corner)
    addiu $a1, $a1, %lo(satan_draw_corner)
    sh $v0, 0x0($a1)
    lhu $v0, 0x2($s3)
    nop
    lui $at, %hi(D_801C87AA)
    sh $v0, %lo(D_801C87AA)($at)
    jal SetDrawOffset
     addu $a0, $s0, $zero
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addu $a1, $s0, $zero
    jal AddPrim
     addiu $a0, $a0, 0x4084
    lw $ra, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop
