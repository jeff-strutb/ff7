# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800A5F00 MoveSaucerRaceCamera
# WHAT IT DOES: Moves the camera behind the rider during the race.
# HOW: A table by the rider's step says whether the camera turns after his movement (1), after the course (2) or
#      stays (0). It turns no more than 0x200 away from the course, and the faster he is the faster it turns. It
#      tilts with the slope by 4 a frame. Last the rider's place on the screen is worked out, and the picture is
#      moved when he would be above or below it.
# Entry: the fast RAM. Exit: the view's matrix saucer_view.
.section .text.MoveSaucerRaceCamera, "ax", @progbits
.globl MoveSaucerRaceCamera
MoveSaucerRaceCamera:
    lui $v0, %hi(saucer_piece_in_part)
    lh $v0, %lo(saucer_piece_in_part)($v0)
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
    bltz $v0, .L800A625C
     sw $s0, 0x10($sp)
    lui $v0, %hi(D_800DDE70)
    lbu $v0, %lo(D_800DDE70)($v0)
    lui $s3, %hi(saucer_camera)
    addiu $s3, $s3, %lo(saucer_camera)
    lui $at, %hi(saucer_step_camera_kinds)
    addu $at, $at, $v0
    lbu $v1, %lo(saucer_step_camera_kinds)($at)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800A5F60
     ori $v0, $zero, 0x2
    beq $v1, $v0, .L800A5F9C
     nop
    j .L800A6044
     nop
.L800A5F60:
    lui $v0, %hi(D_800DDE78)
    lh $v0, %lo(D_800DDE78)($v0)
    nop
    slti $v0, $v0, 0x81
    bne $v0, $zero, .L800A5F9C
     nop
    lui $a0, %hi(D_800DDE98)
    lw $a0, %lo(D_800DDE98)($a0)
    lui $a1, %hi(D_800DDEA0)
    lw $a1, %lo(D_800DDEA0)($a1)
    subu $a0, $zero, $a0
    jal ratan2
     subu $a1, $zero, $a1
    j .L800A5FA4
     andi $a0, $v0, 0xFFF
.L800A5F9C:
    lui $a0, %hi(saucer_path_angle)
    lh $a0, %lo(saucer_path_angle)($a0)
.L800A5FA4:
    lui $v1, %hi(saucer_path_angle)
    lh $v1, %lo(saucer_path_angle)($v1)
    nop
    subu $v0, $a0, $v1
    andi $a2, $v0, 0xFFF
    addiu $v0, $a2, -0x401
    sltiu $v0, $v0, 0x7FF
    beq $v0, $zero, .L800A5FCC
     addiu $v0, $a0, 0x800
    andi $a0, $v0, 0xFFF
.L800A5FCC:
    subu $v0, $a0, $v1
    andi $a2, $v0, 0xFFF
    addiu $v0, $a2, -0x201
    sltiu $v0, $v0, 0x5FF
    beq $v0, $zero, .L800A5FEC
     addiu $v0, $a2, -0x801
    j .L800A5FFC
     addiu $a0, $v1, 0x200
.L800A5FEC:
    sltiu $v0, $v0, 0x5FF
    beq $v0, $zero, .L800A5FFC
     nop
    addiu $a0, $v1, -0x200
.L800A5FFC:
    lui $v0, %hi(D_800DDE78)
    lhu $v0, %lo(D_800DDE78)($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    sll $v1, $v0, 16
    ori $v0, $zero, 0x800
    subu $v0, $v0, $a0
    andi $a0, $v0, 0xFFF
    sra $a2, $v1, 16
    slti $v0, $a2, 0x4
    beq $v0, $zero, .L800A6034
     nop
    ori $a2, $zero, 0x4
.L800A6034:
    lh $a1, 0x2($s3)
    jal TurnTowardAngle
     nop
    sh $v0, 0x2($s3)
.L800A6044:
    lui $v1, %hi(saucer_course_part)
    lw $v1, %lo(saucer_course_part)($v1)
    lui $a0, %hi(saucer_piece_in_part)
    lh $a0, %lo(saucer_piece_in_part)($a0)
    lw $v0, 0xC($v1)
    nop
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L800A607C
     nop
    j .L800A60E4
     ori $a0, $zero, 0x20
.L800A607C:
    lui $v0, %hi(D_800DDE76)
    lh $v0, %lo(D_800DDE76)($v0)
    nop
    slti $v0, $v0, 0x9
    bne $v0, $zero, .L800A609C
     nop
    j .L800A60E4
     ori $a0, $zero, 0x80
.L800A609C:
    lw $v0, 0x8($v1)
    nop
    addu $v0, $v0, $a0
    lbu $v1, 0x0($v0)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800B85DA)
    addu $at, $at, $v0
    lh $v1, %lo(D_800B85DA)($at)
    nop
    sll $v0, $v1, 1
    addu $a0, $v0, $v1
.L800A60E4:
    lh $v0, 0x0($s3)
    addiu $a0, $a0, 0x40
    subu $a0, $a0, $v0
    beq $a0, $zero, .L800A6110
     nop
    blez $a0, .L800A6108
     nop
    j .L800A610C
     addiu $v0, $v0, 0x4
.L800A6108:
    addiu $v0, $v0, -0x4
.L800A610C:
    sh $v0, 0x0($s3)
.L800A6110:
    lui $s0, %hi(saucer_camera)
    addiu $s0, $s0, %lo(saucer_camera)
    addu $a0, $s0, $zero
    lui $s1, %hi(saucer_view)
    addiu $s1, $s1, %lo(saucer_view)
    addu $a1, $s1, $zero
    jal RotMatrix
     sh $zero, 0x4($s3)
    addu $a0, $s1, $zero
    addiu $a1, $s0, 0x8
    addiu $s0, $s2, 0x10
    jal ApplyMatrixSV
     addu $a2, $s0, $zero
    addu $a0, $zero, $zero
    lh $v0, 0x10($s2)
    addu $a1, $zero, $zero
    subu $v0, $zero, $v0
    lui $at, %hi(D_80106A10)
    sw $v0, %lo(D_80106A10)($at)
    lh $v1, 0x12($s2)
    ori $v0, $zero, 0x80
    subu $v0, $v0, $v1
    lui $at, %hi(D_80106A14)
    sw $v0, %lo(D_80106A14)($at)
    lh $v1, 0x14($s2)
    ori $v0, $zero, 0x140
    subu $v0, $v0, $v1
    lui $at, %hi(D_80106A18)
    sw $v0, %lo(D_80106A18)($at)
    lui $v0, %hi(kept_rider_place)
    lw $v0, %lo(kept_rider_place)($v0)
    lui $v1, %hi(saucer_piece_origin)
    lhu $v1, %lo(saucer_piece_origin)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    sh $v0, 0x10($s2)
    lui $v0, %hi(D_800DDE8C)
    lw $v0, %lo(D_800DDE8C)($v0)
    lui $v1, %hi(D_80106A64)
    lhu $v1, %lo(D_80106A64)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    sh $v0, 0x12($s2)
    lui $v0, %hi(D_800DDE90)
    lw $v0, %lo(D_800DDE90)($v0)
    lui $v1, %hi(D_80106A68)
    lhu $v1, %lo(D_80106A68)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    jal SetGeomOffset
     sh $v0, 0x14($s2)
    jal SetGeomScreen
     ori $a0, $zero, 0xA0
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addu $t4, $s0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addu $t4, $s2, $zero
    swc2 $14, 0x0($t4)
    lh $a0, 0x2($s2)
    nop
    bgez $a0, .L800A622C
     slti $v0, $a0, 0x41
    j .L800A6244
     subu $a0, $zero, $a0
.L800A622C:
    bne $v0, $zero, .L800A6240
     ori $v0, $zero, 0x40
    subu $v0, $v0, $a0
    j .L800A6244
     sll $a0, $v0, 1
.L800A6240:
    addu $a0, $zero, $zero
.L800A6244:
    lui $v1, %hi(D_80106A14)
    addiu $v1, $v1, %lo(D_80106A14)
    lw $v0, 0x0($v1)
    nop
    addu $v0, $a0, $v0
    sw $v0, 0x0($v1)
.L800A625C:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine snobo2 800A627C MoveSaucerCameraFromPlace
# WHAT IT DOES: Moves the camera as the routine before does, but from the place kept in saucer_camera_place.
# HOW: The turns and the place of saucer_camera_place are added to what the course and the slope ask for. In mode 1 the camera
#      looks along the course, and while bit 0 of saucer_buttons_held is set the tilt is taken over at once.
# Entry: the fast RAM, the mode. Exit: the view's matrix saucer_view.
.section .text.MoveSaucerCameraFromPlace, "ax", @progbits
.globl MoveSaucerCameraFromPlace
MoveSaucerCameraFromPlace:
    lui $v0, %hi(saucer_piece_in_part)
    lh $v0, %lo(saucer_piece_in_part)($v0)
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    bltz $v0, .L800A66AC
     sw $s1, 0x14($sp)
    lui $s3, %hi(saucer_camera)
    addiu $s3, $s3, %lo(saucer_camera)
    lui $s4, %hi(saucer_camera_place)
    addiu $s4, $s4, %lo(saucer_camera_place)
    ori $a0, $zero, 0x1
    bne $s0, $a0, .L800A62FC
     ori $a2, $zero, 0x40
    lui $v0, %hi(saucer_path_angle)
    lhu $v0, %lo(saucer_path_angle)($v0)
    lui $a0, %hi(D_800B8386)
    lhu $a0, %lo(D_800B8386)($a0)
    lui $a1, %hi(D_80103D06)
    lh $a1, %lo(D_80103D06)($a1)
    subu $a0, $a0, $v0
    jal TurnTowardAngle
     andi $a0, $a0, 0xFFF
    lui $at, %hi(D_80103D06)
    sh $v0, %lo(D_80103D06)($at)
    j .L800A640C
     nop
.L800A62FC:
    lui $v0, %hi(D_800DDE70)
    lbu $v0, %lo(D_800DDE70)($v0)
    lui $at, %hi(saucer_step_camera_kinds)
    addu $at, $at, $v0
    lbu $v1, %lo(saucer_step_camera_kinds)($at)
    nop
    beq $v1, $a0, .L800A632C
     ori $v0, $zero, 0x2
    beq $v1, $v0, .L800A6368
     nop
    j .L800A640C
     nop
.L800A632C:
    lui $v0, %hi(D_800DDE78)
    lh $v0, %lo(D_800DDE78)($v0)
    nop
    slti $v0, $v0, 0x81
    bne $v0, $zero, .L800A6368
     nop
    lui $a0, %hi(D_800DDE98)
    lw $a0, %lo(D_800DDE98)($a0)
    lui $a1, %hi(D_800DDEA0)
    lw $a1, %lo(D_800DDEA0)($a1)
    subu $a0, $zero, $a0
    jal ratan2
     subu $a1, $zero, $a1
    j .L800A6370
     andi $v1, $v0, 0xFFF
.L800A6368:
    lui $v1, %hi(saucer_path_angle)
    lhu $v1, %lo(saucer_path_angle)($v1)
.L800A6370:
    lui $a1, %hi(saucer_path_angle)
    lhu $a1, %lo(saucer_path_angle)($a1)
    nop
    subu $v0, $v1, $a1
    andi $v0, $v0, 0xFFF
    addiu $v0, $v0, -0x401
    sltiu $v0, $v0, 0x7FF
    beq $v0, $zero, .L800A6398
     addiu $v0, $v1, 0x800
    andi $v1, $v0, 0xFFF
.L800A6398:
    subu $v0, $v1, $a1
    andi $a0, $v0, 0xFFF
    addiu $v0, $a0, -0x201
    sltiu $v0, $v0, 0x5FF
    beq $v0, $zero, .L800A63B8
     addiu $v0, $a0, -0x801
    j .L800A63C8
     addiu $v1, $a1, 0x200
.L800A63B8:
    sltiu $v0, $v0, 0x5FF
    beq $v0, $zero, .L800A63C8
     nop
    addiu $v1, $a1, -0x200
.L800A63C8:
    lui $v0, %hi(D_800DDE78)
    lhu $v0, %lo(D_800DDE78)($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    addu $a2, $v0, $zero
    slti $v0, $v0, 0x4
    beq $v0, $zero, .L800A63F0
     ori $a0, $zero, 0x800
    ori $a2, $zero, 0x4
.L800A63F0:
    subu $a0, $a0, $v1
    andi $a0, $a0, 0xFFF
    sll $a2, $a2, 16
    lh $a1, 0x2($s3)
    jal TurnTowardAngle
     sra $a2, $a2, 16
    sh $v0, 0x2($s3)
.L800A640C:
    lui $v1, %hi(saucer_course_part)
    lw $v1, %lo(saucer_course_part)($v1)
    lui $a0, %hi(saucer_piece_in_part)
    lh $a0, %lo(saucer_piece_in_part)($a0)
    lw $v0, 0xC($v1)
    nop
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L800A6444
     nop
    j .L800A64AC
     ori $v1, $zero, 0x20
.L800A6444:
    lui $v0, %hi(D_800DDE76)
    lh $v0, %lo(D_800DDE76)($v0)
    nop
    slti $v0, $v0, 0x9
    bne $v0, $zero, .L800A6464
     nop
    j .L800A64AC
     ori $v1, $zero, 0x80
.L800A6464:
    lw $v0, 0x8($v1)
    nop
    addu $v0, $v0, $a0
    lbu $v1, 0x0($v0)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800B85DA)
    addu $at, $at, $v0
    lh $v1, %lo(D_800B85DA)($at)
    nop
    sll $v0, $v1, 1
    addu $v1, $v0, $v1
.L800A64AC:
    lhu $v0, 0x0($s4)
    nop
    addu $v0, $v1, $v0
    addu $v1, $v0, $zero
    ori $v0, $zero, 0x1
    bne $s0, $v0, .L800A64E8
     nop
    lui $v0, %hi(saucer_buttons_held)
    lw $v0, %lo(saucer_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A64E8
     nop
    j .L800A651C
     sh $v1, 0x0($s3)
.L800A64E8:
    lhu $a0, 0x0($s3)
    nop
    subu $v0, $v1, $a0
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    beq $v1, $zero, .L800A651C
     sll $v0, $a0, 16
    blez $v1, .L800A6514
     sra $v0, $v0, 16
    j .L800A6518
     addiu $v0, $v0, 0x4
.L800A6514:
    addiu $v0, $v0, -0x4
.L800A6518:
    sh $v0, 0x0($s3)
.L800A651C:
    lui $s0, %hi(saucer_camera)
    addiu $s0, $s0, %lo(saucer_camera)
    addu $a0, $s0, $zero
    addiu $s1, $s2, 0x40
    lhu $v0, 0x4($s4)
    addu $a1, $s1, $zero
    jal RotMatrix
     sh $v0, 0x4($s3)
    addu $a0, $s1, $zero
    addiu $a1, $s0, 0x8
    addiu $s0, $s2, 0x10
    jal ApplyMatrixSV
     addu $a2, $s0, $zero
    lh $v0, 0x8($s4)
    lh $v1, 0x10($s2)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x54($s2)
    lh $v0, 0xA($s4)
    lh $v1, 0x12($s2)
    addu $a0, $zero, $zero
    subu $v0, $v0, $v1
    sw $v0, 0x58($s2)
    lh $v0, 0xC($s4)
    lh $v1, 0x14($s2)
    addu $a1, $zero, $zero
    subu $v0, $v0, $v1
    sw $v0, 0x5C($s2)
    lui $v0, %hi(kept_rider_place)
    lw $v0, %lo(kept_rider_place)($v0)
    lui $v1, %hi(saucer_piece_origin)
    lhu $v1, %lo(saucer_piece_origin)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    sh $v0, 0x10($s2)
    lui $v0, %hi(D_800DDE8C)
    lw $v0, %lo(D_800DDE8C)($v0)
    lui $v1, %hi(D_80106A64)
    lhu $v1, %lo(D_80106A64)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    sh $v0, 0x12($s2)
    lui $v0, %hi(D_800DDE90)
    lw $v0, %lo(D_800DDE90)($v0)
    lui $v1, %hi(D_80106A68)
    lhu $v1, %lo(D_80106A68)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    jal SetGeomOffset
     sh $v0, 0x14($s2)
    jal SetGeomScreen
     ori $a0, $zero, 0xA0
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addu $t4, $s0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addu $t4, $s2, $zero
    swc2 $14, 0x0($t4)
    lh $v1, 0x2($s2)
    nop
    addu $v0, $v1, $zero
    bgez $v0, .L800A6638
     slti $v0, $v0, 0x41
    j .L800A6650
     subu $v1, $zero, $v1
.L800A6638:
    bne $v0, $zero, .L800A664C
     ori $v0, $zero, 0x40
    subu $v0, $v0, $v1
    j .L800A6650
     sll $v1, $v0, 1
.L800A664C:
    addu $v1, $zero, $zero
.L800A6650:
    sll $v0, $v1, 16
    lw $v1, 0x58($s2)
    sra $v0, $v0, 16
    addu $v0, $v0, $v1
    sw $v0, 0x58($s2)
    lui $a1, %hi(saucer_view)
    addiu $a1, $a1, %lo(saucer_view)
    lw $v0, 0x40($s2)
    lw $v1, 0x44($s2)
    lw $a0, 0x48($s2)
    sw $v0, 0x0($a1)
    sw $v1, 0x4($a1)
    sw $a0, 0x8($a1)
    lw $v0, 0x4C($s2)
    lw $v1, 0x50($s2)
    lw $a0, 0x54($s2)
    sw $v0, 0xC($a1)
    sw $v1, 0x10($a1)
    sw $a0, 0x14($a1)
    lw $v0, 0x58($s2)
    lw $v1, 0x5C($s2)
    sw $v0, 0x18($a1)
    sw $v1, 0x1C($a1)
.L800A66AC:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine snobo2 800A6854 CircleSlopeCamera
# WHAT IT DOES: Moves the camera round the rider after the finish.
# HOW: The turn gets faster in the first 64 frames. The camera comes down to 48 and nearer up to 256, by 1 a frame.
# Entry: the fast RAM. Exit: saucer_camera_place and the view's matrix saucer_view.
.section .text.CircleSlopeCamera, "ax", @progbits
.globl CircleSlopeCamera
CircleSlopeCamera:
    addiu $sp, $sp, -0x30
    addu $a1, $a0, $zero
    lui $a0, %hi(D_800B838A)
    addiu $a0, $a0, %lo(D_800B838A)
    sw $ra, 0x28($sp)
    lh $v0, 0x0($a0)
    lhu $v1, 0x0($a0)
    slti $v0, $v0, 0x40
    beq $v0, $zero, .L800A6888
     sll $v0, $v1, 16
    addiu $v1, $v1, 0x1
    sh $v1, 0x0($a0)
    sll $v0, $v1, 16
.L800A6888:
    sra $v0, $v0, 20
    lui $v1, %hi(D_800B8386)
    lhu $v1, %lo(D_800B8386)($v1)
    lui $a0, %hi(D_800B838E)
    lh $a0, %lo(D_800B838E)($a0)
    subu $v1, $v1, $v0
    addu $v0, $a0, $zero
    slti $a0, $a0, 0x31
    lui $at, %hi(D_800B8386)
    sh $v1, %lo(D_800B8386)($at)
    bne $a0, $zero, .L800A68C0
     addiu $v0, $v0, -0x1
    lui $at, %hi(D_800B838E)
    sh $v0, %lo(D_800B838E)($at)
.L800A68C0:
    lui $v0, %hi(D_800B8390)
    lh $v0, %lo(D_800B8390)($v0)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x101
    bne $v0, $zero, .L800A68E4
     addiu $v0, $v1, -0x1
    lui $at, %hi(D_800B8390)
    sh $v0, %lo(D_800B8390)($at)
.L800A68E4:
    jal AimSlopeCamera
     addu $a0, $a1, $zero
    lw $ra, 0x28($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
