# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_queig 801B1938 DrawQuake3Dust
# WHAT IT DOES: Draws the dust round the large rock.
# HOW: A half clear model that gets wider with the task's radius and sinks to nothing over twelve frames.
# Entry: nothing; the running task holds place, radius and growth. Exit: the packet pointer moves on.
.section .text.DrawQuake3Dust, "ax", @progbits
.globl DrawQuake3Dust
DrawQuake3Dust:
    addiu $sp, $sp, -0x60
    addiu $a0, $sp, 0x10
    sw $s0, 0x50($sp)
    addiu $s0, $sp, 0x20
    addu $a1, $s0, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s1, $v1, $v0
    lh $v0, 0x4($s1)
    lui $v1, 0x5A64
    sw $v0, 0x34($sp)
    lh $v0, 0x6($s1)
    ori $v1, $v1, 0xFCD3
    sw $v0, 0x38($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x3C($sp)
    lh $a3, 0x12($s1)
    lh $a2, 0x2($s1)
    sll $a3, $a3, 11
    mult $a3, $v1
    addiu $a1, $sp, 0x40
    sll $v0, $a2, 2
    addu $v0, $v0, $a2
    sll $v1, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    ori $v1, $zero, 0x1000
    subu $v1, $v1, $v0
    sra $a3, $a3, 31
    sw $v1, 0x44($sp)
    mfhi $v0
    sra $v0, $v0, 9
    subu $v0, $v0, $a3
    sw $v0, 0x40($sp)
    jal ScaleMatrix
     sw $v0, 0x48($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(quake3_packet)
    lw $a3, %lo(quake3_packet)($a3)
    lui $v0, %hi(quake3_dust_model)
    addiu $v0, $v0, %lo(quake3_dust_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x8
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(quake3_packet)
    sw $v0, %lo(quake3_packet)($at)
    slti $v1, $v1, 0xC
    bne $v1, $zero, .L801B1A98
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1A98:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1AC8
     nop
    lhu $v0, 0x12($s1)
    lhu $v1, 0x2($s1)
    lhu $a0, 0x14($s1)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0x12($s1)
    sh $v1, 0x2($s1)
.L801B1AC8:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_queig 801B1AE0 DrawQuake3Stone
# WHAT IT DOES: Draws one stone that flies up from the ground.
# HOW: A picture that always faces the camera. Its speed changes by the task's pull. From the fifth of its eight frames on it gets darker.
# Entry: nothing; the running task holds place, picture, size, speed and pull. Exit: the packet pointer moves on.
.section .text.DrawQuake3Stone, "ax", @progbits
.globl DrawQuake3Stone
DrawQuake3Stone:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lbu $v0, 0x12($s1)
    lui $s2, %hi(D_801CD468)
    addiu $s2, $s2, %lo(D_801CD468)
    sb $v0, 0x0($s2)
    lhu $v0, 0x14($s1)
    lui $s0, %hi(quake3_stone_matrix)
    addiu $s0, $s0, %lo(quake3_stone_matrix)
    sh $v0, 0x0($s0)
    lhu $v0, 0x14($s1)
    addu $a2, $s0, $zero
    lui $at, %hi(D_801CD47C)
    sh $v0, %lo(D_801CD47C)($at)
    lhu $a1, 0x14($s1)
    addiu $a0, $s1, 0x4
    sll $a1, $a1, 16
    sra $a1, $a1, 20
    jal PlaceBillboard
     subu $a1, $zero, $a1
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x4
    bne $v0, $zero, .L801B1BA4
     ori $a2, $zero, 0xC
    lui $a0, 0x2E80
    ori $a0, $a0, 0x8080
    addiu $v1, $v1, -0x4
    sll $v0, $v1, 8
    addu $v0, $v0, $v1
    sll $v0, $v0, 8
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    subu $a0, $a0, $v0
    lui $at, %hi(D_801CD46C)
    sw $a0, %lo(D_801CD46C)($at)
.L801B1BA4:
    addiu $a0, $s2, -0x4
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(quake3_packet)
    lw $a3, %lo(quake3_packet)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(quake3_packet)
    sw $v0, %lo(quake3_packet)($at)
    bne $v1, $zero, .L801B1C1C
     nop
    lhu $v0, 0x6($s1)
    lhu $v1, 0x16($s1)
    lhu $a0, 0x18($s1)
    addu $v0, $v0, $v1
    lhu $v1, 0x16($s1)
    sh $v0, 0x6($s1)
    lhu $v0, 0x2($s1)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L801B1C1C
     sh $v1, 0x16($s1)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1C1C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_queig 801B1C38 SetQuake3RockPoints
# WHAT IT DOES: Gives the model of the rock a set of points.
# HOW: Copies 97 of them over its own.
# Entry: the points. Exit: nothing.
.section .text.SetQuake3RockPoints, "ax", @progbits
.globl SetQuake3RockPoints
SetQuake3RockPoints:
    addu $t0, $zero, $zero
    lui $a3, %hi(quake3_rock_points)
    addiu $a3, $a3, %lo(quake3_rock_points)
    addu $a2, $a0, $zero
.L801B1C48:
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
    slti $v0, $t0, 0x61
    bne $v0, $zero, .L801B1C48
     addiu $a2, $a2, 0x8
    jr $ra
     nop

# @routine m_queig 801B1C84 MakeQuake3ShapeSteps
# WHAT IT DOES: Works out how far each point of the rock moves from one shape to the other.
# HOW: The difference of 97 pairs of points.
# Entry: the points it starts with, those it ends with, where the ways go. Exit: nothing.
.section .text.MakeQuake3ShapeSteps, "ax", @progbits
.globl MakeQuake3ShapeSteps
MakeQuake3ShapeSteps:
    addu $a3, $zero, $zero
.L801B1C88:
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
    slti $v0, $a3, 0x61
    bne $v0, $zero, .L801B1C88
     addiu $a2, $a2, 0x8
    jr $ra
     nop

# @routine m_queig 801B1CDC DrawQuake3LargeRock
# WHAT IT DOES: Runs the large rock that rises under several targets and then breaks.
# HOW: It spreads flat over the ground for twelve frames and throws up four stones in each. Then it rises in four steps. From frame 15 on its points
#      go over to a second shape in the same way a face is animated. At frame 26 the targets are hit, and from then on the pieces are drawn in
#      place of the model. It ends at frame 45.
# Entry: nothing; the running task holds place, radius and growth. Exit: the packet pointer moves on.
.section .text.DrawQuake3LargeRock, "ax", @progbits
.globl DrawQuake3LargeRock
DrawQuake3LargeRock:
    addiu $sp, $sp, -0x70
    lui $a0, 0x5A64
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s5, 0x64($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v1, 0x12($s2)
    ori $a0, $a0, 0xFCD3
    sll $v1, $v1, 12
    mult $v1, $a0
    sra $v1, $v1, 31
    lh $a0, 0x2($s2)
    mfhi $v0
    sra $v0, $v0, 9
    subu $s1, $v0, $v1
    slti $v0, $a0, 0xC
    bne $v0, $zero, .L801B1D78
     ori $s3, $zero, 0x10
    slti $v0, $a0, 0x10
    beq $v0, $zero, .L801B1D78
     addu $s3, $s1, $zero
    bgez $s1, .L801B1D60
     addu $v0, $s1, $zero
    addiu $v0, $s1, 0x3
.L801B1D60:
    sra $v0, $v0, 2
    ori $v1, $zero, 0x10
    subu $v1, $v1, $a0
    mult $v0, $v1
    mflo $v0
    subu $s3, $s1, $v0
.L801B1D78:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x1A
    beq $v0, $zero, .L801B1E60
     addiu $a0, $sp, 0x10
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    sh $zero, 0x12($sp)
    jal RotMatrix
     sh $zero, 0x10($sp)
    lh $v0, 0x4($s2)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s2)
    addu $a0, $s0, $zero
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s2)
    addiu $a1, $sp, 0x38
    sw $s1, 0x38($sp)
    sw $s3, 0x3C($sp)
    sw $s1, 0x40($sp)
    jal ScaleMatrix
     sw $v0, 0x34($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a3, %hi(quake3_packet)
    lw $a3, %lo(quake3_packet)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(quake3_rock_model)
    addiu $v0, $v0, %lo(quake3_rock_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $zero, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    j .L801B1F4C
     nop
.L801B1E60:
    lui $v0, %hi(quake3_rock_model)
    addiu $v0, $v0, %lo(quake3_rock_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0xC
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(D_1F800028)
    sw $v0, %lo(D_1F800028)($at)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $v1, %hi(quake3_packet)
    lw $v1, %lo(quake3_packet)($v1)
    addiu $v0, $v0, 0x70
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F80000C)
    sw $v1, %lo(D_1F80000C)($at)
    lui $a1, %hi(battle_camera_matrix)
    addiu $a1, $a1, %lo(battle_camera_matrix)
    lui $a0, 0x1F80
    ori $a0, $a0, 0x2C
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    sw $v0, 0x0($a0)
    sw $v1, 0x4($a0)
    lw $v0, 0x8($a1)
    lw $v1, 0xC($a1)
    sw $v0, 0x8($a0)
    sw $v1, 0xC($a0)
    lw $v0, 0x10($a1)
    lw $v1, 0x14($a1)
    sw $v0, 0x10($a0)
    sw $v1, 0x14($a0)
    lw $v0, 0x18($a1)
    lw $v1, 0x1C($a1)
    sw $v0, 0x18($a0)
    sw $v1, 0x1C($a0)
    lui $at, %hi(D_1F800094)
    sw $s1, %lo(D_1F800094)($at)
    lui $at, %hi(D_1F800090)
    sw $s1, %lo(D_1F800090)($at)
    lui $at, %hi(D_1F80008C)
    sw $s1, %lo(D_1F80008C)($at)
    lui $a1, 0x1F80
    ori $a1, $a1, 0xAC
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    swl $v1, 0x7($a1)
    swr $v1, 0x4($a1)
    lh $a1, 0x2($s2)
    lui $a0, 0x1F80
    jal DrawQuake3Pieces
     addiu $a1, $a1, -0x1A
.L801B1F4C:
    lui $at, %hi(quake3_packet)
    sw $v0, %lo(quake3_packet)($at)
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x2D
    bne $v0, $zero, .L801B1F6C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1F6C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B224C
     ori $v0, $zero, 0x1A
    lh $v1, 0x2($s2)
    nop
    bne $v1, $v0, .L801B1FC8
     nop
    addu $s1, $zero, $zero
    ori $s0, $zero, 0x1
.L801B1F98:
    lui $v1, %hi(quake3_targets)
    lw $v1, %lo(quake3_targets)($v1)
    sllv $v0, $s0, $s1
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B1FB8
     nop
    jal ShowTargetHit
     addu $a0, $s1, $zero
.L801B1FB8:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L801B1F98
     nop
.L801B1FC8:
    lh $v0, 0x2($s2)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0xC
    beq $v0, $zero, .L801B21D8
     addiu $v0, $v1, -0xF
    lhu $v0, 0x12($s2)
    lhu $v1, 0x14($s2)
    nop
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x12($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B2008
     addu $s3, $zero, $zero
    addiu $v0, $v1, 0x3
.L801B2008:
    sra $s5, $v0, 2
    sll $v0, $s5, 2
    subu $s5, $v1, $v0
    lhu $v0, 0x12($s2)
    nop
    sll $v0, $v0, 16
    sra $s1, $v0, 17
    sll $s4, $s1, 1
.L801B2028:
    lui $a0, %hi(DrawQuake3Stone)
    addiu $a0, $a0, %lo(DrawQuake3Stone)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $v0, $v1
    div $zero, $v0, $s4
    bne $s4, $zero, .L801B205C
     nop
    break 7
.L801B205C:
    addiu $at, $zero, -0x1
    bne $s4, $at, .L801B2074
     lui $at, 0x8000
    bne $v0, $at, .L801B2074
     nop
    break 6
.L801B2074:
    mfhi $v1
    lhu $v0, 0x4($s2)
    nop
    addu $v0, $v0, $v1
    subu $v0, $v0, $s1
    jal func_80042DA8
     sh $v0, 0x4($s0)
    sra $v1, $s1, 3
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B20A4
     nop
    break 7
.L801B20A4:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B20BC
     lui $at, 0x8000
    bne $v0, $at, .L801B20BC
     nop
    break 6
.L801B20BC:
    mfhi $v1
    lhu $v0, 0x6($s2)
    nop
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x6($s0)
    div $zero, $v0, $s4
    bne $s4, $zero, .L801B20E4
     nop
    break 7
.L801B20E4:
    addiu $at, $zero, -0x1
    bne $s4, $at, .L801B20FC
     lui $at, 0x8000
    bne $v0, $at, .L801B20FC
     nop
    break 6
.L801B20FC:
    mfhi $a0
    addu $v0, $s5, $s3
    andi $v0, $v0, 0x3
    lhu $v1, 0x8($s2)
    sll $v0, $v0, 5
    sh $v0, 0x12($s0)
    addu $v1, $v1, $a0
    subu $v1, $v1, $s1
    jal func_80042DA8
     sh $v1, 0x8($s0)
    bgez $v0, .L801B2130
     addu $v1, $v0, $zero
    addiu $v1, $v0, 0x3
.L801B2130:
    sra $v1, $v1, 2
    sll $v1, $v1, 2
    subu $v1, $v0, $v1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v1, $v0, 6
    addu $v0, $v0, $v1
    addiu $v0, $v0, 0x800
    sh $v0, 0x14($s0)
    lhu $v0, 0x2($s2)
    lhu $v1, 0x12($s0)
    sll $v0, $v0, 1
    addiu $v0, $v0, -0x180
    addu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0x16($s0)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    addiu $s3, $s3, 0x1
    lhu $v1, 0x12($s0)
    lhu $a1, 0x2($s2)
    addiu $v1, $v1, 0x80
    sh $v1, 0x12($s0)
    sra $v1, $v0, 31
    addiu $a1, $a1, 0xC
    mfhi $a0
    sra $a0, $a0, 1
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $v0, $v0, $a1
    sh $v0, 0x18($s0)
    slti $v0, $s3, 0x4
    beq $v0, $zero, .L801B223C
     nop
    j .L801B2028
     nop
.L801B21D8:
    sltiu $v0, $v0, 0x5
    beq $v0, $zero, .L801B223C
     nop
    lui $a0, %hi(quake3_rock_first_shape)
    addiu $a0, $a0, %lo(quake3_rock_first_shape)
    jal SetQuake3RockPoints
     nop
    lui $a0, %hi(quake3_rock_points)
    addiu $a0, $a0, %lo(quake3_rock_points)
    lui $a1, %hi(quake3_rock_shape_steps)
    addiu $a1, $a1, %lo(quake3_rock_shape_steps)
    lh $a3, 0x16($s2)
    jal gteMIMefunc
     ori $a2, $zero, 0x61
    lhu $v0, 0x16($s2)
    lhu $v1, 0x18($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x16($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1001
    bne $v0, $zero, .L801B223C
     ori $v0, $zero, 0x1000
    sh $v0, 0x16($s2)
.L801B223C:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B224C:
    lw $ra, 0x68($sp)
    lw $s5, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_queig 801B2274 DrawQuake3SmallRock
# WHAT IT DOES: Runs the rock that rises under a single target and then breaks.
# HOW: As the large rock, but it throws up three smaller stones in a frame, hits and breaks at frame 24, and ends at frame 43.
# Entry: nothing; the running task holds place, radius and growth. Exit: the packet pointer moves on.
.section .text.DrawQuake3SmallRock, "ax", @progbits
.globl DrawQuake3SmallRock
DrawQuake3SmallRock:
    addiu $sp, $sp, -0x70
    lui $a0, 0x5A64
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x6C($sp)
    sw $s6, 0x68($sp)
    sw $s5, 0x64($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lh $v1, 0x12($s4)
    ori $a0, $a0, 0xFCD3
    sll $v1, $v1, 12
    mult $v1, $a0
    sra $v1, $v1, 31
    lh $a0, 0x2($s4)
    mfhi $v0
    sra $v0, $v0, 9
    subu $s2, $v0, $v1
    slti $v0, $a0, 0xC
    bne $v0, $zero, .L801B2314
     ori $s5, $zero, 0x10
    slti $v0, $a0, 0x10
    beq $v0, $zero, .L801B2314
     addu $s5, $s2, $zero
    bgez $s2, .L801B22FC
     addu $v0, $s2, $zero
    addiu $v0, $s2, 0x3
.L801B22FC:
    sra $v0, $v0, 2
    ori $v1, $zero, 0x10
    subu $v1, $v1, $a0
    mult $v0, $v1
    mflo $v0
    subu $s5, $s2, $v0
.L801B2314:
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x18
    beq $v0, $zero, .L801B23FC
     addiu $a0, $sp, 0x10
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    sh $zero, 0x12($sp)
    jal RotMatrix
     sh $zero, 0x10($sp)
    lh $v0, 0x4($s4)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s4)
    addu $a0, $s0, $zero
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s4)
    addiu $a1, $sp, 0x38
    sw $s2, 0x38($sp)
    sw $s5, 0x3C($sp)
    sw $s2, 0x40($sp)
    jal ScaleMatrix
     sw $v0, 0x34($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a3, %hi(quake3_packet)
    lw $a3, %lo(quake3_packet)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(quake3_rock_model)
    addiu $v0, $v0, %lo(quake3_rock_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $zero, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    j .L801B24E8
     nop
.L801B23FC:
    lui $v0, %hi(quake3_rock_model)
    addiu $v0, $v0, %lo(quake3_rock_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0xC
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(D_1F800028)
    sw $v0, %lo(D_1F800028)($at)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $v1, %hi(quake3_packet)
    lw $v1, %lo(quake3_packet)($v1)
    addiu $v0, $v0, 0x70
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F80000C)
    sw $v1, %lo(D_1F80000C)($at)
    lui $a1, %hi(battle_camera_matrix)
    addiu $a1, $a1, %lo(battle_camera_matrix)
    lui $a0, 0x1F80
    ori $a0, $a0, 0x2C
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    sw $v0, 0x0($a0)
    sw $v1, 0x4($a0)
    lw $v0, 0x8($a1)
    lw $v1, 0xC($a1)
    sw $v0, 0x8($a0)
    sw $v1, 0xC($a0)
    lw $v0, 0x10($a1)
    lw $v1, 0x14($a1)
    sw $v0, 0x10($a0)
    sw $v1, 0x14($a0)
    lw $v0, 0x18($a1)
    lw $v1, 0x1C($a1)
    sw $v0, 0x18($a0)
    sw $v1, 0x1C($a0)
    lui $at, %hi(D_1F800094)
    sw $s2, %lo(D_1F800094)($at)
    lui $at, %hi(D_1F800090)
    sw $s2, %lo(D_1F800090)($at)
    lui $at, %hi(D_1F80008C)
    sw $s2, %lo(D_1F80008C)($at)
    lui $a1, 0x1F80
    ori $a1, $a1, 0xAC
    lwl $v0, 0x7($s4)
    lwr $v0, 0x4($s4)
    lwl $v1, 0xB($s4)
    lwr $v1, 0x8($s4)
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    swl $v1, 0x7($a1)
    swr $v1, 0x4($a1)
    lh $a1, 0x2($s4)
    lui $a0, 0x1F80
    jal DrawQuake3Pieces
     addiu $a1, $a1, -0x18
.L801B24E8:
    lui $at, %hi(quake3_packet)
    sw $v0, %lo(quake3_packet)($at)
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x2B
    bne $v0, $zero, .L801B2508
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B2508:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B27EC
     ori $v0, $zero, 0x18
    lh $v1, 0x2($s4)
    nop
    bne $v1, $v0, .L801B2564
     nop
    addu $s2, $zero, $zero
    ori $s0, $zero, 0x1
.L801B2534:
    lui $v1, %hi(quake3_targets)
    lw $v1, %lo(quake3_targets)($v1)
    sllv $v0, $s0, $s2
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B2554
     nop
    jal ShowTargetHit
     addu $a0, $s2, $zero
.L801B2554:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0xA
    bne $v0, $zero, .L801B2534
     nop
.L801B2564:
    lh $v0, 0x2($s4)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0xC
    beq $v0, $zero, .L801B2778
     addiu $v0, $v1, -0xF
    lhu $v0, 0x12($s4)
    lhu $v1, 0x14($s4)
    nop
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x12($s4)
    addu $v1, $v0, $zero
    bgez $v1, .L801B25A4
     addu $s5, $zero, $zero
    addiu $v0, $v1, 0x3
.L801B25A4:
    sra $s6, $v0, 2
    sll $v0, $s6, 2
    subu $s6, $v1, $v0
.L801B25B0:
    lui $a0, %hi(DrawQuake3Stone)
    addiu $a0, $a0, %lo(DrawQuake3Stone)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $s0, 0x12($s4)
    addu $s3, $v0, $v1
    sll $s0, $s0, 16
    sra $s0, $s0, 17
    sll $s0, $s0, 16
    jal func_80042DA8
     sra $s2, $s0, 16
    sll $s1, $s2, 1
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B25FC
     nop
    break 7
.L801B25FC:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B2614
     lui $at, 0x8000
    bne $v0, $at, .L801B2614
     nop
    break 6
.L801B2614:
    mfhi $v1
    lhu $v0, 0x4($s4)
    nop
    addu $v0, $v0, $v1
    subu $v0, $v0, $s2
    jal func_80042DA8
     sh $v0, 0x4($s3)
    sra $s0, $s0, 19
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B2644
     nop
    break 7
.L801B2644:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B265C
     lui $at, 0x8000
    bne $v0, $at, .L801B265C
     nop
    break 6
.L801B265C:
    mfhi $v1
    lhu $v0, 0x6($s4)
    nop
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x6($s3)
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B2684
     nop
    break 7
.L801B2684:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B269C
     lui $at, 0x8000
    bne $v0, $at, .L801B269C
     nop
    break 6
.L801B269C:
    mfhi $a0
    addu $v0, $s6, $s5
    andi $v0, $v0, 0x3
    lhu $v1, 0x8($s4)
    sll $v0, $v0, 5
    sh $v0, 0x12($s3)
    addu $v1, $v1, $a0
    subu $v1, $v1, $s2
    jal func_80042DA8
     sh $v1, 0x8($s3)
    bgez $v0, .L801B26D0
     addu $v1, $v0, $zero
    addiu $v1, $v0, 0x3
.L801B26D0:
    sra $v1, $v1, 2
    sll $v1, $v1, 2
    subu $v1, $v0, $v1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v1, $v0, 6
    addu $v0, $v0, $v1
    addiu $v0, $v0, 0x400
    sh $v0, 0x14($s3)
    lhu $v0, 0x2($s4)
    lhu $v1, 0x12($s3)
    sll $v0, $v0, 1
    addiu $v0, $v0, -0x180
    addu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0x16($s3)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    addiu $s5, $s5, 0x1
    lhu $v1, 0x12($s3)
    lhu $a1, 0x2($s4)
    addiu $v1, $v1, 0x80
    sh $v1, 0x12($s3)
    sra $v1, $v0, 31
    addiu $a1, $a1, 0xC
    mfhi $a0
    sra $a0, $a0, 1
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $v0, $v0, $a1
    sh $v0, 0x18($s3)
    slti $v0, $s5, 0x3
    beq $v0, $zero, .L801B27DC
     nop
    j .L801B25B0
     nop
.L801B2778:
    sltiu $v0, $v0, 0x5
    beq $v0, $zero, .L801B27DC
     nop
    lui $a0, %hi(quake3_rock_first_shape)
    addiu $a0, $a0, %lo(quake3_rock_first_shape)
    jal SetQuake3RockPoints
     nop
    lui $a0, %hi(quake3_rock_points)
    addiu $a0, $a0, %lo(quake3_rock_points)
    lui $a1, %hi(quake3_rock_shape_steps)
    addiu $a1, $a1, %lo(quake3_rock_shape_steps)
    lh $a3, 0x16($s4)
    jal gteMIMefunc
     ori $a2, $zero, 0x61
    lhu $v0, 0x16($s4)
    lhu $v1, 0x18($s4)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x16($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1001
    bne $v0, $zero, .L801B27DC
     ori $v0, $zero, 0x1000
    sh $v0, 0x16($s4)
.L801B27DC:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B27EC:
    lw $ra, 0x6C($sp)
    lw $s6, 0x68($sp)
    lw $s5, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop
