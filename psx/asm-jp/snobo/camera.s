# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800A4A8C FindCameraTarget
# WHAT IT DOES: Finds the place the camera looks at.
# HOW: The place on the course's middle line beside the rider. Its height lies between the heights of the piece's
#      first and last row, by the way the rider has gone inside the piece. It is no more than 64 below the rider. In
#      the end only the height is used: the other two values are the rider's own.
# Entry: the rider's place within the piece, the piece, the fast RAM. Exit: rider_camera.target.
.section .text.FindCameraTarget, "ax", @progbits
.globl FindCameraTarget
FindCameraTarget:
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    addu $s3, $a1, $zero
    lui $v1, %hi(piece_in_part)
    lh $v1, %lo(piece_in_part)($v1)
    lui $a1, %hi(course_part)
    lw $a1, %lo(course_part)($a1)
    addu $a3, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a2, $zero
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    lh $s1, 0x4($s3)
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 2
    lw $v0, 0x8($a1)
    lw $a1, 0x1C($a1)
    addu $v0, $v0, $v1
    addu $a0, $a0, $a1
    lbu $v1, 0x0($v0)
    lw $a0, 0x4($a0)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_800C0014)
    addiu $v1, $v1, %lo(D_800C0014)
    addu $v0, $v0, $v1
    lh $v1, 0x32($v0)
    lui $a1, %hi(D_80102850)
    lw $a1, %lo(D_80102850)($a1)
    addu $v1, $a0, $v1
    addu $v1, $a0, $v1
    sra $v1, $v1, 1
    subu $s2, $v1, $a1
    lh $v1, 0x182($v0)
    lh $v0, 0x152($v0)
    addu $v1, $a0, $v1
    addu $a0, $a0, $v0
    addu $a0, $a0, $v1
    sra $a0, $a0, 1
    beq $s1, $zero, .L800A4C38
     subu $s4, $a0, $a1
    lui $v0, %hi(angle_in_piece)
    lh $v0, %lo(angle_in_piece)($v0)
    lui $v1, %hi(sin_cos_rows)
    addiu $v1, $v1, %lo(sin_cos_rows)
    sh $zero, 0x12($s0)
    sh $zero, 0x14($s0)
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    lhu $a0, 0x2($v0)
    ori $v0, $zero, 0x1000
    sh $zero, 0x42($s0)
    sh $zero, 0x46($s0)
    sh $v0, 0x48($s0)
    sh $zero, 0x4A($s0)
    sh $zero, 0x4E($s0)
    sh $v1, 0x44($s0)
    subu $v1, $zero, $v1
    sh $a0, 0x40($s0)
    sh $a0, 0x50($s0)
    addiu $a0, $s0, 0x40
    blez $s1, .L800A4BDC
     sh $v1, 0x4C($s0)
    addiu $a1, $s0, 0x10
    lhu $v0, 0x20($s3)
    addu $a2, $a1, $zero
    addu $v0, $s1, $v0
    jal ApplyMatrixSV
     sh $v0, 0x10($s0)
    lhu $v0, 0x10($s0)
    nop
    subu $v0, $v0, $s1
    j .L800A4C0C
     sh $v0, 0x10($s0)
.L800A4BDC:
    addiu $a1, $s0, 0x10
    lh $v0, 0x20($s3)
    addu $a2, $a1, $zero
    subu $s1, $v0, $s1
    subu $v0, $zero, $s1
    jal ApplyMatrixSV
     sh $v0, 0x10($s0)
    lhu $v0, 0x20($s3)
    lhu $v1, 0x10($s0)
    addu $v0, $s1, $v0
    addu $v1, $v1, $v0
    sh $v1, 0x10($s0)
.L800A4C0C:
    lui $v0, %hi(angle_in_piece)
    lh $v0, %lo(angle_in_piece)($v0)
    subu $v1, $s4, $s2
    bgez $v0, .L800A4C24
     nop
    subu $v0, $zero, $v0
.L800A4C24:
    mult $v1, $v0
    mflo $v0
    lh $v1, 0x6($s3)
    j .L800A4C64
     nop
.L800A4C38:
    lhu $v0, 0x20($s3)
    nop
    sh $v0, 0x10($s0)
    lhu $v0, 0x4($a3)
    nop
    sh $v0, 0x14($s0)
    lh $v1, 0x4($a3)
    subu $v0, $s4, $s2
    mult $v0, $v1
    mflo $v0
    lh $v1, 0x36($s3)
.L800A4C64:
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A4C78
     nop
    break 7
.L800A4C78:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A4C90
     lui $at, 0x8000
    bne $v0, $at, .L800A4C90
     nop
    break 6
.L800A4C90:
    mflo $v0
    nop
    addu $s2, $s2, $v0
    addu $a0, $s2, $zero
    lui $v0, %hi(D_800DB1FC)
    lw $v0, %lo(D_800DB1FC)($v0)
    lui $v1, %hi(D_80102850)
    lw $v1, %lo(D_80102850)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    addiu $s4, $v0, 0x40
    slt $v0, $s4, $a0
    beq $v0, $zero, .L800A4CCC
     nop
    addu $a0, $s4, $zero
.L800A4CCC:
    lui $v0, %hi(D_800DB1F8)
    lw $v0, %lo(D_800DB1F8)($v0)
    lui $v1, %hi(piece_origin)
    lhu $v1, %lo(piece_origin)($v1)
    lui $at, %hi(D_800FFAFE)
    sh $a0, %lo(D_800FFAFE)($at)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    lui $at, %hi(D_800FFAFC)
    sh $v0, %lo(D_800FFAFC)($at)
    lui $v0, %hi(D_800DB200)
    lw $v0, %lo(D_800DB200)($v0)
    lui $v1, %hi(D_80102854)
    lhu $v1, %lo(D_80102854)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    lui $at, %hi(D_800FFB00)
    sh $v0, %lo(D_800FFB00)($at)
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine snobo 800A4D38 MoveRaceCamera
# WHAT IT DOES: Moves the camera behind the rider during the race.
# HOW: A table by the rider's step says whether the camera turns after his movement (1), after the course (2) or
#      stays (0). It turns no more than 0x200 away from the course, and the faster he is the faster it turns. It
#      tilts with the slope by 4 a frame. Last the rider's place on the screen is worked out, and the picture is
#      moved when he would be above or below it.
# Entry: the fast RAM. Exit: the view's matrix snowboard_view.
.section .text.MoveRaceCamera, "ax", @progbits
.globl MoveRaceCamera
MoveRaceCamera:
    lui $v0, %hi(piece_in_part)
    lh $v0, %lo(piece_in_part)($v0)
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
    bltz $v0, .L800A5094
     sw $s0, 0x10($sp)
    lui $v0, %hi(D_800DB1E0)
    lbu $v0, %lo(D_800DB1E0)($v0)
    lui $s3, %hi(rider_camera)
    addiu $s3, $s3, %lo(rider_camera)
    lui $at, %hi(step_camera_kinds)
    addu $at, $at, $v0
    lbu $v1, %lo(step_camera_kinds)($at)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800A4D98
     ori $v0, $zero, 0x2
    beq $v1, $v0, .L800A4DD4
     nop
    j .L800A4E7C
     nop
.L800A4D98:
    lui $v0, %hi(D_800DB1E8)
    lh $v0, %lo(D_800DB1E8)($v0)
    nop
    slti $v0, $v0, 0x81
    bne $v0, $zero, .L800A4DD4
     nop
    lui $a0, %hi(D_800DB208)
    lw $a0, %lo(D_800DB208)($a0)
    lui $a1, %hi(D_800DB210)
    lw $a1, %lo(D_800DB210)($a1)
    subu $a0, $zero, $a0
    jal ratan2
     subu $a1, $zero, $a1
    j .L800A4DDC
     andi $a0, $v0, 0xFFF
.L800A4DD4:
    lui $a0, %hi(path_angle)
    lh $a0, %lo(path_angle)($a0)
.L800A4DDC:
    lui $v1, %hi(path_angle)
    lh $v1, %lo(path_angle)($v1)
    nop
    subu $v0, $a0, $v1
    andi $a2, $v0, 0xFFF
    addiu $v0, $a2, -0x401
    sltiu $v0, $v0, 0x7FF
    beq $v0, $zero, .L800A4E04
     addiu $v0, $a0, 0x800
    andi $a0, $v0, 0xFFF
.L800A4E04:
    subu $v0, $a0, $v1
    andi $a2, $v0, 0xFFF
    addiu $v0, $a2, -0x201
    sltiu $v0, $v0, 0x5FF
    beq $v0, $zero, .L800A4E24
     addiu $v0, $a2, -0x801
    j .L800A4E34
     addiu $a0, $v1, 0x200
.L800A4E24:
    sltiu $v0, $v0, 0x5FF
    beq $v0, $zero, .L800A4E34
     nop
    addiu $a0, $v1, -0x200
.L800A4E34:
    lui $v0, %hi(D_800DB1E8)
    lhu $v0, %lo(D_800DB1E8)($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    sll $v1, $v0, 16
    ori $v0, $zero, 0x800
    subu $v0, $v0, $a0
    andi $a0, $v0, 0xFFF
    sra $a2, $v1, 16
    slti $v0, $a2, 0x4
    beq $v0, $zero, .L800A4E6C
     nop
    ori $a2, $zero, 0x4
.L800A4E6C:
    lh $a1, 0x2($s3)
    jal TurnTowardAngle
     nop
    sh $v0, 0x2($s3)
.L800A4E7C:
    lui $v1, %hi(course_part)
    lw $v1, %lo(course_part)($v1)
    lui $a0, %hi(piece_in_part)
    lh $a0, %lo(piece_in_part)($a0)
    lw $v0, 0xC($v1)
    nop
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L800A4EB4
     nop
    j .L800A4F1C
     ori $a0, $zero, 0x40
.L800A4EB4:
    lui $v0, %hi(D_800DB1E6)
    lh $v0, %lo(D_800DB1E6)($v0)
    nop
    slti $v0, $v0, 0x9
    bne $v0, $zero, .L800A4ED4
     nop
    j .L800A4F1C
     ori $a0, $zero, 0x80
.L800A4ED4:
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
    lui $at, %hi(D_800C000E)
    addu $at, $at, $v0
    lh $v1, %lo(D_800C000E)($at)
    nop
    sll $v0, $v1, 1
    addu $a0, $v0, $v1
.L800A4F1C:
    lh $v0, 0x0($s3)
    addiu $a0, $a0, 0x40
    subu $a0, $a0, $v0
    beq $a0, $zero, .L800A4F48
     nop
    blez $a0, .L800A4F40
     nop
    j .L800A4F44
     addiu $v0, $v0, 0x4
.L800A4F40:
    addiu $v0, $v0, -0x4
.L800A4F44:
    sh $v0, 0x0($s3)
.L800A4F48:
    lui $s0, %hi(rider_camera)
    addiu $s0, $s0, %lo(rider_camera)
    addu $a0, $s0, $zero
    lui $s1, %hi(snowboard_view)
    addiu $s1, $s1, %lo(snowboard_view)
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
    lui $at, %hi(D_80102808)
    sw $v0, %lo(D_80102808)($at)
    lh $v1, 0x12($s2)
    ori $v0, $zero, 0x80
    subu $v0, $v0, $v1
    lui $at, %hi(D_8010280C)
    sw $v0, %lo(D_8010280C)($at)
    lh $v1, 0x14($s2)
    ori $v0, $zero, 0x140
    subu $v0, $v0, $v1
    lui $at, %hi(D_80102810)
    sw $v0, %lo(D_80102810)($at)
    lui $v0, %hi(D_800DB1F8)
    lw $v0, %lo(D_800DB1F8)($v0)
    lui $v1, %hi(piece_origin)
    lhu $v1, %lo(piece_origin)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    sh $v0, 0x10($s2)
    lui $v0, %hi(D_800DB1FC)
    lw $v0, %lo(D_800DB1FC)($v0)
    lui $v1, %hi(D_80102850)
    lhu $v1, %lo(D_80102850)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    sh $v0, 0x12($s2)
    lui $v0, %hi(D_800DB200)
    lw $v0, %lo(D_800DB200)($v0)
    lui $v1, %hi(D_80102854)
    lhu $v1, %lo(D_80102854)($v1)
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
    bgez $a0, .L800A5064
     slti $v0, $a0, 0x41
    j .L800A507C
     subu $a0, $zero, $a0
.L800A5064:
    bne $v0, $zero, .L800A5078
     ori $v0, $zero, 0x40
    subu $v0, $v0, $a0
    j .L800A507C
     sll $a0, $v0, 1
.L800A5078:
    addu $a0, $zero, $zero
.L800A507C:
    lui $v1, %hi(D_8010280C)
    addiu $v1, $v1, %lo(D_8010280C)
    lw $v0, 0x0($v1)
    nop
    addu $v0, $a0, $v0
    sw $v0, 0x0($v1)
.L800A5094:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine snobo 800A50B4 MoveCameraFromPlace
# WHAT IT DOES: Moves the camera as the routine before does, but from a place that a table gives.
# HOW: The turns and the place of camera_place are added to what the course and the slope ask for. In mode 1 the camera
#      looks along the course, and while bit 0 of snowboard_buttons_held is set the tilt is taken over at once.
# Entry: the fast RAM, the mode. Exit: the view's matrix snowboard_view.
.section .text.MoveCameraFromPlace, "ax", @progbits
.globl MoveCameraFromPlace
MoveCameraFromPlace:
    lui $v0, %hi(piece_in_part)
    lh $v0, %lo(piece_in_part)($v0)
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    bltz $v0, .L800A54E4
     sw $s1, 0x14($sp)
    lui $s3, %hi(rider_camera)
    addiu $s3, $s3, %lo(rider_camera)
    lui $s4, %hi(camera_place)
    addiu $s4, $s4, %lo(camera_place)
    ori $a0, $zero, 0x1
    bne $s0, $a0, .L800A5134
     ori $a2, $zero, 0x40
    lui $v0, %hi(path_angle)
    lhu $v0, %lo(path_angle)($v0)
    lui $a0, %hi(D_800BFE92)
    lhu $a0, %lo(D_800BFE92)($a0)
    lui $a1, %hi(D_800FFAF6)
    lh $a1, %lo(D_800FFAF6)($a1)
    subu $a0, $a0, $v0
    jal TurnTowardAngle
     andi $a0, $a0, 0xFFF
    lui $at, %hi(D_800FFAF6)
    sh $v0, %lo(D_800FFAF6)($at)
    j .L800A5244
     nop
.L800A5134:
    lui $v0, %hi(D_800DB1E0)
    lbu $v0, %lo(D_800DB1E0)($v0)
    lui $at, %hi(step_camera_kinds)
    addu $at, $at, $v0
    lbu $v1, %lo(step_camera_kinds)($at)
    nop
    beq $v1, $a0, .L800A5164
     ori $v0, $zero, 0x2
    beq $v1, $v0, .L800A51A0
     nop
    j .L800A5244
     nop
.L800A5164:
    lui $v0, %hi(D_800DB1E8)
    lh $v0, %lo(D_800DB1E8)($v0)
    nop
    slti $v0, $v0, 0x81
    bne $v0, $zero, .L800A51A0
     nop
    lui $a0, %hi(D_800DB208)
    lw $a0, %lo(D_800DB208)($a0)
    lui $a1, %hi(D_800DB210)
    lw $a1, %lo(D_800DB210)($a1)
    subu $a0, $zero, $a0
    jal ratan2
     subu $a1, $zero, $a1
    j .L800A51A8
     andi $v1, $v0, 0xFFF
.L800A51A0:
    lui $v1, %hi(path_angle)
    lhu $v1, %lo(path_angle)($v1)
.L800A51A8:
    lui $a1, %hi(path_angle)
    lhu $a1, %lo(path_angle)($a1)
    nop
    subu $v0, $v1, $a1
    andi $v0, $v0, 0xFFF
    addiu $v0, $v0, -0x401
    sltiu $v0, $v0, 0x7FF
    beq $v0, $zero, .L800A51D0
     addiu $v0, $v1, 0x800
    andi $v1, $v0, 0xFFF
.L800A51D0:
    subu $v0, $v1, $a1
    andi $a0, $v0, 0xFFF
    addiu $v0, $a0, -0x201
    sltiu $v0, $v0, 0x5FF
    beq $v0, $zero, .L800A51F0
     addiu $v0, $a0, -0x801
    j .L800A5200
     addiu $v1, $a1, 0x200
.L800A51F0:
    sltiu $v0, $v0, 0x5FF
    beq $v0, $zero, .L800A5200
     nop
    addiu $v1, $a1, -0x200
.L800A5200:
    lui $v0, %hi(D_800DB1E8)
    lhu $v0, %lo(D_800DB1E8)($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    addu $a2, $v0, $zero
    slti $v0, $v0, 0x4
    beq $v0, $zero, .L800A5228
     ori $a0, $zero, 0x800
    ori $a2, $zero, 0x4
.L800A5228:
    subu $a0, $a0, $v1
    andi $a0, $a0, 0xFFF
    sll $a2, $a2, 16
    lh $a1, 0x2($s3)
    jal TurnTowardAngle
     sra $a2, $a2, 16
    sh $v0, 0x2($s3)
.L800A5244:
    lui $v1, %hi(course_part)
    lw $v1, %lo(course_part)($v1)
    lui $a0, %hi(piece_in_part)
    lh $a0, %lo(piece_in_part)($a0)
    lw $v0, 0xC($v1)
    nop
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L800A527C
     nop
    j .L800A52E4
     ori $v1, $zero, 0x40
.L800A527C:
    lui $v0, %hi(D_800DB1E6)
    lh $v0, %lo(D_800DB1E6)($v0)
    nop
    slti $v0, $v0, 0x9
    bne $v0, $zero, .L800A529C
     nop
    j .L800A52E4
     ori $v1, $zero, 0x80
.L800A529C:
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
    lui $at, %hi(D_800C000E)
    addu $at, $at, $v0
    lh $v1, %lo(D_800C000E)($at)
    nop
    sll $v0, $v1, 1
    addu $v1, $v0, $v1
.L800A52E4:
    lhu $v0, 0x0($s4)
    nop
    addu $v0, $v1, $v0
    addu $v1, $v0, $zero
    ori $v0, $zero, 0x1
    bne $s0, $v0, .L800A5320
     nop
    lui $v0, %hi(snowboard_buttons_held)
    lw $v0, %lo(snowboard_buttons_held)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A5320
     nop
    j .L800A5354
     sh $v1, 0x0($s3)
.L800A5320:
    lhu $a0, 0x0($s3)
    nop
    subu $v0, $v1, $a0
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    beq $v1, $zero, .L800A5354
     sll $v0, $a0, 16
    blez $v1, .L800A534C
     sra $v0, $v0, 16
    j .L800A5350
     addiu $v0, $v0, 0x4
.L800A534C:
    addiu $v0, $v0, -0x4
.L800A5350:
    sh $v0, 0x0($s3)
.L800A5354:
    lui $s0, %hi(rider_camera)
    addiu $s0, $s0, %lo(rider_camera)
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
    lui $v0, %hi(D_800DB1F8)
    lw $v0, %lo(D_800DB1F8)($v0)
    lui $v1, %hi(piece_origin)
    lhu $v1, %lo(piece_origin)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    sh $v0, 0x10($s2)
    lui $v0, %hi(D_800DB1FC)
    lw $v0, %lo(D_800DB1FC)($v0)
    lui $v1, %hi(D_80102850)
    lhu $v1, %lo(D_80102850)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    sh $v0, 0x12($s2)
    lui $v0, %hi(D_800DB200)
    lw $v0, %lo(D_800DB200)($v0)
    lui $v1, %hi(D_80102854)
    lhu $v1, %lo(D_80102854)($v1)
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
    bgez $v0, .L800A5470
     slti $v0, $v0, 0x41
    j .L800A5488
     subu $v1, $zero, $v1
.L800A5470:
    bne $v0, $zero, .L800A5484
     ori $v0, $zero, 0x40
    subu $v0, $v0, $v1
    j .L800A5488
     sll $v1, $v0, 1
.L800A5484:
    addu $v1, $zero, $zero
.L800A5488:
    sll $v0, $v1, 16
    lw $v1, 0x58($s2)
    sra $v0, $v0, 16
    addu $v0, $v0, $v1
    sw $v0, 0x58($s2)
    lui $a1, %hi(snowboard_view)
    addiu $a1, $a1, %lo(snowboard_view)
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
.L800A54E4:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine snobo 800A5508 SetLastPieceView
# WHAT IT DOES: Puts the point everything is measured from on the first piece of the part's edge.
# HOW: Takes a corner beside the rider's triangle, moves it 128 back, turns it by the piece's angle and adds the
#      piece's place.
# Entry: the fast RAM. Exit: piece_origin.
.section .text.SetLastPieceView, "ax", @progbits
.globl SetLastPieceView
SetLastPieceView:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(course_part_number)
    lh $a0, %lo(course_part_number)($a0)
    lui $v0, %hi(piece_angle)
    lh $v0, %lo(piece_angle)($v0)
    lui $v1, %hi(sin_cos_rows)
    addiu $v1, $v1, %lo(sin_cos_rows)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $a0, $a0, 1
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lui $at, %hi(part_last_pieces)
    addu $at, $at, $a0
    lhu $s1, %lo(part_last_pieces)($at)
    lhu $v1, 0x0($v0)
    lhu $a2, 0x2($v0)
    lui $v0, 0x2AAA
    sh $a2, 0x40($s0)
    lui $a0, %hi(face_number)
    lhu $a0, %lo(face_number)($a0)
    ori $v0, $v0, 0xAAAB
    sh $zero, 0x42($s0)
    sh $zero, 0x46($s0)
    sll $a0, $a0, 16
    sra $a0, $a0, 17
    sll $a0, $a0, 16
    sra $a1, $a0, 16
    mult $a1, $v0
    sh $zero, 0x4A($s0)
    sh $zero, 0x4E($s0)
    sh $v1, 0x44($s0)
    subu $v1, $zero, $v1
    sll $s1, $s1, 16
    sra $s1, $s1, 16
    sh $v1, 0x4C($s0)
    sh $a2, 0x50($s0)
    ori $v0, $zero, 0x1000
    sra $a0, $a0, 31
    sh $v0, 0x48($s0)
    mfhi $v1
    subu $v1, $v1, $a0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $a1, $a1, $v0
    sll $a1, $a1, 16
    sra $a1, $a1, 15
    lui $at, %hi(course_piece_kinds)
    addu $at, $at, $s1
    lbu $v1, %lo(course_piece_kinds)($at)
    lui $a0, %hi(course_pieces)
    addiu $a0, $a0, %lo(course_pieces)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(finish_edge_corners)
    addu $at, $at, $a1
    lh $v1, %lo(finish_edge_corners)($at)
    addu $v0, $v0, $a0
    sll $v1, $v1, 3
    addiu $v1, $v1, 0x8
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    addiu $a2, $s0, 0x20
    sh $v1, 0x10($s0)
    lhu $v1, 0x2($v0)
    addiu $a0, $s0, 0x40
    sh $v1, 0x12($s0)
    lhu $v0, 0x4($v0)
    addiu $a1, $s0, 0x10
    addiu $v0, $v0, -0x80
    jal ApplyMatrix
     sh $v0, 0x14($s0)
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v1, $v1, 2
    lui $v0, %hi(course_places)
    addiu $v0, $v0, %lo(course_places)
    addu $v1, $v1, $v0
    lw $v0, 0x20($s0)
    lw $a0, 0x0($v1)
    nop
    addu $v0, $v0, $a0
    lui $at, %hi(piece_origin)
    sw $v0, %lo(piece_origin)($at)
    lw $v0, 0x24($s0)
    lw $a0, 0x4($v1)
    nop
    addu $v0, $v0, $a0
    lui $at, %hi(D_80102850)
    sw $v0, %lo(D_80102850)($at)
    lw $v0, 0x28($s0)
    lw $v1, 0x8($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_80102854)
    sw $v0, %lo(D_80102854)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800A56C4 SetCameraBehindRider
# WHAT IT DOES: Sets the camera behind the rider at once.
# HOW: The turns are those of camera_place with the piece's angle taken off, the place is its place.
# Entry: the fast RAM. Exit: the view's matrix snowboard_view.
.section .text.SetCameraBehindRider, "ax", @progbits
.globl SetCameraBehindRider
SetCameraBehindRider:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $s1, %hi(D_800FFAFC)
    addiu $s1, $s1, %lo(D_800FFAFC)
    addiu $a0, $s1, -0x8
    sw $s2, 0x18($sp)
    addiu $s2, $s0, 0x40
    lui $v0, %hi(D_800DB1F8)
    lw $v0, %lo(D_800DB1F8)($v0)
    lui $a2, %hi(piece_origin)
    lhu $a2, %lo(piece_origin)($a2)
    lui $v1, %hi(D_800DB1FC)
    lw $v1, %lo(D_800DB1FC)($v1)
    lui $t0, %hi(piece_angle)
    lhu $t0, %lo(piece_angle)($t0)
    sw $ra, 0x1C($sp)
    sra $v0, $v0, 12
    subu $v0, $v0, $a2
    sra $v1, $v1, 12
    sh $v0, 0x0($s1)
    lui $v0, %hi(D_80102850)
    lhu $v0, %lo(D_80102850)($v0)
    lui $a2, %hi(D_800DB200)
    lw $a2, %lo(D_800DB200)($a2)
    lui $a3, %hi(camera_place)
    lhu $a3, %lo(camera_place)($a3)
    subu $v1, $v1, $v0
    sra $a2, $a2, 12
    lui $at, %hi(D_800FFAFE)
    sh $v1, %lo(D_800FFAFE)($at)
    lui $v1, %hi(D_80102854)
    lhu $v1, %lo(D_80102854)($v1)
    lui $v0, %hi(D_800BFE92)
    lhu $v0, %lo(D_800BFE92)($v0)
    subu $a2, $a2, $v1
    subu $v0, $v0, $t0
    lui $at, %hi(D_800FFB00)
    sh $a2, %lo(D_800FFB00)($at)
    sh $a3, -0x8($s1)
    lui $v1, %hi(D_800BFE94)
    lhu $v1, %lo(D_800BFE94)($v1)
    andi $v0, $v0, 0xFFF
    lui $at, %hi(D_800FFAF6)
    sh $v0, %lo(D_800FFAF6)($at)
    lui $at, %hi(D_800FFAF8)
    sh $v1, %lo(D_800FFAF8)($at)
    jal RotMatrix
     addu $a1, $s2, $zero
    addu $a0, $s2, $zero
    addu $a1, $s1, $zero
    jal ApplyMatrixSV
     addiu $a2, $s0, 0x10
    lui $v0, %hi(D_800BFE98)
    lh $v0, %lo(D_800BFE98)($v0)
    lh $v1, 0x10($s0)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x54($s0)
    lui $v0, %hi(D_800BFE9A)
    lh $v0, %lo(D_800BFE9A)($v0)
    lh $v1, 0x12($s0)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x58($s0)
    lui $v0, %hi(D_800BFE9C)
    lh $v0, %lo(D_800BFE9C)($v0)
    lh $v1, 0x14($s0)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x5C($s0)
    lui $a1, %hi(snowboard_view)
    addiu $a1, $a1, %lo(snowboard_view)
    lw $v0, 0x40($s0)
    lw $v1, 0x44($s0)
    lw $a0, 0x48($s0)
    sw $v0, 0x0($a1)
    sw $v1, 0x4($a1)
    sw $a0, 0x8($a1)
    lw $v0, 0x4C($s0)
    lw $v1, 0x50($s0)
    lw $a0, 0x54($s0)
    sw $v0, 0xC($a1)
    sw $v1, 0x10($a1)
    sw $a0, 0x14($a1)
    lw $v0, 0x58($s0)
    lw $v1, 0x5C($s0)
    sw $v0, 0x18($a1)
    sw $v1, 0x1C($a1)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800A5848 AimStillCamera
# WHAT IT DOES: Lets a camera that stands still look at the rider.
# HOW: The two angles come from the way to him. The camera stands 96 above the point all is measured from.
# Entry: the fast RAM. Exit: the view's matrix snowboard_view.
.section .text.AimStillCamera, "ax", @progbits
.globl AimStillCamera
AimStillCamera:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(D_800DB1F8)
    lw $s1, %lo(D_800DB1F8)($s1)
    lui $v0, %hi(piece_origin)
    lw $v0, %lo(piece_origin)($v0)
    sra $s1, $s1, 12
    subu $s1, $s1, $v0
    mult $s1, $s1
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_800DB200)
    lw $s0, %lo(D_800DB200)($s0)
    lui $v0, %hi(D_80102854)
    lw $v0, %lo(D_80102854)($v0)
    mflo $v1
    sra $s0, $s0, 12
    subu $s0, $s0, $v0
    mult $s0, $s0
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $ra, 0x1C($sp)
    mflo $a0
    jal SquareRoot0
     addu $a0, $v1, $a0
    addu $a1, $v0, $zero
    lui $a0, %hi(D_800DB1FC)
    lw $a0, %lo(D_800DB1FC)($a0)
    lui $v0, %hi(D_80102850)
    lw $v0, %lo(D_80102850)($v0)
    sra $a0, $a0, 12
    jal ratan2
     subu $a0, $a0, $v0
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    jal ratan2
     sh $v0, 0x10($s2)
    addiu $a0, $s2, 0x10
    addiu $a1, $s2, 0x40
    subu $v0, $zero, $v0
    sh $v0, 0x12($s2)
    jal RotMatrix
     sh $zero, 0x14($s2)
    ori $v0, $zero, 0x60
    sw $zero, 0x54($s2)
    sw $v0, 0x58($s2)
    sw $zero, 0x5C($s2)
    lui $a1, %hi(snowboard_view)
    addiu $a1, $a1, %lo(snowboard_view)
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
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
