# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tifa 801B135C CopyFinalHeavenGround
# WHAT IT DOES: Draws a piece of the stage's ground, seen from straight above, into the texture memory.
# HOW: The commands go in front of an order list, so they run in the opposite order: the area and its corner are set, a rectangle
#      clears it, the ground is drawn in the stage's fading colour with the middle of the area as its centre, a quad goes over it, and the
#      normal drawing settings come back. The view is turned round with Tifa, so that the picture lies the same way for both sides.
# Entry: the place on the ground in vx and vy and the size of the piece in vz and pad, the area in the texture memory. Exit:
#        the packet pointer moves on.
.section .text.CopyFinalHeavenGround, "ax", @progbits
.globl CopyFinalHeavenGround
CopyFinalHeavenGround:
    addiu $sp, $sp, -0x68
    addu $a2, $a0, $zero
    sw $s3, 0x5C($sp)
    addu $s3, $a1, $zero
    sw $ra, 0x60($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    lh $v1, 0x4($a2)
    lh $v0, 0x4($s3)
    nop
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B1398
     nop
    break 7
.L801B1398:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B13B0
     lui $at, 0x8000
    bne $v1, $at, .L801B13B0
     nop
    break 6
.L801B13B0:
    mflo $s2
    lui $a0, %hi(tifa_actor)
    lw $a0, %lo(tifa_actor)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    lh $a0, 0x6($a2)
    lh $v1, 0x6($s3)
    addiu $v0, $v0, 0x800
    andi $v0, $v0, 0xFFF
    div $zero, $a0, $v1
    bne $v1, $zero, .L801B140C
     nop
    break 7
.L801B140C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1424
     lui $at, 0x8000
    bne $a0, $at, .L801B1424
     nop
    break 6
.L801B1424:
    mflo $s0
    beq $v0, $zero, .L801B14B8
     ori $v0, $zero, 0x400
    sh $v0, 0x10($sp)
    ori $v0, $zero, 0x800
    sh $v0, 0x12($sp)
    sh $zero, 0x14($sp)
    lh $v0, 0x0($a2)
    nop
    div $zero, $v0, $s2
    bne $s2, $zero, .L801B1458
     nop
    break 7
.L801B1458:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B1470
     lui $at, 0x8000
    bne $v0, $at, .L801B1470
     nop
    break 6
.L801B1470:
    mflo $v0
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x2($a2)
    nop
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B1494
     nop
    break 7
.L801B1494:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B14AC
     lui $at, 0x8000
    bne $v0, $at, .L801B14AC
     nop
    break 6
.L801B14AC:
    mflo $v0
    j .L801B1538
     subu $v0, $zero, $v0
.L801B14B8:
    sh $v0, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    lh $v0, 0x0($a2)
    nop
    div $zero, $v0, $s2
    bne $s2, $zero, .L801B14DC
     nop
    break 7
.L801B14DC:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B14F4
     lui $at, 0x8000
    bne $v0, $at, .L801B14F4
     nop
    break 6
.L801B14F4:
    mflo $v0
    nop
    subu $v0, $zero, $v0
    sw $v0, 0x2C($sp)
    lh $v0, 0x2($a2)
    nop
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B151C
     nop
    break 7
.L801B151C:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B1534
     lui $at, 0x8000
    bne $v0, $at, .L801B1534
     nop
    break 6
.L801B1534:
    mflo $v0
.L801B1538:
    nop
    sw $v0, 0x30($sp)
    addiu $a0, $sp, 0x10
    addiu $s1, $sp, 0x18
    addu $a1, $s1, $zero
    ori $v0, $zero, 0x200
    jal RotMatrix
     sw $v0, 0x34($sp)
    ori $v0, $zero, 0x1000
    div $zero, $v0, $s2
    bne $s2, $zero, .L801B156C
     nop
    break 7
.L801B156C:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B1584
     lui $at, 0x8000
    bne $v0, $at, .L801B1584
     nop
    break 6
.L801B1584:
    mflo $v1
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B1598
     nop
    break 7
.L801B1598:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B15B0
     lui $at, 0x8000
    bne $v0, $at, .L801B15B0
     nop
    break 6
.L801B15B0:
    mflo $v0
    addu $a0, $s1, $zero
    addiu $a1, $sp, 0x38
    ori $s2, $zero, 0x1
    sw $s2, 0x3C($sp)
    sw $v1, 0x38($sp)
    jal ScaleMatrix
     sw $v0, 0x40($sp)
    lui $s0, %hi(ground_picture_environment)
    addiu $s0, $s0, %lo(ground_picture_environment)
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
    lui $a1, %hi(tifa_ground_picture_cover)
    addiu $a1, $a1, %lo(tifa_ground_picture_cover)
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
    lui $v1, %hi(tifa_next_packet)
    lw $v1, %lo(tifa_next_packet)($v1)
    lui $a2, %hi(stage_colour_blue)
    lbu $a2, %lo(stage_colour_blue)($a2)
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $at, %hi(D_1F80000C)
    sw $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F800014)
    sw $s2, %lo(D_1F800014)($at)
    lui $at, %hi(D_1F800010)
    sw $v1, %lo(D_1F800010)($at)
    addiu $v0, $v0, 0x4084
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    jal SetFarColor
     nop
    lui $a0, 0x1F80
    jal TifaMeshDraw
     ori $a1, $zero, 0x100
    lw $a0, 0x48($sp)
    lw $a1, 0x4C($sp)
    lui $at, %hi(tifa_next_packet)
    sw $v0, %lo(tifa_next_packet)($at)
    jal SetGeomOffset
     nop
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $a1, %hi(tifa_ground_picture_clear)
    addiu $a1, $a1, %lo(tifa_ground_picture_clear)
    jal AddPrim
     addiu $a0, $a0, 0x4084
    lui $s0, %hi(ground_picture_area_command)
    addiu $s0, $s0, %lo(ground_picture_area_command)
    addu $a0, $s0, $zero
    jal SetDrawArea
     addu $a1, $s3, $zero
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addu $a1, $s0, $zero
    jal AddPrim
     addiu $a0, $a0, 0x4084
    lui $s0, %hi(ground_picture_offset_command)
    addiu $s0, $s0, %lo(ground_picture_offset_command)
    lhu $v0, 0x0($s3)
    lui $a1, %hi(tifa_ground_picture_offset)
    addiu $a1, $a1, %lo(tifa_ground_picture_offset)
    sh $v0, 0x0($a1)
    lhu $v0, 0x2($s3)
    nop
    lui $at, %hi(D_801F3CF6)
    sh $v0, %lo(D_801F3CF6)($at)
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

# @routine m_tifa 801B17C0 MeasureActorHeight
# WHAT IT DOES: Measures from where to where an actor reaches in height.
# HOW: Looks at the places of all its body parts. Up is below zero, so the top is the least height.
# Entry: the actor. Exit: the top and the bottom.
.section .text.MeasureActorHeight, "ax", @progbits
.globl MeasureActorHeight
MeasureActorHeight:
    addiu $sp, $sp, -0x40
    sw $s5, 0x34($sp)
    addu $s5, $a1, $zero
    sw $s6, 0x38($sp)
    addu $s6, $a2, $zero
    sw $s1, 0x24($sp)
    ori $s1, $zero, 0x7FFF
    sw $s2, 0x28($sp)
    addiu $s2, $zero, -0x8000
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v1, $v0, 2
    sw $ra, 0x3C($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s0, 0x20($sp)
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    blez $v0, .L801B1890
     addu $s0, $zero, $zero
    addu $s4, $a0, $zero
    addu $s3, $v1, $zero
    addu $a0, $s4, $zero
.L801B1840:
    addu $a1, $s0, $zero
    jal GetActorBonePosition
     addiu $a2, $sp, 0x10
    lh $v1, 0x12($sp)
    nop
    slt $v0, $v1, $s1
    beq $v0, $zero, .L801B1864
     slt $v0, $s2, $v1
    addu $s1, $v1, $zero
.L801B1864:
    beq $v0, $zero, .L801B1870
     addiu $s0, $s0, 0x1
    addu $s2, $v1, $zero
.L801B1870:
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $s3
    lh $v0, 0x0($at)
    nop
    slt $v0, $s0, $v0
    bne $v0, $zero, .L801B1840
     addu $a0, $s4, $zero
.L801B1890:
    sh $s1, 0x0($s5)
    sh $s2, 0x0($s6)
    lw $ra, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop
