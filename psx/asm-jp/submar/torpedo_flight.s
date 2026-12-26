# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine submar 800A96C8 AimTorpedoes
# WHAT IT DOES: Works out the angles at which each torpedo heads for its target, and how far that is.
# HOW: As for the enemies: the direction to the target and the direction up give the direction to the side; when the
#      two lie in one line, one of the other axes takes the place of up. All 32 places are gone through.
# Entry: the torpedoes. Exit: their wanted angles and the distance to the target.
.section .text.AimTorpedoes, "ax", @progbits
.globl AimTorpedoes
AimTorpedoes:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_1F800010)
    sw $s2, 0x18($sp)
    lui $s2, %hi(torpedoes)
    addiu $s2, $s2, %lo(torpedoes)
    sw $s3, 0x1C($sp)
    lui $s3, 0x1F80
    ori $s3, $s3, 0x10
    sw $s1, 0x14($sp)
    addiu $s1, $s2, 0x44
    sw $ra, 0x20($sp)
.L800A96F8:
    lw $v0, -0x34($s1)
    lw $v1, 0x0($s2)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    sw $v0, %lo(D_1F800000)($s0)
    lw $v0, -0x30($s1)
    lw $v1, -0x40($s1)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    sw $v0, %lo(D_1F800004)($s0)
    lw $v0, -0x2C($s1)
    lw $v1, -0x3C($s1)
    addu $a0, $s0, $zero
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    jal MakeTorpedoUnitVector
     sw $v0, %lo(D_1F800008)($s0)
    sw $v0, 0x20($s1)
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
    jal MakeTorpedoUnitVector
     addu $a0, $s3, $zero
    bne $v0, $zero, .L800A9814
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
    jal MakeTorpedoUnitVector
     addu $a0, $s3, $zero
    bne $v0, $zero, .L800A9814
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
    jal MakeTorpedoUnitVector
     addu $a0, $s3, $zero
.L800A9814:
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
    bne $t6, $v0, .L800A9878
     sra $t5, $t5, 1
    addu $t4, $zero, $zero
.L800A9878:
    slti $v0, $t6, 0x18
    beq $v0, $zero, .L800A9890
     ori $v0, $zero, 0x18
    subu $v0, $v0, $t6
    j .L800A9898
     srav $t4, $t4, $v0
.L800A9890:
    addiu $t6, $t6, -0x18
    sllv $t4, $t4, $t6
.L800A9898:
    sll $t4, $t4, 1
    lui $at, %hi(sub_view_length)
    addiu $at, $at, %lo(sub_view_length)
    addu $at, $at, $t4
    lhu $a1, 0x0($at)
    lw $a0, %lo(D_1F800004)($s0)
    sllv $a1, $a1, $t5
    jal GetTorpedoAngle
     sra $a1, $a1, 12
    subu $v0, $zero, $v0
    sh $v0, -0x4($s1)
    lw $a0, %lo(D_1F800018)($s0)
    lw $a1, %lo(D_1F800010)($s0)
    jal GetTorpedoAngle
     addiu $s2, $s2, 0xC8
    subu $v0, $zero, $v0
    sh $v0, -0x2($s1)
    sh $zero, 0x0($s1)
    lui $v0, %hi(mine_packets)
    addiu $v0, $v0, %lo(mine_packets)
    sltu $v0, $s2, $v0
    bne $v0, $zero, .L800A96F8
     addiu $s1, $s1, 0xC8
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine submar 800A9AD4 GetTorpedoAxes
# WHAT IT DOES: Works out the three axes of a torpedo from its angles.
# HOW: As for the player's submarine: z through x, and the result through y.
# Entry: the angles, 4096 to a full turn. Exit: the axes, 4096 long.
.section .text.GetTorpedoAxes, "ax", @progbits
.globl GetTorpedoAxes
GetTorpedoAxes:
    addiu $sp, $sp, -0x8
    lh $v0, 0x0($a0)
    lui $a3, %hi(sin_cos_rows)
    addiu $a3, $a3, %lo(sin_cos_rows)
    addiu $v0, $v0, 0x1000
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    lui $at, %hi(sin_cos_rows)
    addiu $at, $at, %lo(sin_cos_rows)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    .word 0x48C00800         # ctc2 $zero, $1
    andi $v1, $v0, 0xFFFF
    ori $t0, $zero, 0x1000
    srl $a2, $v0, 16
    .word 0x48C80000         # ctc2 $t0, $0
    subu $v0, $zero, $v1
    sll $v0, $v0, 16
    or $v0, $v0, $a2
    .word 0x48C21000         # ctc2 $v0, $2
    sll $v0, $v1, 16
    .word 0x48C21800         # ctc2 $v0, $3
    .word 0x48C62000         # ctc2 $a2, $4
    lh $v0, 0x4($a0)
    nop
    addiu $v0, $v0, 0x1000
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    lw $v0, 0x0($v0)
    mtc2 $zero, $1
    andi $v1, $v0, 0xFFFF
    srl $a2, $v0, 16
    sll $v0, $v1, 16
    or $v0, $a2, $v0
    mtc2 $v0, $0
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    subu $v1, $zero, $v1
    sll $a2, $a2, 16
    andi $v1, $v1, 0xFFFF
    or $v0, $a2, $v1
    mtc2 $v0, $2
    mtc2 $zero, $3
    mtc2 $zero, $4
    mtc2 $t0, $5
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    .word 0x4A48E012         # cop2 0x048E012
    andi $t4, $t4, 0xFFFF
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    andi $t6, $t6, 0xFFFF
    mtc2 $t4, $0
    mtc2 $t6, $1
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    .word 0x4A496012         # cop2 0x0496012
    andi $t4, $t4, 0xFFFF
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    andi $t6, $t6, 0xFFFF
    mtc2 $t4, $2
    mtc2 $t6, $3
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    andi $t4, $t4, 0xFFFF
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    andi $t6, $t6, 0xFFFF
    mtc2 $t4, $4
    mtc2 $t6, $5
    lh $v0, 0x2($a0)
    nop
    addiu $v0, $v0, 0x1000
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    lw $v1, 0x0($v0)
    ori $v0, $zero, 0x1000
    andi $a0, $v1, 0xFFFF
    srl $v1, $v1, 16
    .word 0x48C30000         # ctc2 $v1, $0
    .word 0x48C40800         # ctc2 $a0, $1
    .word 0x48C21000         # ctc2 $v0, $2
    subu $v0, $zero, $a0
    andi $a0, $v0, 0xFFFF
    .word 0x48C41800         # ctc2 $a0, $3
    .word 0x48C32000         # ctc2 $v1, $4
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    .word 0x4A48E012         # cop2 0x048E012
    sh $t4, 0x0($a1)
    sh $t5, 0x2($a1)
    sh $t6, 0x4($a1)
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    .word 0x4A496012         # cop2 0x0496012
    sh $t4, 0x8($a1)
    sh $t5, 0xA($a1)
    sh $t6, 0xC($a1)
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x10($a1)
    sh $t5, 0x12($a1)
    sh $t6, 0x14($a1)
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine submar 800A9CB0 SteerTorpedo
# WHAT IT DOES: Turns a torpedo toward its target and brings it to speed.
# HOW: Tilt and heading go on by a sixteenth of what is left, or by the first of an eighth, a quarter and a half that
#      is not 0. It rolls by a sixteenth of a turn with each frame. The share of its direction in the wanted one
#      tells whether the target still lies ahead.
# Entry: the torpedo. Exit: its angles, axes, directions, cell and speed.
.section .text.SteerTorpedo, "ax", @progbits
.globl SteerTorpedo
SteerTorpedo:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lh $v0, 0x40($s0)
    lh $v1, 0x20($s0)
    addiu $v0, $v0, 0x1000
    andi $v0, $v0, 0xFFF
    addiu $v1, $v1, 0x1000
    andi $v1, $v1, 0xFFF
    subu $a0, $v0, $v1
    slti $v0, $a0, 0x801
    bne $v0, $zero, .L800A9CEC
     addu $a1, $zero, $zero
    addiu $a0, $a0, -0x1000
.L800A9CEC:
    slti $v0, $a0, -0x800
    beq $v0, $zero, .L800A9CFC
     nop
    addiu $a0, $a0, 0x1000
.L800A9CFC:
    blez $a0, .L800A9D24
     nop
    sra $a1, $a0, 4
    bne $a1, $zero, .L800A9D64
     nop
    sra $a1, $a0, 3
    bne $a1, $zero, .L800A9D64
     nop
    j .L800A9D48
     sra $a1, $a0, 2
.L800A9D24:
    bgez $a0, .L800A9D64
     addiu $v0, $a0, 0xF
    sra $a1, $v0, 4
    bne $a1, $zero, .L800A9D64
     addiu $v0, $a0, 0x7
    sra $a1, $v0, 3
    bne $a1, $zero, .L800A9D64
     addiu $v0, $a0, 0x3
    sra $a1, $v0, 2
.L800A9D48:
    bne $a1, $zero, .L800A9D64
     srl $v0, $a0, 31
    addu $v0, $a0, $v0
    sra $a1, $v0, 1
    bne $a1, $zero, .L800A9D64
     nop
    addu $a1, $a0, $zero
.L800A9D64:
    addu $v1, $v1, $a1
    slti $v0, $v1, 0x801
    bne $v0, $zero, .L800A9D7C
     slti $v0, $v1, -0x800
    addiu $v1, $v1, -0x1000
    slti $v0, $v1, -0x800
.L800A9D7C:
    beq $v0, $zero, .L800A9D88
     nop
    addiu $v1, $v1, 0x1000
.L800A9D88:
    lh $v0, 0x42($s0)
    sh $v1, 0x20($s0)
    lh $v1, 0x22($s0)
    addiu $v0, $v0, 0x1000
    andi $v0, $v0, 0xFFF
    addiu $v1, $v1, 0x1000
    andi $v1, $v1, 0xFFF
    subu $a0, $v0, $v1
    slti $v0, $a0, 0x801
    bne $v0, $zero, .L800A9DBC
     slti $v0, $a0, -0x800
    j .L800A9DC8
     addiu $a0, $a0, -0x1000
.L800A9DBC:
    beq $v0, $zero, .L800A9DC8
     nop
    addiu $a0, $a0, 0x1000
.L800A9DC8:
    blez $a0, .L800A9DF0
     nop
    sra $a1, $a0, 4
    bne $a1, $zero, .L800A9E30
     nop
    sra $a1, $a0, 3
    bne $a1, $zero, .L800A9E30
     nop
    j .L800A9E14
     sra $a1, $a0, 2
.L800A9DF0:
    bgez $a0, .L800A9E30
     addiu $v0, $a0, 0xF
    sra $a1, $v0, 4
    bne $a1, $zero, .L800A9E30
     addiu $v0, $a0, 0x7
    sra $a1, $v0, 3
    bne $a1, $zero, .L800A9E30
     addiu $v0, $a0, 0x3
    sra $a1, $v0, 2
.L800A9E14:
    bne $a1, $zero, .L800A9E30
     srl $v0, $a0, 31
    addu $v0, $a0, $v0
    sra $a1, $v0, 1
    bne $a1, $zero, .L800A9E30
     nop
    addu $a1, $a0, $zero
.L800A9E30:
    addu $v1, $v1, $a1
    slti $v0, $v1, 0x801
    bne $v0, $zero, .L800A9E48
     slti $v0, $v1, -0x800
    addiu $v1, $v1, -0x1000
    slti $v0, $v1, -0x800
.L800A9E48:
    beq $v0, $zero, .L800A9E54
     addiu $a0, $s0, 0x20
    addiu $v1, $v1, 0x1000
.L800A9E54:
    lhu $v0, 0x24($s0)
    addiu $a1, $s0, 0x28
    sh $v1, 0x22($s0)
    addiu $v0, $v0, 0x100
    andi $v0, $v0, 0xFFF
    jal GetTorpedoAxes
     sh $v0, 0x24($s0)
    lui $v1, %hi(sin_cos_rows)
    addiu $v1, $v1, %lo(sin_cos_rows)
    lh $a0, 0x40($s0)
    lh $v0, 0x42($s0)
    addiu $a0, $a0, 0x1000
    andi $a0, $a0, 0xFFF
    sll $a0, $a0, 2
    addu $a0, $a0, $v1
    addiu $v0, $v0, 0x1000
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lh $a1, 0x2($a0)
    lh $v1, 0x0($v0)
    nop
    mult $a1, $v1
    lhu $v0, 0x2($v0)
    mflo $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $a1, $v0
    lhu $v0, 0x0($a0)
    addiu $a0, $s0, 0x48
    subu $v0, $zero, $v0
    sh $v0, 0x4A($s0)
    sra $v0, $v1, 12
    sh $v0, 0x48($s0)
    mflo $a3
    sra $v0, $a3, 12
    sh $v0, 0x4C($s0)
    lh $v0, 0x3A($s0)
    lhu $v1, 0x38($s0)
    sll $v0, $v0, 16
    or $v1, $v1, $v0
    lhu $v0, 0x3C($s0)
    .word 0x48C34000         # ctc2 $v1, $8
    .word 0x48C24800         # ctc2 $v0, $9
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    nop
    nop
    .word 0x4A4A6012         # cop2 0x04A6012
    nop
    mfc2 $v1, $25
    nop
    lw $v0, 0x0($s0)
    nop
    sra $v0, $v0, 12
    addiu $a0, $v0, 0x800
    bgez $a0, .L800A9F40
     sw $v1, 0x68($s0)
    addiu $a0, $v0, 0x83F
.L800A9F40:
    lw $v0, 0x8($s0)
    ori $v1, $zero, 0x800
    sra $v0, $v0, 12
    subu $v0, $v1, $v0
    bgez $v0, .L800A9F5C
     sra $a1, $a0, 6
    addiu $v0, $v0, 0x3F
.L800A9F5C:
    sra $v0, $v0, 6
    sll $v0, $v0, 6
    lw $a0, 0x70($s0)
    lw $v1, 0x6C($s0)
    addu $v0, $a1, $v0
    sw $v0, 0x80($s0)
    subu $v1, $v1, $a0
    slti $v0, $v1, 0x5
    bne $v0, $zero, .L800A9F9C
     nop
    bgez $v1, .L800A9F90
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x3
.L800A9F90:
    sra $v0, $v0, 2
    j .L800A9FB8
     addu $a0, $a0, $v0
.L800A9F9C:
    blez $v1, .L800A9FAC
     nop
    j .L800A9FB8
     addiu $a0, $a0, 0x1
.L800A9FAC:
    bgez $v1, .L800A9FB8
     nop
    addiu $a0, $a0, -0x1
.L800A9FB8:
    sw $a0, 0x70($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine submar 800A9FD0 MeasureTorpedoToPlayer
# WHAT IT DOES: Works out how far a torpedo is from the player and in which direction.
# HOW: As for the enemies: the sum of the squares is brought to eight bits, two tables give its root and the inverse
#      of the root, and the direction is multiplied with the player's.
# Entry: the torpedo. Exit: its fields about the player.
.section .text.MeasureTorpedoToPlayer, "ax", @progbits
.globl MeasureTorpedoToPlayer
MeasureTorpedoToPlayer:
    addu $t0, $a0, $zero
    lw $a2, 0x0($t0)
    lui $v0, %hi(player_sub)
    lw $v0, %lo(player_sub)($v0)
    lw $v1, 0x4($t0)
    lui $a0, %hi(D_800AE8D8)
    lw $a0, %lo(D_800AE8D8)($a0)
    subu $a2, $a2, $v0
    lui $v0, %hi(D_800AE8D4)
    lw $v0, %lo(D_800AE8D4)($v0)
    sra $a2, $a2, 12
    subu $v1, $v1, $v0
    lw $v0, 0x8($t0)
    sra $v1, $v1, 12
    subu $v0, $v0, $a0
    sra $v0, $v0, 12
    mtc2 $a2, $9
    mtc2 $v1, $10
    mtc2 $v0, $11
    nop
    nop
    .word 0x4AA00428         # cop2 0x0A00428
    sh $a2, 0x50($t0)
    sh $v1, 0x52($t0)
    sh $v0, 0x54($t0)
    mfc2 $a3, $25
    mfc2 $a0, $26
    mfc2 $a1, $27
    addu $a3, $a3, $a0
    addu $a3, $a3, $a1
    mtc2 $a3, $30
    mtc2 $a2, $9
    mtc2 $v1, $10
    mtc2 $v0, $11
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
    bne $a0, $v0, .L800AA08C
     slti $v0, $a0, 0x18
    addu $a3, $zero, $zero
.L800AA08C:
    beq $v0, $zero, .L800AA0A0
     ori $v0, $zero, 0x18
    subu $v0, $v0, $a0
    j .L800AA0A8
     srav $a3, $a3, $v0
.L800AA0A0:
    addiu $v0, $a0, -0x18
    sllv $a3, $a3, $v0
.L800AA0A8:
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
    sra $a3, $v0, 12
    sw $a3, 0x58($t0)
    mfc2 $v0, $25
    mfc2 $a1, $26
    mfc2 $a0, $27
    srav $v0, $v0, $a2
    srav $a1, $a1, $a2
    srav $a0, $a0, $a2
    andi $a2, $v0, 0xFFFF
    sll $v1, $a1, 16
    or $v1, $a2, $v1
    .word 0x48C34000         # ctc2 $v1, $8
    andi $v1, $a0, 0xFFFF
    subu $v0, $zero, $v0
    sll $v0, $v0, 16
    or $v1, $v1, $v0
    .word 0x48C34800         # ctc2 $v1, $9
    subu $a1, $zero, $a1
    andi $a1, $a1, 0xFFFF
    subu $a0, $zero, $a0
    sll $a0, $a0, 16
    or $v1, $a1, $a0
    .word 0x48C35000         # ctc2 $v1, $10
    lui $t1, %hi(D_800AE8FC)
    addiu $t1, $t1, %lo(D_800AE8FC)
    lwc2 $0, 0x0($t1)
    lwc2 $1, 0x4($t1)
    nop
    nop
    .word 0x4A4A6012         # cop2 0x04A6012
    lui $t1, %hi(D_800AE8EC)
    addiu $t1, $t1, %lo(D_800AE8EC)
    lwc2 $2, 0x0($t1)
    lwc2 $3, 0x4($t1)
    mfc2 $v0, $25
    .word 0x4A4AE012         # cop2 0x04AE012
    sw $v0, 0x60($t0)
    mfc2 $v0, $25
    nop
    jr $ra
     sw $v0, 0x5C($t0)

# @routine submar 800AA180 AddTorpedoTrailPoint
# WHAT IT DOES: Adds the place of a torpedo to its trail.
# HOW: The oldest of the five points takes it and becomes the newest. The flight does the same in place, so nothing
#      is known to call this.
# Entry: the torpedo. Exit: its trail.
.section .text.AddTorpedoTrailPoint, "ax", @progbits
.globl AddTorpedoTrailPoint
AddTorpedoTrailPoint:
    lw $v0, 0x0($a0)
    lw $a1, 0x9C($a0)
    lw $v1, 0x4($a0)
    sra $v0, $v0, 12
    sh $v0, 0x0($a1)
    lw $v0, 0x8($a0)
    sra $v1, $v1, 12
    sh $v1, 0x2($a1)
    sra $v0, $v0, 12
    sh $v0, 0x4($a1)
    lw $v0, 0x98($a0)
    lw $v1, 0x94($a0)
    lw $a2, 0x90($a0)
    lw $a3, 0x8C($a0)
    sw $a1, 0x8C($a0)
    sw $v0, 0x9C($a0)
    sw $v1, 0x98($a0)
    sw $a2, 0x94($a0)
    jr $ra
     sw $a3, 0x90($a0)

# @routine submar 800AA1D0 UpdateTorpedoes
# WHAT IT DOES: Moves the torpedoes on by a frame and settles what they hit.
# HOW: One that has a target steers toward it, and both kinds that run go along their direction. Out of the sea a
#      torpedo is gone. A mine less than 64 below it blows up with it, and so does the ground. One that is near
#      enough to its target costs that 256 of its hull, and shakes the picture when the target is the player. When
#      the target no longer lies ahead or has sunk, the torpedo goes straight on for 32 frames at most. An explosion
#      lasts 12 frames.
# Entry: the torpedoes. Exit: the same, the enemies, the player, the mines; the camera's matrix is set again.
.section .text.UpdateTorpedoes, "ax", @progbits
.globl UpdateTorpedoes
UpdateTorpedoes:
    addiu $sp, $sp, -0x28
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    jal AimTorpedoes
     sw $s0, 0x10($sp)
    lui $s1, %hi(torpedoes)
    addiu $s1, $s1, %lo(torpedoes)
    lui $s4, %hi(sea_cells)
    addiu $s4, $s4, %lo(sea_cells)
    ori $s3, $zero, 0xC
    lui $s2, %hi(sound_command)
    addiu $s2, $s2, %lo(sound_command)
    addiu $s0, $s1, 0x84
.L800AA210:
    lw $v0, -0x8($s0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800AA22C
     nop
    jal SteerTorpedo
     addu $a0, $s1, $zero
.L800AA22C:
    lw $a2, 0x0($s1)
    lw $a3, -0x80($s0)
    lw $v0, -0x8($s0)
    lw $a1, -0x7C($s0)
    andi $v0, $v0, 0x6
    beq $v0, $zero, .L800AA298
     lui $a0, 0x80
    lh $v0, -0x4C($s0)
    lw $v1, -0x14($s0)
    nop
    mult $v0, $v1
    mflo $t1
    lh $v0, -0x4A($s0)
    nop
    mult $v0, $v1
    mflo $a0
    lh $v0, -0x48($s0)
    nop
    mult $v0, $v1
    sra $v0, $t1, 12
    addu $a2, $a2, $v0
    sra $v0, $a0, 12
    addu $a3, $a3, $v0
    mflo $v1
    sra $v0, $v1, 12
    addu $a1, $a1, $v0
    lui $a0, 0x80
.L800AA298:
    addu $v0, $a2, $a0
    lui $v1, 0x100
    sltu $v0, $v1, $v0
    bne $v0, $zero, .L800AA2CC
     ori $v0, $zero, 0x1
    addu $v0, $a1, $a0
    sltu $v0, $v1, $v0
    bne $v0, $zero, .L800AA2CC
     ori $v0, $zero, 0x1
    lui $v0, 0x40
    sltu $v0, $v0, $a3
    beq $v0, $zero, .L800AA2DC
     ori $v0, $zero, 0x1
.L800AA2CC:
    sw $v0, -0x8($s0)
    sw $zero, -0x10($s0)
    j .L800AA2E8
     sw $zero, 0x0($s0)
.L800AA2DC:
    sw $a2, 0x0($s1)
    sw $a3, -0x80($s0)
    sw $a1, -0x7C($s0)
.L800AA2E8:
    lw $v0, -0x8($s0)
    nop
    andi $v0, $v0, 0x6
    beq $v0, $zero, .L800AA458
     nop
    lw $v0, 0x4($s0)
    nop
    addiu $v0, $v0, -0x1
    bgtz $v0, .L800AA368
     sw $v0, 0x4($s0)
    lw $v0, 0x0($s1)
    lw $a0, 0x18($s0)
    lw $v1, -0x80($s0)
    sra $v0, $v0, 12
    sh $v0, 0x0($a0)
    lw $v0, -0x7C($s0)
    sra $v1, $v1, 12
    sh $v1, 0x2($a0)
    sra $v0, $v0, 12
    sh $v0, 0x4($a0)
    lw $v1, 0x14($s0)
    lw $a1, 0x10($s0)
    lw $a2, 0xC($s0)
    lw $a3, 0x8($s0)
    lui $v0, %hi(torpedo_trail_time)
    lw $v0, %lo(torpedo_trail_time)($v0)
    sw $a0, 0x8($s0)
    sw $v0, 0x4($s0)
    sw $v1, 0x18($s0)
    sw $a1, 0x14($s0)
    sw $a2, 0x10($s0)
    sw $a3, 0xC($s0)
.L800AA368:
    lw $v0, -0x8($s0)
    nop
    andi $v0, $v0, 0x6
    beq $v0, $zero, .L800AA458
     nop
    jal MeasureTorpedoToPlayer
     addu $a0, $s1, $zero
    lw $v0, -0x8($s0)
    nop
    andi $v0, $v0, 0x6
    beq $v0, $zero, .L800AA458
     nop
    lw $v0, -0x4($s0)
    nop
    sll $v0, $v0, 4
    addu $a0, $v0, $s4
    lhu $v1, 0xA($a0)
    nop
    andi $v0, $v1, 0x2000
    beq $v0, $zero, .L800AA428
     andi $v0, $v1, 0x8000
    bne $v0, $zero, .L800AA428
     nop
    lw $v0, -0x80($s0)
    lhu $v1, 0xC($a0)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x3F
    sltiu $v0, $v0, 0x3F
    beq $v0, $zero, .L800AA428
     ori $v0, $zero, 0x8
    lw $v1, -0x4($s0)
    sw $v0, -0x8($s0)
    sw $s3, -0x10($s0)
    sw $zero, 0x0($s0)
    sll $v1, $v1, 4
    addu $v1, $v1, $s4
    lhu $v0, 0xA($v1)
    nop
    ori $v0, $v0, 0x8080
    sh $v0, 0xA($v1)
    ori $v0, $zero, 0x2B
    sh $v0, 0x0($s2)
    ori $v0, $zero, 0x40
    sw $v0, 0x4($s2)
    ori $v0, $zero, 0x229
    jal RunSoundCommand
     sw $v0, 0x8($s2)
.L800AA428:
    lw $v0, -0x4($s0)
    lw $v1, -0x80($s0)
    sll $v0, $v0, 4
    addu $v0, $v0, $s4
    lhu $v0, 0xE($v0)
    sra $v1, $v1, 12
    subu $v0, $v0, $v1
    bgez $v0, .L800AA458
     ori $v0, $zero, 0x8
    sw $v0, -0x8($s0)
    sw $s3, -0x10($s0)
    sw $zero, 0x0($s0)
.L800AA458:
    lw $v0, -0x8($s0)
    nop
    addiu $v1, $v0, -0x2
    sltiu $v0, $v1, 0x1F
    beq $v0, $zero, .L800AA690
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0000)
    addiu $at, $at, %lo(D_800A0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800AA48C:
    lw $v0, -0x10($s0)
    nop
    blez $v0, .L800AA5E4
     ori $v0, $zero, 0x10
    lw $v0, -0x20($s0)
    lw $v1, -0xC($s0)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800AA534
     nop
    lw $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L800AA52C
     ori $v0, $zero, 0x2B
    sh $v0, 0x0($s2)
    ori $v0, $zero, 0x40
    sw $v0, 0x4($s2)
    ori $v0, $zero, 0x22A
    jal RunSoundCommand
     sw $v0, 0x8($s2)
    lw $v1, 0x0($s0)
    lui $v0, %hi(player_sub)
    addiu $v0, $v0, %lo(player_sub)
    bne $v1, $v0, .L800AA514
     nop
    lui $v0, %hi(sub_shake)
    lw $v0, %lo(sub_shake)($v0)
    lui $v1, %hi(sub_shake_step)
    lw $v1, %lo(sub_shake_step)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(sub_shake)
    sw $v0, %lo(sub_shake)($at)
    lw $v1, 0x0($s0)
.L800AA514:
    nop
    lw $v0, 0x10($v1)
    nop
    addiu $v0, $v0, -0x100
    sw $v0, 0x10($v1)
    sw $zero, 0x0($s0)
.L800AA52C:
    j .L800AA644
     ori $v0, $zero, 0x20
.L800AA534:
    lw $v0, -0x1C($s0)
    nop
    slti $v0, $v0, 0x800
    bne $v0, $zero, .L800AA568
     nop
    lw $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L800AA5BC
     nop
    lw $v0, 0x10($v0)
    nop
    bgtz $v0, .L800AA5B8
     nop
.L800AA568:
    lw $v1, -0x10($s0)
    ori $v0, $zero, 0x4
    sw $v0, -0x8($s0)
    slti $v1, $v1, 0x20
    bne $v1, $zero, .L800AA588
     sw $zero, 0x0($s0)
    ori $v0, $zero, 0x20
    sw $v0, -0x10($s0)
.L800AA588:
    lui $v0, %hi(D_800F6BEC)
    addiu $v0, $v0, %lo(D_800F6BEC)
    sltu $v0, $s1, $v0
    beq $v0, $zero, .L800AA64C
     nop
    lui $v1, %hi(torpedoes_missed)
    addiu $v1, $v1, %lo(torpedoes_missed)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    j .L800AA64C
     sw $v0, 0x0($v1)
.L800AA5B8:
    lw $v0, 0x0($s0)
.L800AA5BC:
    lw $v1, 0x0($s0)
    lw $v0, 0x0($v0)
    nop
    sw $v0, -0x74($s0)
    lw $v0, 0x4($v1)
    lw $v1, 0x0($s0)
    sw $v0, -0x70($s0)
    lw $v0, 0x8($v1)
    j .L800AA64C
     sw $v0, -0x6C($s0)
.L800AA5E4:
    sw $v0, -0x8($s0)
    lui $v0, %hi(D_800F6BEC)
    addiu $v0, $v0, %lo(D_800F6BEC)
    sltu $v0, $s1, $v0
    sw $zero, 0x0($s0)
    beq $v0, $zero, .L800AA690
     sw $s3, -0x10($s0)
    lui $v1, %hi(torpedoes_missed)
    addiu $v1, $v1, %lo(torpedoes_missed)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    j .L800AA690
     sw $v0, 0x0($v1)
.L800AA61C:
    lw $v0, -0x10($s0)
    nop
    blez $v0, .L800AA660
     ori $v0, $zero, 0x10
    lw $v0, -0x20($s0)
    lw $v1, -0xC($s0)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800AA64C
     ori $v0, $zero, 0x10
.L800AA644:
    sw $v0, -0x8($s0)
    sw $s3, -0x10($s0)
.L800AA64C:
    lw $v0, -0x10($s0)
    nop
    addiu $v0, $v0, -0x1
    j .L800AA690
     sw $v0, -0x10($s0)
.L800AA660:
    sw $v0, -0x8($s0)
    j .L800AA690
     sw $s3, -0x10($s0)
.L800AA66C:
    lw $v0, -0x10($s0)
    nop
    addiu $v0, $v0, -0x1
    bgtz $v0, .L800AA690
     sw $v0, -0x10($s0)
    ori $v0, $zero, 0x1
    sw $v0, -0x8($s0)
    sw $zero, -0x10($s0)
    sw $zero, 0x0($s0)
.L800AA690:
    addiu $s1, $s1, 0xC8
    lui $v0, %hi(mine_packets)
    addiu $v0, $v0, %lo(mine_packets)
    sltu $v0, $s1, $v0
    bne $v0, $zero, .L800AA210
     addiu $s0, $s0, 0xC8
    lui $v0, %hi(sub_camera_matrix)
    addiu $v0, $v0, %lo(sub_camera_matrix)
    lw $t4, 0x0($v0)
    lw $t5, 0x4($v0)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($v0)
    lw $t5, 0xC($v0)
    lw $t6, 0x10($v0)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($v0)
    lw $t5, 0x18($v0)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($v0)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @table submar 800A0000 D_800A0000
.section .rodata.D_800A0000, "a", @progbits
.globl D_800A0000
D_800A0000:
    .word .L800AA48C
    .word .L800AA690
    .word .L800AA61C
    .word .L800AA690
    .word .L800AA690
    .word .L800AA690
    .word .L800AA66C
    .word .L800AA690
    .word .L800AA690
    .word .L800AA690
    .word .L800AA690
    .word .L800AA690
    .word .L800AA690
    .word .L800AA690
    .word .L800AA66C
    .word .L800AA690
    .word .L800AA690
    .word .L800AA690
    .word .L800AA690
    .word .L800AA690
    .word .L800AA690
    .word .L800AA690
    .word .L800AA690
    .word .L800AA690
    .word .L800AA690
    .word .L800AA690
    .word .L800AA690
    .word .L800AA690
    .word .L800AA690
    .word .L800AA690
    .word .L800AA66C
