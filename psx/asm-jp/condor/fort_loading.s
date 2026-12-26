# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800B1FD0 LoadFortGroundPieces
# WHAT IT DOES: Works out the frame round a piece of ground.
# HOW: The lowest and the highest place of its three corners from the left and from the top, each moved by 0x4000. The
#      tilt a unit gets on it is the same for all pieces.
# Entry: the piece. Exit: its limits, pitch and roll.
.section .text.LoadFortGroundPieces, "ax", @progbits
.globl LoadFortGroundPieces
LoadFortGroundPieces:
    addiu $sp, $sp, -0x88
    sh $zero, 0x50($sp)
    sh $zero, 0x52($sp)
    sh $zero, 0x54($sp)
    sh $zero, 0x58($sp)
    sh $zero, 0x5A($sp)
    sh $zero, 0x5C($sp)
    lh $v1, 0x28($a0)
    nop
    andi $v0, $v1, 0x8000
    addu $v0, $v1, $zero
    lh $v1, 0x30($a0)
    addiu $t1, $v0, 0x4000
    andi $v0, $v1, 0x8000
    addu $v0, $v1, $zero
    lh $v1, 0x38($a0)
    addiu $t0, $v0, 0x4000
    andi $v0, $v1, 0x8000
    addu $v0, $v1, $zero
    addiu $a1, $v0, 0x4000
    sll $v0, $t1, 16
    sra $a2, $v0, 16
    sll $v0, $t0, 16
    sra $v1, $v0, 16
    slt $v0, $v1, $a2
    bne $v0, $zero, .L800B2058
     addu $a3, $a1, $zero
    sll $v0, $a1, 16
    sra $v1, $v0, 16
    slt $v0, $v1, $a2
    bne $v0, $zero, .L800B2070
     addu $v0, $v1, $zero
    j .L800B2070
     addu $v0, $a2, $zero
.L800B2058:
    sll $v0, $a1, 16
    sra $a1, $v0, 16
    slt $v0, $a1, $v1
    bne $v0, $zero, .L800B2070
     addu $v0, $a1, $zero
    addu $v0, $v1, $zero
.L800B2070:
    sh $v0, 0x40($a0)
    sll $v0, $t1, 16
    sra $a1, $v0, 16
    sll $v0, $t0, 16
    sra $v1, $v0, 16
    slt $v0, $a1, $v1
    bne $v0, $zero, .L800B20A8
     sll $v0, $a3, 16
    sra $v1, $v0, 16
    slt $v0, $a1, $v1
    beq $v0, $zero, .L800B20BC
     addu $v0, $a1, $zero
    j .L800B20BC
     addu $v0, $v1, $zero
.L800B20A8:
    sra $a1, $v0, 16
    slt $v0, $v1, $a1
    bne $v0, $zero, .L800B20BC
     addu $v0, $a1, $zero
    addu $v0, $v1, $zero
.L800B20BC:
    lh $v1, 0x2A($a0)
    sh $v0, 0x42($a0)
    andi $v0, $v1, 0x8000
    addu $v0, $v1, $zero
    lh $v1, 0x32($a0)
    addiu $t1, $v0, 0x4000
    andi $v0, $v1, 0x8000
    addu $v0, $v1, $zero
    lh $v1, 0x3A($a0)
    addiu $t0, $v0, 0x4000
    andi $v0, $v1, 0x8000
    addu $v0, $v1, $zero
    addiu $a1, $v0, 0x4000
    sll $v0, $t1, 16
    sra $a2, $v0, 16
    sll $v0, $t0, 16
    sra $v1, $v0, 16
    slt $v0, $v1, $a2
    bne $v0, $zero, .L800B2128
     addu $a3, $a1, $zero
    sll $v0, $a1, 16
    sra $v1, $v0, 16
    slt $v0, $v1, $a2
    bne $v0, $zero, .L800B2140
     addu $v0, $v1, $zero
    j .L800B2140
     addu $v0, $a2, $zero
.L800B2128:
    sll $v0, $a1, 16
    sra $a1, $v0, 16
    slt $v0, $a1, $v1
    bne $v0, $zero, .L800B2140
     addu $v0, $a1, $zero
    addu $v0, $v1, $zero
.L800B2140:
    sh $v0, 0x44($a0)
    sll $v0, $t1, 16
    sra $a1, $v0, 16
    sll $v0, $t0, 16
    sra $v1, $v0, 16
    slt $v0, $a1, $v1
    bne $v0, $zero, .L800B2178
     sll $v0, $a3, 16
    sra $v1, $v0, 16
    slt $v0, $a1, $v1
    beq $v0, $zero, .L800B218C
     addu $v0, $a1, $zero
    j .L800B218C
     addu $v0, $v1, $zero
.L800B2178:
    sra $a1, $v0, 16
    slt $v0, $v1, $a1
    bne $v0, $zero, .L800B218C
     addu $v0, $a1, $zero
    addu $v0, $v1, $zero
.L800B218C:
    sh $v0, 0x46($a0)
    ori $v0, $zero, 0x100
    sh $v0, 0x48($a0)
    sh $zero, 0x4A($a0)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine condor 800B21A8 ReadFortGround
# WHAT IT DOES: Reads the pieces of the ground from the file.
# HOW: The heights change their place with the depth, so that the pieces lie as the camera sees them. Each corner is
#      turned into a place of the screen, from which the frame round the piece is made. The numbers of the pieces beside
#      it have their bytes the other way round. The packets of the outlines lie behind the pieces.
# Entry: the file and the ground. Exit: the pieces, and their number in fort_ground_count.
.section .text.ReadFortGround, "ax", @progbits
.globl ReadFortGround
ReadFortGround:
    addiu $sp, $sp, -0x58
    sw $s2, 0x38($sp)
    addu $s2, $a1, $zero
    ori $v0, $zero, 0x9800
    sw $s4, 0x40($sp)
    addu $s4, $s2, $v0
    ori $v0, $zero, 0xD000
    addu $v0, $s2, $v0
    sw $fp, 0x50($sp)
    sw $v0, 0x20($sp)
    ori $v0, $zero, 0x60
    lui $at, %hi(fort_view_x)
    sh $v0, %lo(fort_view_x)($at)
    ori $v0, $zero, 0x198
    sw $ra, 0x54($sp)
    sw $s7, 0x4C($sp)
    sw $s6, 0x48($sp)
    sw $s5, 0x44($sp)
    sw $s3, 0x3C($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    sh $zero, 0x28($sp)
    lui $at, %hi(fort_view_y)
    sh $v0, %lo(fort_view_y)($at)
    lbu $v0, 0x1($a0)
    lbu $v1, 0x0($a0)
    sll $v0, $v0, 8
    addu $v1, $v1, $v0
    lui $at, %hi(fort_ground_count)
    sw $v1, %lo(fort_ground_count)($at)
    beq $v1, $zero, .L800B24EC
     addiu $fp, $a0, 0x10
    addiu $s7, $sp, 0x14
    addiu $s6, $sp, 0x18
    lui $s5, %hi(fort_camera_place)
    addiu $s5, $s5, %lo(fort_camera_place)
    addiu $s3, $s4, 0x6
    addiu $s1, $a0, 0x2C
    addiu $s0, $s2, 0x24
.L800B2244:
    jal SetLineF4
     addu $a0, $s4, $zero
    addu $a0, $s4, $zero
    jal SetShadeTex
     ori $a1, $zero, 0x1
    lhu $v0, 0x0($fp)
    nop
    sh $v0, 0x0($s2)
    lhu $v0, -0x1A($s1)
    nop
    sh $v0, -0x22($s0)
    lhu $v0, -0x18($s1)
    nop
    sh $v0, -0x20($s0)
    lhu $v0, -0x16($s1)
    nop
    sh $v0, -0x1C($s0)
    lhu $v0, -0x14($s1)
    nop
    sh $v0, -0x1A($s0)
    lhu $v0, -0x12($s1)
    nop
    sh $v0, -0x18($s0)
    lhu $v0, -0x10($s1)
    nop
    sh $v0, -0x14($s0)
    lhu $v0, -0xE($s1)
    nop
    sh $v0, -0x12($s0)
    lhu $v0, -0xC($s1)
    nop
    sh $v0, -0x10($s0)
    lhu $v0, -0xA($s1)
    nop
    sh $v0, -0xC($s0)
    lhu $v0, -0x8($s1)
    nop
    sh $v0, -0xA($s0)
    lhu $v0, -0x6($s1)
    nop
    sh $v0, -0x8($s0)
    lhu $v0, -0x18($s1)
    nop
    sh $v0, -0x22($s0)
    lhu $v0, -0x12($s1)
    nop
    sh $v0, -0x1A($s0)
    lhu $v0, -0xC($s1)
    nop
    sh $v0, -0x12($s0)
    lhu $v0, -0x6($s1)
    nop
    sh $v0, -0xA($s0)
    lhu $v0, -0x1A($s1)
    addiu $a0, $s2, 0x8
    subu $v0, $zero, $v0
    sh $v0, -0x20($s0)
    lhu $v0, -0x14($s1)
    addiu $a1, $sp, 0x10
    subu $v0, $zero, $v0
    sh $v0, -0x18($s0)
    lhu $v0, -0xE($s1)
    addu $a2, $s7, $zero
    subu $v0, $zero, $v0
    sh $v0, -0x10($s0)
    lhu $v0, -0x8($s1)
    addu $a3, $s6, $zero
    subu $v0, $zero, $v0
    jal RotTransPers
     sh $v0, -0x8($s0)
    addiu $a0, $s2, 0x10
    addiu $a1, $sp, 0x10
    lhu $v0, 0x10($sp)
    lhu $v1, 0x0($s5)
    addu $a2, $s7, $zero
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xA0
    sh $v0, 0x4($s0)
    lh $v0, 0x12($sp)
    lhu $v1, 0x4($s5)
    addu $a3, $s6, $zero
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x78
    jal RotTransPers
     sh $v0, 0x6($s0)
    addiu $a0, $s2, 0x18
    addiu $a1, $sp, 0x10
    lhu $v0, 0x10($sp)
    lhu $v1, 0x0($s5)
    addu $a2, $s7, $zero
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xA0
    sh $v0, 0xC($s0)
    lh $v0, 0x12($sp)
    lhu $v1, 0x4($s5)
    addu $a3, $s6, $zero
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x78
    jal RotTransPers
     sh $v0, 0xE($s0)
    lhu $v0, 0x10($sp)
    lhu $v1, 0x0($s5)
    nop
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xA0
    sh $v0, 0x14($s0)
    lh $v0, 0x12($sp)
    lhu $v1, 0x4($s5)
    addiu $fp, $fp, 0x20
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x78
    sh $v0, 0x16($s0)
    lhu $v0, -0x4($s1)
    addu $a0, $s2, $zero
    sh $v0, -0x4($s0)
    lhu $a2, -0x4($s0)
    lhu $v0, -0x2($s1)
    addiu $s2, $s2, 0x4C
    sh $v0, -0x2($s0)
    lhu $a1, 0x0($s1)
    addiu $s1, $s1, 0x20
    srl $v0, $a2, 8
    sll $v1, $a2, 8
    lhu $a2, -0x2($s0)
    or $v0, $v0, $v1
    sh $v0, -0x4($s0)
    srl $v0, $a2, 8
    sll $v1, $a2, 8
    sh $a1, 0x0($s0)
    lhu $a2, 0x0($s0)
    or $v0, $v0, $v1
    sh $v0, -0x2($s0)
    srl $v0, $a2, 8
    sll $v1, $a2, 8
    or $v0, $v0, $v1
    jal LoadFortGroundPieces
     sh $v0, 0x0($s0)
    ori $v0, $zero, 0x80
    addiu $s0, $s0, 0x4C
    sb $v0, -0x2($s3)
    sb $zero, -0x1($s3)
    sb $zero, 0x0($s3)
    lw $t0, 0x20($sp)
    addiu $s3, $s3, 0x1C
    lw $v0, 0x0($s4)
    lw $v1, 0x4($s4)
    lw $a0, 0x8($s4)
    lw $a1, 0xC($s4)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    lw $v0, 0x10($s4)
    lw $v1, 0x14($s4)
    lw $a0, 0x18($s4)
    sw $v0, 0x10($t0)
    sw $v1, 0x14($t0)
    sw $a0, 0x18($t0)
    addiu $t0, $t0, 0x1C
    sw $t0, 0x20($sp)
    lhu $t0, 0x28($sp)
    lui $v1, %hi(fort_ground_count)
    lw $v1, %lo(fort_ground_count)($v1)
    addiu $v0, $t0, 0x1
    sh $v0, 0x28($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800B2244
     addiu $s4, $s4, 0x1C
.L800B24EC:
    lw $ra, 0x54($sp)
    lw $fp, 0x50($sp)
    lw $s7, 0x4C($sp)
    lw $s6, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine condor 800B2520 LoadFortCamera
# WHAT IT DOES: Loads the camera and the pictures of the battle.
# HOW: The view from the file is turned by the camera's own pitch, which stays at 70. The map's picture and the pictures
#      of the panels go to the picture memory, the rest of the pictures file is spread to its places from 80188000 on.
# Entry: the middle of the screen and a number that is not used. Exit: the camera's globals.
.section .text.LoadFortCamera, "ax", @progbits
.globl LoadFortCamera
LoadFortCamera:
    addiu $sp, $sp, -0x30
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x1C($sp)
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    lui $at, %hi(fort_buttons_held)
    sw $zero, %lo(fort_buttons_held)($at)
    jal InitGeom
     addu $s1, $a1, $zero
    addu $a0, $s0, $zero
    jal SetGeomOffset
     addu $a1, $s1, $zero
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x80
    jal ReadPackedFortFile
     lui $a2, 0x801B
    lui $a0, %hi(D_801B0000)
    lw $a0, %lo(D_801B0000)($a0)
    nop
    andi $v0, $a0, 0x3
    beq $v0, $zero, .L800B258C
     lui $s3, 0x801B
    addiu $v0, $zero, -0x4
    and $a0, $a0, $v0
    addiu $a0, $a0, 0x4
.L800B258C:
    addu $a0, $a0, $s3
    lui $a1, 0x8018
    ori $a1, $a1, 0xFF80
    jal func_80042BC0
     ori $a2, $zero, 0x80
    lui $s2, %hi(fort_camera)
    addiu $s2, $s2, %lo(fort_camera)
    lui $a0, %hi(D_8018FFA4)
    lh $a0, %lo(D_8018FFA4)($a0)
    lui $a2, 0x8018
    ori $a2, $a2, 0xFF80
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a1, 0x8($a2)
    sw $v0, 0x0($s2)
    sw $v1, 0x4($s2)
    sw $a1, 0x8($s2)
    lw $v0, 0xC($a2)
    lw $v1, 0x10($a2)
    lw $a1, 0x14($a2)
    sw $v0, 0xC($s2)
    sw $v1, 0x10($s2)
    sw $a1, 0x14($s2)
    lw $v0, 0x18($a2)
    lw $v1, 0x1C($a2)
    sw $v0, 0x18($s2)
    sw $v1, 0x1C($s2)
    lui $at, %hi(fort_camera_distance)
    sw $a0, %lo(fort_camera_distance)($at)
    jal SetGeomScreen
     nop
    jal SetRotMatrix
     addu $a0, $s2, $zero
    jal SetTransMatrix
     addu $a0, $s2, $zero
    lui $a0, %hi(fort_camera_turn)
    addiu $a0, $a0, %lo(fort_camera_turn)
    lui $s0, %hi(fort_view)
    addiu $s0, $s0, %lo(fort_view)
    ori $v0, $zero, 0x46
    lui $s1, %hi(fort_camera_place)
    addiu $s1, $s1, %lo(fort_camera_place)
    sh $v0, 0x0($a0)
    lui $at, %hi(D_8012C6DE)
    sh $zero, %lo(D_8012C6DE)($at)
    lui $at, %hi(D_8012C6E0)
    sh $zero, %lo(D_8012C6E0)($at)
    sw $zero, 0x0($s1)
    lui $at, %hi(D_8012C6F0)
    sw $zero, %lo(D_8012C6F0)($at)
    lui $at, %hi(D_8012C6F4)
    sw $zero, %lo(D_8012C6F4)($at)
    jal RotMatrix
     addu $a1, $s0, $zero
    addu $a0, $s0, $zero
    jal TransMatrix
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal MulMatrix2
     addu $a1, $s2, $zero
    jal SetRotMatrix
     addu $a0, $s2, $zero
    jal SetTransMatrix
     addu $a0, $s2, $zero
    ori $a0, $zero, 0x140
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal LoadFortMapPicture
     ori $a3, $zero, 0x1F0
    ori $a0, $zero, 0x3
    lui $a1, 0x4
    jal ReadPackedFortFile
     lui $a2, 0x801B
    lui $a0, 0x801B
    lui $a1, 0x8018
    ori $a1, $a1, 0x8000
    jal func_80042BC0
     ori $a2, $zero, 0x8000
    ori $a1, $zero, 0x380
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x380
    lui $a0, %hi(D_801B0014)
    lw $a0, %lo(D_801B0014)($a0)
    ori $s0, $zero, 0xF0
    jal LoadFortPicture
     sw $s0, 0x10($sp)
    ori $a1, $zero, 0x3C0
    addu $a2, $zero, $zero
    lui $a0, %hi(D_801B0018)
    lw $a0, %lo(D_801B0018)($a0)
    ori $a3, $zero, 0x3C0
    jal LoadFortPicture
     sw $s0, 0x10($sp)
    ori $a1, $zero, 0x340
    addu $a2, $zero, $zero
    lui $a0, %hi(D_801B001C)
    lw $a0, %lo(D_801B001C)($a0)
    ori $a3, $zero, 0x340
    jal LoadFortPicture
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_801B0020)
    lw $a0, %lo(D_801B0020)($a0)
    nop
    andi $v0, $a0, 0x3
    beq $v0, $zero, .L800B2740
     lui $a1, 0x8019
    addiu $v0, $zero, -0x4
    and $a0, $a0, $v0
    addiu $a0, $a0, 0x4
.L800B2740:
    addu $a0, $a0, $s3
    jal func_80042BC0
     ori $a2, $zero, 0x8000
    lui $a0, %hi(D_801B0024)
    lw $a0, %lo(D_801B0024)($a0)
    nop
    andi $v0, $a0, 0x3
    beq $v0, $zero, .L800B2770
     lui $a1, 0x8019
    addiu $v0, $zero, -0x4
    and $a0, $a0, $v0
    addiu $a0, $a0, 0x4
.L800B2770:
    addu $a0, $a0, $s3
    ori $a1, $a1, 0x8000
    jal func_80042BC0
     ori $a2, $zero, 0x8000
    lui $a0, %hi(D_801B0028)
    lw $a0, %lo(D_801B0028)($a0)
    nop
    andi $v0, $a0, 0x3
    beq $v0, $zero, .L800B27A4
     lui $a1, 0x801A
    addiu $v0, $zero, -0x4
    and $a0, $a0, $v0
    addiu $a0, $a0, 0x4
.L800B27A4:
    addu $a0, $a0, $s3
    jal func_80042BC0
     ori $a2, $zero, 0x8000
    lui $a0, %hi(D_801B002C)
    lw $a0, %lo(D_801B002C)($a0)
    nop
    andi $v0, $a0, 0x3
    beq $v0, $zero, .L800B27D4
     lui $a1, 0x801A
    addiu $v0, $zero, -0x4
    and $a0, $a0, $v0
    addiu $a0, $a0, 0x4
.L800B27D4:
    addu $a0, $a0, $s3
    ori $a1, $a1, 0x8000
    jal func_80042BC0
     ori $a2, $zero, 0x8000
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine condor 800B2804 LoadFortUnitData
# WHAT IT DOES: Loads the values of the units, the ground and the models.
# HOW: The heights at which the marker stands over each kind of unit come from a table of the program. The models stay at
#      801B0000.
# Entry: nothing. Exit: the ground's pieces.
.section .text.LoadFortUnitData, "ax", @progbits
.globl LoadFortUnitData
LoadFortUnitData:
    addiu $sp, $sp, -0x30
    sw $ra, 0x2C($sp)
    sw $s0, 0x28($sp)
    lui $a1, %hi(D_800A02EC)
    addiu $a1, $a1, %lo(D_800A02EC)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    lwl $a0, 0xB($a1)
    lwr $a0, 0x8($a1)
    swl $v0, 0x13($sp)
    swr $v0, 0x10($sp)
    swl $v1, 0x17($sp)
    swr $v1, 0x14($sp)
    swl $a0, 0x1B($sp)
    swr $a0, 0x18($sp)
    lwl $v0, 0xF($a1)
    lwr $v0, 0xC($a1)
    lwl $v1, 0x13($a1)
    lwr $v1, 0x10($a1)
    lwl $a0, 0x17($a1)
    lwr $a0, 0x14($a1)
    swl $v0, 0x1F($sp)
    swr $v0, 0x1C($sp)
    swl $v1, 0x23($sp)
    swr $v1, 0x20($sp)
    swl $a0, 0x27($sp)
    swr $a0, 0x24($sp)
    addu $v1, $zero, $zero
    addiu $a0, $sp, 0x10
.L800B2880:
    lbu $v0, 0x0($a0)
    nop
    lui $at, %hi(fort_marker_heights)
    addiu $at, $at, %lo(fort_marker_heights)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    addiu $v1, $v1, 0x1
    sltiu $v0, $v1, 0x18
    bne $v0, $zero, .L800B2880
     addiu $a0, $a0, 0x1
    ori $a0, $zero, 0x4
    lui $a1, 0x1
    jal ReadFortFile
     lui $a2, 0x8018
    addu $a0, $zero, $zero
    lui $a1, 0x4
    jal ReadPackedFortFile
     lui $a2, 0x801B
    lui $a0, %hi(D_801B0008)
    lw $a0, %lo(D_801B0008)($a0)
    nop
    andi $v0, $a0, 0x3
    beq $v0, $zero, .L800B28EC
     lui $s0, 0x801B
    addiu $v0, $zero, -0x4
    and $a0, $a0, $v0
    addiu $a0, $a0, 0x4
.L800B28EC:
    lui $a1, %hi(fort_ground)
    addiu $a1, $a1, %lo(fort_ground)
    jal ReadFortGround
     addu $a0, $a0, $s0
    lui $a0, %hi(D_801B000C)
    lw $a0, %lo(D_801B000C)($a0)
    nop
    andi $v0, $a0, 0x3
    beq $v0, $zero, .L800B2920
     lui $a1, 0x801B
    addiu $v0, $zero, -0x4
    and $a0, $a0, $v0
    addiu $a0, $a0, 0x4
.L800B2920:
    addu $a0, $a0, $s0
    jal func_80042BC0
     lui $a2, 0x4
    lw $ra, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine condor 800B2940 LoadFortPicture
# WHAT IT DOES: Puts a picture of the file into the picture memory.
# HOW: The library finds the pixels and the palette. Each goes to the place given, whatever the file says.
# Entry: where the picture lies in the file, the place of the pixels and of the palette. Exit: the size of the pixels,
#        width in the low half.
.section .text.LoadFortPicture, "ax", @progbits
.globl LoadFortPicture
LoadFortPicture:
    addiu $sp, $sp, -0x40
    sw $s1, 0x2C($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x30($sp)
    addu $s2, $a2, $zero
    sw $s3, 0x34($sp)
    addu $s3, $a3, $zero
    srl $a0, $a0, 2
    sll $a0, $a0, 2
    lui $v0, 0x801B
    sw $s4, 0x38($sp)
    lw $s4, 0x50($sp)
    addu $a0, $a0, $v0
    sw $ra, 0x3C($sp)
    jal OpenTIM
     sw $s0, 0x28($sp)
    jal ReadTIM
     addiu $a0, $sp, 0x10
    lw $a1, 0x20($sp)
    nop
    beq $a1, $zero, .L800B29F0
     addu $s0, $zero, $zero
    lw $v1, 0x1C($sp)
    lui $a0, %hi(fort_picture_area)
    addiu $a0, $a0, %lo(fort_picture_area)
    sh $s1, 0x0($a0)
    lui $at, %hi(D_8012AF3E)
    sh $s2, %lo(D_8012AF3E)($at)
    lhu $v0, 0x4($v1)
    nop
    lui $at, %hi(D_8012AF40)
    sh $v0, %lo(D_8012AF40)($at)
    lhu $v0, 0x6($v1)
    nop
    lui $at, %hi(D_8012AF42)
    sh $v0, %lo(D_8012AF42)($at)
    jal LoadImage
     nop
    lw $v1, 0x1C($sp)
    nop
    lh $v0, 0x6($v1)
    lh $v1, 0x4($v1)
    sll $v0, $v0, 16
    or $s0, $v1, $v0
.L800B29F0:
    lw $a1, 0x18($sp)
    nop
    beq $a1, $zero, .L800B2A40
     nop
    lw $v1, 0x14($sp)
    lui $a0, %hi(fort_picture_area)
    addiu $a0, $a0, %lo(fort_picture_area)
    sh $s3, 0x0($a0)
    lui $at, %hi(D_8012AF3E)
    sh $s4, %lo(D_8012AF3E)($at)
    lhu $v0, 0x4($v1)
    nop
    lui $at, %hi(D_8012AF40)
    sh $v0, %lo(D_8012AF40)($at)
    lhu $v0, 0x6($v1)
    nop
    lui $at, %hi(D_8012AF42)
    sh $v0, %lo(D_8012AF42)($at)
    jal LoadImage
     nop
.L800B2A40:
    jal DrawSync
     addu $a0, $zero, $zero
    addu $v0, $s0, $zero
    lw $ra, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine condor 800B2A70 LoadFortMapPicture
# WHAT IT DOES: Loads the picture of the map.
# HOW: Its two halves stand beside each other, 256 by 512 words each. The palette is put down twice, 8 lines apart.
#      Another palette goes to line 497.
# Entry: the place of the pixels and of the palette. Exit: 0.
.section .text.LoadFortMapPicture, "ax", @progbits
.globl LoadFortMapPicture
LoadFortMapPicture:
    addiu $sp, $sp, -0x48
    sw $s3, 0x34($sp)
    addu $s3, $a0, $zero
    sw $s6, 0x40($sp)
    addu $s6, $a1, $zero
    sw $s5, 0x3C($sp)
    addu $s5, $a2, $zero
    sw $s1, 0x2C($sp)
    addu $s1, $a3, $zero
    ori $a0, $zero, 0x1
    lui $a1, 0x4
    ori $a1, $a1, 0x8000
    lui $a2, 0x801B
    sw $ra, 0x44($sp)
    sw $s4, 0x38($sp)
    sw $s2, 0x30($sp)
    jal ReadPackedFortFile
     sw $s0, 0x28($sp)
    lui $s0, %hi(fort_picture_area)
    addiu $s0, $s0, %lo(fort_picture_area)
    addu $a0, $s0, $zero
    lui $a1, 0x801B
    ori $s2, $zero, 0x100
    ori $s4, $zero, 0x1
    sh $s5, 0x0($s0)
    lui $at, %hi(D_8012AF3E)
    sh $s1, %lo(D_8012AF3E)($at)
    lui $at, %hi(D_8012AF40)
    sh $s2, %lo(D_8012AF40)($at)
    lui $at, %hi(D_8012AF42)
    sh $s4, %lo(D_8012AF42)($at)
    jal LoadImage
     ori $a1, $a1, 0x14
    jal DrawSync
     addu $a0, $zero, $zero
    addu $a0, $s0, $zero
    lui $a1, 0x801B
    addiu $s1, $s1, 0x8
    sh $s5, 0x0($s0)
    lui $at, %hi(D_8012AF3E)
    sh $s1, %lo(D_8012AF3E)($at)
    lui $at, %hi(D_8012AF40)
    sh $s2, %lo(D_8012AF40)($at)
    lui $at, %hi(D_8012AF42)
    sh $s4, %lo(D_8012AF42)($at)
    jal LoadImage
     ori $a1, $a1, 0x14
    jal DrawSync
     addu $a0, $zero, $zero
    addu $a0, $s0, $zero
    lui $a1, 0x801B
    ori $s1, $zero, 0x200
    sh $s3, 0x0($s0)
    lui $at, %hi(D_8012AF3E)
    sh $s6, %lo(D_8012AF3E)($at)
    lui $at, %hi(D_8012AF40)
    sh $s2, %lo(D_8012AF40)($at)
    lui $at, %hi(D_8012AF42)
    sh $s1, %lo(D_8012AF42)($at)
    jal LoadImage
     ori $a1, $a1, 0x220
    jal DrawSync
     addu $a0, $zero, $zero
    ori $a0, $zero, 0x2
    lui $a1, 0x4
    ori $a1, $a1, 0x8000
    jal ReadPackedFortFile
     lui $a2, 0x801B
    addu $a0, $s0, $zero
    addiu $s3, $s3, 0x100
    sh $s3, 0x0($s0)
    lui $at, %hi(D_8012AF3E)
    sh $s6, %lo(D_8012AF3E)($at)
    lui $at, %hi(D_8012AF40)
    sh $s2, %lo(D_8012AF40)($at)
    lui $at, %hi(D_8012AF42)
    sh $s1, %lo(D_8012AF42)($at)
    jal LoadImage
     lui $a1, 0x801B
    jal DrawSync
     addu $a0, $zero, $zero
    ori $a0, $zero, 0x5
    lui $a1, 0x13
    lui $a2, 0x8016
    jal ReadPackedFortFile
     ori $a2, $a2, 0x8000
    addu $a0, $s0, $zero
    lui $a1, 0x8016
    ori $v0, $zero, 0x1F1
    sh $zero, 0x0($a0)
    lui $at, %hi(D_8012AF3E)
    sh $v0, %lo(D_8012AF3E)($at)
    lui $at, %hi(D_8012AF40)
    sh $s2, %lo(D_8012AF40)($at)
    lui $at, %hi(D_8012AF42)
    sh $s4, %lo(D_8012AF42)($at)
    jal LoadImage
     ori $a1, $a1, 0x8014
    jal DrawSync
     addu $a0, $zero, $zero
    addu $v0, $zero, $zero
    lw $ra, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine condor 800B2C30 ReadFortFile
# WHAT IT DOES: Reads a file as it is on the disc and waits for it.
# HOW: The table has the first sector and the size of each file. The size given is not used.
# Entry: the file's number, a size, the place to load to. Exit: nothing.
.section .text.ReadFortFile, "ax", @progbits
.globl ReadFortFile
ReadFortFile:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(fort_files)
    addiu $v0, $v0, %lo(fort_files)
    sll $a0, $a0, 3
    addu $v1, $a0, $v0
    addu $v0, $v0, $a0
    sw $ra, 0x10($sp)
    lw $a0, 0x0($v1)
    lw $a1, 0x4($v0)
    lui $a3, %hi(DoNothingForFort)
    addiu $a3, $a3, %lo(DoNothingForFort)
    jal DiscRead
     nop
.L800B2C64:
    jal DiscStep
     nop
    bne $v0, $zero, .L800B2C64
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine condor 800B2C84 ReadPackedFortFile
# WHAT IT DOES: Reads a packed file and waits for it.
# HOW: The same with the routine that unpacks what it reads.
# Entry: the file's number, a size that is not used, the place to load to. Exit: nothing.
.section .text.ReadPackedFortFile, "ax", @progbits
.globl ReadPackedFortFile
ReadPackedFortFile:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(fort_files)
    addiu $v0, $v0, %lo(fort_files)
    sll $a0, $a0, 3
    addu $v1, $a0, $v0
    addu $v0, $v0, $a0
    sw $ra, 0x10($sp)
    lw $a0, 0x0($v1)
    lw $a1, 0x4($v0)
    lui $a3, %hi(DoNothingForFort)
    addiu $a3, $a3, %lo(DoNothingForFort)
    jal DiscReadPacked
     nop
.L800B2CB8:
    jal DiscStep
     nop
    bne $v0, $zero, .L800B2CB8
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
