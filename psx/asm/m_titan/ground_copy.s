# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_titan 801B2D88 CopyTitanGroundTextures
# WHAT IT DOES: Draws the stage's ground, seen straight from above, into a piece of the texture memory.
# HOW: The scene's place is taken from the view's; when Titan is turned round, the other of the two matrices is used and the view is not negated.
#      The commands go in front of an order list, so they run in the opposite order: the corner and the area are set, a rectangle clears it, the
#      ground is drawn with the middle of the area as its centre, a half clear quad adds the picture to itself, and the normal drawing settings
#      come back.
# Entry: where to look from, the area. Exit: the packet pointer moves on.
.section .text.CopyTitanGroundTextures, "ax", @progbits
.globl CopyTitanGroundTextures
CopyTitanGroundTextures:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(D_801D35B6)
    lh $v0, %lo(D_801D35B6)($v0)
    addu $a2, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    bne $v0, $zero, .L801B2E04
     sw $s0, 0x18($sp)
    lui $a0, %hi(D_801D3828)
    addiu $a0, $a0, %lo(D_801D3828)
    lh $v0, 0x0($a2)
    lui $v1, %hi(D_801D3DA0)
    lw $v1, %lo(D_801D3DA0)($v1)
    subu $v0, $zero, $v0
    subu $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lh $v0, 0x4($a2)
    lui $v1, %hi(D_801D3DA8)
    lw $v1, %lo(D_801D3DA8)($v1)
    subu $v0, $zero, $v0
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D382C)
    sw $v0, %lo(D_801D382C)($at)
    lh $v0, 0x2($a2)
    nop
    lui $at, %hi(D_801D3830)
    sw $v0, %lo(D_801D3830)($at)
    j .L801B2E4C
     addiu $s2, $a0, -0x14
.L801B2E04:
    lh $v0, 0x0($a2)
    lui $v1, %hi(D_801D3DA0)
    lw $v1, %lo(D_801D3DA0)($v1)
    lui $a0, %hi(D_801D3848)
    addiu $a0, $a0, %lo(D_801D3848)
    subu $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lh $v0, 0x4($a2)
    lui $v1, %hi(D_801D3DA8)
    lw $v1, %lo(D_801D3DA8)($v1)
    nop
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D384C)
    sw $v0, %lo(D_801D384C)($at)
    lh $v0, 0x2($a2)
    addiu $s2, $a0, -0x14
    lui $at, %hi(D_801D3850)
    sw $v0, %lo(D_801D3850)($at)
.L801B2E4C:
    lui $s0, %hi(titan_copy_drawing)
    addiu $s0, $s0, %lo(titan_copy_drawing)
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
    lui $a1, %hi(titan_brightening_quad)
    addiu $a1, $a1, %lo(titan_brightening_quad)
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
    lui $a0, %hi(titan_stage_request)
    addiu $a0, $a0, %lo(titan_stage_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(stage_ground_model)
    lw $v0, %lo(stage_ground_model)($v0)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x4084
    jal DrawTitanMesh
     sw $v0, 0x0($a0)
    lw $a0, 0x10($sp)
    lw $a1, 0x14($sp)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal SetGeomOffset
     nop
    lui $v0, %hi(D_801D3888)
    addiu $v0, $v0, %lo(D_801D3888)
    lhu $v1, 0x4($s1)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addiu $a1, $v0, -0xC
    sh $v1, 0x0($v0)
    lhu $v0, 0x6($s1)
    nop
    lui $at, %hi(D_801D388A)
    sh $v0, %lo(D_801D388A)($at)
    jal AddPrim
     addiu $a0, $a0, 0x4084
    lui $s0, %hi(titan_area_packet)
    addiu $s0, $s0, %lo(titan_area_packet)
    addu $a0, $s0, $zero
    jal SetDrawArea
     addu $a1, $s1, $zero
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addu $a1, $s0, $zero
    jal AddPrim
     addiu $a0, $a0, 0x4084
    lui $s0, %hi(titan_offset_packet)
    addiu $s0, $s0, %lo(titan_offset_packet)
    lhu $v0, 0x0($s1)
    lui $a1, %hi(titan_copy_offset)
    addiu $a1, $a1, %lo(titan_copy_offset)
    sh $v0, 0x0($a1)
    lhu $v0, 0x2($s1)
    nop
    lui $at, %hi(D_801D3A62)
    sh $v0, %lo(D_801D3A62)($at)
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

# @routine m_titan 801B3014 ShowTitanGroundCopy
# WHAT IT DOES: Shows the copy of the ground in the upper left corner of the screen, 96 wide and 128 high. Nothing is known to reach it.
# HOW: Draws one quad behind all else, with the copy for its texture.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.ShowTitanGroundCopy, "ax", @progbits
.globl ShowTitanGroundCopy
ShowTitanGroundCopy:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    lui $s0, %hi(battle_packet_pointer)
    lw $s0, %lo(battle_packet_pointer)($s0)
    sw $s1, 0x14($sp)
    lui $s1, %hi(current_effect_task)
    lh $s1, %lo(current_effect_task)($s1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    addu $a0, $s0, $zero
    sll $s1, $s1, 5
    jal SetPolyFT4
     addu $s1, $s1, $v0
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
    ori $v0, $zero, 0x10C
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
    lhu $v0, 0x2($s1)
    addiu $s0, $s0, 0x28
    lui $at, %hi(battle_packet_pointer)
    sw $s0, %lo(battle_packet_pointer)($at)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
