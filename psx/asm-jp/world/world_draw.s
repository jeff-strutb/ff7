# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800AA8C8 GetHorizonDrop
# WHAT IT DOES: Gives how far a thing on the ground sinks because the map is drawn round like a ball.
# HOW: Has the geometry processor bring the place to the screen. What lies farther than the view's own
#      distance is lowered by the square of the rest and by the square of its place left or right.
# Entry: the place in x and z from the middle of the view. Exit: what to take from the height.
.section .text.GetHorizonDrop, "ax", @progbits
.globl GetHorizonDrop
GetHorizonDrop:
    addiu $sp, $sp, -0x30
    sw $s1, 0x24($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x28($sp)
    addu $s2, $a1, $zero
    sw $ra, 0x2C($sp)
    sw $s0, 0x20($sp)
    lui $a1, %hi(D_800A0260)
    addiu $a1, $a1, %lo(D_800A0260)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x13($sp)
    swr $v0, 0x10($sp)
    swl $v1, 0x17($sp)
    swr $v1, 0x14($sp)
    addiu $s0, $sp, 0x10
    jal SetWorldPointMatrix
     addu $a0, $s0, $zero
    sh $s1, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $s2, 0x14($sp)
    addu $t4, $s0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $sp, 0x18
    addu $t4, $v0, $zero
    mfc2 $t5, $19
    nop
    sra $t5, $t5, 2
    sw $t5, 0x0($t4)
    addiu $v0, $sp, 0x1C
    addu $t4, $v0, $zero
    swc2 $14, 0x0($t4)
    lhu $s0, 0x1C($sp)
    jal GetWorldCurveStart
     nop
    lw $v1, 0x18($sp)
    nop
    subu $v1, $v1, $v0
    blez $v1, .L800AA9A8
     sw $v1, 0x18($sp)
    mult $v1, $v1
    mflo $v0
    sll $v1, $s0, 16
    sra $v1, $v1, 16
    mult $v1, $v1
    sra $v0, $v0, 12
    mflo $v1
    sra $v1, $v1, 10
    j .L800AA9AC
     addu $v0, $v0, $v1
.L800AA9A8:
    addu $v0, $zero, $zero
.L800AA9AC:
    sw $v0, 0x18($sp)
    sra $v0, $v0, 2
    lw $ra, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine world 800AA9D0 GetBuggyAnimation
# WHAT IT DOES: Chooses the movement of the model of kind 6 while it moves.
# HOW: Four states in unit6_motion_state: 1 the usual one, 2 on the way to ground 11, 3 on it, 4 on the way back.
#      The two ways last until their sixth frame. A new state starts at frame 0. Ground 4 counts as 11
#      for leaving.
# Entry: the model's frame. Exit: the state, which is the movement's number.
.section .text.GetBuggyAnimation, "ax", @progbits
.globl GetBuggyAnimation
GetBuggyAnimation:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(unit6_motion_state)
    lw $s1, %lo(unit6_motion_state)($s1)
    sw $s0, 0x10($sp)
    sw $ra, 0x18($sp)
    jal GetPlayerTerrain
     addu $s0, $a0, $zero
    lui $v1, %hi(unit6_motion_state)
    lw $v1, %lo(unit6_motion_state)($v1)
    ori $a1, $zero, 0x2
    beq $v1, $a1, .L800AAA54
     addu $a0, $v0, $zero
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L800AAA20
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L800AAA3C
     ori $v0, $zero, 0xB
    j .L800AAAA8
     ori $v0, $zero, 0x1
.L800AAA20:
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800AAA70
     ori $v0, $zero, 0x4
    beq $v1, $v0, .L800AAA94
     ori $v0, $zero, 0x1
    j .L800AAAA8
     nop
.L800AAA3C:
    bne $a0, $v0, .L800AAAB0
     nop
    lui $at, %hi(unit6_motion_state)
    sw $a1, %lo(unit6_motion_state)($at)
    j .L800AAAB0
     nop
.L800AAA54:
    lbu $v0, 0x0($s0)
    nop
    sltiu $v0, $v0, 0x6
    bne $v0, $zero, .L800AAAB0
     ori $v0, $zero, 0x3
    j .L800AAAA8
     nop
.L800AAA70:
    ori $v1, $zero, 0x4
    beq $a0, $v1, .L800AAAB0
     ori $v0, $zero, 0xB
    beq $a0, $v0, .L800AAAB0
     nop
    lui $at, %hi(unit6_motion_state)
    sw $v1, %lo(unit6_motion_state)($at)
    j .L800AAAB0
     nop
.L800AAA94:
    lbu $v0, 0x0($s0)
    nop
    sltiu $v0, $v0, 0x6
    bne $v0, $zero, .L800AAAB0
     ori $v0, $zero, 0x1
.L800AAAA8:
    lui $at, %hi(unit6_motion_state)
    sw $v0, %lo(unit6_motion_state)($at)
.L800AAAB0:
    lui $v0, %hi(unit6_motion_state)
    lw $v0, %lo(unit6_motion_state)($v0)
    nop
    beq $v0, $s1, .L800AAAD0
     nop
    sb $zero, 0x0($s0)
    lui $v0, %hi(unit6_motion_state)
    lw $v0, %lo(unit6_motion_state)($v0)
.L800AAAD0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine world 800AAAE8 PrepareWorldEntity
# WHAT IT DOES: Draws a model on the world map.
# HOW: Only one that is marked to be drawn, is not hidden, and has its data in memory. The pose is the one a
#      script set, or comes from how far the model went since the last frame. The place is counted from the
#      middle of the view in the map's ring. In the air the player's model takes the three angles of
#      SetPlayerEntityTilt. Kind 6 leans with the slope of the ground, softened over some frames. What a model
#      carries is drawn at the same place. Then the frame goes on by the model's rate, and the place of the
#      shadow is put into the free halves of its polygon.
# Entry: the model. Exit: nothing.
.section .text.PrepareWorldEntity, "ax", @progbits
.globl PrepareWorldEntity
PrepareWorldEntity:
    addiu $sp, $sp, -0x68
    sw $s0, 0x40($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x64($sp)
    sw $fp, 0x60($sp)
    sw $s7, 0x5C($sp)
    sw $s6, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    lbu $v1, 0x51($s0)
    nop
    andi $v0, $v1, 0x8
    beq $v0, $zero, .L800AAB30
     andi $v0, $v1, 0xFD
    sb $v0, 0x51($s0)
.L800AAB30:
    beq $s0, $zero, .L800AB308
     nop
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    beq $v0, $zero, .L800AB308
     nop
    lbu $v0, 0x51($s0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800AB308
     nop
    lbu $a0, 0x50($s0)
    jal GetWorldModel
     nop
    addu $s1, $v0, $zero
    bne $s1, $zero, .L800AAB8C
     nop
    lbu $v0, 0x51($s0)
    nop
    andi $v0, $v0, 0xFD
    j .L800AB308
     sb $v0, 0x51($s0)
.L800AAB8C:
    lw $v0, 0x8($s0)
    nop
    beq $v0, $zero, .L800AABD0
     addu $s5, $zero, $zero
    lbu $a0, 0x50($v0)
    jal GetWorldModel
     nop
    addu $s5, $v0, $zero
    bne $s5, $zero, .L800AABD0
     nop
    lw $v1, 0x8($s0)
    nop
    lbu $v0, 0x51($v1)
    nop
    andi $v0, $v0, 0xFD
    j .L800AB308
     sb $v0, 0x51($v1)
.L800AABD0:
    lb $v0, 0x5D($s0)
    nop
    beq $v0, $zero, .L800AABF0
     addu $s7, $zero, $zero
    bgez $v0, .L800AACE8
     addu $s4, $v0, $zero
    j .L800AACB4
     addu $v0, $zero, $zero
.L800AABF0:
    lw $v1, 0xC($s0)
    lw $v0, 0x1C($s0)
    nop
    subu $s2, $v1, $v0
    bgtz $s2, .L800AAC0C
     nop
    subu $s2, $v0, $v1
.L800AAC0C:
    lui $v0, 0x2
    ori $v0, $v0, 0x3FFF
    slt $v0, $v0, $s2
    beq $v0, $zero, .L800AAC28
     lui $v0, 0x4
    ori $v0, $v0, 0x8000
    subu $s2, $v0, $s2
.L800AAC28:
    lw $v1, 0x14($s0)
    lw $v0, 0x24($s0)
    nop
    subu $a0, $v1, $v0
    bgtz $a0, .L800AAC44
     nop
    subu $a0, $v0, $v1
.L800AAC44:
    lui $v0, 0x1
    ori $v0, $v0, 0xBFFF
    slt $v0, $v0, $a0
    beq $v0, $zero, .L800AAC64
     mult $s2, $s2
    lui $v0, 0x3
    ori $v0, $v0, 0x8000
    subu $a0, $v0, $a0
.L800AAC64:
    mflo $v1
    mult $a0, $a0
    lbu $a1, 0x50($s0)
    mflo $v0
    addu $s7, $v1, $v0
    slti $v0, $s7, 0x64
    xori $s4, $v0, 0x1
    ori $v0, $zero, 0x6
    bne $a1, $v0, .L800AACC4
     nop
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    xor $v0, $s0, $v0
    sltiu $v0, $v0, 0x1
    sll $v0, $v0, 5
    beq $s7, $zero, .L800AACBC
     sb $v0, 0x58($s0)
    jal GetBuggyAnimation
     addiu $a0, $s0, 0x53
.L800AACB4:
    j .L800AACE8
     addu $s4, $v0, $zero
.L800AACBC:
    j .L800AACE8
     addu $s4, $zero, $zero
.L800AACC4:
    jal IsWorldModelInMask
     ori $a0, $zero, 0x2000
    beq $v0, $zero, .L800AACE8
     nop
    blez $s7, .L800AACE4
     ori $v0, $zero, 0x20
    j .L800AACE8
     sb $v0, 0x58($s0)
.L800AACE4:
    sb $zero, 0x58($s0)
.L800AACE8:
    addiu $v0, $zero, -0x1
    sb $v0, 0x1($s1)
    sll $v0, $s4, 16
    lbu $v1, 0x4($s1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800AAD18
     sll $v1, $s4, 16
    lbu $v0, 0x4($s1)
    nop
    addiu $s4, $v0, -0x1
    sll $v1, $s4, 16
.L800AAD18:
    lhu $a0, 0x1A($s1)
    lw $v0, 0x1C($s1)
    sra $v1, $v1, 12
    addu $v0, $v0, $a0
    addu $a0, $v1, $v0
    lbu $v0, 0x53($s0)
    lhu $v1, 0x0($a0)
    nop
    sltu $v0, $v0, $v1
    bne $v0, $zero, .L800AAD70
     addu $s3, $zero, $zero
    lbu $v0, 0x51($s0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800AAD64
     nop
    lbu $v0, 0x0($a0)
    j .L800AAD68
     addiu $v0, $v0, -0x1
.L800AAD64:
    addu $v0, $zero, $zero
.L800AAD68:
    sb $v0, 0x53($s0)
    addu $s3, $zero, $zero
.L800AAD70:
    addu $s2, $zero, $zero
    sh $zero, 0x2C($sp)
    sh $zero, 0x2A($sp)
    sh $zero, 0x28($sp)
    lbu $v0, 0x51($s0)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800AAE1C
     addu $fp, $zero, $zero
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    bne $s0, $v0, .L800AAE1C
     nop
    lui $v0, %hi(player_air_angle_x)
    lbu $v0, %lo(player_air_angle_x)($v0)
    sb $zero, 0x6($s1)
    sb $zero, 0x7($s1)
    sw $zero, 0x8($s1)
    addiu $v0, $v0, -0x40
    sb $v0, 0x5($s1)
    lw $v1, 0x10($s0)
    lui $v0, %hi(worldViewHeight)
    lw $v0, %lo(worldViewHeight)($v0)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L800AADE4
     nop
    addiu $v0, $v0, 0x3
.L800AADE4:
    sra $v0, $v0, 2
    sw $v0, 0xC($s1)
    lui $v0, %hi(player_air_angle_y)
    lhu $v0, %lo(player_air_angle_y)($v0)
    sw $zero, 0x10($s1)
    lhu $v1, 0x3C($s0)
    lui $a0, %hi(player_air_angle_z)
    lhu $a0, %lo(player_air_angle_z)($a0)
    addu $v0, $v0, $v1
    lhu $v1, 0x3E($s0)
    sh $a0, 0x2C($sp)
    addu $v0, $v0, $v1
    j .L800AAF38
     sh $v0, 0x2A($sp)
.L800AAE1C:
    jal GetWorldViewCentre
     addiu $a0, $sp, 0x18
    lui $v0, 0xFFFD
    lw $a0, 0xC($s0)
    lw $v1, 0x18($sp)
    ori $v0, $v0, 0xC000
    subu $s2, $a0, $v1
    slt $v0, $s2, $v0
    bne $v0, $zero, .L800AAE5C
     lui $v0, 0x4
    lui $v0, 0x2
    ori $v0, $v0, 0x3FFF
    slt $v0, $v0, $s2
    beq $v0, $zero, .L800AAE64
     nop
    lui $v0, 0xFFFB
.L800AAE5C:
    ori $v0, $v0, 0x8000
    addu $s2, $s2, $v0
.L800AAE64:
    bgez $s2, .L800AAE70
     addu $v0, $s2, $zero
    addiu $v0, $s2, 0x3
.L800AAE70:
    lui $v1, 0xFFFE
    sra $v0, $v0, 2
    sw $v0, 0x8($s1)
    lw $a0, 0x14($s0)
    lw $v0, 0x20($sp)
    ori $v1, $v1, 0x4000
    subu $s3, $a0, $v0
    slt $v1, $s3, $v1
    bne $v1, $zero, .L800AAEB0
     lui $v0, 0x3
    lui $v0, 0x1
    ori $v0, $v0, 0xBFFF
    slt $v0, $v0, $s3
    beq $v0, $zero, .L800AAEB8
     nop
    lui $v0, 0xFFFC
.L800AAEB0:
    ori $v0, $v0, 0x8000
    addu $s3, $s3, $v0
.L800AAEB8:
    bgez $s3, .L800AAEC4
     addu $v0, $s3, $zero
    addiu $v0, $s3, 0x3
.L800AAEC4:
    lui $v1, %hi(player_unit)
    lw $v1, %lo(player_unit)($v1)
    sra $v0, $v0, 2
    beq $s0, $v1, .L800AAEE8
     sw $v0, 0x10($s1)
    addu $a0, $s2, $zero
    jal GetHorizonDrop
     addu $a1, $s3, $zero
    addu $fp, $v0, $zero
.L800AAEE8:
    lw $v0, 0x10($s0)
    lui $v1, %hi(worldViewHeight)
    lw $v1, %lo(worldViewHeight)($v1)
    lh $a0, 0x44($s0)
    subu $v0, $v0, $v1
    addu $a0, $v0, $a0
    subu $v0, $a0, $fp
    bgez $v0, .L800AAF10
     nop
    addiu $v0, $v0, 0x3
.L800AAF10:
    sra $v0, $v0, 2
    sw $v0, 0xC($s1)
    ori $v0, $zero, 0xC0
    sb $v0, 0x5($s1)
    lh $v0, 0x3C($s0)
    lh $v1, 0x3E($s0)
    sb $zero, 0x7($s1)
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sb $v0, 0x6($s1)
.L800AAF38:
    beq $s5, $zero, .L800AAF88
     nop
    lw $v0, 0x8($s1)
    nop
    sw $v0, 0x8($s5)
    lw $v0, 0xC($s1)
    nop
    sw $v0, 0xC($s5)
    lw $v0, 0x10($s1)
    nop
    sw $v0, 0x10($s5)
    lbu $v0, 0x5($s1)
    nop
    sb $v0, 0x5($s5)
    lbu $v0, 0x6($s1)
    nop
    sb $v0, 0x6($s5)
    lbu $v0, 0x7($s1)
    nop
    sb $v0, 0x7($s5)
.L800AAF88:
    lbu $a0, 0x50($s0)
    ori $v0, $zero, 0x6
    bne $a0, $v0, .L800AB078
     sll $a2, $s4, 16
    lui $v1, %hi(player_unit)
    lw $v1, %lo(player_unit)($v1)
    nop
    lbu $v0, 0x50($v1)
    lbu $s6, 0x53($s0)
    bne $v0, $a0, .L800AB044
     nop
    lbu $v0, 0x51($v1)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800AB048
     addu $a0, $s1, $zero
    jal GetPlayerGroundNormal
     addiu $a0, $sp, 0x30
    lw $a1, 0x34($sp)
    lw $a0, 0x38($sp)
    jal GetWorldAngle
     subu $a1, $zero, $a1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lw $a0, 0x30($sp)
    lw $a1, 0x34($sp)
    lui $a2, %hi(unit6_tilt_x)
    lw $a2, %lo(unit6_tilt_x)($a2)
    nop
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    subu $v1, $v1, $v0
    sra $v1, $v1, 2
    lui $at, %hi(unit6_tilt_x)
    sw $v1, %lo(unit6_tilt_x)($at)
    jal GetWorldAngle
     subu $a1, $zero, $a1
    sll $v0, $v0, 16
    lui $a0, %hi(unit6_tilt_z)
    lw $a0, %lo(unit6_tilt_z)($a0)
    sra $v0, $v0, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v1, $v1, $v0
    sra $v1, $v1, 2
    lui $at, %hi(unit6_tilt_z)
    sw $v1, %lo(unit6_tilt_z)($at)
.L800AB044:
    addu $a0, $s1, $zero
.L800AB048:
    addu $a1, $s0, $zero
    sll $a2, $s4, 16
    sra $a2, $a2, 16
    lui $v0, %hi(unit6_tilt_x)
    lhu $v0, %lo(unit6_tilt_x)($v0)
    lui $v1, %hi(unit6_tilt_z)
    lhu $v1, %lo(unit6_tilt_z)($v1)
    addu $a3, $s6, $zero
    sh $v0, 0x28($sp)
    addiu $v0, $sp, 0x28
    j .L800AB08C
     sh $v1, 0x2C($sp)
.L800AB078:
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    sra $a2, $a2, 16
    lbu $a3, 0x53($s0)
    addiu $v0, $sp, 0x28
.L800AB08C:
    jal PrepareWorldModel
     sw $v0, 0x10($sp)
    beq $s5, $zero, .L800AB0F0
     ori $v0, $zero, 0x3
    lbu $v1, 0x50($s0)
    nop
    bne $v1, $v0, .L800AB0CC
     sll $v0, $s4, 16
    lw $v0, 0x8($s0)
    nop
    beq $v0, $zero, .L800AB0F0
     addu $a0, $s5, $zero
    addu $a1, $zero, $zero
    lbu $a3, 0x53($v0)
    j .L800AB0E4
     addu $a2, $zero, $zero
.L800AB0CC:
    beq $v0, $zero, .L800AB0D8
     ori $a2, $zero, 0x2
    ori $a2, $zero, 0x3
.L800AB0D8:
    addu $a0, $s5, $zero
    addu $a1, $zero, $zero
    lbu $a3, 0x53($s0)
.L800AB0E4:
    addiu $v0, $sp, 0x28
    jal PrepareWorldModel
     sw $v0, 0x10($sp)
.L800AB0F0:
    lbu $a1, 0x51($s0)
    addu $a0, $s0, $zero
    jal AddWorldEntityEffects
     andi $a1, $a1, 0x1
    lbu $v0, 0x58($s0)
    nop
    srl $v0, $v0, 4
    beq $v0, $zero, .L800AB180
     nop
    lbu $v1, 0x59($s0)
    lui $v0, %hi(worldFrameStep)
    lbu $v0, %lo(worldFrameStep)($v0)
    nop
    addu $v1, $v1, $v0
    lbu $v0, 0x58($s0)
    andi $a0, $v1, 0xFF
    srl $v0, $v0, 4
    divu $zero, $a0, $v0
    bne $v0, $zero, .L800AB144
     nop
    break 7
.L800AB144:
    mflo $a0
    sb $v1, 0x59($s0)
    lbu $v0, 0x58($s0)
    lbu $v1, 0x59($s0)
    srl $v0, $v0, 4
    divu $zero, $v1, $v0
    bne $v0, $zero, .L800AB168
     nop
    break 7
.L800AB168:
    mfhi $a1
    lbu $v0, 0x53($s0)
    nop
    addu $v0, $v0, $a0
    sb $v0, 0x53($s0)
    sb $a1, 0x59($s0)
.L800AB180:
    lbu $v1, 0x50($s0)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800AB220
     ori $v0, $zero, 0x5
    lbu $v0, 0x51($s0)
    nop
    andi $v0, $v0, 0x80
    bne $v0, $zero, .L800AB1C0
     ori $v0, $zero, 0x20
    lbu $v0, 0x58($s0)
    nop
    beq $v0, $zero, .L800AB1C8
     slti $v0, $s7, 0xC8
    lbu $v0, 0x58($s0)
    nop
    addiu $v0, $v0, 0x1
.L800AB1C0:
    sb $v0, 0x58($s0)
    slti $v0, $s7, 0xC8
.L800AB1C8:
    bne $v0, $zero, .L800AB25C
     nop
    lw $v0, 0x8($s0)
    nop
    beq $v0, $zero, .L800AB25C
     nop
    lbu $v1, 0x53($v0)
    nop
    addiu $v1, $v1, 0x1
    sb $v1, 0x53($v0)
    lhu $a0, 0x1A($s5)
    lw $v0, 0x1C($s5)
    nop
    addu $v0, $v0, $a0
    lhu $v0, 0x0($v0)
    andi $v1, $v1, 0xFF
    sltu $v1, $v1, $v0
    bne $v1, $zero, .L800AB25C
     nop
    lw $v0, 0x8($s0)
    j .L800AB25C
     sb $zero, 0x53($v0)
.L800AB220:
    bne $v1, $v0, .L800AB25C
     nop
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    beq $s0, $v0, .L800AB258
     ori $v0, $zero, 0x20
    lbu $v0, 0x58($s0)
    nop
    beq $v0, $zero, .L800AB25C
     nop
    lbu $v0, 0x58($s0)
    nop
    addiu $v0, $v0, 0x1
.L800AB258:
    sb $v0, 0x58($s0)
.L800AB25C:
    jal GetWorldBufferIndex
     nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addiu $v1, $v1, 0x90
    addu $s1, $s0, $v1
    sh $zero, 0x2C($sp)
    sh $zero, 0x28($sp)
    lbu $v1, 0x50($s0)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800AB29C
     addiu $v0, $zero, -0xA
    sh $v0, 0x28($sp)
    j .L800AB2A8
     ori $v0, $zero, 0x50
.L800AB29C:
    ori $v0, $zero, 0xB
    bne $v1, $v0, .L800AB2AC
     addiu $v0, $zero, -0x168
.L800AB2A8:
    sh $v0, 0x2C($sp)
.L800AB2AC:
    jal GetWorldViewRoll
     nop
    addiu $a0, $sp, 0x28
    lhu $a1, 0x3C($s0)
    lhu $v1, 0x3E($s0)
    sll $v0, $v0, 2
    addu $a1, $a1, $v1
    addu $a1, $a1, $v0
    sll $a1, $a1, 16
    jal RotateWorldOffset
     sra $a1, $a1, 16
    lhu $v0, 0x28($sp)
    nop
    addu $v0, $s2, $v0
    sh $v0, 0x1E($s1)
    lhu $v0, 0x42($s0)
    nop
    subu $v0, $v0, $fp
    sh $v0, 0x48($s0)
    lhu $v0, 0x2C($sp)
    nop
    addu $v0, $s3, $v0
    sh $v0, 0x26($s1)
.L800AB308:
    lw $ra, 0x64($sp)
    lw $fp, 0x60($sp)
    lw $s7, 0x5C($sp)
    lw $s6, 0x58($sp)
    lw $s5, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine world 800AB33C GetBuggyTilt
# WHAT IT DOES: Gives how the model of kind 6 leans with the ground.
# HOW: Copies the two softened angles; the one about y is 0.
# Entry: where to put them. Exit: nothing.
.section .text.GetBuggyTilt, "ax", @progbits
.globl GetBuggyTilt
GetBuggyTilt:
    beq $a0, $zero, .L800AB360
     nop
    lui $v0, %hi(unit6_tilt_x)
    lhu $v0, %lo(unit6_tilt_x)($v0)
    lui $v1, %hi(unit6_tilt_z)
    lhu $v1, %lo(unit6_tilt_z)($v1)
    sh $zero, 0x2($a0)
    sh $v0, 0x0($a0)
    sh $v1, 0x4($a0)
.L800AB360:
    jr $ra
     nop

# @routine world 800AB368 DrawEntityShadowIfNeeded
# WHAT IT DOES: Draws the shadow of a model, where it has one.
# HOW: Kinds 0 to 2 but in poses 2 to 5, and kinds 4, 19, 41 and 42, have one on some kinds of ground, the
#      player's only while its height is not softened. Kinds 3 and 11 always have one.
# Entry: the model. Exit: nothing.
.section .text.DrawEntityShadowIfNeeded, "ax", @progbits
.globl DrawEntityShadowIfNeeded
DrawEntityShadowIfNeeded:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $s0, $zero, .L800AB448
     sw $ra, 0x14($sp)
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    beq $v0, $zero, .L800AB448
     nop
    lbu $v0, 0x51($s0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800AB448
     nop
    lbu $a1, 0x50($s0)
    jal IsWorldModelInMask
     ori $a0, $zero, 0x7
    beq $v0, $zero, .L800AB3D0
     nop
    lbu $v0, 0x5D($s0)
    nop
    addiu $v0, $v0, -0x2
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L800AB3E4
     nop
.L800AB3D0:
    lbu $a0, 0x50($s0)
    jal IsChocoboModel
     nop
    beq $v0, $zero, .L800AB428
     nop
.L800AB3E4:
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    bne $s0, $v0, .L800AB40C
     lui $v1, 0x311B
    lui $v0, %hi(player_height_step)
    lw $v0, %lo(player_height_step)($v0)
    nop
    bne $v0, $zero, .L800AB428
     nop
.L800AB40C:
    lhu $v0, 0x4A($s0)
    ori $v1, $v1, 0x6F05
    andi $v0, $v0, 0x1F
    srav $v1, $v1, $v0
    andi $v1, $v1, 0x1
    bne $v1, $zero, .L800AB440
     nop
.L800AB428:
    lbu $v1, 0x50($s0)
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800AB440
     ori $v0, $zero, 0xB
    bne $v1, $v0, .L800AB448
     nop
.L800AB440:
    jal DrawWorldEntityShadow
     addu $a0, $s0, $zero
.L800AB448:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800AB45C MapUnitEndFrame
# WHAT IT DOES: Ends the frame for a model.
# HOW: Forgets the model it ran into once one of the two has moved, and keeps its place as the last one.
# Entry: the model. Exit: nothing.
.section .text.MapUnitEndFrame, "ax", @progbits
.globl MapUnitEndFrame
MapUnitEndFrame:
    addu $a2, $a0, $zero
    lw $v1, 0x4($a2)
    nop
    beq $v1, $zero, .L800AB49C
     nop
    lbu $v0, 0x51($a2)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800AB498
     nop
    lbu $v0, 0x51($v1)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800AB49C
     nop
.L800AB498:
    sw $zero, 0x4($a2)
.L800AB49C:
    lw $v0, 0xC($a2)
    lw $v1, 0x10($a2)
    lw $a0, 0x14($a2)
    lw $a1, 0x18($a2)
    sw $v0, 0x1C($a2)
    sw $v1, 0x20($a2)
    sw $a0, 0x24($a2)
    sw $a1, 0x28($a2)
    jr $ra
     nop

# @routine world 800AB4C4 StartWorldEntityFrame
# WHAT IT DOES: Ends the frame for all models on the map.
# HOW: Calls MapUnitEndFrame for each, then clears the three flags that hold for one frame.
# Entry: nothing. Exit: nothing.
.section .text.StartWorldEntityFrame, "ax", @progbits
.globl StartWorldEntityFrame
StartWorldEntityFrame:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(active_units)
    lw $s0, %lo(active_units)($s0)
    nop
    beq $s0, $zero, .L800AB4F8
     sw $ra, 0x14($sp)
.L800AB4E0:
    jal MapUnitEndFrame
     addu $a0, $s0, $zero
    lw $s0, 0x0($s0)
    nop
    bne $s0, $zero, .L800AB4E0
     nop
.L800AB4F8:
    lui $s0, %hi(active_units)
    lw $s0, %lo(active_units)($s0)
    nop
    beq $s0, $zero, .L800AB52C
     nop
.L800AB50C:
    lbu $v0, 0x51($s0)
    nop
    andi $v0, $v0, 0xF8
    sb $v0, 0x51($s0)
    lw $s0, 0x0($s0)
    nop
    bne $s0, $zero, .L800AB50C
     nop
.L800AB52C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800AB540 DrawWorldEntities
# WHAT IT DOES: Draws all models on the map and then their shadows.
# HOW: Goes through the list twice.
# Entry: nothing. Exit: nothing.
.section .text.DrawWorldEntities, "ax", @progbits
.globl DrawWorldEntities
DrawWorldEntities:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(active_units)
    lw $s0, %lo(active_units)($s0)
    nop
    beq $s0, $zero, .L800AB574
     sw $ra, 0x14($sp)
.L800AB55C:
    jal PrepareWorldEntity
     addu $a0, $s0, $zero
    lw $s0, 0x0($s0)
    nop
    bne $s0, $zero, .L800AB55C
     nop
.L800AB574:
    lui $s0, %hi(active_units)
    lw $s0, %lo(active_units)($s0)
    nop
    beq $s0, $zero, .L800AB5A0
     nop
.L800AB588:
    jal DrawEntityShadowIfNeeded
     addu $a0, $s0, $zero
    lw $s0, 0x0($s0)
    nop
    bne $s0, $zero, .L800AB588
     nop
.L800AB5A0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
