# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800AC1A8 TakeNextFortRoutePoint
# WHAT IT DOES: Gives a unit its next way.
# HOW: An own unit gets none and turns up the map. An enemy takes the next point of its route from the data file: the
#      high byte of its counter is the route and the low one the point. A point is two bytes in steps of 16, upwards.
#      At the end of the route the enemy stops.
# Entry: the unit. Exit: the unit's target, step and turn.
.section .text.TakeNextFortRoutePoint, "ax", @progbits
.globl TakeNextFortRoutePoint
TakeNextFortRoutePoint:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lhu $v0, 0x6($s0)
    sb $zero, 0x3A($s0)
    sb $zero, 0x3B($s0)
    sh $zero, 0x58($s0)
    sh $zero, 0x5A($s0)
    sltiu $v0, $v0, 0x10
    beq $v0, $zero, .L800AC1F4
     sh $zero, 0x5C($s0)
    addiu $a0, $s0, 0x58
    ori $v0, $zero, 0x100
    sh $v0, 0x5A($s0)
    sh $zero, 0x26($s0)
    sh $zero, 0x28($s0)
    j .L800AC458
     sh $zero, 0x24($s0)
.L800AC1F4:
    lui $a0, 0x8018
    lui $v1, %hi(D_80180004)
    lhu $v1, %lo(D_80180004)($v1)
    lhu $v0, 0x24($s0)
    addu $v1, $v1, $a0
    srl $v0, $v0, 8
    sll $v0, $v0, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    lhu $a1, 0x24($s0)
    addu $v1, $v0, $a0
    andi $v0, $a1, 0xFF
    sll $v0, $v0, 1
    addu $v1, $v1, $v0
    lhu $v1, 0x0($v1)
    ori $v0, $zero, 0xFF
    andi $a0, $v1, 0xFF
    beq $a0, $v0, .L800AC468
     addiu $v0, $a1, 0x1
    sh $v0, 0x24($s0)
    sll $v0, $a0, 4
    srl $v1, $v1, 8
    sll $v1, $v1, 4
    sh $v0, 0x26($s0)
    ori $v0, $zero, 0x400
    lh $a1, 0x48($s0)
    lhu $a0, 0x26($s0)
    subu $v0, $v0, $v1
    sh $v0, 0x28($s0)
    lhu $v1, 0x28($s0)
    subu $a0, $a0, $a1
    lh $a1, 0x4A($s0)
    lui $at, %hi(fort_walk_rest_y)
    sw $zero, %lo(fort_walk_rest_y)($at)
    lui $at, %hi(fort_walk_rest_x)
    sw $zero, %lo(fort_walk_rest_x)($at)
    lui $at, %hi(fort_walk_goes_up)
    sw $zero, %lo(fort_walk_goes_up)($at)
    lui $at, %hi(fort_walk_goes_left)
    sw $zero, %lo(fort_walk_goes_left)($at)
    lui $at, %hi(fort_walk_left_x)
    sw $a0, %lo(fort_walk_left_x)($at)
    bgez $a0, .L800AC2BC
     subu $v1, $v1, $a1
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_walk_goes_left)
    sw $v0, %lo(fort_walk_goes_left)($at)
    subu $v0, $zero, $a0
    lui $at, %hi(fort_walk_left_x)
    sw $v0, %lo(fort_walk_left_x)($at)
.L800AC2BC:
    lui $at, %hi(fort_walk_left_y)
    sw $v1, %lo(fort_walk_left_y)($at)
    bgez $v1, .L800AC2E0
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_walk_goes_up)
    sw $v0, %lo(fort_walk_goes_up)($at)
    subu $v0, $zero, $v1
    lui $at, %hi(fort_walk_left_y)
    sw $v0, %lo(fort_walk_left_y)($at)
.L800AC2E0:
    lui $a0, %hi(fort_walk_left_x)
    lw $a0, %lo(fort_walk_left_x)($a0)
    lui $v1, %hi(fort_walk_left_y)
    lw $v1, %lo(fort_walk_left_y)($v1)
    nop
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800AC378
     ori $v0, $zero, 0x100
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    sll $v0, $v1, 8
    bne $v0, $zero, .L800AC31C
     nop
    j .L800AC348
     ori $v0, $zero, 0x1
.L800AC31C:
    div $zero, $v0, $a0
    bne $a0, $zero, .L800AC32C
     nop
    break 7
.L800AC32C:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800AC344
     lui $at, 0x8000
    bne $v0, $at, .L800AC344
     nop
    break 6
.L800AC344:
    mflo $v0
.L800AC348:
    nop
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    lui $v0, %hi(fort_step_y)
    lw $v0, %lo(fort_step_y)($v0)
    nop
    bne $v0, $zero, .L800AC3E8
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    j .L800AC3E8
     nop
.L800AC378:
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    sll $v0, $a0, 8
    bne $v0, $zero, .L800AC394
     nop
    j .L800AC3C0
     ori $v0, $zero, 0x1
.L800AC394:
    div $zero, $v0, $v1
    bne $v1, $zero, .L800AC3A4
     nop
    break 7
.L800AC3A4:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800AC3BC
     lui $at, 0x8000
    bne $v0, $at, .L800AC3BC
     nop
    break 6
.L800AC3BC:
    mflo $v0
.L800AC3C0:
    nop
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    lui $v0, %hi(fort_step_x)
    lw $v0, %lo(fort_step_x)($v0)
    nop
    bne $v0, $zero, .L800AC3E8
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800AC3E8:
    lui $v0, %hi(fort_walk_goes_left)
    lw $v0, %lo(fort_walk_goes_left)($v0)
    nop
    beq $v0, $zero, .L800AC414
     nop
    lui $v0, %hi(fort_step_x)
    lw $v0, %lo(fort_step_x)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800AC414:
    lui $v0, %hi(fort_walk_goes_up)
    lw $v0, %lo(fort_walk_goes_up)($v0)
    nop
    beq $v0, $zero, .L800AC440
     addiu $a0, $s0, 0x58
    lui $v0, %hi(fort_step_y)
    lw $v0, %lo(fort_step_y)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
.L800AC440:
    lui $v0, %hi(fort_step_x)
    lhu $v0, %lo(fort_step_x)($v0)
    lui $v1, %hi(fort_step_y)
    lhu $v1, %lo(fort_step_y)($v1)
    sh $v0, 0x58($s0)
    sh $v1, 0x5A($s0)
.L800AC458:
    jal GetFortStepAngle
     nop
    j .L800AC47C
     sh $v0, 0x34($s0)
.L800AC468:
    lbu $v0, 0x4($s0)
    ori $v1, $zero, 0x800
    sh $v1, 0x34($s0)
    andi $v0, $v0, 0xFE
    sb $v0, 0x4($s0)
.L800AC47C:
    sh $zero, 0x38($s0)
    sh $zero, 0x36($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine condor 800AC498 StartFortAnimation
# WHAT IT DOES: Starts the animation that belongs to the action of a unit.
# HOW: Clears the counters of the animation and the blow. The data file has eight scripts for each kind, one for each
#      action. The first pose is taken at once.
# Entry: the unit. Exit: the script's first word, 0 when there is no script.
.section .text.StartFortAnimation, "ax", @progbits
.globl StartFortAnimation
StartFortAnimation:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    lhu $a0, 0x6($s0)
    sb $zero, 0x2B($s0)
    sb $zero, 0x2C($s0)
    sb $zero, 0x2D($s0)
    sb $zero, 0x2E($s0)
    sb $zero, 0x2F($s0)
    lui $v1, %hi(D_80180006)
    lhu $v1, %lo(D_80180006)($v1)
    lbu $v0, 0x2A($s0)
    lui $a1, 0x8018
    sh $zero, 0x32($s0)
    sll $a0, $a0, 4
    addu $v1, $v1, $a0
    sll $v0, $v0, 1
    addu $v1, $v1, $v0
    lui $at, %hi(D_80180000)
    addu $at, $v1, $at
    lhu $a0, %lo(D_80180000)($at)
    ori $v0, $zero, 0xFF
    andi $v1, $a0, 0xFF
    bne $v1, $v0, .L800AC50C
     sh $a0, 0x30($s0)
    j .L800AC5A8
     addu $v0, $zero, $zero
.L800AC50C:
    lhu $v0, 0x32($s0)
    nop
    addu $v0, $a0, $v0
    andi $v0, $v0, 0xFFFF
    addu $v0, $v0, $a1
    lhu $v1, 0x0($v0)
    ori $v0, $zero, 0xFFFF
    andi $a0, $v1, 0xFFFF
    bne $a0, $v0, .L800AC54C
     ori $v0, $zero, 0xFFFE
    ori $v0, $zero, 0xFF
    sb $v0, 0x2C($s0)
    jal SetFortUnitModel
     addu $a0, $s0, $zero
    j .L800AC5A4
     addu $a0, $zero, $zero
.L800AC54C:
    bne $a0, $v0, .L800AC564
     nop
    lhu $v0, 0x30($s0)
    sh $zero, 0x32($s0)
    addu $v0, $v0, $a1
    lhu $v1, 0x0($v0)
.L800AC564:
    nop
    andi $a1, $v1, 0x80
    beq $a1, $zero, .L800AC578
     andi $a0, $v1, 0xFF
    addu $a0, $zero, $zero
.L800AC578:
    andi $s1, $v1, 0xFFFF
    srl $v0, $s1, 8
    sb $a0, 0x2B($s0)
    bne $a1, $zero, .L800AC594
     sb $v0, 0x2C($s0)
    jal SetFortUnitModel
     addu $a0, $s0, $zero
.L800AC594:
    lhu $v0, 0x32($s0)
    addu $a0, $s1, $zero
    addiu $v0, $v0, 0x2
    sh $v0, 0x32($s0)
.L800AC5A4:
    addu $v0, $a0, $zero
.L800AC5A8:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine condor 800AC5C0 IsFortPlaceBlocked
# WHAT IT DOES: Tells whether a unit cannot be put at a place.
# HOW: Makes a unit of the kind's size for the test only and looks for units in its way and for ground below it.
# Entry: the kind and the place. Exit: 1 when the place is taken or has no ground, else 0.
.section .text.IsFortPlaceBlocked, "ax", @progbits
.globl IsFortPlaceBlocked
IsFortPlaceBlocked:
    addiu $sp, $sp, -0x90
    sll $a0, $a0, 16
    sra $a0, $a0, 11
    sw $ra, 0x8C($sp)
    sw $s0, 0x88($sp)
    lhu $v0, 0x0($a1)
    lui $a3, %hi(fort_camera_distance)
    lhu $a3, %lo(fort_camera_distance)($a3)
    addiu $s0, $sp, 0x10
    sh $v0, 0x58($sp)
    lhu $v1, 0x2($a1)
    ori $v0, $zero, 0x400
    sh $a3, 0x5C($sp)
    subu $v0, $v0, $v1
    lui $v1, %hi(D_80180000)
    sh $v0, 0x5A($sp)
    lhu $a2, %lo(D_80180000)($v1)
    lhu $v0, 0x0($a1)
    addu $a2, $a2, $v1
    addiu $v0, $v0, -0x100
    addu $a2, $a2, $a0
    sh $v0, 0x60($sp)
    ori $v0, $zero, 0x200
    lhu $v1, 0x2($a1)
    addu $a0, $s0, $zero
    sh $a3, 0x64($sp)
    subu $v0, $v0, $v1
    sh $v0, 0x62($sp)
    lbu $v0, 0xD($a2)
    addu $a1, $zero, $zero
    sb $v0, 0x32($sp)
    lbu $v0, 0xE($a2)
    ori $a2, $zero, 0x27
    jal CountFortUnitsTouching
     sb $v0, 0x33($sp)
    lui $v0, %hi(found_fort_unit_count)
    lh $v0, %lo(found_fort_unit_count)($v0)
    nop
    bne $v0, $zero, .L800AC678
     ori $v0, $zero, 0x1
    jal FindFortGround
     addu $a0, $s0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    nor $v0, $zero, $v0
    sltiu $v0, $v0, 0x1
.L800AC678:
    lw $ra, 0x8C($sp)
    lw $s0, 0x88($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine condor 800AC68C IsFortGroundMissing
# WHAT IT DOES: Tells whether a place has no ground.
# HOW: The same test as above without the units.
# Entry: the kind and the place. Exit: 1 without ground, else 0.
.section .text.IsFortGroundMissing, "ax", @progbits
.globl IsFortGroundMissing
IsFortGroundMissing:
    addiu $sp, $sp, -0x90
    sll $a0, $a0, 16
    sw $ra, 0x88($sp)
    lhu $v0, 0x0($a1)
    lui $a3, %hi(fort_camera_distance)
    lhu $a3, %lo(fort_camera_distance)($a3)
    sra $a0, $a0, 11
    sh $v0, 0x58($sp)
    lhu $v1, 0x2($a1)
    ori $v0, $zero, 0x400
    sh $a3, 0x5C($sp)
    subu $v0, $v0, $v1
    lui $v1, %hi(D_80180000)
    sh $v0, 0x5A($sp)
    lhu $a2, %lo(D_80180000)($v1)
    lhu $v0, 0x0($a1)
    addu $a2, $a2, $v1
    addiu $v0, $v0, -0x100
    addu $a2, $a2, $a0
    sh $v0, 0x60($sp)
    lhu $v1, 0x2($a1)
    ori $v0, $zero, 0x200
    sh $a3, 0x64($sp)
    subu $v0, $v0, $v1
    sh $v0, 0x62($sp)
    lbu $v0, 0xD($a2)
    nop
    sb $v0, 0x32($sp)
    lbu $v0, 0xE($a2)
    addiu $a0, $sp, 0x10
    jal FindFortGround
     sb $v0, 0x33($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    nor $v0, $zero, $v0
    sltiu $v0, $v0, 0x1
    lw $ra, 0x88($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine condor 800AC72C CreateFortUnit
# WHAT IT DOES: Makes a unit, shot or marker.
# HOW: A slot of the field, or any slot with bit 7 set, needs a free place with ground, whose tilt the unit gets. Then
#      the values of the kind are copied from the data file, the first animation starts, the slot's number spreads
#      the units' first moves over several frames, and the unit takes its first way.
# Entry: the unit's record, what to make, the slot, the place. Exit: 0, or 1 when the place cannot be used.
.section .text.CreateFortUnit, "ax", @progbits
.globl CreateFortUnit
CreateFortUnit:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    addu $t1, $a2, $zero
    lui $a1, %hi(D_80180000)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
    lhu $v0, 0x0($a3)
    lhu $t0, %lo(D_80180000)($a1)
    lbu $a0, 0x0($s2)
    lui $a2, %hi(fort_camera_distance)
    lhu $a2, %lo(fort_camera_distance)($a2)
    sh $v0, 0x48($s0)
    ori $v0, $zero, 0x400
    addu $s1, $t0, $a1
    lhu $v1, 0x2($a3)
    sll $a0, $a0, 5
    sh $a2, 0x4C($s0)
    subu $v0, $v0, $v1
    sh $v0, 0x4A($s0)
    lhu $v0, 0x0($a3)
    addu $s1, $s1, $a0
    addiu $v0, $v0, -0x100
    sh $v0, 0x50($s0)
    lhu $v1, 0x2($a3)
    ori $v0, $zero, 0x200
    sh $a2, 0x54($s0)
    subu $v0, $v0, $v1
    sh $v0, 0x52($s0)
    lbu $v0, 0xD($s1)
    nop
    sb $v0, 0x22($s0)
    lbu $v0, 0xE($s1)
    sh $zero, 0x60($s0)
    sh $zero, 0x62($s0)
    sh $zero, 0x64($s0)
    sb $v0, 0x23($s0)
    andi $v0, $t1, 0x7F
    addu $s3, $v0, $zero
    slti $v0, $v0, 0x28
    bne $v0, $zero, .L800AC7EC
     addu $a0, $s0, $zero
    andi $v0, $t1, 0x80
    beq $v0, $zero, .L800AC874
     nop
.L800AC7EC:
    addu $a1, $zero, $zero
    jal CountFortUnitsTouching
     ori $a2, $zero, 0x27
    lui $v0, %hi(found_fort_unit_count)
    lh $v0, %lo(found_fort_unit_count)($v0)
    nop
    bne $v0, $zero, .L800ACA84
     ori $v0, $zero, 0x1
    jal FindFortGround
     addu $a0, $s0, $zero
    sh $v0, 0xA($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $v1, $zero, -0x1
    beq $v0, $v1, .L800ACA84
     ori $v0, $zero, 0x1
    lhu $v1, 0xA($s0)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(fort_ground)
    addiu $v1, $v1, %lo(fort_ground)
    addu $v0, $v0, $v1
    lhu $v1, 0x48($v0)
    nop
    sh $v1, 0x60($s0)
    lui $v1, %hi(fort_camera_distance)
    lhu $v1, %lo(fort_camera_distance)($v1)
    lhu $v0, 0x4A($v0)
    sh $v1, 0x54($s0)
    sh $v0, 0x64($s0)
.L800AC874:
    lui $v0, %hi(fort_model_divisor)
    lhu $v0, %lo(fort_model_divisor)($v0)
    lui $v1, %hi(fort_camera_distance)
    lw $v1, %lo(fort_camera_distance)($v1)
    nop
    div $zero, $v1, $v0
    bne $v0, $zero, .L800AC898
     nop
    break 7
.L800AC898:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800AC8B0
     lui $at, 0x8000
    bne $v1, $at, .L800AC8B0
     nop
    break 6
.L800AC8B0:
    mflo $v1
    lui $a0, %hi(fort_camera_distance)
    lhu $a0, %lo(fort_camera_distance)($a0)
    sb $zero, 0x2($s0)
    sb $zero, 0x3($s0)
    sb $zero, 0x4($s0)
    sb $zero, 0x5($s0)
    sh $s3, 0x8($s0)
    ori $v0, $zero, 0x1
    sh $v0, 0x0($s0)
    sh $a0, 0x54($s0)
    sw $v1, 0x68($s0)
    sw $v1, 0x6C($s0)
    sw $v1, 0x70($s0)
    lbu $v0, 0x0($s2)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x4($s2)
    nop
    sh $v0, 0xC($s0)
    lhu $v0, 0x0($s1)
    nop
    sh $v0, 0xE($s0)
    lbu $v0, 0x2($s1)
    nop
    sb $v0, 0x10($s0)
    lbu $v0, 0x2($s1)
    nop
    sb $v0, 0x11($s0)
    lbu $v0, 0x5($s1)
    nop
    sb $v0, 0x12($s0)
    lbu $v0, 0x6($s1)
    nop
    sb $v0, 0x13($s0)
    lbu $v0, 0x7($s1)
    nop
    sll $v0, $v0, 4
    sb $v0, 0x14($s0)
    lbu $v0, 0xA($s1)
    nop
    sb $v0, 0x16($s0)
    lbu $v0, 0xB($s1)
    nop
    sb $v0, 0x17($s0)
    lbu $v0, 0xC($s1)
    nop
    addu $v0, $v0, $s3
    addiu $v0, $v0, 0x1
    sh $v0, 0x18($s0)
    lbu $v0, 0x6($s2)
    lhu $v1, 0x6($s0)
    sh $zero, 0x1E($s0)
    sb $v0, 0x20($s0)
    lui $at, %hi(next_fort_unit_numbers)
    addiu $at, $at, %lo(next_fort_unit_numbers)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    sh $zero, 0x1C($s0)
    sb $v0, 0x21($s0)
    lbu $v0, 0xC($s1)
    nop
    sh $v0, 0x1A($s0)
    lbu $v0, 0x3($s2)
    nop
    sll $v0, $v0, 8
    jal func_80042DA8
     sh $v0, 0x24($s0)
    addu $a0, $s0, $zero
    andi $v0, $v0, 0x3FF
    sh $v0, 0x38($s0)
    jal StartFortAnimation
     sb $zero, 0x2A($s0)
    lbu $v0, 0x2C($s0)
    andi $v1, $s3, 0x7
    addu $v0, $v0, $v1
    sb $v0, 0x2C($s0)
    lbu $v0, 0xF($s1)
    lbu $v1, 0x6($s0)
    sb $v0, 0x3C($s0)
    lbu $v0, 0x10($s1)
    addu $a0, $s0, $zero
    sb $v0, 0x3D($s0)
    lbu $a1, 0x10($s1)
    ori $v0, $zero, 0xFF
    sb $v0, 0x40($s0)
    sb $v0, 0x41($s0)
    sb $v1, 0x43($s0)
    jal TakeNextFortRoutePoint
     sh $a1, 0x3E($s0)
    lhu $v1, 0x26($s0)
    lh $v0, 0x48($s0)
    nop
    bne $v1, $v0, .L800ACA48
     nop
    lhu $v1, 0x28($s0)
    lh $v0, 0x4A($s0)
    nop
    bne $v1, $v0, .L800ACA48
     nop
    jal TakeNextFortRoutePoint
     addu $a0, $s0, $zero
.L800ACA48:
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    subu $v1, $s0, $v1
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v1, $v0, 8
    addu $v0, $v0, $v1
    sll $v1, $v0, 16
    addu $v0, $v0, $v1
    subu $v0, $zero, $v0
    sra $v0, $v0, 3
    slti $v0, $v0, 0x14
    bne $v0, $zero, .L800ACA84
     addu $v0, $zero, $zero
    sh $zero, 0xE($s0)
.L800ACA84:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine condor 800ACAA4 PlaceFirstFortUnits
# WHAT IT DOES: Puts the player's units on the field at the start.
# HOW: In the first try they come from a list in the data file, in another try from the places that were kept.
# Entry: nothing. Exit: fort_ally_count is the number of units, and the counts are written.
.section .text.PlaceFirstFortUnits, "ax", @progbits
.globl PlaceFirstFortUnits
PlaceFirstFortUnits:
    lui $v0, %hi(fort_phase)
    lw $v0, %lo(fort_phase)($v0)
    addiu $sp, $sp, -0x38
    sw $ra, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    bne $v0, $zero, .L800ACC24
     sw $s0, 0x20($sp)
    lui $s2, %hi(fort_units)
    addiu $s2, $s2, %lo(fort_units)
    lui $v1, %hi(D_80180008)
    lhu $v1, %lo(D_80180008)($v1)
    lui $v0, 0x8018
    addu $s3, $v1, $v0
    lbu $v1, 0x0($s3)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800ACC24
     nop
    addiu $s0, $s3, 0x6
    addiu $s1, $s2, 0x6
.L800ACAF8:
    lui $v1, %hi(new_fort_unit)
    lw $v1, %lo(new_fort_unit)($v1)
    lbu $v0, 0x0($s3)
    lui $a2, %hi(fort_ally_count)
    lw $a2, %lo(fort_ally_count)($a2)
    sb $v0, 0x0($v1)
    lui $v1, %hi(new_fort_unit)
    lw $v1, %lo(new_fort_unit)($v1)
    lbu $v0, -0x5($s0)
    nop
    sb $v0, 0x1($v1)
    lui $v1, %hi(new_fort_unit)
    lw $v1, %lo(new_fort_unit)($v1)
    lbu $v0, -0x4($s0)
    nop
    sb $v0, 0x2($v1)
    lui $v1, %hi(new_fort_unit)
    lw $v1, %lo(new_fort_unit)($v1)
    lbu $v0, -0x3($s0)
    nop
    sb $v0, 0x3($v1)
    lui $v1, %hi(new_fort_unit)
    lw $v1, %lo(new_fort_unit)($v1)
    lhu $v0, -0x2($s0)
    nop
    sh $v0, 0x4($v1)
    lbu $v0, 0x0($s0)
    nop
    sb $v0, 0x6($v1)
    lui $a1, %hi(new_fort_unit)
    lw $a1, %lo(new_fort_unit)($a1)
    nop
    lbu $v0, 0x1($a1)
    addu $a0, $s2, $zero
    sll $v0, $v0, 4
    sh $v0, 0x18($sp)
    lbu $v0, 0x2($a1)
    addiu $a3, $sp, 0x18
    sll $v0, $v0, 4
    jal CreateFortUnit
     sh $v0, 0x1A($sp)
    sll $v0, $v0, 16
    bne $v0, $zero, .L800ACC10
     nop
    lhu $v0, 0x0($s1)
    nop
    lui $at, %hi(next_fort_unit_numbers)
    addiu $at, $at, %lo(next_fort_unit_numbers)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sb $v1, 0x1B($s1)
    addiu $v1, $v1, 0x1
    andi $v0, $v1, 0xFF
    sltiu $v0, $v0, 0x64
    bne $v0, $zero, .L800ACBE0
     addiu $s2, $s2, 0x78
    ori $v1, $zero, 0x1
.L800ACBE0:
    lhu $v0, 0x0($s1)
    addiu $s1, $s1, 0x78
    lui $at, %hi(next_fort_unit_numbers)
    addiu $at, $at, %lo(next_fort_unit_numbers)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v0, %hi(fort_ally_count)
    lw $v0, %lo(fort_ally_count)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_ally_count)
    sw $v0, %lo(fort_ally_count)($at)
.L800ACC10:
    addiu $s3, $s3, 0x8
    lbu $v1, 0x0($s3)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800ACAF8
     addiu $s0, $s0, 0x8
.L800ACC24:
    lui $v1, %hi(fort_phase)
    lw $v1, %lo(fort_phase)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800ACD88
     addiu $v0, $zero, -0x1
    lui $s2, %hi(fort_units)
    addiu $s2, $s2, %lo(fort_units)
    lui $s3, %hi(kept_fort_units)
    addiu $s3, $s3, %lo(kept_fort_units)
    lh $v1, 0x0($s3)
    nop
    beq $v1, $v0, .L800ACD88
     nop
    addiu $s1, $s3, 0x6
    addiu $s0, $s2, 0x6
.L800ACC60:
    lui $v1, %hi(new_fort_unit)
    lw $v1, %lo(new_fort_unit)($v1)
    lbu $v0, -0x2($s1)
    lui $a2, %hi(fort_ally_count)
    lw $a2, %lo(fort_ally_count)($a2)
    sb $v0, 0x0($v1)
    lui $v0, %hi(new_fort_unit)
    lw $v0, %lo(new_fort_unit)($v0)
    nop
    sb $zero, 0x1($v0)
    lui $v0, %hi(new_fort_unit)
    lw $v0, %lo(new_fort_unit)($v0)
    nop
    sb $zero, 0x2($v0)
    lui $v0, %hi(new_fort_unit)
    lw $v0, %lo(new_fort_unit)($v0)
    nop
    sb $zero, 0x3($v0)
    lui $v0, %hi(new_fort_unit)
    lw $v0, %lo(new_fort_unit)($v0)
    nop
    sb $zero, 0x6($v0)
    lui $a1, %hi(new_fort_unit)
    lw $a1, %lo(new_fort_unit)($a1)
    sh $zero, 0x4($v0)
    lhu $v0, 0x0($s3)
    addu $a0, $s2, $zero
    sh $v0, 0x18($sp)
    lhu $v0, -0x4($s1)
    addiu $a3, $sp, 0x18
    jal CreateFortUnit
     sh $v0, 0x1A($sp)
    lhu $v1, 0x0($s2)
    nop
    beq $v1, $zero, .L800ACD00
     addu $a0, $v0, $zero
    lhu $v0, 0x0($s1)
    nop
    sh $v0, 0x2E($s0)
    sh $v0, 0x30($s0)
.L800ACD00:
    sll $v0, $a0, 16
    bne $v0, $zero, .L800ACD74
     nop
    lhu $v0, 0x0($s0)
    nop
    lui $at, %hi(next_fort_unit_numbers)
    addiu $at, $at, %lo(next_fort_unit_numbers)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sb $v1, 0x1B($s0)
    addiu $v1, $v1, 0x1
    andi $v0, $v1, 0xFF
    sltiu $v0, $v0, 0x64
    bne $v0, $zero, .L800ACD44
     addiu $s2, $s2, 0x78
    ori $v1, $zero, 0x1
.L800ACD44:
    lhu $v0, 0x0($s0)
    addiu $s0, $s0, 0x78
    lui $at, %hi(next_fort_unit_numbers)
    addiu $at, $at, %lo(next_fort_unit_numbers)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v0, %hi(fort_ally_count)
    lw $v0, %lo(fort_ally_count)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_ally_count)
    sw $v0, %lo(fort_ally_count)($at)
.L800ACD74:
    addiu $s3, $s3, 0x8
    lh $v1, 0x0($s3)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L800ACC60
     addiu $s1, $s1, 0x8
.L800ACD88:
    jal UpdateFortUnitCounts
     nop
    lw $ra, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine condor 800ACDB0 SendFortEnemies
# WHAT IT DOES: Lets the next enemy in when its time has come.
# HOW: Each battle has a list of enemies in the data file. The time goes by with the speed of the battle. No enemy comes
#      while twenty are on the field or while the player still places the units.
# Entry: nothing; called once a frame. Exit: fort_enemies_sent counts the enemies that have come, fort_enemy_count those on the field.
.section .text.SendFortEnemies, "ax", @progbits
.globl SendFortEnemies
SendFortEnemies:
    addiu $sp, $sp, -0x20
    lui $v1, %hi(fort_phase)
    lw $v1, %lo(fort_phase)($v1)
    ori $v0, $zero, 0x1
    sw $ra, 0x1C($sp)
    beq $v1, $v0, .L800AD018
     sw $s0, 0x18($sp)
    lui $v0, %hi(fort_battle_number)
    lh $v0, %lo(fort_battle_number)($v0)
    lui $a0, 0x8018
    sll $v0, $v0, 1
    lui $at, %hi(D_8018000A)
    addu $at, $v0, $at
    lhu $v1, %lo(D_8018000A)($at)
    lui $v0, %hi(fort_enemies_sent)
    lw $v0, %lo(fort_enemies_sent)($v0)
    addu $a1, $v1, $a0
    sll $v0, $v0, 3
    addu $a1, $a1, $v0
    lbu $v1, 0x0($a1)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800AD018
     nop
    lui $v0, %hi(fort_enemy_count)
    lw $v0, %lo(fort_enemy_count)($v0)
    nop
    slti $v0, $v0, 0x14
    beq $v0, $zero, .L800AD018
     nop
    lui $v0, %hi(fort_speed)
    lh $v0, %lo(fort_speed)($v0)
    lui $v1, %hi(fort_wave_time)
    lw $v1, %lo(fort_wave_time)($v1)
    nop
    addu $v0, $v0, $v1
    addu $a0, $v0, $zero
    lui $at, %hi(fort_wave_time)
    sw $v0, %lo(fort_wave_time)($at)
    beq $a0, $zero, .L800ACE6C
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    mult $a0, $v0
    sra $v1, $a0, 31
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 5
    subu $a0, $v0, $v1
.L800ACE6C:
    lhu $v1, 0x4($a1)
    lhu $v0, 0x4($a1)
    lui $at, %hi(fort_wave_seconds)
    sh $a0, %lo(fort_wave_seconds)($at)
    slt $v0, $a0, $v0
    lui $at, %hi(next_enemy_time)
    sh $v1, %lo(next_enemy_time)($at)
    bne $v0, $zero, .L800AD018
     ori $v1, $zero, 0x14
    lui $a0, %hi(D_800BF220)
    addiu $a0, $a0, %lo(D_800BF220)
.L800ACE98:
    lhu $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L800ACEBC
     addu $v0, $v1, $zero
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x28
    bne $v0, $zero, .L800ACE98
     addiu $a0, $a0, 0x78
    ori $v0, $zero, 0xFFFF
.L800ACEBC:
    andi $a2, $v0, 0xFFFF
    ori $v0, $zero, 0xFFFF
    beq $a2, $v0, .L800AD018
     addiu $a3, $sp, 0x10
    lui $v1, %hi(new_fort_unit)
    lw $v1, %lo(new_fort_unit)($v1)
    lbu $v0, 0x0($a1)
    nop
    sb $v0, 0x0($v1)
    lui $v1, %hi(new_fort_unit)
    lw $v1, %lo(new_fort_unit)($v1)
    lbu $v0, 0x1($a1)
    nop
    sb $v0, 0x1($v1)
    lui $v1, %hi(new_fort_unit)
    lw $v1, %lo(new_fort_unit)($v1)
    lbu $v0, 0x2($a1)
    nop
    sb $v0, 0x2($v1)
    lui $v1, %hi(new_fort_unit)
    lw $v1, %lo(new_fort_unit)($v1)
    lbu $v0, 0x3($a1)
    nop
    sb $v0, 0x3($v1)
    lui $v1, %hi(new_fort_unit)
    lw $v1, %lo(new_fort_unit)($v1)
    lhu $v0, 0x4($a1)
    nop
    sh $v0, 0x4($v1)
    lbu $v0, 0x6($a1)
    nop
    sb $v0, 0x6($v1)
    lui $a1, %hi(new_fort_unit)
    lw $a1, %lo(new_fort_unit)($a1)
    nop
    lbu $v0, 0x1($a1)
    nop
    sll $v0, $v0, 4
    sh $v0, 0x10($sp)
    lbu $v0, 0x2($a1)
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    sll $v0, $v0, 4
    sh $v0, 0x12($sp)
    sll $v0, $a2, 4
    subu $v0, $v0, $a2
    sll $v0, $v0, 3
    addu $s0, $v0, $v1
    jal CreateFortUnit
     addu $a0, $s0, $zero
    sll $v0, $v0, 16
    bne $v0, $zero, .L800AD018
     nop
    lui $v0, %hi(fort_enemy_count)
    lw $v0, %lo(fort_enemy_count)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_enemy_count)
    sw $v0, %lo(fort_enemy_count)($at)
    jal UpdateFortUnitCounts
     nop
    lhu $v0, 0x6($s0)
    nop
    lui $at, %hi(next_fort_unit_numbers)
    addiu $at, $at, %lo(next_fort_unit_numbers)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sb $v1, 0x21($s0)
    addiu $v1, $v1, 0x1
    andi $v0, $v1, 0xFF
    sltiu $v0, $v0, 0x64
    bne $v0, $zero, .L800ACFE8
     nop
    ori $v1, $zero, 0x1
.L800ACFE8:
    lhu $v0, 0x6($s0)
    nop
    lui $at, %hi(next_fort_unit_numbers)
    addiu $at, $at, %lo(next_fort_unit_numbers)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v0, %hi(fort_enemies_sent)
    lw $v0, %lo(fort_enemies_sent)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_enemies_sent)
    sw $v0, %lo(fort_enemies_sent)($at)
.L800AD018:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
