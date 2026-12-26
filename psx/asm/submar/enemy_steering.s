# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine submar 800A32C8 AimEnemySubs
# WHAT IT DOES: Works out the angles at which each enemy heads for the next point of its route.
# HOW: The direction to the point and the direction up give the direction to the side; when the two lie in one
#      line, one of the other axes takes the place of up. The pitch follows from the way's height and its flat
#      length, the heading from the side. The roll is always 0.
# Entry: the enemies. Exit: their wanted angles.
.section .text.AimEnemySubs, "ax", @progbits
.globl AimEnemySubs
AimEnemySubs:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_1F800010)
    sw $s2, 0x18($sp)
    lui $s2, %hi(enemy_subs)
    addiu $s2, $s2, %lo(enemy_subs)
    sw $s3, 0x1C($sp)
    lui $s3, 0x1F80
    ori $s3, $s3, 0x10
    sw $s1, 0x14($sp)
    addiu $s1, $s2, 0x28
    sw $ra, 0x20($sp)
.L800A32F8:
    lw $v0, 0xC($s1)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800A34FC
     addu $a0, $s0, $zero
    lw $v0, 0x30($s1)
    lw $v1, 0x0($s2)
    lw $v0, 0x0($v0)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    sw $v0, %lo(D_1F800000)($s0)
    lw $v0, 0x30($s1)
    lw $v1, -0x24($s1)
    lw $v0, 0x4($v0)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    sw $v0, %lo(D_1F800004)($s0)
    lw $v0, 0x30($s1)
    lw $v1, -0x20($s1)
    lw $v0, 0x8($v0)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    jal MakeEnemySubUnitVector
     sw $v0, %lo(D_1F800008)($s0)
    lw $v0, %lo(D_1F800004)($s0)
    lw $a2, %lo(D_1F800000)($s0)
    nop
    .word 0x48C60000         # ctc2 $a2, $0
    .word 0x48C21000         # ctc2 $v0, $2
    lw $v0, %lo(D_1F800008)($s0)
    nop
    .word 0x48C22000         # ctc2 $v0, $4
    lui $v0, %hi(sub_up_direction)
    addiu $v0, $v0, %lo(sub_up_direction)
    lwc2 $9, 0x0($v0)
    lwc2 $10, 0x4($v0)
    lwc2 $11, 0x8($v0)
    nop
    nop
    .word 0x4B78000C         # cop2 0x178000C
    swc2 $25, %lo(D_1F800010)($s0)
    swc2 $26, %lo(D_1F800014)($s0)
    swc2 $27, %lo(D_1F800018)($s0)
    jal MakeEnemySubUnitVector
     addu $a0, $s3, $zero
    bne $v0, $zero, .L800A3430
     nop
    lui $v0, %hi(sub_back_axis)
    addiu $v0, $v0, %lo(sub_back_axis)
    lwc2 $9, 0x0($v0)
    lwc2 $10, 0x4($v0)
    lwc2 $11, 0x8($v0)
    nop
    nop
    .word 0x4B78000C         # cop2 0x178000C
    swc2 $25, %lo(D_1F800010)($s0)
    swc2 $26, %lo(D_1F800014)($s0)
    swc2 $27, %lo(D_1F800018)($s0)
    jal MakeEnemySubUnitVector
     addu $a0, $s3, $zero
    bne $v0, $zero, .L800A3430
     nop
    lui $v0, %hi(sub_left_axis)
    addiu $v0, $v0, %lo(sub_left_axis)
    lwc2 $9, 0x0($v0)
    lwc2 $10, 0x4($v0)
    lwc2 $11, 0x8($v0)
    nop
    nop
    .word 0x4B78000C         # cop2 0x178000C
    swc2 $25, %lo(D_1F800010)($s0)
    swc2 $26, %lo(D_1F800014)($s0)
    swc2 $27, %lo(D_1F800018)($s0)
    jal MakeEnemySubUnitVector
     addu $a0, $s3, $zero
.L800A3430:
    lwc2 $9, %lo(D_1F800000)($s0)
    mtc2 $zero, $10
    lwc2 $11, %lo(D_1F800008)($s0)
    nop
    nop
    .word 0x4AA00428         # cop2 0x0A00428
    mfc2 $t4, $25
    mfc2 $t5, $27
    nop
    addu $t4, $t4, $t5
    mtc2 $t4, $30
    nop
    nop
    mfc2 $t6, $31
    nop
    sra $t6, $t6, 1
    sll $t6, $t6, 1
    ori $t5, $zero, 0x1F
    subu $t5, $t5, $t6
    srl $v0, $t5, 31
    addu $t5, $t5, $v0
    ori $v0, $zero, 0x20
    bne $t6, $v0, .L800A3494
     sra $t5, $t5, 1
    addu $t4, $zero, $zero
.L800A3494:
    slti $v0, $t6, 0x18
    beq $v0, $zero, .L800A34AC
     ori $v0, $zero, 0x18
    subu $v0, $v0, $t6
    j .L800A34B4
     srav $t4, $t4, $v0
.L800A34AC:
    addiu $t6, $t6, -0x18
    sllv $t4, $t4, $t6
.L800A34B4:
    sll $t4, $t4, 1
    lui $at, %hi(sub_view_length)
    addiu $at, $at, %lo(sub_view_length)
    addu $at, $at, $t4
    lhu $a1, 0x0($at)
    lw $a0, %lo(D_1F800004)($s0)
    sllv $a1, $a1, $t5
    jal GetEnemySubAngle
     sra $a1, $a1, 12
    subu $v0, $zero, $v0
    sh $v0, -0x4($s1)
    lw $a0, %lo(D_1F800018)($s0)
    lw $a1, %lo(D_1F800010)($s0)
    jal GetEnemySubAngle
     nop
    subu $v0, $zero, $v0
    sh $v0, -0x2($s1)
    sh $zero, 0x0($s1)
.L800A34FC:
    addiu $s2, $s2, 0x74
    lui $v0, %hi(sea_map)
    addiu $v0, $v0, %lo(sea_map)
    sltu $v0, $s2, $v0
    bne $v0, $zero, .L800A32F8
     addiu $s1, $s1, 0x74
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine submar 800A3534 GetEnemySubAngle
# WHAT IT DOES: Gives the angle of a slope.
# HOW: A table of 1024 values covers an eighth of the circle; the rest follows by turning the slope over.
# Entry: the height and the length. Exit: the angle, 4096 to a full turn, from -2048 to 2048.
.section .text.GetEnemySubAngle, "ax", @progbits
.globl GetEnemySubAngle
GetEnemySubAngle:
    bgez $a0, .L800A3540
     addu $a2, $a0, $zero
    subu $a2, $zero, $a0
.L800A3540:
    bgez $a1, .L800A354C
     addu $v1, $a1, $zero
    subu $v1, $zero, $a1
.L800A354C:
    bne $v1, $zero, .L800A3564
     slt $v0, $a2, $v1
    bne $a2, $zero, .L800A35D0
     ori $v1, $zero, 0x400
    j .L800A35EC
     addu $v0, $zero, $zero
.L800A3564:
    bne $v0, $zero, .L800A357C
     addu $a3, $zero, $zero
    addu $a3, $v1, $zero
    addu $v1, $a2, $zero
    addu $a2, $a3, $zero
    ori $a3, $zero, 0x1
.L800A357C:
    lui $v0, 0x1F
    ori $v0, $v0, 0xFFFF
    slt $v0, $v0, $a2
    bne $v0, $zero, .L800A3598
     nop
    j .L800A359C
     sll $a2, $a2, 10
.L800A3598:
    sra $v1, $v1, 10
.L800A359C:
    div $zero, $a2, $v1
    nop
    mflo $v1
    andi $v1, $v1, 0x3FF
    sll $v0, $v1, 1
    lui $at, %hi(arctangents)
    addiu $at, $at, %lo(arctangents)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    ori $v0, $zero, 0x1
    bne $a3, $v0, .L800A35D0
     ori $v0, $zero, 0x400
    subu $v1, $v0, $v1
.L800A35D0:
    bgez $a1, .L800A35DC
     ori $v0, $zero, 0x800
    subu $v1, $v0, $v1
.L800A35DC:
    bgez $a0, .L800A35EC
     addu $v0, $v1, $zero
    subu $v1, $zero, $v1
    addu $v0, $v1, $zero
.L800A35EC:
    jr $ra
     nop

# @routine submar 800A35F4 MakeEnemySubUnitVector
# WHAT IT DOES: Makes a direction 4096 long.
# HOW: The sum of the squares is brought to eight bits, and two tables give its root and the inverse of the root.
# Entry: the direction, up to 0x7FFF each way. Exit: the direction; its length before is returned.
.section .text.MakeEnemySubUnitVector, "ax", @progbits
.globl MakeEnemySubUnitVector
MakeEnemySubUnitVector:
    addu $t0, $a0, $zero
    lw $a0, 0x0($t0)
    lw $a1, 0x4($t0)
    lw $a2, 0x8($t0)
    mtc2 $a0, $9
    mtc2 $a1, $10
    mtc2 $a2, $11
    nop
    nop
    .word 0x4AA00428         # cop2 0x0A00428
    mfc2 $a3, $25
    mfc2 $v0, $26
    mfc2 $v1, $27
    addu $a3, $a3, $v0
    addu $a3, $a3, $v1
    mtc2 $a3, $30
    mtc2 $a0, $9
    mtc2 $a1, $10
    mtc2 $a2, $11
    mfc2 $a0, $31
    nop
    sra $v0, $a0, 1
    sll $a0, $v0, 1
    ori $v0, $zero, 0x1F
    subu $v0, $v0, $a0
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $a1, $v0, 1
    ori $v0, $zero, 0x20
    bne $a0, $v0, .L800A3674
     slti $v0, $a0, 0x18
    addu $a3, $zero, $zero
.L800A3674:
    beq $v0, $zero, .L800A3688
     ori $v0, $zero, 0x18
    subu $v0, $v0, $a0
    j .L800A3690
     srav $a3, $a3, $v0
.L800A3688:
    addiu $v0, $a0, -0x18
    sllv $a3, $a3, $v0
.L800A3690:
    sll $v1, $a3, 1
    lui $at, %hi(D_800AD58C)
    addiu $at, $at, %lo(D_800AD58C)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    mtc2 $v0, $8
    lui $at, %hi(sub_view_length)
    addiu $at, $at, %lo(sub_view_length)
    addu $at, $at, $v1
    lhu $a3, 0x0($at)
    .word 0x4B90003D         # cop2 0x190003D
    sllv $v0, $a3, $a1
    sra $a3, $v0, 12
    mfc2 $v0, $25
    mfc2 $v1, $26
    mfc2 $a0, $27
    srav $v0, $v0, $a1
    srav $v1, $v1, $a1
    srav $a0, $a0, $a1
    sw $v0, 0x0($t0)
    addu $v0, $a3, $zero
    sw $v1, 0x4($t0)
    jr $ra
     sw $a0, 0x8($t0)

# @routine submar 800A36F4 UpdateEnemySubs
# WHAT IT DOES: Moves the enemies on by a frame, and lets them sink, notice the player and shoot.
# HOW: Each turns by a small step toward its wanted angles and goes along its heading, unless that leads out of the
#      sea. One without hull sinks until it lies on the ground. The direction to the player tells whether the player
#      looks at it and whether it looks at him. A point of the route that is near enough makes way for the next. An
#      enemy that is alarmed, looks at the player and has a loaded tube puts a torpedo into a free place of the
#      upper sixteen. The ring of the sonar raises the alarm by a level, and a timer lowers it. Last the tubes load.
# Entry: the player, the enemies, the sonar. Exit: the enemies, the torpedoes, the counts of the sinking and sunk.
.section .text.UpdateEnemySubs, "ax", @progbits
.globl UpdateEnemySubs
UpdateEnemySubs:
    addiu $sp, $sp, -0x10
    lui $t2, %hi(enemy_subs)
    addiu $t2, $t2, %lo(enemy_subs)
    lui $t8, %hi(sin_cos_rows)
    addiu $t8, $t8, %lo(sin_cos_rows)
    ori $t7, $zero, 0x800
    lui $t5, %hi(player_sub)
    addiu $t5, $t5, %lo(player_sub)
    lui $t3, %hi(torpedoes)
    addiu $t3, $t3, %lo(torpedoes)
    lui $t6, %hi(D_800B1E80)
    addiu $t6, $t6, %lo(D_800B1E80)
    addiu $t0, $t2, 0x3C
.L800A3728:
    lw $v0, -0x8($t0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800A38B0
     nop
    lh $v0, -0x18($t0)
    lh $v1, -0x20($t0)
    addiu $v0, $v0, 0x1000
    andi $v0, $v0, 0xFFF
    addiu $v1, $v1, 0x1000
    andi $v1, $v1, 0xFFF
    subu $a0, $v0, $v1
    slti $v0, $a0, 0x801
    bne $v0, $zero, .L800A376C
     slti $v0, $a0, -0x800
    addiu $a0, $a0, -0x1000
    slti $v0, $a0, -0x800
.L800A376C:
    beq $v0, $zero, .L800A3778
     nop
    addiu $a0, $a0, 0x1000
.L800A3778:
    blez $a0, .L800A3788
     nop
    j .L800A3794
     ori $a0, $zero, 0x4
.L800A3788:
    bgez $a0, .L800A3794
     nop
    addiu $a0, $zero, -0x4
.L800A3794:
    addu $v1, $v1, $a0
    slti $v0, $v1, 0x801
    bne $v0, $zero, .L800A37AC
     slti $v0, $v1, -0x800
    addiu $v1, $v1, -0x1000
    slti $v0, $v1, -0x800
.L800A37AC:
    beq $v0, $zero, .L800A37B8
     nop
    addiu $v1, $v1, 0x1000
.L800A37B8:
    lh $v0, -0x16($t0)
    sh $v1, -0x20($t0)
    lh $v1, -0x1E($t0)
    addiu $v0, $v0, 0x1000
    andi $v0, $v0, 0xFFF
    addiu $v1, $v1, 0x1000
    andi $v1, $v1, 0xFFF
    subu $a0, $v0, $v1
    slti $v0, $a0, 0x801
    bne $v0, $zero, .L800A37EC
     slti $v0, $a0, -0x800
    addiu $a0, $a0, -0x1000
    slti $v0, $a0, -0x800
.L800A37EC:
    beq $v0, $zero, .L800A37F8
     nop
    addiu $a0, $a0, 0x1000
.L800A37F8:
    blez $a0, .L800A3808
     nop
    j .L800A3814
     ori $a0, $zero, 0x8
.L800A3808:
    bgez $a0, .L800A3814
     nop
    addiu $a0, $zero, -0x8
.L800A3814:
    addu $v1, $v1, $a0
    slti $v0, $v1, 0x801
    bne $v0, $zero, .L800A382C
     slti $v0, $v1, -0x800
    addiu $v1, $v1, -0x1000
    slti $v0, $v1, -0x800
.L800A382C:
    beq $v0, $zero, .L800A383C
     sll $v0, $v1, 16
    addiu $v1, $v1, 0x1000
    sll $v0, $v1, 16
.L800A383C:
    sra $v0, $v0, 16
    addiu $v0, $v0, 0x1000
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    lh $a0, -0x20($t0)
    addu $v0, $v0, $t8
    sh $v1, -0x1E($t0)
    lh $v1, 0x0($v0)
    addiu $a0, $a0, 0x1000
    andi $a0, $a0, 0xFFF
    sll $a0, $a0, 2
    addu $a0, $a0, $t8
    lh $a1, 0x2($a0)
    nop
    mult $a1, $v1
    lhu $v0, 0x2($v0)
    mflo $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $a1, $v0
    lhu $v0, 0x0($a0)
    nop
    subu $v0, $zero, $v0
    sh $v0, -0x26($t0)
    sra $v0, $v1, 12
    sh $v0, -0x28($t0)
    mflo $a1
    sra $v0, $a1, 12
    sh $v0, -0x24($t0)
.L800A38B0:
    lw $v1, -0x8($t0)
    nop
    andi $v0, $v1, 0x1
    beq $v0, $zero, .L800A3A2C
     lui $t1, 0x80
    lw $a2, -0x10($t0)
    lh $v0, -0x28($t0)
    nop
    mult $v0, $a2
    mflo $a1
    lh $v0, -0x24($t0)
    nop
    mult $v0, $a2
    mflo $a0
    lh $v0, -0x26($t0)
    nop
    mult $v0, $a2
    lw $v1, 0x0($t2)
    sra $v0, $a1, 12
    addu $a1, $v1, $v0
    lw $v1, -0x34($t0)
    sra $v0, $a0, 12
    addu $a0, $v1, $v0
    lw $v1, -0x38($t0)
    mflo $a3
    sra $v0, $a3, 12
    addu $v1, $v1, $v0
    addu $v0, $a1, $t1
    lui $a3, 0x100
    sltu $v0, $a3, $v0
    bne $v0, $zero, .L800A3948
     lui $v0, 0x40
    sltu $v0, $v0, $v1
    bne $v0, $zero, .L800A3948
     addu $v0, $a0, $t1
    sltu $v0, $a3, $v0
    beq $v0, $zero, .L800A3960
     nop
.L800A3948:
    lw $v0, -0x8($t0)
    addiu $v1, $zero, -0x2
    and $v0, $v0, $v1
    ori $v0, $v0, 0x2
    j .L800A4338
     sw $v0, -0x8($t0)
.L800A3960:
    sw $a1, 0x0($t2)
    sra $a1, $a1, 12
    sw $a0, -0x34($t0)
    sra $a0, $a0, 12
    addiu $v0, $a1, 0x800
    bgez $v0, .L800A3980
     sw $v1, -0x38($t0)
    addiu $v0, $a1, 0x83F
.L800A3980:
    sra $a1, $v0, 6
    bgez $a1, .L800A3994
     slti $v0, $a1, 0x40
    addu $a1, $zero, $zero
    slti $v0, $a1, 0x40
.L800A3994:
    bne $v0, $zero, .L800A39A0
     subu $v0, $t7, $a0
    ori $a1, $zero, 0x3F
.L800A39A0:
    bgez $v0, .L800A39B0
     sra $a0, $v0, 6
    addiu $v0, $v0, 0x3F
    sra $a0, $v0, 6
.L800A39B0:
    bgez $a0, .L800A39C0
     slti $v0, $a0, 0x40
    addu $a0, $zero, $zero
    slti $v0, $a0, 0x40
.L800A39C0:
    bne $v0, $zero, .L800A39D0
     sll $v0, $a0, 6
    ori $a0, $zero, 0x3F
    sll $v0, $a0, 6
.L800A39D0:
    lw $v1, -0xC($t0)
    addu $v0, $v0, $a1
    sw $v0, 0x34($t0)
    subu $v1, $v1, $a2
    addiu $v0, $v1, 0x8
    sltiu $v0, $v0, 0x11
    bne $v0, $zero, .L800A3A04
     nop
    bgez $v1, .L800A39FC
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x7
.L800A39FC:
    j .L800A3A20
     sra $v1, $v0, 3
.L800A3A04:
    blez $v1, .L800A3A14
     nop
    j .L800A3A20
     ori $v1, $zero, 0x1
.L800A3A14:
    bgez $v1, .L800A3A20
     nop
    addiu $v1, $zero, -0x1
.L800A3A20:
    addu $a2, $a2, $v1
    j .L800A3B50
     sw $a2, -0x10($t0)
.L800A3A2C:
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L800A3B50
     nop
    lw $v0, -0x34($t0)
    nop
    sra $v0, $v0, 12
    subu $v1, $t7, $v0
    bgez $v1, .L800A3A54
     nop
    addiu $v1, $v1, 0x3F
.L800A3A54:
    lw $v0, 0x0($t2)
    nop
    sra $a1, $v0, 12
    addiu $a0, $a1, 0x800
    sra $v0, $v1, 6
    bgez $a0, .L800A3A74
     sll $v1, $v0, 6
    addiu $a0, $a1, 0x83F
.L800A3A74:
    sra $v0, $a0, 6
    addu $v0, $v1, $v0
    sll $v0, $v0, 4
    lui $at, %hi(D_800B5F5A)
    addiu $at, $at, %lo(D_800B5F5A)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    lw $a0, -0x38($t0)
    sll $v0, $v0, 12
    slt $v0, $a0, $v0
    beq $v0, $zero, .L800A3B24
     addiu $v0, $a0, 0x800
    lh $v1, -0x20($t0)
    sw $v0, -0x38($t0)
    addu $v0, $v1, $zero
    slti $v1, $v1, -0x2FF
    bne $v1, $zero, .L800A3AC0
     addiu $v0, $v0, -0x4
    sh $v0, -0x20($t0)
.L800A3AC0:
    lh $v0, -0x1C($t0)
    nop
    addu $a0, $v0, $zero
    slti $v0, $v0, -0x2FF
    bne $v0, $zero, .L800A3B50
     addiu $v0, $a0, -0x4
    lh $v1, -0x28($t0)
    nop
    bgez $v1, .L800A3AEC
     sh $v0, -0x1C($t0)
    addiu $v1, $v1, 0x3
.L800A3AEC:
    lw $v0, 0x0($t2)
    sra $v1, $v1, 2
    addu $v0, $v0, $v1
    sw $v0, 0x0($t2)
    lh $v1, -0x24($t0)
    nop
    bgez $v1, .L800A3B10
     nop
    addiu $v1, $v1, 0x3
.L800A3B10:
    lw $v0, -0x34($t0)
    sra $v1, $v1, 2
    addu $v0, $v0, $v1
    j .L800A3B50
     sw $v0, -0x34($t0)
.L800A3B24:
    lui $a0, %hi(enemy_subs_sunk)
    addiu $a0, $a0, %lo(enemy_subs_sunk)
    lui $a1, %hi(enemy_subs_sinking)
    addiu $a1, $a1, %lo(enemy_subs_sinking)
    sw $zero, -0x8($t0)
    lw $v0, 0x0($a0)
    lw $v1, 0x0($a1)
    addiu $v0, $v0, 0x1
    addiu $v1, $v1, -0x1
    sw $v0, 0x0($a0)
    sw $v1, 0x0($a1)
.L800A3B50:
    lw $v0, -0x8($t0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A3C44
     nop
    lw $v1, 0x1C($t0)
    lw $v0, 0x0($t2)
    lw $a1, 0x0($v1)
    lw $a0, 0x4($v1)
    subu $a1, $a1, $v0
    lw $v0, -0x38($t0)
    sra $a1, $a1, 12
    subu $a0, $a0, $v0
    lw $v0, 0x8($v1)
    lw $v1, -0x34($t0)
    sra $a0, $a0, 12
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    mtc2 $a1, $9
    mtc2 $a0, $10
    mtc2 $v0, $11
    nop
    nop
    .word 0x4AA00428         # cop2 0x0A00428
    mfc2 $a1, $25
    mfc2 $v0, $26
    mfc2 $v1, $27
    addu $a1, $a1, $v0
    addu $a1, $a1, $v1
    mtc2 $a1, $30
    nop
    nop
    mfc2 $a0, $31
    nop
    sra $v0, $a0, 1
    sll $a0, $v0, 1
    ori $v0, $zero, 0x1F
    subu $v0, $v0, $a0
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v1, $v0, 1
    ori $v0, $zero, 0x20
    bne $a0, $v0, .L800A3C04
     slti $v0, $a0, 0x18
    addu $a1, $zero, $zero
.L800A3C04:
    beq $v0, $zero, .L800A3C18
     ori $v0, $zero, 0x18
    subu $v0, $v0, $a0
    j .L800A3C20
     srav $a1, $a1, $v0
.L800A3C18:
    addiu $v0, $a0, -0x18
    sllv $a1, $a1, $v0
.L800A3C20:
    sll $v0, $a1, 1
    lui $at, %hi(sub_view_length)
    addiu $at, $at, %lo(sub_view_length)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sllv $v0, $v0, $v1
    sra $a1, $v0, 12
    sw $a1, 0x20($t0)
.L800A3C44:
    lw $v0, -0x8($t0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800A3E74
     nop
    lw $a2, 0x0($t2)
    lw $v0, 0x0($t5)
    lw $a1, -0x38($t0)
    lw $a0, -0x34($t0)
    subu $a2, $a2, $v0
    lw $v0, 0x4($t5)
    sra $a2, $a2, 12
    subu $a1, $a1, $v0
    lw $v0, 0x8($t5)
    sra $a1, $a1, 12
    subu $a0, $a0, $v0
    sra $a0, $a0, 12
    mtc2 $a2, $9
    mtc2 $a1, $10
    mtc2 $a0, $11
    nop
    nop
    .word 0x4AA00428         # cop2 0x0A00428
    sh $a2, 0x10($t0)
    sh $a1, 0x12($t0)
    sh $a0, 0x14($t0)
    mfc2 $a3, $25
    mfc2 $v0, $26
    mfc2 $v1, $27
    addu $a3, $a3, $v0
    addu $a3, $a3, $v1
    mtc2 $a3, $30
    mtc2 $a2, $9
    mtc2 $a1, $10
    mtc2 $a0, $11
    mfc2 $a0, $31
    nop
    sra $v0, $a0, 1
    sll $a0, $v0, 1
    ori $v0, $zero, 0x1F
    subu $v0, $v0, $a0
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $a2, $v0, 1
    ori $v0, $zero, 0x20
    bne $a0, $v0, .L800A3D04
     slti $v0, $a0, 0x18
    addu $a3, $zero, $zero
.L800A3D04:
    beq $v0, $zero, .L800A3D18
     ori $v0, $zero, 0x18
    subu $v0, $v0, $a0
    j .L800A3D20
     srav $a3, $a3, $v0
.L800A3D18:
    addiu $v0, $a0, -0x18
    sllv $a3, $a3, $v0
.L800A3D20:
    sll $v1, $a3, 1
    lui $at, %hi(D_800AD58C)
    addiu $at, $at, %lo(D_800AD58C)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    mtc2 $v0, $8
    lui $at, %hi(sub_view_length)
    addiu $at, $at, %lo(sub_view_length)
    addu $at, $at, $v1
    lhu $a3, 0x0($at)
    .word 0x4B90003D         # cop2 0x190003D
    sllv $v0, $a3, $a2
    sra $v0, $v0, 12
    sw $v0, 0x4($t0)
    mfc2 $v1, $25
    mfc2 $a1, $26
    mfc2 $a0, $27
    srav $v1, $v1, $a2
    srav $a1, $a1, $a2
    srav $a0, $a0, $a2
    andi $a2, $v1, 0xFFFF
    sll $v0, $a1, 16
    or $v0, $a2, $v0
    .word 0x48C24000         # ctc2 $v0, $8
    andi $v0, $a0, 0xFFFF
    subu $v1, $zero, $v1
    sll $v1, $v1, 16
    or $v0, $v0, $v1
    .word 0x48C24800         # ctc2 $v0, $9
    subu $a1, $zero, $a1
    andi $a1, $a1, 0xFFFF
    subu $a0, $zero, $a0
    sll $a0, $a0, 16
    or $v0, $a1, $a0
    .word 0x48C25000         # ctc2 $v0, $10
    lui $t9, %hi(D_800AE8FC)
    addiu $t9, $t9, %lo(D_800AE8FC)
    lwc2 $0, 0x0($t9)
    lwc2 $1, 0x4($t9)
    nop
    nop
    .word 0x4A4A6012         # cop2 0x04A6012
    lui $t9, %hi(D_800AE8EC)
    addiu $t9, $t9, %lo(D_800AE8EC)
    lwc2 $2, 0x0($t9)
    lwc2 $3, 0x4($t9)
    addiu $v0, $t2, 0x14
    lwc2 $4, 0x0($v0)
    lwc2 $5, 0x4($v0)
    mfc2 $a0, $25
    nop
    .word 0x4A4AE012         # cop2 0x04AE012
    lui $v0, %hi(enemy_ahead_limit)
    lw $v0, %lo(enemy_ahead_limit)($v0)
    nop
    slt $v0, $a0, $v0
    beq $v0, $zero, .L800A3E18
     addiu $v1, $zero, -0x5
    lw $v0, -0x8($t0)
    j .L800A3E24
     and $v0, $v0, $v1
.L800A3E18:
    lw $v0, -0x8($t0)
    nop
    ori $v0, $v0, 0x4
.L800A3E24:
    sw $v0, -0x8($t0)
    sw $a0, 0x8($t0)
    mfc2 $a0, $25
    nop
    .word 0x4A4B6012         # cop2 0x04B6012
    sw $a0, 0xC($t0)
    mfc2 $a0, $26
    lui $v0, %hi(enemy_sight_limit)
    lw $v0, %lo(enemy_sight_limit)($v0)
    nop
    slt $v0, $a0, $v0
    beq $v0, $zero, .L800A3E64
     addiu $v1, $zero, -0x9
    lw $v0, -0x8($t0)
    j .L800A3E70
     and $v0, $v0, $v1
.L800A3E64:
    lw $v0, -0x8($t0)
    nop
    ori $v0, $v0, 0x8
.L800A3E70:
    sw $v0, -0x8($t0)
.L800A3E74:
    lw $v0, -0x8($t0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800A4338
     nop
    lw $v0, -0x2C($t0)
    nop
    bgtz $v0, .L800A3EC4
     ori $v0, $zero, 0x20
    lui $v1, %hi(enemy_subs_sinking)
    addiu $v1, $v1, %lo(enemy_subs_sinking)
    sw $v0, -0x8($t0)
    sw $zero, -0x4($t0)
    sw $zero, 0x0($t0)
    sw $zero, -0x2C($t0)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    j .L800A4338
     sw $v0, 0x0($v1)
.L800A3EC4:
    lw $a0, 0x1C($t0)
    lw $v0, 0x20($t0)
    lw $v1, 0x10($a0)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A3EF8
     nop
    lw $v0, 0x18($a0)
    nop
    sw $v0, 0x1C($t0)
    lw $v0, 0x14($v0)
    nop
    sw $v0, -0xC($t0)
.L800A3EF8:
    lw $v0, -0x8($t0)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L800A4120
     nop
    lui $v0, %hi(enemies_may_shoot)
    lw $v0, %lo(enemies_may_shoot)($v0)
    nop
    beq $v0, $zero, .L800A4120
     nop
    lw $v0, -0x4($t0)
    nop
    beq $v0, $zero, .L800A4120
     nop
    lui $a1, %hi(D_800F6030)
    addiu $a1, $a1, %lo(D_800F6030)
    addu $a0, $t2, $zero
.L800A3F3C:
    lw $v1, 0x60($a0)
    lui $v0, 0x2
    bne $v1, $v0, .L800A4110
     addiu $v0, $t2, 0x10
    ori $a2, $zero, 0x10
    addu $t4, $a0, $zero
    addiu $t1, $a1, 0xC80
    addiu $a1, $t3, 0xC80
    ori $a3, $zero, 0xC80
.L800A3F60:
    lw $v1, 0x7C($a1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A40F0
     nop
    lw $v0, 0x4($t0)
    nop
    slti $v0, $v0, 0x200
    beq $v0, $zero, .L800A4120
     nop
    lw $v0, 0x0($t2)
    nop
    sw $v0, 0x0($a1)
    lw $v0, -0x38($t0)
    nop
    sw $v0, 0x4($a1)
    lw $v0, -0x34($t0)
    nop
    sw $v0, 0x8($a1)
    lw $v0, 0x0($t2)
    nop
    sra $v0, $v0, 12
    sh $v0, 0xA0($a1)
    lw $v0, -0x38($t0)
    nop
    sra $v0, $v0, 12
    sh $v0, 0xA2($a1)
    lw $v0, -0x34($t0)
    nop
    sra $v0, $v0, 12
    sh $v0, 0xA4($a1)
    lw $v0, 0x0($t5)
    nop
    sw $v0, 0x10($a1)
    lw $v0, 0x4($t5)
    nop
    sw $v0, 0x14($a1)
    lw $v0, 0x8($t5)
    nop
    sw $v0, 0x18($a1)
    lhu $v0, -0x20($t0)
    nop
    sh $v0, 0x20($a1)
    lhu $v0, -0x1E($t0)
    nop
    sh $v0, 0x22($a1)
    lhu $v0, -0x1C($t0)
    nop
    sh $v0, 0x24($a1)
    lw $v0, 0x0($t6)
    nop
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    sw $v0, 0x70($a1)
    lw $a0, 0x4($t6)
    lui $v1, %hi(torpedo_trail_time)
    lw $v1, %lo(torpedo_trail_time)($v1)
    ori $v0, $zero, 0x2
    sw $v0, 0x7C($a1)
    sw $t5, 0x84($a1)
    sw $v1, 0x88($a1)
    addiu $v1, $t3, 0xA0
    addu $v1, $a3, $v1
    addiu $v0, $v1, 0x8
    sw $v1, 0x8C($a1)
    sw $a0, 0x74($a1)
    sw $v0, 0x90($a1)
    addiu $v0, $v1, 0x10
    sw $v0, 0x94($a1)
    addiu $v0, $v1, 0x18
    sw $v0, 0x98($a1)
    addiu $v0, $v1, 0x20
    addu $a0, $t3, $a3
    sw $v0, 0x9C($a1)
    addiu $v0, $t3, 0xA8
    lw $v1, 0x0($v1)
    lw $a0, 0xA4($a0)
    addu $v0, $a3, $v0
    sw $v1, 0x0($v0)
    addiu $v0, $t3, 0xAC
    addu $v0, $a3, $v0
    sw $a0, 0x0($v0)
    addiu $v0, $t3, 0xB0
    addu $v0, $a3, $v0
    sw $v1, 0x0($v0)
    addiu $v0, $t3, 0xB4
    addu $v0, $a3, $v0
    sw $a0, 0x0($v0)
    addiu $v0, $t3, 0xB8
    addu $v0, $a3, $v0
    sw $v1, 0x0($v0)
    addiu $v0, $t3, 0xBC
    addu $v0, $a3, $v0
    sw $a0, 0x0($v0)
    addiu $v0, $t3, 0xC0
    addu $v0, $a3, $v0
    sw $v1, 0x0($v0)
    sw $a0, 0x0($t1)
    j .L800A4120
     sw $zero, 0x60($t4)
.L800A40F0:
    addiu $t1, $t1, 0xC8
    addiu $a1, $a1, 0xC8
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x20
    bne $v0, $zero, .L800A3F60
     addiu $a3, $a3, 0xC8
    j .L800A4120
     nop
.L800A4110:
    addiu $a0, $a0, 0x4
    slt $v0, $a0, $v0
    bne $v0, $zero, .L800A3F3C
     nop
.L800A4120:
    lw $v1, 0x4($t0)
    lui $v0, %hi(sonar_range)
    lw $v0, %lo(sonar_range)($v0)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A4238
     addiu $v1, $zero, -0x11
    lw $v0, -0x8($t0)
    lui $v1, %hi(sonar_ring_active)
    lw $v1, %lo(sonar_ring_active)($v1)
    ori $v0, $v0, 0x10
    beq $v1, $zero, .L800A424C
     sw $v0, -0x8($t0)
    lui $v1, %hi(sonar_ring_radius)
    lw $v1, %lo(sonar_ring_radius)($v1)
    lw $v0, 0x4($t0)
    nop
    subu $v1, $v1, $v0
    bltz $v1, .L800A4204
     nop
    lui $v0, %hi(sonar_ring_width)
    lw $v0, %lo(sonar_ring_width)($v0)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A4204
     ori $v0, $zero, 0x200
    lw $v1, -0x4($t0)
    nop
    beq $v1, $v0, .L800A41DC
     sltiu $v0, $v1, 0x201
    beq $v0, $zero, .L800A41B0
     nop
    beq $v1, $zero, .L800A41CC
     ori $v0, $zero, 0x100
    j .L800A424C
     nop
.L800A41B0:
    ori $v0, $zero, 0x400
    beq $v1, $v0, .L800A41E8
     nop
    beq $v1, $t7, .L800A41FC
     ori $v0, $zero, 0x2D
    j .L800A424C
     nop
.L800A41CC:
    sw $v0, -0x4($t0)
    ori $v0, $zero, 0x3C
    j .L800A424C
     sw $v0, 0x0($t0)
.L800A41DC:
    ori $v0, $zero, 0x400
    j .L800A41F8
     sw $v0, -0x4($t0)
.L800A41E8:
    ori $v0, $zero, 0x2D
    sw $v1, -0x4($t0)
    j .L800A424C
     sw $v0, 0x0($t0)
.L800A41F8:
    ori $v0, $zero, 0x2D
.L800A41FC:
    j .L800A424C
     sw $v0, 0x0($t0)
.L800A4204:
    lw $v1, -0x4($t0)
    ori $a0, $zero, 0x200
    beq $v1, $a0, .L800A424C
     sltiu $v0, $v1, 0x201
    beq $v0, $zero, .L800A424C
     nop
    beq $v1, $zero, .L800A424C
     ori $v0, $zero, 0x100
    bne $v1, $v0, .L800A424C
     ori $v0, $zero, 0x2D
    sw $a0, -0x4($t0)
    j .L800A424C
     sw $v0, 0x0($t0)
.L800A4238:
    lw $v0, -0x8($t0)
    sw $zero, -0x4($t0)
    sw $zero, 0x0($t0)
    and $v0, $v0, $v1
    sw $v0, -0x8($t0)
.L800A424C:
    lw $v0, 0x0($t0)
    nop
    addiu $v0, $v0, -0x1
    bgez $v0, .L800A42CC
     sw $v0, 0x0($t0)
    lw $v1, -0x4($t0)
    ori $a0, $zero, 0x200
    beq $v1, $a0, .L800A42C4
     sltiu $v0, $v1, 0x201
    beq $v0, $zero, .L800A4290
     nop
    beq $v1, $zero, .L800A42C8
     ori $v0, $zero, 0x100
    beq $v1, $v0, .L800A42C4
     nop
    j .L800A42CC
     sw $zero, 0x0($t0)
.L800A4290:
    ori $v0, $zero, 0x400
    beq $v1, $v0, .L800A42B4
     nop
    bne $v1, $t7, .L800A42C8
     nop
    sw $v0, -0x4($t0)
    ori $v0, $zero, 0x2D
    j .L800A42CC
     sw $v0, 0x0($t0)
.L800A42B4:
    ori $v0, $zero, 0x2D
    sw $a0, -0x4($t0)
    j .L800A42CC
     sw $v0, 0x0($t0)
.L800A42C4:
    sw $zero, -0x4($t0)
.L800A42C8:
    sw $zero, 0x0($t0)
.L800A42CC:
    lui $a1, 0x1
    lui $a3, 0x2
    addu $a0, $t2, $zero
    addiu $a2, $t2, 0x10
.L800A42DC:
    lw $v1, 0x60($a0)
    nop
    and $v0, $v1, $a1
    beq $v0, $zero, .L800A4310
     nop
    andi $v1, $v1, 0xFFFF
    addiu $v1, $v1, -0x1
    bne $v1, $zero, .L800A4308
     andi $v0, $v1, 0xFFFF
    j .L800A4324
     lui $v1, 0x2
.L800A4308:
    j .L800A4324
     or $v1, $v0, $a1
.L800A4310:
    and $v0, $v1, $a3
    bne $v0, $zero, .L800A4324
     nop
    lui $v1, 0x1
    ori $v1, $v1, 0x60
.L800A4324:
    sw $v1, 0x60($a0)
    addiu $a0, $a0, 0x4
    slt $v0, $a0, $a2
    bne $v0, $zero, .L800A42DC
     nop
.L800A4338:
    addiu $t2, $t2, 0x74
    lui $v0, %hi(sea_map)
    addiu $v0, $v0, %lo(sea_map)
    sltu $v0, $t2, $v0
    bne $v0, $zero, .L800A3728
     addiu $t0, $t0, 0x74
    addiu $sp, $sp, 0x10
    jr $ra
     nop

# @routine submar 800A435C LockEnemySub
# WHAT IT DOES: Locks on to the nearest enemy the player looks at.
# HOW: An enemy already locked on to stays the one while it is in range and in front. When it left the range its
#      alarm ends; when it is no longer in front the alarm goes back to low. Then the nearest one with a high alarm
#      takes its place.
# Entry: the enemies. Exit: their alarms.
.section .text.LockEnemySub, "ax", @progbits
.globl LockEnemySub
LockEnemySub:
    lui $v0, %hi(D_800B0924)
    lw $v0, %lo(D_800B0924)($v0)
    lui $a0, %hi(enemy_subs)
    addiu $a0, $a0, %lo(enemy_subs)
    andi $v0, $v0, 0x800
    beq $v0, $zero, .L800A43CC
     nop
    lui $v0, %hi(D_800B0920)
    lw $v0, %lo(D_800B0920)($v0)
    nop
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L800A43A8
     lui $a3, 0x7FFF
    lui $at, %hi(D_800B0924)
    sw $zero, %lo(D_800B0924)($at)
    lui $at, %hi(D_800B0928)
    sw $zero, %lo(D_800B0928)($at)
    j .L800A4418
     nop
.L800A43A8:
    lw $v0, 0x34($a0)
    nop
    andi $v0, $v0, 0x4
    bne $v0, $zero, .L800A449C
     ori $v0, $zero, 0x200
    sw $v0, 0x38($a0)
    ori $v0, $zero, 0x2D
    j .L800A4414
     sw $v0, 0x3C($a0)
.L800A43CC:
    addiu $a0, $a0, 0x74
    lui $v0, %hi(sea_map)
    addiu $v0, $v0, %lo(sea_map)
    sltu $v0, $a0, $v0
    beq $v0, $zero, .L800A4418
     lui $a3, 0x7FFF
    lw $v0, 0x38($a0)
    nop
    andi $v0, $v0, 0x800
    beq $v0, $zero, .L800A43CC
     nop
    lw $v0, 0x34($a0)
    nop
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L800A43A8
     nop
    sw $zero, 0x38($a0)
    sw $zero, 0x3C($a0)
.L800A4414:
    lui $a3, 0x7FFF
.L800A4418:
    ori $a3, $a3, 0xFFFF
    addu $a2, $zero, $zero
    lui $a0, %hi(enemy_subs)
    addiu $a0, $a0, %lo(enemy_subs)
    ori $t1, $zero, 0x14
    addiu $t0, $a0, 0x570
    addu $a1, $a0, $zero
.L800A4434:
    lw $v0, 0x34($a1)
    nop
    andi $v0, $v0, 0x14
    bne $v0, $t1, .L800A4478
     nop
    lw $v0, 0x38($a1)
    nop
    andi $v0, $v0, 0x400
    beq $v0, $zero, .L800A4478
     nop
    lw $v1, 0x40($a1)
    nop
    slt $v0, $v1, $a3
    beq $v0, $zero, .L800A4478
     nop
    addu $a3, $v1, $zero
    addu $a2, $a1, $zero
.L800A4478:
    addiu $a0, $a0, 0x74
    sltu $v0, $a0, $t0
    bne $v0, $zero, .L800A4434
     addiu $a1, $a1, 0x74
    beq $a2, $zero, .L800A449C
     ori $v0, $zero, 0x800
    sw $v0, 0x38($a2)
    ori $v0, $zero, 0x2D
    sw $v0, 0x3C($a2)
.L800A449C:
    jr $ra
     nop
