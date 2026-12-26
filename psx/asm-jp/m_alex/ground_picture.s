# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_alex 801B1BE4 TakeAlexanderGroundPictures
# WHAT IT DOES: Draws the stage's ground as seen through a matrix into a piece of the texture memory.
# HOW: The commands go in front of an order list, so they run in the opposite order: the area and its corner are set, a
#      rectangle clears it, the ground is drawn with the middle of the area as its centre and in the stage's fading
#      colour, a quad goes over it, and the normal drawing settings come back.
# Entry: the matrix, the area. Exit: the packet pointer moves on.
.section .text.TakeAlexanderGroundPictures, "ax", @progbits
.globl TakeAlexanderGroundPictures
TakeAlexanderGroundPictures:
    addiu $sp, $sp, -0x28
    sw $s2, 0x20($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    sw $s0, 0x18($sp)
    lui $s0, %hi(ground_picture_restore)
    addiu $s0, $s0, %lo(ground_picture_restore)
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    addu $a0, $s0, $zero
    sw $ra, 0x24($sp)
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
    lui $v1, %hi(D_801EDB88)
    addiu $v1, $v1, %lo(D_801EDB88)
    lhu $v0, 0x4($s1)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addiu $a1, $v1, -0x10
    lui $at, %hi(D_801EDB98)
    sh $v0, %lo(D_801EDB98)($at)
    sh $v0, 0x0($v1)
    lhu $v0, 0x6($s1)
    nop
    lui $at, %hi(D_801EDB9A)
    sh $v0, %lo(D_801EDB9A)($at)
    lui $at, %hi(D_801EDB92)
    sh $v0, %lo(D_801EDB92)($at)
    jal AddPrim
     addiu $a0, $a0, 0x4084
    addiu $a0, $sp, 0x10
    jal ReadGeomOffset
     addiu $a1, $sp, 0x14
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
     addu $a0, $s2, $zero
    jal SetTransMatrix
     addu $a0, $s2, $zero
    lui $a0, %hi(stage_colour_red)
    lbu $a0, %lo(stage_colour_red)($a0)
    lui $a1, %hi(stage_colour_green)
    lbu $a1, %lo(stage_colour_green)($a1)
    lui $a2, %hi(stage_colour_blue)
    lbu $a2, %lo(stage_colour_blue)($a2)
    lui $v0, %hi(stage_ground_model)
    lw $v0, %lo(stage_ground_model)($v0)
    lui $s0, %hi(ground_picture_request)
    addiu $s0, $s0, %lo(ground_picture_request)
    jal SetFarColor
     sw $v0, 0x0($s0)
    addu $a0, $s0, $zero
    addu $a2, $zero, $zero
    lui $v0, %hi(stage_fade_level)
    lhu $v0, %lo(stage_fade_level)($v0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $at, %hi(D_801EDB62)
    sh $v0, %lo(D_801EDB62)($at)
    jal DrawEffectMesh
     addiu $a1, $a1, 0x4084
    lw $a0, 0x10($sp)
    lw $a1, 0x14($sp)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal SetGeomOffset
     nop
    lui $v0, %hi(D_801EDB74)
    addiu $v0, $v0, %lo(D_801EDB74)
    lhu $v1, 0x4($s1)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addiu $a1, $v0, -0xC
    sh $v1, 0x0($v0)
    lhu $v0, 0x6($s1)
    nop
    lui $at, %hi(D_801EDB76)
    sh $v0, %lo(D_801EDB76)($at)
    jal AddPrim
     addiu $a0, $a0, 0x4084
    lui $s0, %hi(ground_picture_clip)
    addiu $s0, $s0, %lo(ground_picture_clip)
    addu $a0, $s0, $zero
    jal SetDrawArea
     addu $a1, $s1, $zero
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addu $a1, $s0, $zero
    jal AddPrim
     addiu $a0, $a0, 0x4084
    lui $s0, %hi(ground_picture_offset)
    addiu $s0, $s0, %lo(ground_picture_offset)
    lhu $v0, 0x0($s1)
    lui $a1, %hi(ground_picture_corner)
    addiu $a1, $a1, %lo(ground_picture_corner)
    sh $v0, 0x0($a1)
    lhu $v0, 0x2($s1)
    nop
    lui $at, %hi(D_801EE22E)
    sh $v0, %lo(D_801EE22E)($at)
    jal SetDrawOffset
     addu $a0, $s0, $zero
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addu $a1, $s0, $zero
    jal AddPrim
     addiu $a0, $a0, 0x4084
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_alex 801B2F38 PhotographAlexanderGround
# WHAT IT DOES: Makes the picture of the ground at the place where the summon stands.
# HOW: Looks straight down on it. When the summon is turned round, the picture's place along z is
#      not negated.
# Entry: nothing. Exit: nothing.
.section .text.PhotographAlexanderGround, "ax", @progbits
.globl PhotographAlexanderGround
PhotographAlexanderGround:
    lui $v0, %hi(summon_space)
    lhu $v0, %lo(summon_space)($v0)
    lui $v1, %hi(D_801EDB52)
    lh $v1, %lo(D_801EDB52)($v1)
    addiu $sp, $sp, -0x38
    sw $ra, 0x30($sp)
    lui $at, %hi(D_801EDE3C)
    sh $v0, %lo(D_801EDE3C)($at)
    lui $at, %hi(ground_picture_place)
    sh $v0, %lo(ground_picture_place)($at)
    beq $v1, $zero, .L801B2F78
     nop
    lui $v0, %hi(D_801EDB4C)
    lw $v0, %lo(D_801EDB4C)($v0)
    j .L801B2F88
     nop
.L801B2F78:
    lui $v0, %hi(D_801EDB4C)
    lw $v0, %lo(D_801EDB4C)($v0)
    nop
    subu $v0, $zero, $v0
.L801B2F88:
    lui $at, %hi(D_801EDE48)
    sw $v0, %lo(D_801EDE48)($at)
    lui $a0, %hi(ground_picture_view)
    addiu $a0, $a0, %lo(ground_picture_view)
    lui $a1, %hi(ground_picture_place)
    addiu $a1, $a1, %lo(ground_picture_place)
    jal CompMatrix
     addiu $a2, $sp, 0x10
    lui $a1, %hi(ground_picture_area)
    addiu $a1, $a1, %lo(ground_picture_area)
    jal TakeAlexanderGroundPictures
     addiu $a0, $sp, 0x10
    lw $ra, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
