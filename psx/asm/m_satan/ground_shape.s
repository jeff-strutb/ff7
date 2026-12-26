# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_satan 801B5760 ResetSatanSlamPoints
# WHAT IT DOES: Gives the ground's mesh the places of its points anew.
# HOW: Copies them all.
# Entry: the places. Exit: nothing.
.section .text.ResetSatanSlamPoints, "ax", @progbits
.globl ResetSatanSlamPoints
ResetSatanSlamPoints:
    addu $t0, $zero, $zero
    lui $a3, %hi(D_801BF984)
    addiu $a3, $a3, %lo(D_801BF984)
    addu $a2, $a0, $zero
.L801B5770:
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    lwl $v1, 0x7($a2)
    lwr $v1, 0x4($a2)
    swl $v0, 0x3($a3)
    swr $v0, 0x0($a3)
    swl $v1, 0x7($a3)
    swr $v1, 0x4($a3)
    addiu $a3, $a3, 0x8
    addiu $t0, $t0, 0x1
    slti $v0, $t0, 0x135
    bne $v0, $zero, .L801B5770
     addiu $a2, $a2, 0x8
    jr $ra
     nop

# @routine m_satan 801B57AC FindSatanSlamPointMoves
# WHAT IT DOES: Finds how far each point goes from one shape of the ground to another.
# HOW: Takes the first place from the second.
# Entry: the points of the first shape, those of the second, the room for the ways. Exit: the ways.
.section .text.FindSatanSlamPointMoves, "ax", @progbits
.globl FindSatanSlamPointMoves
FindSatanSlamPointMoves:
    addu $a3, $zero, $zero
.L801B57B0:
    lhu $v0, 0x0($a1)
    lhu $v1, 0x0($a0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($a2)
    lhu $v0, 0x2($a1)
    lhu $v1, 0x2($a0)
    addiu $a3, $a3, 0x1
    subu $v0, $v0, $v1
    sh $v0, 0x2($a2)
    lhu $v1, 0x4($a0)
    addiu $a0, $a0, 0x8
    lhu $v0, 0x4($a1)
    addiu $a1, $a1, 0x8
    subu $v0, $v0, $v1
    sh $v0, 0x4($a2)
    slti $v0, $a3, 0x135
    bne $v0, $zero, .L801B57B0
     addiu $a2, $a2, 0x8
    jr $ra
     nop

# @routine m_satan 801B5804 DrawSatanSlamGroundModel
# WHAT IT DOES: Draws the ground with the battle's own routine for models. Nothing known reaches it.
# HOW: Fills in a request without fading.
# Entry: nothing; the view is set. Exit: the packet pointer moves on.
.section .text.DrawSatanSlamGroundModel, "ax", @progbits
.globl DrawSatanSlamGroundModel
DrawSatanSlamGroundModel:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(satan_ground_mesh)
    addiu $v0, $v0, %lo(satan_ground_mesh)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x20
    lui $a0, 0x1F80
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(satan_packet_pointer)
    lw $a3, %lo(satan_packet_pointer)($a3)
    ori $a2, $zero, 0xC
    sw $ra, 0x10($sp)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $at, %hi(satan_packet_pointer)
    sw $v0, %lo(satan_packet_pointer)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_satan 801B5884 DrawSatanSlamGroundPlain
# WHAT IT DOES: Draws the ground in one piece. Nothing known reaches it.
# HOW: Fills in the work record for the plain way of drawing.
# Entry: the work record, the fade; the view is set. Exit: the packet pointer moves on.
.section .text.DrawSatanSlamGroundPlain, "ax", @progbits
.globl DrawSatanSlamGroundPlain
DrawSatanSlamGroundPlain:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(satan_ground_mesh)
    addiu $v0, $v0, %lo(satan_ground_mesh)
    sw $ra, 0x10($sp)
    sw $v0, 0x0($a0)
    ori $v0, $zero, 0xC
    sw $v0, 0x8($a0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $v1, %hi(satan_packet_pointer)
    lw $v1, %lo(satan_packet_pointer)($v1)
    sw $zero, 0x10($a0)
    addiu $v0, $v0, 0x70
    sw $v0, 0x4($a0)
    jal DrawSatanSlamGround
     sw $v1, 0xC($a0)
    lui $at, %hi(satan_packet_pointer)
    sw $v0, %lo(satan_packet_pointer)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_satan 801B58DC LiftActorsOnSatanSlamGround
# WHAT IT DOES: Puts every actor over the ground's mesh as high as the mesh is there.
# HOW: For an actor inside the mesh it finds the face below and how far down that lies. A part of that distance is added to the place
#      the actor had before the effect. An actor that is lifted loses its shadow, and gets it back at height 0 if it had one.
# Entry: the work record, how much of the ground's height is there, 0x1000 for all. Exit: the actors' heights and display flags.
.section .text.LiftActorsOnSatanSlamGround, "ax", @progbits
.globl LiftActorsOnSatanSlamGround
LiftActorsOnSatanSlamGround:
    addiu $sp, $sp, -0x40
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    lui $v1, %hi(satan_turned_round)
    lw $v1, %lo(satan_turned_round)($v1)
    lui $v0, %hi(satan_ground_mesh)
    addiu $v0, $v0, %lo(satan_ground_mesh)
    sw $ra, 0x3C($sp)
    sw $fp, 0x38($sp)
    sw $s7, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s0, 0x18($sp)
    sw $a1, 0x10($sp)
    sw $v0, 0x0($s1)
    beq $v1, $zero, .L801B5950
     sw $v1, 0x10($s1)
    lui $v0, %hi(D_801E0838)
    lw $v0, %lo(D_801E0838)($v0)
    lui $v1, %hi(D_801E0840)
    lw $v1, %lo(D_801E0840)($v1)
    addiu $fp, $v0, -0x888
    addiu $s7, $v0, 0x888
    addiu $s6, $v1, -0xD58
    j .L801B5970
     addiu $s5, $v1, 0xE70
.L801B5950:
    lui $v0, %hi(D_801E0838)
    lw $v0, %lo(D_801E0838)($v0)
    lui $v1, %hi(D_801E0840)
    lw $v1, %lo(D_801E0840)($v1)
    addiu $fp, $v0, -0x888
    addiu $s7, $v0, 0x888
    addiu $s6, $v1, -0xE70
    addiu $s5, $v1, 0xD58
.L801B5970:
    addu $s4, $zero, $zero
    lui $s0, %hi(D_80151909)
    addiu $s0, $s0, %lo(D_80151909)
    lui $s3, %hi(D_801E07CA)
    addiu $s3, $s3, %lo(D_801E07CA)
    addu $s2, $zero, $zero
    lui $at, %hi(model_faces_read)
    sh $zero, %lo(model_faces_read)($at)
    lui $at, %hi(model_faces_drawn)
    sh $zero, %lo(model_faces_drawn)($at)
.L801B5998:
    lui $v0, %hi(D_80151A24)
    addiu $v0, $v0, %lo(D_80151A24)
    addu $v1, $s2, $v0
    lh $a0, 0x28($v1)
    nop
    slt $v0, $a0, $fp
    bne $v0, $zero, .L801B5A80
     addiu $a1, $v1, 0x28
    slt $v0, $s7, $a0
    bne $v0, $zero, .L801B5A80
     nop
    lh $v1, 0x2C($v1)
    nop
    slt $v0, $v1, $s6
    bne $v0, $zero, .L801B5A80
     slt $v0, $s5, $v1
    bne $v0, $zero, .L801B5A80
     nop
    jal FindSatanSlamGroundUnder
     addu $a0, $s1, $zero
    lw $v0, 0xD8($s1)
    nop
    beq $v0, $zero, .L801B5A80
     addiu $a0, $s1, 0x98
    addiu $a1, $s1, 0xA0
    lhu $v0, 0x0($s3)
    addiu $a2, $s1, 0xA8
    jal DistanceDownToPlane
     sh $v0, 0x9A($s1)
    sll $v0, $v0, 16
    lw $a3, 0x10($sp)
    sra $v0, $v0, 16
    mult $v0, $a3
    lhu $v1, 0x0($s3)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $s2
    sh $v1, 0x0($at)
    beq $v0, $zero, .L801B5A50
     nop
    lbu $v0, 0x0($s0)
    j .L801B5A7C
     ori $v0, $v0, 0x10
.L801B5A50:
    lui $at, %hi(satan_actor_flags)
    addiu $at, $at, %lo(satan_actor_flags)
    addu $at, $at, $s4
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L801B5A80
     nop
    lbu $v0, 0x0($s0)
    nop
    andi $v0, $v0, 0xEF
.L801B5A7C:
    sb $v0, 0x0($s0)
.L801B5A80:
    addiu $s0, $s0, 0xB9C
    addiu $s3, $s3, 0x8
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0xA
    bne $v0, $zero, .L801B5998
     addiu $s2, $s2, 0xB9C
    lw $ra, 0x3C($sp)
    lw $fp, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop
