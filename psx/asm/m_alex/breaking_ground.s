# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_alex 801B2FC8 RunAlexanderGround
# WHAT IT DOES: Breaks the ground open and keeps it open for a while.
# HOW: The first frame makes a picture of the ground. In the next 40 the mesh goes through ten shapes, four frames
#      for each, and it is drawn for 60 frames more. The mesh has an order list of its own, which is
#      hung in at the farthest depth. Four flat quads over the same place go in front of it in that depth, so they are drawn
#      first. Two sets of lists and quads take turns.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.RunAlexanderGround, "ax", @progbits
.globl RunAlexanderGround
RunAlexanderGround:
    addiu $sp, $sp, -0x60
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x5C($sp)
    sw $s6, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    addu $s6, $v0, $v1
    lh $s0, 0x2($s6)
    nop
    bne $s0, $zero, .L801B3038
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B33E0
     nop
    jal PhotographAlexanderGround
     nop
    j .L801B33E0
     nop
.L801B3038:
    addiu $s0, $s0, -0x1
    slti $v0, $s0, 0x28
    beq $v0, $zero, .L801B30E8
     andi $v0, $s0, 0x3
    bne $v0, $zero, .L801B308C
     nop
    bgez $s0, .L801B305C
     addu $v0, $s0, $zero
    addiu $v0, $s0, 0x3
.L801B305C:
    lui $a0, %hi(ground_mesh)
    addiu $a0, $a0, %lo(ground_mesh)
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    lui $at, %hi(ground_shapes)
    addiu $at, $at, %lo(ground_shapes)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    lui $a2, %hi(ground_shape_ways)
    addiu $a2, $a2, %lo(ground_shape_ways)
    jal GetAlexanderGroundOffsets
     nop
.L801B308C:
    bgez $s0, .L801B3098
     addu $v0, $s0, $zero
    addiu $v0, $s0, 0x3
.L801B3098:
    sra $v0, $v0, 2
    sll $v1, $v0, 2
    subu $v0, $s0, $v1
    addiu $v0, $v0, 0x1
    sll $v0, $v0, 12
    bgez $v0, .L801B30B8
     nop
    addiu $v0, $v0, 0x3
.L801B30B8:
    lui $a0, %hi(ground_mesh)
    addiu $a0, $a0, %lo(ground_mesh)
    lui $at, %hi(ground_shapes)
    addiu $at, $at, %lo(ground_shapes)
    addu $at, $at, $v1
    lw $a1, 0x0($at)
    lui $a2, %hi(ground_shape_ways)
    addiu $a2, $a2, %lo(ground_shape_ways)
    jal MoveAlexanderGround
     sra $a3, $v0, 2
    j .L801B3104
     ori $a1, $zero, 0x100
.L801B30E8:
    addiu $s0, $s0, -0x28
    slti $v0, $s0, 0x3C
    bne $v0, $zero, .L801B3104
     ori $a1, $zero, 0x100
    addiu $v0, $zero, -0x1
    j .L801B3404
     sh $v0, 0x0($s6)
.L801B3104:
    lui $a0, %hi(ground_side)
    lw $a0, %lo(ground_side)($a0)
    lui $s0, %hi(ground_depths)
    addiu $s0, $s0, %lo(ground_depths)
    sll $a0, $a0, 10
    jal ClearOTagR
     addu $a0, $a0, $s0
    lui $a0, %hi(summon_view)
    addiu $a0, $a0, %lo(summon_view)
    lui $a2, %hi(ground_work)
    lw $a2, %lo(ground_work)($a2)
    lui $a1, %hi(ground_mesh_matrix)
    addiu $a1, $a1, %lo(ground_mesh_matrix)
    jal CompMatrix
     addiu $a2, $a2, 0x20
    lui $a0, %hi(ground_work)
    lw $a0, %lo(ground_work)($a0)
    addu $s4, $zero, $zero
    jal SetRotMatrix
     addiu $a0, $a0, 0x20
    lui $a0, %hi(ground_work)
    lw $a0, %lo(ground_work)($a0)
    addu $s5, $zero, $zero
    jal SetTransMatrix
     addiu $a0, $a0, 0x20
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(ground_mesh_request)
    addiu $a0, $a0, %lo(ground_mesh_request)
    ori $a2, $zero, 0x8
    lui $a1, %hi(ground_side)
    lw $a1, %lo(ground_side)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $a1, $a1, 10
    jal DrawAlexanderGround
     addu $a1, $a1, $s0
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $a2, %hi(ground_side)
    lw $a2, %lo(ground_side)($a2)
    addiu $a1, $s0, 0x3FC
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    addiu $a0, $a0, 0x406C
    sll $a2, $a2, 10
    addu $a1, $a2, $a1
    jal AddPrims
     addu $a2, $a2, $s0
    lui $v0, %hi(ground_work)
    lw $v0, %lo(ground_work)($v0)
    ori $s3, $zero, 0x1000
    sh $zero, 0x1A($v0)
    sh $zero, 0x12($v0)
    sh $zero, 0xA($v0)
    sh $zero, 0x2($v0)
.L801B31EC:
    sll $v0, $s5, 12
    sra $a0, $v0, 1
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $a1, $v0, 5
    subu $a1, $a1, $v0
    sll $a1, $a1, 4
    addu $a1, $a1, $a0
    sll $a1, $a1, 3
    sra $a1, $a1, 12
    addiu $a1, $a1, -0x16E4
    srl $v0, $s3, 31
    addu $v0, $s3, $v0
    sra $a0, $v0, 1
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    sra $v1, $v1, 12
    addiu $v1, $v1, -0x16E4
    addu $a2, $zero, $zero
    sll $v0, $s4, 1
    addu $v0, $v0, $s4
    lui $a0, %hi(ground_work)
    lw $a0, %lo(ground_work)($a0)
    sll $s2, $v0, 3
    sh $a1, 0xC($a0)
    sh $a1, 0x4($a0)
    sh $v1, 0x1C($a0)
    sh $v1, 0x14($a0)
.L801B3270:
    sll $v0, $a2, 12
    sra $a1, $v0, 1
    sll $v1, $a1, 3
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v0, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    addu $v1, $v1, $a1
    sra $v1, $v1, 12
    addiu $v1, $v1, -0x1539
    addiu $s1, $a2, 0x1
    sll $v0, $s1, 12
    sra $a1, $v0, 1
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $a0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x1539
    lui $a0, %hi(ground_work)
    lw $a0, %lo(ground_work)($a0)
    lui $t0, %hi(ground_side)
    lw $t0, %lo(ground_side)($t0)
    addiu $a1, $a0, 0x8
    addiu $a2, $a0, 0x10
    addiu $a3, $a0, 0x18
    sh $v0, 0x18($a0)
    sh $v0, 0x8($a0)
    sll $v0, $t0, 1
    addu $v0, $v0, $t0
    sll $v0, $v0, 5
    sh $v1, 0x10($a0)
    sh $v1, 0x0($a0)
    lui $v1, %hi(ground_quads)
    addiu $v1, $v1, %lo(ground_quads)
    addu $s0, $s2, $v1
    addu $v0, $v0, $s0
    addiu $v1, $v0, 0x8
    sw $v1, 0x10($sp)
    addiu $v1, $v0, 0xC
    sw $v1, 0x14($sp)
    addiu $v1, $v0, 0x10
    addiu $v0, $v0, 0x14
    sw $v0, 0x1C($sp)
    addiu $v0, $a0, 0x40
    sw $v0, 0x20($sp)
    addiu $v0, $a0, 0x44
    sw $v1, 0x18($sp)
    jal RotTransPers4
     sw $v0, 0x24($sp)
    lui $v0, %hi(ground_work)
    lw $v0, %lo(ground_work)($v0)
    nop
    lw $v0, 0x44($v0)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B33A8
     addiu $s2, $s2, 0x18
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $v0, %hi(ground_side)
    lw $v0, %lo(ground_side)($v0)
    addiu $a0, $a0, 0x406C
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 5
    jal AddPrim
     addu $a1, $a1, $s0
.L801B33A8:
    addu $a2, $s1, $zero
    slti $v0, $a2, 0x2
    bne $v0, $zero, .L801B3270
     addiu $s4, $s4, 0x1
    addiu $s5, $s5, 0x1
    slti $v0, $s5, 0x2
    bne $v0, $zero, .L801B31EC
     addiu $s3, $s3, 0x1000
    lui $v0, %hi(ground_side)
    lw $v0, %lo(ground_side)($v0)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(ground_side)
    sw $v0, %lo(ground_side)($at)
.L801B33E0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3404
     nop
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s6)
.L801B3404:
    lw $ra, 0x5C($sp)
    lw $s6, 0x58($sp)
    lw $s5, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop
