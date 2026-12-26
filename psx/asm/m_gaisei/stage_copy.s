# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_gaisei 801B1608 CopyStageForLandscaper
# WHAT IT DOES: Draws the stage's ground, seen from straight above the targets, into a piece of the texture memory.
# HOW: The commands go in front of an order list, so they run in the opposite order: the area and its corner are set, a rectangle clears it, the
#      ground is drawn with the middle of the area as its centre, a half clear quad goes over it, and the normal drawing settings come back.
# Entry: a place whose y is how far away the eye is, the area. Exit: the battle's packet pointer moves on.
.section .text.CopyStageForLandscaper, "ax", @progbits
.globl CopyStageForLandscaper
CopyStageForLandscaper:
    addiu $sp, $sp, -0x48
    sw $s2, 0x40($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x3C($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(landscaper_stage_turn)
    addiu $a0, $a0, %lo(landscaper_stage_turn)
    addiu $a1, $sp, 0x10
    sw $ra, 0x44($sp)
    jal RotMatrix
     sw $s0, 0x38($sp)
    lui $a1, %hi(landscaper_stage_scale)
    addiu $a1, $a1, %lo(landscaper_stage_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    lui $s0, %hi(landscaper_draw_environment)
    addiu $s0, $s0, %lo(landscaper_draw_environment)
    addu $a0, $s0, $zero
    lui $v1, %hi(landscaper_stage_center)
    lw $v1, %lo(landscaper_stage_center)($v1)
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    lui $a1, %hi(D_801D6EF8)
    lw $a1, %lo(D_801D6EF8)($a1)
    xori $v0, $v0, 0x1
    sw $a1, 0x28($sp)
    sll $a1, $v0, 6
    addu $a1, $a1, $v0
    sll $a1, $a1, 4
    subu $a1, $a1, $v0
    sll $a1, $a1, 2
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    lui $v0, %hi(battle_frames)
    addiu $v0, $v0, %lo(battle_frames)
    sw $v1, 0x24($sp)
    lh $v1, 0x2($s2)
    addu $a1, $a1, $v0
    jal SetDrawEnv
     sw $v1, 0x2C($sp)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addu $a1, $s0, $zero
    jal AddPrim
     addiu $a0, $a0, 0x4084
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $a1, %hi(landscaper_stage_overlay)
    addiu $a1, $a1, %lo(landscaper_stage_overlay)
    jal AddPrim
     addiu $a0, $a0, 0x4084
    addiu $a0, $sp, 0x30
    jal ReadGeomOffset
     addiu $a1, $sp, 0x34
    lhu $v0, 0x4($s1)
    nop
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    srl $v0, $v0, 31
    addu $a0, $a0, $v0
    lhu $v0, 0x6($s1)
    sra $a0, $a0, 1
    sll $v0, $v0, 16
    sra $a1, $v0, 16
    srl $v0, $v0, 31
    addu $a1, $a1, $v0
    jal SetGeomOffset
     sra $a1, $a1, 1
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(landscaper_stage_request)
    addiu $a0, $a0, %lo(landscaper_stage_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(stage_ground_model)
    lw $v0, %lo(stage_ground_model)($v0)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x4084
    jal DrawLandscaperGround
     sw $v0, 0x0($a0)
    lw $a0, 0x30($sp)
    lw $a1, 0x34($sp)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal SetGeomOffset
     nop
    lui $s0, %hi(landscaper_stage_clear)
    addiu $s0, $s0, %lo(landscaper_stage_clear)
    jal SetTile
     addu $a0, $s0, $zero
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addu $a1, $s0, $zero
    jal AddPrim
     addiu $a0, $a0, 0x4084
    lui $s0, %hi(landscaper_area_packet)
    addiu $s0, $s0, %lo(landscaper_area_packet)
    addu $a0, $s0, $zero
    jal SetDrawArea
     addu $a1, $s1, $zero
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addu $a1, $s0, $zero
    jal AddPrim
     addiu $a0, $a0, 0x4084
    lui $s0, %hi(landscaper_offset_packet)
    addiu $s0, $s0, %lo(landscaper_offset_packet)
    lhu $v0, 0x0($s1)
    lui $a1, %hi(landscaper_offset)
    addiu $a1, $a1, %lo(landscaper_offset)
    sh $v0, 0x0($a1)
    lhu $v0, 0x2($s1)
    nop
    lui $at, %hi(D_801BEEAE)
    sh $v0, %lo(D_801BEEAE)($at)
    jal SetDrawOffset
     addu $a0, $s0, $zero
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addu $a1, $s0, $zero
    jal AddPrim
     addiu $a0, $a0, 0x4084
    lw $ra, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine m_gaisei 801B181C ShowLandscaperStageCopy
# WHAT IT DOES: Shows the picture of the ground in the corner of the screen. Nothing in the program calls it.
# HOW: One textured quad of 96 by 128 points behind everything else.
# Entry: nothing. Exit: the battle's packet pointer moves on.
.section .text.ShowLandscaperStageCopy, "ax", @progbits
.globl ShowLandscaperStageCopy
ShowLandscaperStageCopy:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(battle_packet_pointer)
    lw $s0, %lo(battle_packet_pointer)($s0)
    sw $ra, 0x14($sp)
    jal SetPolyFT4
     addu $a0, $s0, $zero
    ori $v0, $zero, 0x80
    ori $v1, $zero, 0x60
    sb $v0, 0x4($s0)
    sb $v0, 0x5($s0)
    sb $v0, 0x6($s0)
    ori $v0, $zero, 0x80
    sh $v1, 0x10($s0)
    sh $v1, 0x20($s0)
    ori $v1, $zero, 0xC0
    sh $v0, 0x1A($s0)
    sh $v0, 0x22($s0)
    ori $v0, $zero, 0xFF
    sb $v0, 0x1D($s0)
    sb $v0, 0x25($s0)
    ori $v0, $zero, 0x10D
    sb $zero, 0xC($s0)
    sb $zero, 0xD($s0)
    sb $v1, 0x14($s0)
    sb $zero, 0x15($s0)
    sb $zero, 0x1C($s0)
    sb $v1, 0x24($s0)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addu $a1, $s0, $zero
    sh $zero, 0x8($s0)
    sh $zero, 0xA($s0)
    sh $zero, 0x12($s0)
    sh $zero, 0x18($s0)
    sh $v0, 0x16($s0)
    jal AddPrim
     addiu $a0, $a0, 0x4084
    addiu $s0, $s0, 0x28
    lui $at, %hi(battle_packet_pointer)
    sw $s0, %lo(battle_packet_pointer)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
