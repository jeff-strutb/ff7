# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800A7E20 IsOutsideFortGround
# WHAT IT DOES: Tells whether a place lies outside of a piece of ground.
# HOW: The piece is a triangle. Seen from its first corner the place must lie between the two others, 8 steps of angle
#      more on one side, and the same from the second corner.
# Entry: the piece and the place. Exit: 1 outside, 0 inside.
.section .text.IsOutsideFortGround, "ax", @progbits
.globl IsOutsideFortGround
IsOutsideFortGround:
    addiu $sp, $sp, -0x38
    sw $s1, 0x2C($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x28($sp)
    addiu $s0, $s1, 0x28
    addu $a0, $s0, $zero
    sh $a1, 0x10($sp)
    addiu $a1, $sp, 0x10
    sw $ra, 0x30($sp)
    sh $a2, 0x12($sp)
    jal GetFortDirection
     sh $zero, 0x14($sp)
    addu $a0, $s0, $zero
    lui $at, %hi(ground_place_angle)
    sh $v0, %lo(ground_place_angle)($at)
    jal GetFortDirection
     addiu $a1, $s1, 0x30
    addu $a0, $s0, $zero
    lui $at, %hi(ground_first_angle)
    sh $v0, %lo(ground_first_angle)($at)
    jal GetFortDirection
     addiu $a1, $s1, 0x38
    addiu $v0, $v0, 0x8
    addu $a1, $v0, $zero
    lui $at, %hi(ground_second_angle)
    sh $v0, %lo(ground_second_angle)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $v1, %hi(ground_first_angle)
    lh $v1, %lo(ground_first_angle)($v1)
    lui $a2, %hi(ground_place_angle)
    lhu $a2, %lo(ground_place_angle)($a2)
    addu $a0, $v1, $zero
    slt $v1, $v1, $v0
    bne $v1, $zero, .L800A7EBC
     addu $v0, $a1, $zero
    addu $v0, $a0, $zero
    j .L800A7EC0
     addu $v1, $a1, $zero
.L800A7EBC:
    addu $v1, $a0, $zero
.L800A7EC0:
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    sll $v0, $v1, 16
    sra $a1, $v0, 16
    subu $v0, $a0, $a1
    slti $v0, $v0, 0x800
    beq $v0, $zero, .L800A7EF8
     sll $v0, $a2, 16
    sra $v1, $v0, 16
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800A7F14
     ori $v0, $zero, 0x1
    j .L800A7F08
     slt $v0, $v1, $a1
.L800A7EF8:
    sra $v1, $v0, 16
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800A7F10
     slt $v0, $a1, $v1
.L800A7F08:
    bne $v0, $zero, .L800A7F14
     ori $v0, $zero, 0x1
.L800A7F10:
    addu $v0, $zero, $zero
.L800A7F14:
    bne $v0, $zero, .L800A7FEC
     ori $v0, $zero, 0x1
    addiu $s0, $s1, 0x30
    addu $a0, $s0, $zero
    jal GetFortDirection
     addiu $a1, $sp, 0x10
    addu $a0, $s0, $zero
    lui $at, %hi(ground_place_angle)
    sh $v0, %lo(ground_place_angle)($at)
    jal GetFortDirection
     addiu $a1, $s1, 0x38
    addu $a0, $s0, $zero
    lui $at, %hi(ground_first_angle)
    sh $v0, %lo(ground_first_angle)($at)
    jal GetFortDirection
     addiu $a1, $s1, 0x28
    addu $a0, $v0, $zero
    sll $v0, $a0, 16
    lui $v1, %hi(ground_first_angle)
    lh $v1, %lo(ground_first_angle)($v1)
    lui $a2, %hi(ground_place_angle)
    lhu $a2, %lo(ground_place_angle)($a2)
    sra $v0, $v0, 16
    lui $at, %hi(ground_second_angle)
    sh $a0, %lo(ground_second_angle)($at)
    addu $a1, $v1, $zero
    slt $v1, $v1, $v0
    bne $v1, $zero, .L800A7F94
     addu $v0, $a0, $zero
    addu $v0, $a1, $zero
    j .L800A7F98
     addu $v1, $a0, $zero
.L800A7F94:
    addu $v1, $a1, $zero
.L800A7F98:
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    sll $v0, $v1, 16
    sra $a1, $v0, 16
    subu $v0, $a0, $a1
    slti $v0, $v0, 0x800
    beq $v0, $zero, .L800A7FD0
     sll $v0, $a2, 16
    sra $v1, $v0, 16
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800A7FEC
     ori $v0, $zero, 0x1
    j .L800A7FE0
     slt $v0, $v1, $a1
.L800A7FD0:
    sra $v1, $v0, 16
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800A7FE8
     slt $v0, $a1, $v1
.L800A7FE0:
    bne $v0, $zero, .L800A7FEC
     ori $v0, $zero, 0x1
.L800A7FE8:
    addu $v0, $zero, $zero
.L800A7FEC:
    lw $ra, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine condor 800A8004 FindFortGround
# WHAT IT DOES: Finds the piece of ground a unit stands on and tilts the unit with it.
# HOW: Goes through all pieces. The frame round a piece is looked at first, the exact test only follows inside of it.
# Entry: the unit. Exit: the number of the piece, -1 when there is no ground; the unit's tilt is the piece's.
.section .text.FindFortGround, "ax", @progbits
.globl FindFortGround
FindFortGround:
    addiu $sp, $sp, -0x38
    sw $s5, 0x24($sp)
    addu $s5, $a0, $zero
    sw $s1, 0x14($sp)
    lui $s1, %hi(fort_ground)
    addiu $s1, $s1, %lo(fort_ground)
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $ra, 0x30($sp)
    sw $s7, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s0, 0x10($sp)
    lhu $s7, 0x50($s5)
    lhu $s6, 0x52($s5)
    lui $v0, %hi(fort_ground_count)
    lw $v0, %lo(fort_ground_count)($v0)
    addiu $a0, $s7, 0x4000
    blez $v0, .L800A8124
     addiu $v1, $s6, 0x4000
    sll $v0, $a0, 16
    sra $s4, $v0, 16
    sll $v0, $v1, 16
    sra $s3, $v0, 16
    addiu $s0, $s1, 0x4A
.L800A806C:
    lh $v0, -0xA($s0)
    nop
    slt $v0, $s4, $v0
    bne $v0, $zero, .L800A8100
     addiu $v0, $s2, 0x1
    lh $v0, -0x8($s0)
    nop
    slt $v0, $v0, $s4
    bne $v0, $zero, .L800A8100
     addiu $v0, $s2, 0x1
    lh $v0, -0x6($s0)
    nop
    slt $v0, $s3, $v0
    bne $v0, $zero, .L800A8100
     addiu $v0, $s2, 0x1
    lh $v0, -0x4($s0)
    nop
    slt $v0, $v0, $s3
    bne $v0, $zero, .L800A8100
     addiu $v0, $s2, 0x1
    sll $a1, $s7, 16
    sll $a2, $s6, 16
    addu $a0, $s1, $zero
    sra $a1, $a1, 16
    jal IsOutsideFortGround
     sra $a2, $a2, 16
    sll $v0, $v0, 16
    bne $v0, $zero, .L800A8100
     addiu $v0, $s2, 0x1
    lhu $v0, -0x2($s0)
    nop
    sh $v0, 0x60($s5)
    sll $v0, $s2, 16
    lhu $v1, 0x0($s0)
    sra $v0, $v0, 16
    j .L800A8128
     sh $v1, 0x64($s5)
.L800A8100:
    addu $s2, $v0, $zero
    addiu $s0, $s0, 0x4C
    sll $v0, $v0, 16
    lui $v1, %hi(fort_ground_count)
    lw $v1, %lo(fort_ground_count)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A806C
     addiu $s1, $s1, 0x4C
.L800A8124:
    addiu $v0, $zero, -0x1
.L800A8128:
    lw $ra, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine condor 800A8158 FindFortGroundBeside
# WHAT IT DOES: Finds the piece of ground a unit has come to when it left its own.
# HOW: Tries the three pieces beside the old one, then all.
# Entry: the unit. Exit: the number of the piece or -1.
.section .text.FindFortGroundBeside, "ax", @progbits
.globl FindFortGroundBeside
FindFortGroundBeside:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    lhu $v1, 0xA($s1)
    lhu $a1, 0x50($s1)
    lhu $a2, 0x52($s1)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $a0, $a1, 0x4000
    lui $v1, %hi(fort_ground)
    addiu $v1, $v1, %lo(fort_ground)
    lui $at, %hi(D_8010C35C)
    addiu $at, $at, %lo(D_8010C35C)
    addu $at, $at, $v0
    lh $s0, 0x0($at)
    sll $a0, $a0, 16
    sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $a3, $v0, $v1
    lh $v0, 0x40($a3)
    sra $a0, $a0, 16
    slt $v0, $a0, $v0
    bne $v0, $zero, .L800A823C
     addiu $t0, $a2, 0x4000
    lh $v0, 0x42($a3)
    nop
    slt $v0, $v0, $a0
    bne $v0, $zero, .L800A8240
     addiu $v0, $zero, -0x1
    sll $v1, $t0, 16
    lh $v0, 0x44($a3)
    sra $v1, $v1, 16
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800A8240
     addiu $v0, $zero, -0x1
    lh $v0, 0x46($a3)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A8240
     addiu $v0, $zero, -0x1
    addu $a0, $a3, $zero
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    sll $a2, $a2, 16
    jal IsOutsideFortGround
     sra $a2, $a2, 16
    sll $v0, $v0, 16
    beq $v0, $zero, .L800A8240
     addu $v0, $s0, $zero
.L800A823C:
    addiu $v0, $zero, -0x1
.L800A8240:
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L800A843C
     addu $v0, $v1, $zero
    lhu $v1, 0xA($s1)
    lhu $a1, 0x50($s1)
    lhu $a2, 0x52($s1)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $a0, $a1, 0x4000
    lui $v1, %hi(fort_ground)
    addiu $v1, $v1, %lo(fort_ground)
    lui $at, %hi(D_8010C35E)
    addiu $at, $at, %lo(D_8010C35E)
    addu $at, $at, $v0
    lh $s0, 0x0($at)
    sll $a0, $a0, 16
    sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $a3, $v0, $v1
    lh $v0, 0x40($a3)
    sra $a0, $a0, 16
    slt $v0, $a0, $v0
    bne $v0, $zero, .L800A8324
     addiu $t0, $a2, 0x4000
    lh $v0, 0x42($a3)
    nop
    slt $v0, $v0, $a0
    bne $v0, $zero, .L800A8328
     addiu $v0, $zero, -0x1
    sll $v1, $t0, 16
    lh $v0, 0x44($a3)
    sra $v1, $v1, 16
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800A8328
     addiu $v0, $zero, -0x1
    lh $v0, 0x46($a3)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A8328
     addiu $v0, $zero, -0x1
    addu $a0, $a3, $zero
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    sll $a2, $a2, 16
    jal IsOutsideFortGround
     sra $a2, $a2, 16
    sll $v0, $v0, 16
    beq $v0, $zero, .L800A8328
     addu $v0, $s0, $zero
.L800A8324:
    addiu $v0, $zero, -0x1
.L800A8328:
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L800A843C
     addu $v0, $v1, $zero
    lhu $v1, 0xA($s1)
    lhu $a1, 0x50($s1)
    lhu $a2, 0x52($s1)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $a0, $a1, 0x4000
    lui $v1, %hi(fort_ground)
    addiu $v1, $v1, %lo(fort_ground)
    lui $at, %hi(D_8010C360)
    addiu $at, $at, %lo(D_8010C360)
    addu $at, $at, $v0
    lh $s0, 0x0($at)
    sll $a0, $a0, 16
    sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $a3, $v0, $v1
    lh $v0, 0x40($a3)
    sra $a0, $a0, 16
    slt $v0, $a0, $v0
    bne $v0, $zero, .L800A840C
     addiu $t0, $a2, 0x4000
    lh $v0, 0x42($a3)
    nop
    slt $v0, $v0, $a0
    bne $v0, $zero, .L800A8410
     addiu $v0, $zero, -0x1
    sll $v1, $t0, 16
    lh $v0, 0x44($a3)
    sra $v1, $v1, 16
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800A8410
     addiu $v0, $zero, -0x1
    lh $v0, 0x46($a3)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A8410
     addiu $v0, $zero, -0x1
    addu $a0, $a3, $zero
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    sll $a2, $a2, 16
    jal IsOutsideFortGround
     sra $a2, $a2, 16
    sll $v0, $v0, 16
    beq $v0, $zero, .L800A8410
     addu $v0, $s0, $zero
.L800A840C:
    addiu $v0, $zero, -0x1
.L800A8410:
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L800A8438
     nop
    jal FindFortGround
     addu $a0, $s1, $zero
    sll $v0, $v0, 16
    j .L800A843C
     sra $v0, $v0, 16
.L800A8438:
    addu $v0, $v1, $zero
.L800A843C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine condor 800A8454 WalkAlongGroundEdge
# WHAT IT DOES: Lets a unit that has run into the edge of the ground go on along it.
# HOW: Takes the angle of the piece's open side, or the one the other way round when that is nearer to the way the unit
#      went. 64 steps of angle keep it off the edge.
# Entry: the unit. Exit: 1 with the unit's new step, 0 when the piece has no open side.
.section .text.WalkAlongGroundEdge, "ax", @progbits
.globl WalkAlongGroundEdge
WalkAlongGroundEdge:
    addiu $sp, $sp, -0x30
    sw $s2, 0x28($sp)
    addu $s2, $a0, $zero
    sw $ra, 0x2C($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    lhu $v0, 0x50($s2)
    lhu $a0, 0xA($s2)
    lui $v1, %hi(D_8012C59E)
    lhu $v1, %lo(D_8012C59E)($v1)
    sh $v0, 0x10($sp)
    lhu $a1, 0x52($s2)
    lui $v0, %hi(fort_kept_model_place)
    lhu $v0, %lo(fort_kept_model_place)($v0)
    sh $v1, 0x1A($sp)
    lui $v1, %hi(fort_ground)
    addiu $v1, $v1, %lo(fort_ground)
    sh $zero, 0x14($sp)
    sh $zero, 0x1C($sp)
    sh $v0, 0x18($sp)
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    sh $a1, 0x12($sp)
    addu $a1, $v0, $v1
    lh $v0, 0x20($a1)
    addiu $v1, $zero, -0x1
    beq $v0, $v1, .L800A84F4
     ori $s1, $zero, 0x1
    lh $v0, 0x22($a1)
    nop
    beq $v0, $v1, .L800A84F4
     ori $s1, $zero, 0x2
    lh $v0, 0x24($a1)
    nop
    bne $v0, $v1, .L800A84F4
     addu $s1, $zero, $zero
    ori $s1, $zero, 0x3
.L800A84F4:
    addu $v1, $s1, $zero
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800A8538
     slti $v0, $v1, 0x3
    beq $v0, $zero, .L800A851C
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L800A8530
     addiu $a0, $a1, 0x28
    j .L800A8554
     nop
.L800A851C:
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800A8544
     addiu $a0, $a1, 0x38
    j .L800A8554
     nop
.L800A8530:
    j .L800A8548
     addiu $a1, $a1, 0x30
.L800A8538:
    addiu $a0, $a1, 0x30
    j .L800A8548
     addiu $a1, $a1, 0x38
.L800A8544:
    addiu $a1, $a1, 0x28
.L800A8548:
    jal GetFortDirection
     nop
    addu $s0, $v0, $zero
.L800A8554:
    beq $s1, $zero, .L800A85C0
     addu $v0, $zero, $zero
    jal GetFortStepAngle
     addiu $a0, $s2, 0x58
    andi $v0, $v0, 0xFFF
    ori $v1, $zero, 0x1000
    subu $v1, $v1, $v0
    addu $v1, $v1, $s0
    addiu $v1, $v1, 0x400
    andi $v1, $v1, 0xFFF
    slti $v1, $v1, 0x800
    bne $v1, $zero, .L800A8594
     addiu $v0, $s0, 0x800
    andi $v0, $v0, 0xFFF
    j .L800A8598
     addiu $s0, $v0, -0x40
.L800A8594:
    addiu $s0, $s0, 0x40
.L800A8598:
    sll $a0, $s0, 16
    jal SetFortStepFromAngle
     sra $a0, $a0, 16
    lui $v1, %hi(fort_step_x)
    lhu $v1, %lo(fort_step_x)($v1)
    lui $a0, %hi(fort_step_y)
    lhu $a0, %lo(fort_step_y)($a0)
    ori $v0, $zero, 0x1
    sh $v1, 0x58($s2)
    sh $a0, 0x5A($s2)
.L800A85C0:
    lw $ra, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine condor 800A85DC TestFortUnitSides
# WHAT IT DOES: Tells which of the ways a unit goes are not blocked by another unit.
# HOW: A way is blocked when the other unit touches the unit on that side. A slanting way is tested as its two parts.
# Entry: the unit, the other one, the ways as bits: 1 up, 2 down, 4 left, 8 right. Exit: the bits that are left.
.section .text.TestFortUnitSides, "ax", @progbits
.globl TestFortUnitSides
TestFortUnitSides:
    andi $a3, $a2, 0x3
    andi $t2, $a2, 0xC
    addiu $a2, $a2, -0x1
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    lbu $v0, 0x22($a0)
    lbu $v1, 0x22($a1)
    lhu $t1, 0x48($a0)
    lhu $t4, 0x4A($a0)
    lhu $t3, 0x48($a1)
    lhu $t5, 0x4A($a1)
    lbu $t6, 0x23($a0)
    lbu $a1, 0x23($a1)
    addu $v0, $v0, $v1
    srl $t0, $v0, 1
    sltiu $v0, $a2, 0xA
    beq $v0, $zero, .L800A8AA0
     nop
    sll $v0, $a2, 2
    lui $at, %hi(D_800A00F8)
    addiu $at, $at, %lo(D_800A00F8)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800A8644:
    sll $v0, $t4, 16
    sra $a0, $v0, 16
    sll $v0, $t5, 16
    sra $v1, $v0, 16
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800A869C
     subu $v0, $a0, $t6
    bne $v1, $v0, .L800A8AA0
     ori $a3, $zero, 0x1
    sll $v0, $t1, 16
    sra $a0, $v0, 16
    sll $v0, $t3, 16
    sra $v1, $v0, 16
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800A868C
     subu $v0, $a0, $t0
    j .L800A8694
     slt $v0, $v0, $v1
.L800A868C:
    subu $v0, $v1, $t0
    slt $v0, $v0, $a0
.L800A8694:
    bne $v0, $zero, .L800A8AA0
     addu $a3, $zero, $zero
.L800A869C:
    j .L800A8AA0
     ori $a3, $zero, 0x1
.L800A86A4:
    sll $v0, $t4, 16
    sra $a0, $v0, 16
    sll $v0, $t5, 16
    sra $v1, $v0, 16
    slt $v0, $a0, $v1
    beq $v0, $zero, .L800A86FC
     subu $v0, $v1, $a1
    bne $a0, $v0, .L800A8AA0
     ori $a3, $zero, 0x2
    sll $v0, $t1, 16
    sra $a0, $v0, 16
    sll $v0, $t3, 16
    sra $v1, $v0, 16
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800A86EC
     subu $v0, $a0, $t0
    j .L800A86F4
     slt $v0, $v0, $v1
.L800A86EC:
    subu $v0, $v1, $t0
    slt $v0, $v0, $a0
.L800A86F4:
    bne $v0, $zero, .L800A8AA0
     addu $a3, $zero, $zero
.L800A86FC:
    j .L800A8AA0
     ori $a3, $zero, 0x2
.L800A8704:
    sll $v0, $t1, 16
    sra $a0, $v0, 16
    sll $v0, $t3, 16
    sra $v1, $v0, 16
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800A875C
     subu $v0, $a0, $t0
    bne $v1, $v0, .L800A8AA0
     ori $a3, $zero, 0x4
    sll $v0, $t4, 16
    sra $a0, $v0, 16
    sll $v0, $t5, 16
    sra $v1, $v0, 16
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800A874C
     subu $v0, $a0, $t6
    j .L800A8754
     slt $v0, $v0, $v1
.L800A874C:
    subu $v0, $v1, $a1
    slt $v0, $v0, $a0
.L800A8754:
    bne $v0, $zero, .L800A8AA0
     addu $a3, $zero, $zero
.L800A875C:
    j .L800A8AA0
     ori $a3, $zero, 0x4
.L800A8764:
    sll $v0, $t1, 16
    sra $a0, $v0, 16
    sll $v0, $t3, 16
    sra $v1, $v0, 16
    slt $v0, $a0, $v1
    beq $v0, $zero, .L800A87BC
     subu $v0, $v1, $t0
    bne $a0, $v0, .L800A8AA0
     ori $a3, $zero, 0x8
    sll $v0, $t4, 16
    sra $a0, $v0, 16
    sll $v0, $t5, 16
    sra $v1, $v0, 16
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800A87AC
     subu $v0, $a0, $t6
    j .L800A87B4
     slt $v0, $v0, $v1
.L800A87AC:
    subu $v0, $v1, $a1
    slt $v0, $v0, $a0
.L800A87B4:
    bne $v0, $zero, .L800A8AA0
     addu $a3, $zero, $zero
.L800A87BC:
    j .L800A8AA0
     ori $a3, $zero, 0x8
.L800A87C4:
    sll $v0, $t4, 16
    sra $a0, $v0, 16
    sll $v0, $t5, 16
    sra $v1, $v0, 16
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800A881C
     subu $v0, $a0, $t6
    bne $v1, $v0, .L800A8820
     ori $a3, $zero, 0x1
    sll $v0, $t1, 16
    sra $a0, $v0, 16
    sll $v0, $t3, 16
    sra $v1, $v0, 16
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800A880C
     subu $v0, $a0, $t0
    j .L800A8814
     slt $v0, $v0, $v1
.L800A880C:
    subu $v0, $v1, $t0
    slt $v0, $v0, $a0
.L800A8814:
    bne $v0, $zero, .L800A8820
     addu $a3, $zero, $zero
.L800A881C:
    ori $a3, $zero, 0x1
.L800A8820:
    sll $v0, $t1, 16
    sra $a0, $v0, 16
    sll $v0, $t3, 16
    sra $v1, $v0, 16
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800A89DC
     subu $v0, $a0, $t0
    bne $v1, $v0, .L800A8AA0
     ori $t2, $zero, 0x4
    sll $v0, $t4, 16
    sra $a0, $v0, 16
    sll $v0, $t5, 16
    sra $v1, $v0, 16
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800A89CC
     subu $v0, $a0, $t6
    j .L800A89D4
     slt $v0, $v0, $v1
.L800A8868:
    sll $v0, $t4, 16
    sra $a0, $v0, 16
    sll $v0, $t5, 16
    sra $v1, $v0, 16
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800A88C0
     subu $v0, $a0, $t6
    bne $v1, $v0, .L800A88C4
     ori $a3, $zero, 0x1
    sll $v0, $t1, 16
    sra $a0, $v0, 16
    sll $v0, $t3, 16
    sra $v1, $v0, 16
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800A88B0
     subu $v0, $a0, $t0
    j .L800A88B8
     slt $v0, $v0, $v1
.L800A88B0:
    subu $v0, $v1, $t0
    slt $v0, $v0, $a0
.L800A88B8:
    bne $v0, $zero, .L800A88C4
     addu $a3, $zero, $zero
.L800A88C0:
    ori $a3, $zero, 0x1
.L800A88C4:
    sll $v0, $t1, 16
    sra $a0, $v0, 16
    sll $v0, $t3, 16
    sra $v1, $v0, 16
    slt $v0, $a0, $v1
    beq $v0, $zero, .L800A8AA0
     ori $t2, $zero, 0x8
    subu $v0, $v1, $t0
    bne $a0, $v0, .L800A8AA0
     nop
    sll $v0, $t4, 16
    sra $a0, $v0, 16
    sll $v0, $t5, 16
    sra $v1, $v0, 16
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800A8910
     subu $v0, $a0, $t6
    j .L800A8918
     slt $v0, $v0, $v1
.L800A8910:
    subu $v0, $v1, $a1
    slt $v0, $v0, $a0
.L800A8918:
    bne $v0, $zero, .L800A8AA0
     addu $t2, $zero, $zero
    j .L800A8AA0
     ori $t2, $zero, 0x8
.L800A8928:
    sll $v0, $t4, 16
    sra $a0, $v0, 16
    sll $v0, $t5, 16
    sra $v1, $v0, 16
    slt $v0, $a0, $v1
    beq $v0, $zero, .L800A8980
     subu $v0, $v1, $a1
    bne $a0, $v0, .L800A8984
     ori $a3, $zero, 0x2
    sll $v0, $t1, 16
    sra $a0, $v0, 16
    sll $v0, $t3, 16
    sra $v1, $v0, 16
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800A8970
     subu $v0, $a0, $t0
    j .L800A8978
     slt $v0, $v0, $v1
.L800A8970:
    subu $v0, $v1, $t0
    slt $v0, $v0, $a0
.L800A8978:
    bne $v0, $zero, .L800A8984
     addu $a3, $zero, $zero
.L800A8980:
    ori $a3, $zero, 0x2
.L800A8984:
    sll $v0, $t1, 16
    sra $a0, $v0, 16
    sll $v0, $t3, 16
    sra $v1, $v0, 16
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800A89DC
     subu $v0, $a0, $t0
    bne $v1, $v0, .L800A8AA0
     ori $t2, $zero, 0x4
    sll $v0, $t4, 16
    sra $a0, $v0, 16
    sll $v0, $t5, 16
    sra $v1, $v0, 16
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800A89CC
     subu $v0, $a0, $t6
    j .L800A89D4
     slt $v0, $v0, $v1
.L800A89CC:
    subu $v0, $v1, $a1
    slt $v0, $v0, $a0
.L800A89D4:
    bne $v0, $zero, .L800A8AA0
     addu $t2, $zero, $zero
.L800A89DC:
    j .L800A8AA0
     ori $t2, $zero, 0x4
.L800A89E4:
    sll $v0, $t4, 16
    sra $a0, $v0, 16
    sll $v0, $t5, 16
    sra $v1, $v0, 16
    slt $v0, $a0, $v1
    beq $v0, $zero, .L800A8A3C
     subu $v0, $v1, $a1
    bne $a0, $v0, .L800A8A40
     ori $a3, $zero, 0x2
    sll $v0, $t1, 16
    sra $a0, $v0, 16
    sll $v0, $t3, 16
    sra $v1, $v0, 16
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800A8A2C
     subu $v0, $a0, $t0
    j .L800A8A34
     slt $v0, $v0, $v1
.L800A8A2C:
    subu $v0, $v1, $t0
    slt $v0, $v0, $a0
.L800A8A34:
    bne $v0, $zero, .L800A8A40
     addu $a3, $zero, $zero
.L800A8A3C:
    ori $a3, $zero, 0x2
.L800A8A40:
    sll $v0, $t1, 16
    sra $a0, $v0, 16
    sll $v0, $t3, 16
    sra $v1, $v0, 16
    slt $v0, $a0, $v1
    beq $v0, $zero, .L800A8AA0
     ori $t2, $zero, 0x8
    subu $v0, $v1, $t0
    bne $a0, $v0, .L800A8AA0
     nop
    sll $v0, $t4, 16
    sra $a0, $v0, 16
    sll $v0, $t5, 16
    sra $v1, $v0, 16
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800A8A8C
     subu $v0, $a0, $t6
    j .L800A8A94
     slt $v0, $v0, $v1
.L800A8A8C:
    subu $v0, $v1, $a1
    slt $v0, $v0, $a0
.L800A8A94:
    bne $v0, $zero, .L800A8AA0
     addu $t2, $zero, $zero
    ori $t2, $zero, 0x8
.L800A8AA0:
    jr $ra
     or $v0, $a3, $t2

# @table condor 800A00F8 D_800A00F8
.section .rodata.D_800A00F8, "a", @progbits
.globl D_800A00F8
D_800A00F8:
    .word .L800A8644
    .word .L800A86A4
    .word .L800A8AA0
    .word .L800A8704
    .word .L800A87C4
    .word .L800A8928
    .word .L800A8AA0
    .word .L800A8764
    .word .L800A8868
    .word .L800A89E4

# @routine condor 800A8AA8 SlideFortUnit
# WHAT IT DOES: Lets a unit that runs into others slide past them.
# HOW: Gathers the free ways over all units the last search found. With one way left the unit goes a pixel in it. When
#      nothing is left and it has slid before, it keeps to that way. Nothing is known to reach it.
# Entry: the unit; found_fort_units holds the units found. Exit: 128 when no way is left, 1 when it has moved, else 0.
.section .text.SlideFortUnit, "ax", @progbits
.globl SlideFortUnit
SlideFortUnit:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s4, 0x20($sp)
    addu $s4, $zero, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $ra, 0x24($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    lh $v0, 0x5A($s0)
    nop
    beq $v0, $zero, .L800A8AEC
     addu $s1, $zero, $zero
    bgez $v0, .L800A8AEC
     ori $s1, $zero, 0x2
    ori $s1, $zero, 0x1
.L800A8AEC:
    lh $v0, 0x58($s0)
    nop
    beq $v0, $zero, .L800A8B10
     nop
    bgez $v0, .L800A8B0C
     nop
    j .L800A8B10
     ori $s1, $s1, 0x4
.L800A8B0C:
    ori $s1, $s1, 0x8
.L800A8B10:
    lui $v0, %hi(found_fort_unit_count)
    lh $v0, %lo(found_fort_unit_count)($v0)
    nop
    blez $v0, .L800A8B84
     addu $s2, $zero, $zero
    sll $v0, $s2, 16
.L800A8B28:
    sra $v0, $v0, 13
    sll $a2, $s1, 16
    addu $a0, $s0, $zero
    lui $at, %hi(found_fort_units)
    addiu $at, $at, %lo(found_fort_units)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    jal TestFortUnitSides
     sra $a2, $a2, 16
    or $v0, $s3, $v0
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    beq $v0, $zero, .L800A8B64
     addiu $v0, $s2, 0x1
    addiu $s4, $s4, 0x1
.L800A8B64:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    lui $v1, %hi(found_fort_unit_count)
    lh $v1, %lo(found_fort_unit_count)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A8B28
     sll $v0, $s2, 16
.L800A8B84:
    sll $v0, $s3, 16
    bne $v0, $zero, .L800A8BBC
     andi $v0, $s3, 0x3
    sll $v0, $s4, 16
    bne $v0, $zero, .L800A8BBC
     andi $v0, $s3, 0x3
    lhu $v0, 0x0($s0)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L800A8CE4
     ori $v0, $zero, 0x80
    lbu $s3, 0x42($s0)
    nop
    andi $v0, $s3, 0x3
.L800A8BBC:
    beq $v0, $zero, .L800A8BD4
     andi $v0, $s3, 0xC
    beq $v0, $zero, .L800A8BD8
     sll $v0, $s1, 16
.L800A8BCC:
    j .L800A8CE4
     addu $v0, $zero, $zero
.L800A8BD4:
    sll $v0, $s1, 16
.L800A8BD8:
    sra $v0, $v0, 16
    sll $v1, $s3, 16
    sra $v1, $v1, 16
    beq $v0, $v1, .L800A8BCC
     sltiu $v0, $v1, 0x9
    beq $v0, $zero, .L800A8CBC
     ori $s2, $zero, 0x1
    sll $v0, $v1, 2
    lui $at, %hi(D_800A0120)
    addiu $at, $at, %lo(D_800A0120)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800A8C14:
    lh $v0, 0x5A($s0)
    nop
    bgez $v0, .L800A8C40
     nop
    lhu $v0, 0x4A($s0)
    lhu $v1, 0x52($s0)
    addiu $v0, $v0, -0x1
    addiu $v1, $v1, -0x1
    sh $v0, 0x4A($s0)
    sh $v1, 0x52($s0)
    lh $v0, 0x5A($s0)
.L800A8C40:
    nop
    blez $v0, .L800A8CC4
     sll $v0, $s2, 16
    lhu $v0, 0x4A($s0)
    lhu $v1, 0x52($s0)
    addiu $v0, $v0, 0x1
    addiu $v1, $v1, 0x1
    sh $v0, 0x4A($s0)
    j .L800A8CC0
     sh $v1, 0x52($s0)
.L800A8C68:
    lh $v0, 0x58($s0)
    nop
    bgez $v0, .L800A8C94
     nop
    lhu $v0, 0x48($s0)
    lhu $v1, 0x50($s0)
    addiu $v0, $v0, -0x1
    addiu $v1, $v1, -0x1
    sh $v0, 0x48($s0)
    sh $v1, 0x50($s0)
    lh $v0, 0x58($s0)
.L800A8C94:
    nop
    blez $v0, .L800A8CC4
     sll $v0, $s2, 16
    lhu $v0, 0x48($s0)
    lhu $v1, 0x50($s0)
    addiu $v0, $v0, 0x1
    addiu $v1, $v1, 0x1
    sh $v0, 0x48($s0)
    j .L800A8CC0
     sh $v1, 0x50($s0)
.L800A8CBC:
    addu $s2, $zero, $zero
.L800A8CC0:
    sll $v0, $s2, 16
.L800A8CC4:
    sra $v1, $v0, 16
    beq $v1, $zero, .L800A8CE4
     addu $v0, $v1, $zero
    lhu $v0, 0x0($s0)
    sb $s3, 0x42($s0)
    ori $v0, $v0, 0x8
    sh $v0, 0x0($s0)
    addu $v0, $v1, $zero
.L800A8CE4:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @table condor 800A0120 D_800A0120
.section .rodata.D_800A0120, "a", @progbits
.globl D_800A0120
D_800A0120:
    .word .L800A8CBC
    .word .L800A8C14
    .word .L800A8C14
    .word .L800A8CBC
    .word .L800A8C68
    .word .L800A8CBC
    .word .L800A8CBC
    .word .L800A8CBC
    .word .L800A8C68
