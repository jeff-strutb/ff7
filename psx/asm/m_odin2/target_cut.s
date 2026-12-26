# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_odin2 801B29C8 DrawOdinSwordTargetBody
# WHAT IT DOES: Draws the body of an actor.
# HOW: Part by part, each with its own matrix and flags and with the palette and the texture scroll of the actor.
# Entry: the actor, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets.
# Exit: the place behind the last packet.
.section .text.DrawOdinSwordTargetBody, "ax", @progbits
.globl DrawOdinSwordTargetBody
DrawOdinSwordTargetBody:
    addiu $sp, $sp, -0x50
    sw $s7, 0x44($sp)
    addu $s7, $a1, $zero
    sw $fp, 0x48($sp)
    addu $fp, $a2, $zero
    sw $s5, 0x3C($sp)
    addu $s5, $a3, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(battleModels)
    addiu $v1, $v1, %lo(battleModels)
    sw $s2, 0x30($sp)
    addu $s2, $v0, $v1
    sw $ra, 0x4C($sp)
    sw $s6, 0x40($sp)
    sw $s4, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    lh $v0, 0x10($s2)
    nop
    blez $v0, .L801B2AE8
     addu $s3, $zero, $zero
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $s6, $v0, 2
    ori $s4, $zero, 0x174
    addu $s1, $s2, $zero
.L801B2A54:
    lw $v0, 0x78($s1)
    nop
    beq $v0, $zero, .L801B2AD0
     nop
    addu $s0, $s2, $s4
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x10
    lw $v0, 0x78($s1)
    addu $a1, $s7, $zero
    sw $v0, 0x10($sp)
    addu $v0, $s2, $s3
    lbu $v0, 0x3F($v0)
    addu $a2, $fp, $zero
    ori $v0, $v0, 0x90
    sw $v0, 0x14($sp)
    lui $at, %hi(actor_texture_scrolls)
    addiu $at, $at, %lo(actor_texture_scrolls)
    addu $at, $at, $s6
    lhu $v1, 0x0($at)
    ori $v0, $zero, 0x20
    sh $zero, 0x1A($sp)
    sh $v0, 0x1C($sp)
    sh $v1, 0x18($sp)
    lhu $v0, 0x16($s2)
    addu $a3, $s5, $zero
    jal DrawOdinSwordAfterimageModel
     sh $v0, 0x1E($sp)
    addu $s5, $v0, $zero
.L801B2AD0:
    addiu $s4, $s4, 0x34
    lh $v0, 0x10($s2)
    addiu $s3, $s3, 0x1
    slt $v0, $s3, $v0
    bne $v0, $zero, .L801B2A54
     addiu $s1, $s1, 0x4
.L801B2AE8:
    addu $v0, $s5, $zero
    lw $ra, 0x4C($sp)
    lw $fp, 0x48($sp)
    lw $s7, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_odin2 801B2B20 DrawOdinSwordTargetPicture
# WHAT IT DOES: Draws an actor into a square of the video RAM instead of the screen.
# HOW: An order table of its own holds a tile that clears the square, the commands that send all drawing there, the actor, and last the drawing
#      settings of the present picture, so that the battle goes on as before. While the actor is drawn, the middle of its body is brought to the
#      middle of the square. The table is put behind all else the picture has.
# Entry: the actor, the square, where to store the middle. Exit: the middle on the screen, with its depth.
.section .text.DrawOdinSwordTargetPicture, "ax", @progbits
.globl DrawOdinSwordTargetPicture
DrawOdinSwordTargetPicture:
    addiu $sp, $sp, -0x40
    sw $s5, 0x34($sp)
    addu $s5, $a0, $zero
    sw $s1, 0x24($sp)
    addu $s1, $a1, $zero
    sw $s3, 0x2C($sp)
    addu $s3, $a2, $zero
    sw $s4, 0x30($sp)
    lui $s4, %hi(odin_sword_picture_order)
    addiu $s4, $s4, %lo(odin_sword_picture_order)
    addu $a0, $s4, $zero
    ori $a1, $zero, 0x1000
    sw $ra, 0x38($sp)
    sw $s2, 0x28($sp)
    jal ClearOTagR
     sw $s0, 0x20($sp)
    addiu $s2, $s4, 0x3FF8
    addu $a0, $s2, $zero
    lhu $v0, 0x4($s1)
    lui $a1, %hi(D_801F1CE8)
    addiu $a1, $a1, %lo(D_801F1CE8)
    sh $v0, 0x0($a1)
    lhu $v0, 0x6($s1)
    nop
    lui $at, %hi(D_801F1CEA)
    sh $v0, %lo(D_801F1CEA)($at)
    jal AddPrim
     addiu $a1, $a1, -0xC
    lui $s0, %hi(odin_sword_area_command)
    addiu $s0, $s0, %lo(odin_sword_area_command)
    addu $a0, $s0, $zero
    jal SetDrawArea
     addu $a1, $s1, $zero
    addu $a0, $s2, $zero
    jal AddPrim
     addu $a1, $s0, $zero
    lui $s0, %hi(odin_sword_offset_command)
    addiu $s0, $s0, %lo(odin_sword_offset_command)
    lhu $v0, 0x0($s1)
    lui $a1, %hi(odin_sword_picture_offset)
    addiu $a1, $a1, %lo(odin_sword_picture_offset)
    sh $v0, 0x0($a1)
    lhu $v0, 0x2($s1)
    nop
    lui $at, %hi(D_801F5E22)
    sh $v0, %lo(D_801F5E22)($at)
    jal SetDrawOffset
     addu $a0, $s0, $zero
    addu $a0, $s2, $zero
    jal AddPrim
     addu $a1, $s0, $zero
    addiu $a0, $sp, 0x10
    jal ReadGeomOffset
     addiu $a1, $sp, 0x14
    sll $v0, $s5, 1
    addu $v0, $v0, $s5
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $s5
    sll $s0, $s0, 2
    lui $v0, %hi(actor_part_nodes)
    addiu $v0, $v0, %lo(actor_part_nodes)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    addu $s0, $s0, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $s0, $s0, $v0
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(odin_sword_zero_point)
    addiu $a0, $a0, %lo(odin_sword_zero_point)
    addu $a1, $s3, $zero
    addiu $a2, $sp, 0x18
    jal RotTransPers
     addiu $a3, $sp, 0x1C
    sh $v0, 0x4($s3)
    lhu $v0, 0x4($s1)
    lh $a0, 0x0($s3)
    lh $a1, 0x2($s3)
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    lw $v0, 0x10($sp)
    sra $v1, $v1, 1
    subu $a0, $a0, $v0
    lhu $v0, 0x6($s1)
    subu $a0, $v1, $a0
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    lw $v0, 0x14($sp)
    sra $v1, $v1, 1
    subu $a1, $a1, $v0
    jal SetGeomOffset
     subu $a1, $v1, $a1
    addu $a0, $s5, $zero
    addu $a1, $s4, $zero
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawOdinSwordTargetBody
     ori $a2, $zero, 0xC
    lw $a0, 0x10($sp)
    lw $a1, 0x14($sp)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal SetGeomOffset
     nop
    lui $s0, %hi(odin_sword_settings_command)
    addiu $s0, $s0, %lo(odin_sword_settings_command)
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
    addiu $a0, $s4, 0x4
    jal AddPrim
     addu $a1, $s0, $zero
    addiu $a1, $s4, 0x3FFC
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addu $a2, $s4, $zero
    jal AddPrims
     addiu $a0, $a0, 0x4084
    lw $ra, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_odin2 801B2D88 InitOdinSwordCutHalves
# WHAT IT DOES: Prepares the two halves of a target's picture.
# HOW: There are two sets of quads, as one of them is still being drawn. The upper half of a set ends and the lower one begins at a line through
#      the middle, which can be tilted; the picture is cut at the same line. The corners on the screen are kept apart, to move the halves later.
# Entry: the middle of the target on the screen, the slope of the cut, 0x1000 is one to one. Exit: the quads and the corners.
.section .text.InitOdinSwordCutHalves, "ax", @progbits
.globl InitOdinSwordCutHalves
InitOdinSwordCutHalves:
    addu $t2, $a0, $zero
    lui $t6, 0x900
    lui $t3, 0x2C80
    ori $t3, $t3, 0x8080
    ori $t5, $zero, 0x12C
    lui $t4, %hi(D_801F7288)
    addiu $t4, $t4, %lo(D_801F7288)
    addiu $a3, $t4, -0x4
    addu $t1, $a3, $zero
    addu $a2, $zero, $zero
.L801B2DB0:
    addu $a0, $zero, $zero
    ori $t0, $zero, 0xFF
    addu $v1, $a2, $zero
.L801B2DBC:
    addu $v0, $v1, $t4
    lui $at, %hi(odin_sword_half_quads)
    addiu $at, $at, %lo(odin_sword_half_quads)
    addu $at, $at, $v1
    sw $t6, 0x0($at)
    sw $t3, 0x0($v0)
    addu $v0, $t1, $v1
    lui $at, %hi(D_801F729A)
    addiu $at, $at, %lo(D_801F729A)
    addu $at, $at, $v1
    sh $t5, 0x0($at)
    sb $zero, 0x1C($v0)
    lui $at, %hi(D_801F7290)
    addiu $at, $at, %lo(D_801F7290)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    sb $t0, 0x24($v0)
    lui $at, %hi(D_801F7298)
    addiu $at, $at, %lo(D_801F7298)
    addu $at, $at, $v1
    sb $t0, 0x0($at)
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x2
    bne $v0, $zero, .L801B2DBC
     addiu $v1, $v1, 0x28
    sll $v1, $a1, 7
    subu $v0, $zero, $v1
    sra $t0, $v0, 12
    addiu $a0, $t0, -0x80
    subu $v1, $v1, $a1
    sra $v1, $v1, 12
    addiu $v0, $v1, -0x80
    sb $zero, 0x15($a3)
    lui $at, %hi(D_801F7291)
    addiu $at, $at, %lo(D_801F7291)
    addu $at, $at, $a2
    sb $zero, 0x0($at)
    sb $a0, 0x35($a3)
    lui $at, %hi(D_801F72A1)
    addiu $at, $at, %lo(D_801F72A1)
    addu $at, $at, $a2
    sb $a0, 0x0($at)
    sb $v0, 0x3D($a3)
    lui $at, %hi(D_801F72A9)
    addiu $at, $at, %lo(D_801F72A9)
    addu $at, $at, $a2
    sb $v0, 0x0($at)
    ori $v0, $zero, 0xFF
    sb $v0, 0x4D($a3)
    lui $at, %hi(D_801F72C9)
    addiu $at, $at, %lo(D_801F72C9)
    addu $at, $at, $a2
    sb $v0, 0x0($at)
    addiu $a2, $a2, 0x50
    slti $v0, $a2, 0xA0
    bne $v0, $zero, .L801B2DB0
     addiu $a3, $a3, 0x50
    lhu $v0, 0x0($t2)
    nop
    addiu $v0, $v0, -0x80
    lui $at, %hi(D_801F733C)
    sh $v0, %lo(D_801F733C)($at)
    lui $at, %hi(D_801F7334)
    sh $v0, %lo(D_801F7334)($at)
    lui $at, %hi(D_801F732C)
    sh $v0, %lo(D_801F732C)($at)
    lui $at, %hi(odin_sword_half_corners)
    sh $v0, %lo(odin_sword_half_corners)($at)
    lhu $v0, 0x0($t2)
    nop
    addiu $v0, $v0, 0x7F
    lui $at, %hi(D_801F7340)
    sh $v0, %lo(D_801F7340)($at)
    lui $at, %hi(D_801F7338)
    sh $v0, %lo(D_801F7338)($at)
    lui $at, %hi(D_801F7330)
    sh $v0, %lo(D_801F7330)($at)
    lui $at, %hi(D_801F7328)
    sh $v0, %lo(D_801F7328)($at)
    lhu $v0, 0x2($t2)
    nop
    addiu $v0, $v0, -0x80
    lui $at, %hi(D_801F732A)
    sh $v0, %lo(D_801F732A)($at)
    lui $at, %hi(D_801F7326)
    sh $v0, %lo(D_801F7326)($at)
    lhu $v0, 0x2($t2)
    nop
    addu $v0, $v0, $t0
    lui $at, %hi(D_801F7336)
    sh $v0, %lo(D_801F7336)($at)
    lui $at, %hi(D_801F732E)
    sh $v0, %lo(D_801F732E)($at)
    lhu $v0, 0x2($t2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_801F733A)
    sh $v0, %lo(D_801F733A)($at)
    lui $at, %hi(D_801F7332)
    sh $v0, %lo(D_801F7332)($at)
    lhu $v0, 0x2($t2)
    nop
    addiu $v0, $v0, 0x7F
    lui $at, %hi(D_801F7342)
    sh $v0, %lo(D_801F7342)($at)
    lui $at, %hi(D_801F733E)
    sh $v0, %lo(D_801F733E)($at)
    jr $ra
     nop

# @routine m_odin2 801B2F70 MoveOdinSwordCutHalf
# WHAT IT DOES: Moves one half of a target's picture along the cut.
# HOW: The offset goes to the side, and the offset times the slope down. With a slope below 0 the offset is turned round.
# Entry: the offset, the slope of the cut, the set of quads, the half. Exit: the corners of the quad.
.section .text.MoveOdinSwordCutHalf, "ax", @progbits
.globl MoveOdinSwordCutHalf
MoveOdinSwordCutHalf:
    addu $t0, $a0, $zero
    addu $t1, $a1, $zero
    bgez $t1, .L801B2F84
     addu $v1, $a2, $zero
    subu $t0, $zero, $t0
.L801B2F84:
    sll $a2, $a3, 4
    sll $a0, $a3, 2
    addu $a0, $a0, $a3
    sll $a0, $a0, 3
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $a0, $a0, $v0
    lui $v1, %hi(odin_sword_half_quads)
    addiu $v1, $v1, %lo(odin_sword_half_quads)
    mult $t1, $t0
    lui $at, %hi(odin_sword_half_corners)
    addiu $at, $at, %lo(odin_sword_half_corners)
    addu $at, $at, $a2
    lhu $a1, 0x0($at)
    addu $v1, $a0, $v1
    addu $a1, $a1, $t0
    sh $a1, 0x18($v1)
    lui $at, %hi(D_801F728C)
    addiu $at, $at, %lo(D_801F728C)
    addu $at, $at, $a0
    sh $a1, 0x0($at)
    lui $at, %hi(D_801F7328)
    addiu $at, $at, %lo(D_801F7328)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    nop
    addu $v0, $v0, $t0
    sh $v0, 0x20($v1)
    lui $at, %hi(D_801F7294)
    addiu $at, $at, %lo(D_801F7294)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_801F7326)
    addiu $at, $at, %lo(D_801F7326)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    mflo $v1
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    lui $at, %hi(D_801F728E)
    addiu $at, $at, %lo(D_801F728E)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_801F732A)
    addiu $at, $at, %lo(D_801F732A)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_801F7296)
    addiu $at, $at, %lo(D_801F7296)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_801F732E)
    addiu $at, $at, %lo(D_801F732E)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_801F729E)
    addiu $at, $at, %lo(D_801F729E)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_801F7332)
    addiu $at, $at, %lo(D_801F7332)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_801F72A6)
    addiu $at, $at, %lo(D_801F72A6)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    jr $ra
     nop

# @routine m_odin2 801B30B4 DrawOdinSwordCutTarget
# WHAT IT DOES: A task that cuts one target in two, in nine frames.
# HOW: In the first frame the target is drawn into the video RAM, gets its old display flags back and the screen goes white. Then the two halves
#      of its picture slide apart, a little slower in every frame. A colour is counted down in the last two frames, but nothing here uses it.
# Entry: nothing; the running task has the target in state and counts the frames. Exit: nothing.
.section .text.DrawOdinSwordCutTarget, "ax", @progbits
.globl DrawOdinSwordCutTarget
DrawOdinSwordCutTarget:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    bne $v1, $zero, .L801B31C8
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B33A0
     nop
    lui $a1, %hi(odin_sword_picture_area)
    addiu $a1, $a1, %lo(odin_sword_picture_area)
    addiu $s0, $s1, 0x4
    lh $a0, 0x0($s1)
    jal DrawOdinSwordTargetPicture
     addu $a2, $s0, $zero
    lh $a0, 0x0($s1)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    lui $at, %hi(odin_sword_kept_flags)
    addiu $at, $at, %lo(odin_sword_kept_flags)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    sll $v0, $v0, 2
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lbu $a0, 0x0($s1)
    jal EndActorSpecialLook
     nop
    addu $a0, $s0, $zero
    lui $at, %hi(odin_sword_cut_slope)
    sw $zero, %lo(odin_sword_cut_slope)($at)
    jal InitOdinSwordCutHalves
     addu $a1, $zero, $zero
    lui $a1, 0x2C80
    ori $a1, $a1, 0x8080
    lui $v1, 0x40
    ori $v1, $v1, 0x4040
    ori $v0, $zero, 0x8
    lui $at, %hi(odin_sword_first_half_shift)
    sw $zero, %lo(odin_sword_first_half_shift)($at)
    lui $at, %hi(odin_sword_second_half_shift)
    sw $zero, %lo(odin_sword_second_half_shift)($at)
    lui $at, %hi(odin_sword_half_speed)
    sw $v0, %lo(odin_sword_half_speed)($at)
    lui $at, %hi(odin_sword_half_colour)
    sw $a1, %lo(odin_sword_half_colour)($at)
    lui $at, %hi(odin_sword_half_colour_step)
    sw $v1, %lo(odin_sword_half_colour_step)($at)
    jal FadeScreenToWhite
     ori $a0, $zero, 0x1
    j .L801B33A0
     nop
.L801B31C8:
    blez $v1, .L801B33A0
     addiu $v1, $v1, -0x1
    slti $v0, $v1, 0x6
    beq $v0, $zero, .L801B324C
     nop
    bne $v1, $zero, .L801B31EC
     nop
    jal FadeScreenFromWhite
     ori $a0, $zero, 0x3
.L801B31EC:
    lui $a1, %hi(odin_sword_cut_slope)
    lw $a1, %lo(odin_sword_cut_slope)($a1)
    lui $a0, %hi(odin_sword_first_half_shift)
    lw $a0, %lo(odin_sword_first_half_shift)($a0)
    lui $v1, %hi(odin_sword_half_speed)
    lw $v1, %lo(odin_sword_half_speed)($v1)
    lui $a2, %hi(odin_sword_half_set)
    lw $a2, %lo(odin_sword_half_set)($a2)
    lui $v0, %hi(odin_sword_second_half_shift)
    lw $v0, %lo(odin_sword_second_half_shift)($v0)
    addu $a0, $a0, $v1
    subu $v0, $v0, $v1
    lui $at, %hi(odin_sword_second_half_shift)
    sw $v0, %lo(odin_sword_second_half_shift)($at)
    sll $v0, $v1, 8
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    sra $v0, $v0, 12
    lui $at, %hi(odin_sword_first_half_shift)
    sw $a0, %lo(odin_sword_first_half_shift)($at)
    lui $at, %hi(odin_sword_half_speed)
    sw $v0, %lo(odin_sword_half_speed)($at)
    j .L801B32DC
     addu $a3, $zero, $zero
.L801B324C:
    addiu $v1, $v1, -0x6
    slti $v0, $v1, 0x2
    bne $v0, $zero, .L801B3268
     addu $a3, $zero, $zero
    addiu $v0, $zero, -0x1
    j .L801B33C4
     sh $v0, 0x0($s1)
.L801B3268:
    lui $a1, %hi(odin_sword_cut_slope)
    lw $a1, %lo(odin_sword_cut_slope)($a1)
    lui $a0, %hi(odin_sword_first_half_shift)
    lw $a0, %lo(odin_sword_first_half_shift)($a0)
    lui $v1, %hi(odin_sword_half_speed)
    lw $v1, %lo(odin_sword_half_speed)($v1)
    lui $a2, %hi(odin_sword_half_set)
    lw $a2, %lo(odin_sword_half_set)($a2)
    lui $v0, %hi(odin_sword_second_half_shift)
    lw $v0, %lo(odin_sword_second_half_shift)($v0)
    lui $t0, %hi(odin_sword_half_colour_step)
    lw $t0, %lo(odin_sword_half_colour_step)($t0)
    addu $a0, $a0, $v1
    subu $v0, $v0, $v1
    lui $at, %hi(odin_sword_second_half_shift)
    sw $v0, %lo(odin_sword_second_half_shift)($at)
    sll $v0, $v1, 8
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $v1, %hi(odin_sword_half_colour)
    lw $v1, %lo(odin_sword_half_colour)($v1)
    sra $v0, $v0, 12
    lui $at, %hi(odin_sword_first_half_shift)
    sw $a0, %lo(odin_sword_first_half_shift)($at)
    lui $at, %hi(odin_sword_half_speed)
    sw $v0, %lo(odin_sword_half_speed)($at)
    subu $v1, $v1, $t0
    lui $at, %hi(odin_sword_half_colour)
    sw $v1, %lo(odin_sword_half_colour)($at)
.L801B32DC:
    jal MoveOdinSwordCutHalf
     nop
    lui $a0, %hi(odin_sword_second_half_shift)
    lw $a0, %lo(odin_sword_second_half_shift)($a0)
    lui $a1, %hi(odin_sword_cut_slope)
    lw $a1, %lo(odin_sword_cut_slope)($a1)
    lui $a2, %hi(odin_sword_half_set)
    lw $a2, %lo(odin_sword_half_set)($a2)
    jal MoveOdinSwordCutHalf
     ori $a3, $zero, 0x1
    lui $s0, %hi(odin_sword_half_quads)
    addiu $s0, $s0, %lo(odin_sword_half_quads)
    lhu $a0, 0x8($s1)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $v1, %hi(odin_sword_half_set)
    lw $v1, %lo(odin_sword_half_set)($v1)
    sll $a0, $a0, 16
    sra $a0, $a0, 18
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x70
    addu $a0, $a0, $v0
    sll $a1, $v1, 2
    addu $a1, $a1, $v1
    sll $a1, $a1, 4
    jal AddPrim
     addu $a1, $a1, $s0
    addiu $s0, $s0, 0x28
    lhu $a0, 0x8($s1)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $v1, %hi(odin_sword_half_set)
    lw $v1, %lo(odin_sword_half_set)($v1)
    sll $a0, $a0, 16
    sra $a0, $a0, 18
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x70
    addu $a0, $a0, $v0
    sll $a1, $v1, 2
    addu $a1, $a1, $v1
    sll $a1, $a1, 4
    jal AddPrim
     addu $a1, $a1, $s0
    lui $v0, %hi(odin_sword_half_set)
    lw $v0, %lo(odin_sword_half_set)($v0)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(odin_sword_half_set)
    sw $v0, %lo(odin_sword_half_set)($at)
.L801B33A0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B33C4
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B33C4:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_odin2 801B33DC CutOdinSwordTargets
# WHAT IT DOES: A task that goes from target to target, shows each one and cuts it.
# HOW: Every 15 frames the next target of the set is taken. If it is hit, its display flags are kept, its shadow goes and a sound plays; otherwise
#      the battle only shows its result. The view goes to a place by chance, twenty times the target's radius away from its middle. Three frames
#      later a target that is hit is cut.
# Entry: nothing; the running task has the first target to look at in state and counts the frames. Exit: the camera's place and aim.
.section .text.CutOdinSwordTargets, "ax", @progbits
.globl CutOdinSwordTargets
CutOdinSwordTargets:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x30
    sw $s1, 0x24($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B3784
     addu $s0, $v0, $s1
    lui $v0, 0x8888
    lhu $v1, 0x2($s0)
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 16
    sra $a0, $v1, 16
    mult $a0, $v0
    sra $v1, $v1, 31
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    subu $a0, $a0, $v1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    bne $a0, $zero, .L801B369C
     ori $v0, $zero, 0x3
    lh $v0, 0x0($s0)
    lui $a0, %hi(odin_sword_targets)
    lw $a0, %lo(odin_sword_targets)($a0)
    j .L801B3474
     addu $v1, $v0, $zero
.L801B346C:
    addu $v1, $v0, $zero
    sh $v1, 0x0($s0)
.L801B3474:
    srav $v0, $a0, $v0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B346C
     addiu $v0, $v1, 0x1
    lui $v0, %hi(hitTargetMask)
    lh $v0, %lo(hitTargetMask)($v0)
    lh $a1, 0x0($s0)
    nop
    srav $v0, $v0, $a1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B353C
     sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    ori $a0, $zero, 0x20
    lui $at, %hi(odin_sword_kept_flags)
    addiu $at, $at, %lo(odin_sword_kept_flags)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
    lh $a2, 0x0($s0)
    ori $a1, $zero, 0x40
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    ori $v1, $v1, 0x10
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    jal PlayEffectSound
     ori $a2, $zero, 0x1A3
    j .L801B3544
     nop
.L801B353C:
    jal ShowTargetHit
     addu $a0, $a1, $zero
.L801B3544:
    lh $a0, 0x0($s0)
    lui $s1, %hi(odin_sword_cut_aim)
    addiu $s1, $s1, %lo(odin_sword_cut_aim)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s1, $zero
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    lui $a0, %hi(odin_sword_cut_work)
    lw $a0, %lo(odin_sword_cut_work)($a0)
    bgez $v1, .L801B35A8
     sra $v0, $v0, 10
    addiu $v0, $v1, 0x3FF
    sra $v0, $v0, 10
.L801B35A8:
    sll $v0, $v0, 10
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x200
    sh $v0, 0x0($a0)
    ori $v0, $zero, 0x400
    jal func_80042DA8
     sh $v0, 0x2($a0)
    andi $v0, $v0, 0x7FF
    lui $a0, %hi(odin_sword_cut_work)
    lw $a0, %lo(odin_sword_cut_work)($a0)
    subu $v0, $zero, $v0
    addiu $a1, $a0, 0x8
    jal RotMatrixYXZ
     sh $v0, 0x4($a0)
    lui $a1, %hi(odin_sword_cut_work)
    lw $a1, %lo(odin_sword_cut_work)($a1)
    lh $a2, 0x0($s0)
    addiu $a0, $a1, 0x8
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    addu $a2, $a1, $zero
    sh $zero, 0x2($a1)
    sh $zero, 0x4($a1)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    jal ApplyMatrixSV
     sh $v0, 0x0($a1)
    lui $a0, %hi(odin_sword_cut_work)
    lw $a0, %lo(odin_sword_cut_work)($a0)
    lhu $v1, 0x0($s1)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(odin_sword_cut_eye)
    sh $v0, %lo(odin_sword_cut_eye)($at)
    lhu $v0, 0x2($a0)
    lui $v1, %hi(D_801F5E96)
    lhu $v1, %lo(D_801F5E96)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_801F5E9E)
    sh $v0, %lo(D_801F5E9E)($at)
    lhu $v0, 0x4($a0)
    lui $v1, %hi(D_801F5E98)
    lhu $v1, %lo(D_801F5E98)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_801F5EA0)
    sh $v0, %lo(D_801F5EA0)($at)
    j .L801B36F8
     nop
.L801B369C:
    bne $a0, $v0, .L801B36F8
     nop
    lh $v1, 0x0($s0)
    lui $v0, %hi(hitTargetMask)
    lh $v0, %lo(hitTargetMask)($v0)
    nop
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B36F0
     addu $a0, $v1, $zero
    lui $a0, %hi(DrawOdinSwordCutTarget)
    addiu $a0, $a0, %lo(DrawOdinSwordCutTarget)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $a0, 0x0($s0)
    addu $v0, $v0, $s1
    addiu $v1, $a0, 0x1
    sh $v1, 0x0($s0)
    j .L801B36F8
     sh $a0, 0x0($v0)
.L801B36F0:
    addiu $v0, $a0, 0x1
    sh $v0, 0x0($s0)
.L801B36F8:
    lui $a1, %hi(odin_sword_cut_eye)
    addiu $a1, $a1, %lo(odin_sword_cut_eye)
    lui $a0, %hi(camera_eye)
    addiu $a0, $a0, %lo(camera_eye)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x3($a0)
    swr $v0, 0x0($a0)
    swl $v1, 0x7($a0)
    swr $v1, 0x4($a0)
    lui $a1, %hi(odin_sword_cut_aim)
    addiu $a1, $a1, %lo(odin_sword_cut_aim)
    lui $a0, %hi(camera_target)
    addiu $a0, $a0, %lo(camera_target)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x3($a0)
    swr $v0, 0x0($a0)
    swl $v1, 0x7($a0)
    swr $v1, 0x4($a0)
    lhu $v0, 0x2($s0)
    lui $v1, %hi(odin_sword_cut_frames)
    lh $v1, %lo(odin_sword_cut_frames)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B3784
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B3784:
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
