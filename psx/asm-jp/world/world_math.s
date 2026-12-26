# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800ADC40 ResetWorldLoader
# WHAT IT DOES: Says that nobody holds the disc drive on the world map.
# HOW: Clears the bits in world_drive_users.
# Entry: nothing. Exit: nothing.
.section .text.ResetWorldLoader, "ax", @progbits
.globl ResetWorldLoader
ResetWorldLoader:
    lui $at, %hi(world_drive_users)
    sw $zero, %lo(world_drive_users)($at)
    jr $ra
     nop

# @routine world 800ADC50 ClaimWorldLoader
# WHAT IT DOES: Asks for the disc drive for one of its users.
# HOW: Each user is a bit; a higher one takes the drive from the lower ones and has them stop: user 0 the
#      loading of the map, user 2 through CancelWorldModelLoad.
# Entry: the user. Exit: 1 when he has it, 0 when a higher one does.
.section .text.ClaimWorldLoader, "ax", @progbits
.globl ClaimWorldLoader
ClaimWorldLoader:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sll $a0, $a0, 16
    lui $a1, %hi(world_drive_users)
    lw $a1, %lo(world_drive_users)($a1)
    sra $v1, $a0, 16
    srav $v0, $a1, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800ADC9C
     sw $ra, 0x14($sp)
    addiu $v1, $v1, 0x1
    addiu $v0, $zero, -0x1
    sllv $v0, $v0, $v1
    and $v0, $v0, $a1
    bne $v0, $zero, .L800ADCA0
     ori $a0, $zero, 0x1
    j .L800ADD08
     ori $v0, $zero, 0x1
.L800ADC9C:
    ori $a0, $zero, 0x1
.L800ADCA0:
    lui $v1, %hi(world_drive_users)
    lw $v1, %lo(world_drive_users)($v1)
    sllv $v0, $a0, $s0
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800ADD04
     nop
    bne $v1, $a0, .L800ADCD0
     andi $v0, $v1, 0x4
    jal CancelWorldBlockLoad
     nop
    j .L800ADCE4
     ori $v1, $zero, 0x1
.L800ADCD0:
    beq $v0, $zero, .L800ADCE4
     ori $v1, $zero, 0x1
    jal CancelWorldModelLoad
     nop
    ori $v1, $zero, 0x1
.L800ADCE4:
    lui $a0, %hi(world_drive_users)
    lw $a0, %lo(world_drive_users)($a0)
    sllv $v1, $v1, $s0
    or $v1, $v1, $a0
    lui $at, %hi(world_drive_users)
    sw $v1, %lo(world_drive_users)($at)
    j .L800ADD08
     ori $v0, $zero, 0x1
.L800ADD04:
    addu $v0, $zero, $zero
.L800ADD08:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800ADD1C ReleaseWorldLoader
# WHAT IT DOES: Gives the disc drive back.
# HOW: Error 80 when the user does not have it. When the next one below is user 0, the map's loading goes on.
# Entry: the user. Exit: nothing.
.section .text.ReleaseWorldLoader, "ax", @progbits
.globl ReleaseWorldLoader
ReleaseWorldLoader:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addiu $v1, $a0, 0x1
    addiu $v0, $zero, -0x1
    lui $a1, %hi(world_drive_users)
    lw $a1, %lo(world_drive_users)($a1)
    sllv $v0, $v0, $v1
    and $v0, $v0, $a1
    bne $v0, $zero, .L800ADD60
     sw $ra, 0x14($sp)
    srav $v0, $a1, $a0
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800ADD6C
     sll $v0, $s0, 16
.L800ADD60:
    jal ReportWorldError
     ori $a0, $zero, 0x50
    sll $v0, $s0, 16
.L800ADD6C:
    sra $a0, $v0, 16
    ori $a2, $zero, 0x1
    sllv $v0, $a2, $a0
    lui $v1, %hi(world_drive_users)
    lw $v1, %lo(world_drive_users)($v1)
    nor $v0, $zero, $v0
    and $a1, $v0, $v1
    lui $at, %hi(world_drive_users)
    sw $a1, %lo(world_drive_users)($at)
    beq $a0, $zero, .L800ADDEC
     addiu $v0, $a0, -0x1
    sllv $v1, $a2, $v0
    beq $v1, $zero, .L800ADDD8
     and $v0, $v1, $a1
    bne $v0, $zero, .L800ADDD8
     nop
    srl $v1, $v1, 1
    beq $v1, $zero, .L800ADDD8
     and $v0, $v1, $a1
    bne $v0, $zero, .L800ADDDC
     ori $v0, $zero, 0x1
    addu $a0, $a1, $zero
.L800ADDC4:
    srl $v1, $v1, 1
    beq $v1, $zero, .L800ADDD8
     and $v0, $v1, $a0
    beq $v0, $zero, .L800ADDC4
     nop
.L800ADDD8:
    ori $v0, $zero, 0x1
.L800ADDDC:
    bne $v1, $v0, .L800ADDEC
     nop
    jal AllowWorldBlockLoad
     nop
.L800ADDEC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800ADE00 MixWorldRandom
# WHAT IT DOES: Makes the next 521 random numbers of the world map.
# HOW: Each byte is mixed with the one 32 before it, in a ring of 521.
# Entry: nothing. Exit: the pool holds new numbers.
.section .text.MixWorldRandom, "ax", @progbits
.globl MixWorldRandom
MixWorldRandom:
    addu $a0, $zero, $zero
    lui $a1, %hi(world_random_pool)
    addiu $a1, $a1, %lo(world_random_pool)
.L800ADE0C:
    lbu $v0, 0x0($a1)
    lui $at, %hi(D_8010B015)
    addiu $at, $at, %lo(D_8010B015)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    addiu $a0, $a0, 0x1
    xor $v0, $v0, $v1
    sb $v0, 0x0($a1)
    slti $v0, $a0, 0x20
    bne $v0, $zero, .L800ADE0C
     addiu $a1, $a1, 0x1
    ori $a0, $zero, 0x20
    lui $a1, %hi(D_8010AE4C)
    addiu $a1, $a1, %lo(D_8010AE4C)
.L800ADE44:
    lbu $v0, 0x0($a1)
    lui $at, %hi(D_8010AE0C)
    addiu $at, $at, %lo(D_8010AE0C)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    addiu $a0, $a0, 0x1
    xor $v0, $v0, $v1
    sb $v0, 0x0($a1)
    slti $v0, $a0, 0x209
    bne $v0, $zero, .L800ADE44
     addiu $a1, $a1, 0x1
    jr $ra
     nop

# @routine world 800ADE78 SeedWorldRandom
# WHAT IT DOES: Starts the random numbers of the world map from a seed.
# HOW: Makes 17 words from the top bits of a simple generator, fills up to 521 words with shifts and
#      exclusive ors of earlier ones, keeps the low byte of each and mixes the pool three times.
# Entry: the seed. Exit: the next number starts a new round.
.section .text.SeedWorldRandom, "ax", @progbits
.globl SeedWorldRandom
SeedWorldRandom:
    addiu $sp, $sp, -0x840
    sw $ra, 0x838($sp)
    addu $a3, $zero, $zero
    addu $a2, $zero, $zero
    lui $t0, 0x5D58
    ori $t0, $t0, 0x8B65
    lui $t1, 0x8000
.L800ADE94:
    ori $a1, $zero, 0x1F
.L800ADE98:
    mult $a0, $t0
    addiu $a1, $a1, -0x1
    srl $v1, $a3, 1
    mflo $v0
    addiu $a0, $v0, 0x1
    and $v0, $a0, $t1
    bgez $a1, .L800ADE98
     or $a3, $v1, $v0
    sll $v0, $a2, 2
    addiu $v1, $sp, 0x10
    addu $v0, $v0, $v1
    sw $a3, 0x0($v0)
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x11
    bne $v0, $zero, .L800ADE94
     addiu $a1, $sp, 0x54
    ori $a2, $zero, 0x11
    lw $v0, 0x50($sp)
    lw $v1, 0x10($sp)
    lw $a0, 0x4C($sp)
    sll $v0, $v0, 23
    srl $v1, $v1, 9
    xor $v0, $v0, $v1
    xor $v0, $v0, $a0
    sw $v0, 0x50($sp)
.L800ADEFC:
    addiu $a2, $a2, 0x1
    lw $v0, -0x44($a1)
    lw $v1, -0x40($a1)
    lw $a0, -0x4($a1)
    sll $v0, $v0, 23
    srl $v1, $v1, 9
    xor $v0, $v0, $v1
    xor $v0, $v0, $a0
    sw $v0, 0x0($a1)
    slti $v0, $a2, 0x209
    bne $v0, $zero, .L800ADEFC
     addiu $a1, $a1, 0x4
    addu $a2, $zero, $zero
    addiu $v1, $sp, 0x10
.L800ADF34:
    lbu $v0, 0x0($v1)
    nop
    lui $at, %hi(world_random_pool)
    addiu $at, $at, %lo(world_random_pool)
    addu $at, $at, $a2
    sb $v0, 0x0($at)
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x209
    bne $v0, $zero, .L800ADF34
     addiu $v1, $v1, 0x4
    jal MixWorldRandom
     nop
    jal MixWorldRandom
     nop
    jal MixWorldRandom
     nop
    ori $v0, $zero, 0x208
    lui $at, %hi(world_random_index)
    sw $v0, %lo(world_random_index)($at)
    lw $ra, 0x838($sp)
    addiu $sp, $sp, 0x840
    jr $ra
     nop

# @routine world 800ADF90 GetWorldRandom
# WHAT IT DOES: Gives the next random number of the world map.
# HOW: Goes through the pool and makes a new one at its end.
# Entry: nothing. Exit: 0 to 255.
.section .text.GetWorldRandom, "ax", @progbits
.globl GetWorldRandom
GetWorldRandom:
    lui $v0, %hi(world_random_index)
    lw $v0, %lo(world_random_index)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addiu $v0, $v0, 0x1
    lui $at, %hi(world_random_index)
    sw $v0, %lo(world_random_index)($at)
    slti $v0, $v0, 0x209
    bne $v0, $zero, .L800ADFC8
     nop
    jal MixWorldRandom
     nop
    lui $at, %hi(world_random_index)
    sw $zero, %lo(world_random_index)($at)
.L800ADFC8:
    lui $v0, %hi(world_random_index)
    lw $v0, %lo(world_random_index)($v0)
    nop
    lui $at, %hi(world_random_pool)
    addiu $at, $at, %lo(world_random_pool)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800ADFF4 GetWorldDistance
# WHAT IT DOES: Gives how far two places on the world map are apart.
# HOW: Adds the differences in the three directions, the shorter way round the map's ring.
# Entry: the two places. Exit: the sum.
.section .text.GetWorldDistance, "ax", @progbits
.globl GetWorldDistance
GetWorldDistance:
    lw $v1, 0x0($a0)
    lw $v0, 0x0($a1)
    nop
    subu $a2, $v1, $v0
    bgtz $a2, .L800AE010
     nop
    subu $a2, $v0, $v1
.L800AE010:
    lui $v0, 0x2
    ori $v0, $v0, 0x3FFF
    slt $v0, $v0, $a2
    beq $v0, $zero, .L800AE02C
     lui $v0, 0x4
    ori $v0, $v0, 0x8000
    subu $a2, $v0, $a2
.L800AE02C:
    lw $v1, 0x4($a0)
    lw $v0, 0x4($a1)
    nop
    subu $a3, $v1, $v0
    bgtz $a3, .L800AE048
     nop
    subu $a3, $v0, $v1
.L800AE048:
    lw $a0, 0x8($a0)
    lw $a1, 0x8($a1)
    nop
    subu $v1, $a0, $a1
    bgtz $v1, .L800AE064
     lui $v0, 0x1
    subu $v1, $a1, $a0
.L800AE064:
    ori $v0, $v0, 0xBFFF
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800AE080
     nop
    lui $v0, 0x3
    ori $v0, $v0, 0x8000
    subu $v1, $v0, $v1
.L800AE080:
    addu $v0, $a2, $a3
    jr $ra
     addu $v0, $v0, $v1

# @routine world 800AE08C RotateWorldOffset
# WHAT IT DOES: Turns a vector about the upright axis.
# HOW: Has the library make a matrix of the angle and the geometry processor use it.
# Entry: the vector, the angle. Exit: the vector is turned in its place.
.section .text.RotateWorldOffset, "ax", @progbits
.globl RotateWorldOffset
RotateWorldOffset:
    addiu $sp, $sp, -0x58
    sw $s1, 0x4C($sp)
    addu $s1, $a0, $zero
    addu $v0, $a1, $zero
    sw $ra, 0x50($sp)
    beq $s1, $zero, .L800AE138
     sw $s0, 0x48($sp)
    addiu $a0, $sp, 0x30
    addiu $a1, $sp, 0x10
    sw $zero, 0x40($sp)
    sw $zero, 0x3C($sp)
    sw $zero, 0x38($sp)
    sh $zero, 0x34($sp)
    sh $zero, 0x30($sp)
    jal RotMatrix
     sh $v0, 0x32($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    addiu $a0, $sp, 0x10
    addiu $s0, $sp, 0x38
    jal TransMatrix
     addu $a1, $s0, $zero
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $t4, $s1, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addu $t4, $s0, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    lhu $v0, 0x38($sp)
    nop
    sh $v0, 0x0($s1)
    lhu $v0, 0x3C($sp)
    nop
    sh $v0, 0x2($s1)
    lhu $v0, 0x40($sp)
    nop
    sh $v0, 0x4($s1)
.L800AE138:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine world 800AE150 GetWorldAngle
# WHAT IT DOES: Gives the direction of a step on the world map.
# HOW: A table holds the angles up to an eighth of a circle, by 256 times the quotient of the shorter part and
#      the longer one. The signs and which part is longer choose one of eight ways to use it.
# Entry: the step in x and z. Exit: the angle, a full circle is 0x1000; 0 for no step.
.section .text.GetWorldAngle, "ax", @progbits
.globl GetWorldAngle
GetWorldAngle:
    bne $a0, $zero, .L800AE160
     addu $v0, $zero, $zero
    beq $a1, $zero, .L800AE440
     nop
.L800AE160:
    bltz $a1, .L800AE2C8
     nop
    bltz $a0, .L800AE218
     slt $v0, $a0, $a1
    bne $v0, $zero, .L800AE1C8
     sll $v0, $a1, 8
    div $zero, $v0, $a0
    bne $a0, $zero, .L800AE188
     nop
    break 7
.L800AE188:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800AE1A0
     lui $at, 0x8000
    bne $v0, $at, .L800AE1A0
     nop
    break 6
.L800AE1A0:
    mflo $v0
    nop
    sll $v0, $v0, 1
    lui $at, %hi(world_angle_table)
    addiu $at, $at, %lo(world_angle_table)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    ori $v0, $zero, 0x400
    j .L800AE440
     subu $v0, $v0, $v1
.L800AE1C8:
    sll $v0, $a0, 8
    div $zero, $v0, $a1
    bne $a1, $zero, .L800AE1DC
     nop
    break 7
.L800AE1DC:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L800AE1F4
     lui $at, 0x8000
    bne $v0, $at, .L800AE1F4
     nop
    break 6
.L800AE1F4:
    mflo $v0
    nop
    sll $v0, $v0, 1
    lui $at, %hi(world_angle_table)
    addiu $at, $at, %lo(world_angle_table)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    j .L800AE444
     sll $v0, $v0, 16
.L800AE218:
    subu $a0, $zero, $a0
    slt $v0, $a1, $a0
    bne $v0, $zero, .L800AE278
     nop
    sll $v0, $a0, 8
    div $zero, $v0, $a1
    bne $a1, $zero, .L800AE23C
     nop
    break 7
.L800AE23C:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L800AE254
     lui $at, 0x8000
    bne $v0, $at, .L800AE254
     nop
    break 6
.L800AE254:
    mflo $v0
    nop
    sll $v0, $v0, 1
    lui $at, %hi(world_angle_table)
    addiu $at, $at, %lo(world_angle_table)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    j .L800AE440
     subu $v0, $zero, $v0
.L800AE278:
    sll $v0, $a1, 8
    div $zero, $v0, $a0
    bne $a0, $zero, .L800AE28C
     nop
    break 7
.L800AE28C:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800AE2A4
     lui $at, 0x8000
    bne $v0, $at, .L800AE2A4
     nop
    break 6
.L800AE2A4:
    mflo $v0
    nop
    sll $v0, $v0, 1
    lui $at, %hi(world_angle_table)
    addiu $at, $at, %lo(world_angle_table)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    j .L800AE440
     addiu $v0, $v0, -0x400
.L800AE2C8:
    bgez $a0, .L800AE38C
     nop
    subu $a0, $zero, $a0
    subu $a1, $zero, $a1
    slt $v0, $a0, $a1
    bne $v0, $zero, .L800AE33C
     nop
    sll $v0, $a1, 8
    div $zero, $v0, $a0
    bne $a0, $zero, .L800AE2F8
     nop
    break 7
.L800AE2F8:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800AE310
     lui $at, 0x8000
    bne $v0, $at, .L800AE310
     nop
    break 6
.L800AE310:
    mflo $v0
    nop
    sll $v0, $v0, 1
    lui $at, %hi(world_angle_table)
    addiu $at, $at, %lo(world_angle_table)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    subu $v0, $zero, $v0
    j .L800AE440
     addiu $v0, $v0, -0x400
.L800AE33C:
    sll $v0, $a0, 8
    div $zero, $v0, $a1
    bne $a1, $zero, .L800AE350
     nop
    break 7
.L800AE350:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L800AE368
     lui $at, 0x8000
    bne $v0, $at, .L800AE368
     nop
    break 6
.L800AE368:
    mflo $v0
    nop
    sll $v0, $v0, 1
    lui $at, %hi(world_angle_table)
    addiu $at, $at, %lo(world_angle_table)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    j .L800AE440
     addiu $v0, $v0, -0x800
.L800AE38C:
    subu $a1, $zero, $a1
    slt $v0, $a1, $a0
    bne $v0, $zero, .L800AE3F0
     nop
    sll $v0, $a0, 8
    div $zero, $v0, $a1
    bne $a1, $zero, .L800AE3B0
     nop
    break 7
.L800AE3B0:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L800AE3C8
     lui $at, 0x8000
    bne $v0, $at, .L800AE3C8
     nop
    break 6
.L800AE3C8:
    mflo $v0
    nop
    sll $v0, $v0, 1
    lui $at, %hi(world_angle_table)
    addiu $at, $at, %lo(world_angle_table)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    ori $v0, $zero, 0x800
    j .L800AE440
     subu $v0, $v0, $v1
.L800AE3F0:
    sll $v0, $a1, 8
    div $zero, $v0, $a0
    bne $a0, $zero, .L800AE404
     nop
    break 7
.L800AE404:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800AE41C
     lui $at, 0x8000
    bne $v0, $at, .L800AE41C
     nop
    break 6
.L800AE41C:
    mflo $v0
    nop
    sll $v0, $v0, 1
    lui $at, %hi(world_angle_table)
    addiu $at, $at, %lo(world_angle_table)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x400
.L800AE440:
    sll $v0, $v0, 16
.L800AE444:
    jr $ra
     sra $v0, $v0, 16

# @routine world 800AE44C GetAngleToWorldPoint
# WHAT IT DOES: Gives the direction from one place on the world map to another.
# HOW: Takes the difference; the map's ring is not looked at.
# Entry: the place it is seen from, the other place. Exit: the angle.
.section .text.GetAngleToWorldPoint, "ax", @progbits
.globl GetAngleToWorldPoint
GetAngleToWorldPoint:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $a2, 0x0($a1)
    lw $v0, 0x0($a0)
    lw $v1, 0x8($a1)
    lw $a1, 0x8($a0)
    subu $a0, $a2, $v0
    jal GetWorldAngle
     subu $a1, $v1, $a1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
