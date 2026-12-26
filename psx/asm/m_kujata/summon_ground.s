# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kujata 801B3878 DrawKjataGroundPicture
# WHAT IT DOES: Draws the stage's ground as seen through a matrix, and what lies under the summon, into a piece of the
#               texture memory.
# HOW: The commands go in front of an order list, so they run in the opposite order: the area and its corner are set, a
#      rectangle clears it, the stage's ground is drawn, over it a model and a disc of sixteen triangles at the summon's
#      place, and the normal drawing settings come back.
# Entry: the matrix, the area. Exit: the packet pointer moves on.
.section .text.DrawKjataGroundPicture, "ax", @progbits
.globl DrawKjataGroundPicture
DrawKjataGroundPicture:
    addiu $sp, $sp, -0x90
    sw $s7, 0x84($sp)
    addu $s7, $a0, $zero
    sw $s5, 0x7C($sp)
    addu $s5, $a1, $zero
    sw $s0, 0x68($sp)
    lui $s0, %hi(picture_end_commands)
    addiu $s0, $s0, %lo(picture_end_commands)
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    addu $a0, $s0, $zero
    sw $ra, 0x88($sp)
    sw $s6, 0x80($sp)
    sw $s4, 0x78($sp)
    sw $s3, 0x74($sp)
    sw $s2, 0x70($sp)
    sw $s1, 0x6C($sp)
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
    addiu $a0, $sp, 0x58
    jal ReadGeomOffset
     addiu $a1, $sp, 0x5C
    lhu $v0, 0x4($s5)
    nop
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    srl $v0, $v0, 31
    addu $a0, $a0, $v0
    lhu $v0, 0x6($s5)
    sra $a0, $a0, 1
    sll $v0, $v0, 16
    sra $a1, $v0, 16
    srl $v0, $v0, 31
    addu $a1, $a1, $v0
    jal SetGeomOffset
     sra $a1, $a1, 1
    lui $v0, %hi(D_801EFCAA)
    lh $v0, %lo(D_801EFCAA)($v0)
    nop
    bne $v0, $zero, .L801B3968
     nop
    lui $v0, %hi(D_801EFCA4)
    lw $v0, %lo(D_801EFCA4)($v0)
    j .L801B3978
     addiu $v0, $v0, -0x1388
.L801B3968:
    lui $v0, %hi(D_801EFCA4)
    lw $v0, %lo(D_801EFCA4)($v0)
    nop
    addiu $v0, $v0, 0x1388
.L801B3978:
    lui $at, %hi(D_801EFD58)
    sw $v0, %lo(D_801EFD58)($at)
    addu $a0, $s7, $zero
    lui $a1, %hi(picture_summon_place)
    addiu $a1, $a1, %lo(picture_summon_place)
    jal CompMatrix
     addiu $a2, $sp, 0x20
    jal SetRotMatrix
     addiu $a0, $sp, 0x20
    jal SetTransMatrix
     addiu $a0, $sp, 0x20
    addu $s4, $zero, $zero
    addiu $s6, $zero, -0xC81
    lui $s1, %hi(battle_packet_pointer)
    lw $s1, %lo(battle_packet_pointer)($s1)
    ori $s3, $zero, 0x100
    sh $zero, 0x44($sp)
    sh $zero, 0x40($sp)
    sh $zero, 0x42($sp)
    sh $zero, 0x52($sp)
    sh $zero, 0x4A($sp)
    addiu $s2, $s1, 0x16
    sll $s0, $s4, 8
.L801B39D4:
    jal rsin
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 5
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal rcos
     sh $v1, 0x48($sp)
    addu $a0, $s3, $zero
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 5
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal rsin
     sh $v1, 0x4C($sp)
    addu $a0, $s3, $zero
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 5
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal rcos
     sh $v1, 0x50($sp)
    addiu $a0, $sp, 0x40
    addiu $a1, $sp, 0x48
    addiu $a2, $sp, 0x50
    addiu $a3, $s1, 0x8
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 5
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    addiu $v0, $s1, 0x10
    sh $v1, 0x54($sp)
    sw $v0, 0x10($sp)
    addiu $v0, $s1, 0x18
    sw $v0, 0x14($sp)
    addiu $v0, $sp, 0x60
    sw $v0, 0x18($sp)
    addiu $v0, $sp, 0x64
    jal RotTransPers3
     sw $v0, 0x1C($sp)
    addu $a1, $s1, $zero
    lui $v0, 0x700
    sw $v0, 0x0($s1)
    lui $v0, 0x2600
    sw $v0, -0x12($s2)
    ori $v0, $zero, 0x130
    sh $s6, 0x6($s2)
    sh $s6, -0x2($s2)
    sh $s6, -0xA($s2)
    sh $v0, 0x0($s2)
    addiu $s2, $s2, 0x20
    addiu $s1, $s1, 0x20
    addiu $s3, $s3, 0x100
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addiu $s4, $s4, 0x1
    jal AddPrim
     addiu $a0, $a0, 0x4084
    slti $v0, $s4, 0x10
    bne $v0, $zero, .L801B39D4
     sll $s0, $s4, 8
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    ori $a1, $zero, 0x20
    lui $at, %hi(battle_packet_pointer)
    sw $s1, %lo(battle_packet_pointer)($at)
    jal ChangeTexturePage
     addiu $a0, $a0, 0x4084
    lui $a0, %hi(picture_model_request)
    addiu $a0, $a0, %lo(picture_model_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectMesh
     addiu $a1, $a1, 0x4084
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    ori $a1, $zero, 0x40
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal ChangeTexturePage
     addiu $a0, $a0, 0x4084
    jal SetRotMatrix
     addu $a0, $s7, $zero
    jal SetTransMatrix
     addu $a0, $s7, $zero
    lui $a0, %hi(picture_ground_request)
    addiu $a0, $a0, %lo(picture_ground_request)
    addu $a2, $zero, $zero
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(stage_ground_model)
    lw $v0, %lo(stage_ground_model)($v0)
    addiu $a1, $a1, 0x4084
    jal DrawEffectMesh
     sw $v0, 0x0($a0)
    lw $a0, 0x58($sp)
    lw $a1, 0x5C($sp)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal SetGeomOffset
     nop
    lui $v0, %hi(D_801EFD38)
    addiu $v0, $v0, %lo(D_801EFD38)
    lhu $v1, 0x4($s5)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addiu $a1, $v0, -0xC
    sh $v1, 0x0($v0)
    lhu $v0, 0x6($s5)
    nop
    lui $at, %hi(D_801EFD3A)
    sh $v0, %lo(D_801EFD3A)($at)
    jal AddPrim
     addiu $a0, $a0, 0x4084
    lui $s0, %hi(picture_area_command)
    addiu $s0, $s0, %lo(picture_area_command)
    addu $a0, $s0, $zero
    jal SetDrawArea
     addu $a1, $s5, $zero
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addu $a1, $s0, $zero
    jal AddPrim
     addiu $a0, $a0, 0x4084
    lui $s0, %hi(picture_corner_command)
    addiu $s0, $s0, %lo(picture_corner_command)
    lhu $v0, 0x0($s5)
    lui $a1, %hi(picture_corner)
    addiu $a1, $a1, %lo(picture_corner)
    sh $v0, 0x0($a1)
    lhu $v0, 0x2($s5)
    nop
    lui $at, %hi(D_801F04AE)
    sh $v0, %lo(D_801F04AE)($at)
    jal SetDrawOffset
     addu $a0, $s0, $zero
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addu $a1, $s0, $zero
    jal AddPrim
     addiu $a0, $a0, 0x4084
    lw $ra, 0x88($sp)
    lw $s7, 0x84($sp)
    lw $s6, 0x80($sp)
    lw $s5, 0x7C($sp)
    lw $s4, 0x78($sp)
    lw $s3, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop
