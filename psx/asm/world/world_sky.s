# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800AE4B8 ResetWorldSky
# WHAT IT DOES: Makes the polygon that fills the sky with colour, for both picture buffers.
# HOW: The upper two corners have the colour of sky_colour_top, the lower two that of sky_colour_bottom.
# Entry: nothing. Exit: the polygons and their draw modes are ready; the horizon is at 0.
.section .text.ResetWorldSky, "ax", @progbits
.globl ResetWorldSky
ResetWorldSky:
    addiu $sp, $sp, -0x30
    sw $s2, 0x20($sp)
    addu $s2, $zero, $zero
    sw $s4, 0x28($sp)
    lui $s4, %hi(sky_colour_top)
    addiu $s4, $s4, %lo(sky_colour_top)
    sw $s3, 0x24($sp)
    lui $s3, %hi(sky_colour_bottom)
    addiu $s3, $s3, %lo(sky_colour_bottom)
    sw $s1, 0x1C($sp)
    addu $s1, $zero, $zero
    sw $s0, 0x18($sp)
    addu $s0, $zero, $zero
    sw $ra, 0x2C($sp)
.L800AE4F0:
    lui $v1, %hi(sky_colour_polys)
    addiu $v1, $v1, %lo(sky_colour_polys)
    addu $v1, $s0, $v1
    lui $a0, %hi(sky_colour_draw_modes)
    addiu $a0, $a0, %lo(sky_colour_draw_modes)
    addu $a0, $s1, $a0
    lbu $v0, 0x0($s4)
    addiu $s1, $s1, 0xC
    sb $v0, 0xC($v1)
    sb $v0, 0x4($v1)
    lbu $v0, 0x1($s4)
    addiu $s0, $s0, 0x24
    sb $v0, 0xD($v1)
    sb $v0, 0x5($v1)
    lbu $v0, 0x2($s4)
    addiu $s2, $s2, 0x1
    sb $v0, 0xE($v1)
    sb $v0, 0x6($v1)
    lbu $v0, 0x0($s3)
    ori $a2, $zero, 0x1
    sb $v0, 0x1C($v1)
    sb $v0, 0x14($v1)
    lbu $v0, 0x1($s3)
    addu $a3, $zero, $zero
    sb $v0, 0x1D($v1)
    sb $v0, 0x15($v1)
    lbu $a1, 0x2($s3)
    ori $v0, $zero, 0x8
    sb $v0, 0x3($v1)
    ori $v0, $zero, 0x38
    sb $v0, 0x7($v1)
    sb $a1, 0x1E($v1)
    sb $a1, 0x16($v1)
    addu $a1, $zero, $zero
    jal SetDrawMode
     sw $zero, 0x10($sp)
    slti $v0, $s2, 0x2
    bne $v0, $zero, .L800AE4F0
     nop
    lui $at, %hi(sky_horizon)
    sw $zero, %lo(sky_horizon)($at)
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine world 800AE5B8 GetWorldSkyPolygon
# WHAT IT DOES: Gives the polygon of the sky's colour for this frame.
# HOW: Takes the one of the current picture buffer.
# Entry: nothing. Exit: its address.
.section .text.GetWorldSkyPolygon, "ax", @progbits
.globl GetWorldSkyPolygon
GetWorldSkyPolygon:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal GetWorldBufferIndex
     nop
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(sky_colour_polys)
    addiu $v0, $v0, %lo(sky_colour_polys)
    addu $v0, $v1, $v0
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800AE5F0 SkyColourDrawMode
# WHAT IT DOES: Gives the draw mode that goes with the sky's colour in this frame.
# HOW: Takes the one of the current picture buffer.
# Entry: nothing. Exit: its address.
.section .text.SkyColourDrawMode, "ax", @progbits
.globl SkyColourDrawMode
SkyColourDrawMode:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal GetWorldBufferIndex
     nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(sky_colour_draw_modes)
    addiu $v0, $v0, %lo(sky_colour_draw_modes)
    addu $v0, $v1, $v0
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800AE628 GetWorldHorizon
# WHAT IT DOES: Gives the line on the screen where the horizon is.
# HOW: Reads what PlaceWorldSky worked out.
# Entry: nothing. Exit: the line.
.section .text.GetWorldHorizon, "ax", @progbits
.globl GetWorldHorizon
GetWorldHorizon:
    lui $v0, %hi(sky_horizon)
    lw $v0, %lo(sky_horizon)($v0)
    jr $ra
     nop

# @routine world 800AE638 PlaceWorldSky
# WHAT IT DOES: Finds the horizon and lays the polygon of the sky's colour above it.
# HOW: Brings a point 0x4000 ahead on the ground to the screen; the horizon is 26 lines below it. The four corners
#      are 360 wide, reach 24 lines over the top of the screen and are turned with the view's roll.
# Entry: the view's turn. Exit: the horizon in sky_horizon.
.section .text.PlaceWorldSky, "ax", @progbits
.globl PlaceWorldSky
PlaceWorldSky:
    addiu $sp, $sp, -0x70
    sw $s0, 0x58($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x68($sp)
    sw $s3, 0x64($sp)
    sw $s2, 0x60($sp)
    jal GetWorldBufferIndex
     sw $s1, 0x5C($sp)
    addiu $a0, $sp, 0x10
    subu $s0, $zero, $s0
    sll $s0, $s0, 16
    sra $a1, $s0, 16
    addiu $a2, $zero, -0x4000
    sll $s1, $v0, 3
    addu $s1, $s1, $v0
    sll $s1, $s1, 2
    lui $v0, %hi(sky_colour_polys)
    addiu $v0, $v0, %lo(sky_colour_polys)
    lui $v1, %hi(worldViewHeight)
    lhu $v1, %lo(worldViewHeight)($v1)
    addu $s1, $s1, $v0
    sh $zero, 0x10($sp)
    sh $a2, 0x14($sp)
    subu $v1, $zero, $v1
    jal RotateWorldOffset
     sh $v1, 0x12($sp)
    jal SetWorldPointMatrix
     addiu $a0, $sp, 0x10
    addiu $s3, $sp, 0x10
    sh $zero, 0x14($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x10($sp)
    addu $t4, $s3, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $sp, 0x50
    addu $t4, $v0, $zero
    swc2 $14, 0x0($t4)
    lhu $v0, 0x52($sp)
    sh $zero, 0x1A($sp)
    sh $zero, 0x18($sp)
    addiu $v0, $v0, 0x1A
    sw $v0, 0x50($sp)
    lui $at, %hi(sky_horizon)
    sw $v0, %lo(sky_horizon)($at)
    jal GetWorldViewRoll
     nop
    addiu $a0, $sp, 0x18
    addiu $s0, $sp, 0x30
    addu $a1, $s0, $zero
    jal RotMatrix
     sh $v0, 0x1C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    addiu $s2, $sp, 0x20
    addu $a1, $s2, $zero
    lw $v1, 0x50($sp)
    ori $v0, $zero, 0xA0
    sw $v0, 0x20($sp)
    sw $zero, 0x28($sp)
    jal TransMatrix
     sw $v1, 0x24($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lhu $v0, 0x50($sp)
    addiu $a0, $zero, -0xB4
    sh $zero, 0x14($sp)
    sh $a0, 0x10($sp)
    subu $v0, $zero, $v0
    addiu $v0, $v0, -0x18
    sh $v0, 0x12($sp)
    addu $t4, $s3, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addu $t4, $s2, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    lhu $v0, 0x20($sp)
    nop
    sh $v0, 0x8($s1)
    lhu $v0, 0x24($sp)
    nop
    sh $v0, 0xA($s1)
    lhu $v0, 0x50($sp)
    ori $v1, $zero, 0xB4
    sh $v1, 0x10($sp)
    subu $v0, $zero, $v0
    addiu $v0, $v0, -0x18
    sh $v0, 0x12($sp)
    addu $t4, $s3, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addu $t4, $s2, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    lhu $v0, 0x20($sp)
    nop
    sh $v0, 0x10($s1)
    lhu $v0, 0x24($sp)
    nop
    sh $v0, 0x12($s1)
    sh $a0, 0x10($sp)
    sh $zero, 0x12($sp)
    addu $t4, $s3, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addu $t4, $s2, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    lhu $v0, 0x20($sp)
    nop
    sh $v0, 0x18($s1)
    lhu $v0, 0x24($sp)
    nop
    sh $v0, 0x1A($s1)
    sh $v1, 0x10($sp)
    sh $zero, 0x12($sp)
    addu $t4, $s3, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addu $t4, $s2, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    lhu $v0, 0x20($sp)
    nop
    sh $v0, 0x20($s1)
    lhu $v0, 0x24($sp)
    nop
    sh $v0, 0x22($s1)
    lw $ra, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine world 800AE8AC SkyCloudsInit
# WHAT IT DOES: Makes the polygons of the clouds and of the picture in the sky, for both picture buffers.
# HOW: Three for the clouds, half through, from the texture at 576,256 with the colours at 240,492, and one
#      for the picture, from the texture at 704,256. The picture is off.
# Entry: nothing. Exit: the polygons are ready.
.section .text.SkyCloudsInit, "ax", @progbits
.globl SkyCloudsInit
SkyCloudsInit:
    addiu $sp, $sp, -0x38
    sw $s7, 0x2C($sp)
    addu $s7, $zero, $zero
    sw $s6, 0x28($sp)
    ori $s6, $zero, 0x40
    sw $fp, 0x30($sp)
    ori $fp, $zero, 0xFF
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s5, 0x24($sp)
    lui $s5, %hi(D_8010B0FC)
    addiu $s5, $s5, %lo(D_8010B0FC)
    sw $ra, 0x34($sp)
    sw $s4, 0x20($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
.L800AE8F4:
    lui $a0, %hi(sky_cloud_polys)
    addiu $a0, $a0, %lo(sky_cloud_polys)
    addu $s1, $s2, $a0
    sltu $v0, $s1, $s5
    beq $v0, $zero, .L800AE9A0
     nop
    addu $s4, $s2, $zero
    addiu $s0, $s1, 0x16
.L800AE914:
    ori $v0, $zero, 0x9
    sb $v0, -0x13($s0)
    ori $v0, $zero, 0x2C
    ori $a0, $zero, 0xC0
    sb $a0, -0x1($s0)
    sb $v0, -0xF($s0)
    lbu $v1, -0xF($s0)
    ori $v0, $zero, 0x7B0F
    sb $s6, -0x10($s0)
    sb $s6, -0x11($s0)
    sb $s6, -0x12($s0)
    sb $a0, -0x9($s0)
    sb $fp, 0xF($s0)
    sb $fp, 0x7($s0)
    sh $v0, -0x8($s0)
    ori $v1, $v1, 0x2
    jal GetGraphType
     sb $v1, -0xF($s0)
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800AE980
     ori $v0, $zero, 0xA9
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800AE980
     ori $v0, $zero, 0x39
    ori $v0, $zero, 0xA9
.L800AE980:
    sh $v0, 0x0($s0)
    addiu $s1, $s1, 0x28
    lui $a0, %hi(D_8010B0FC)
    addiu $a0, $a0, %lo(D_8010B0FC)
    addu $v0, $s4, $a0
    sltu $v0, $s1, $v0
    bne $v0, $zero, .L800AE914
     addiu $s0, $s0, 0x28
.L800AE9A0:
    lui $v1, %hi(sky_picture_polys)
    addiu $v1, $v1, %lo(sky_picture_polys)
    addu $v1, $s3, $v1
    ori $v0, $zero, 0x9
    sb $v0, 0x3($v1)
    ori $v0, $zero, 0x2E
    jal GetGraphType
     sb $v0, 0x7($v1)
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800AE9E0
     addu $s0, $s3, $zero
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800AE9E4
     ori $v0, $zero, 0x3B
.L800AE9E0:
    ori $v0, $zero, 0xAB
.L800AE9E4:
    lui $at, %hi(D_800C67CE)
    addiu $at, $at, %lo(D_800C67CE)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    addiu $s3, $s3, 0x28
    addiu $s2, $s2, 0x78
    addiu $s7, $s7, 0x1
    slti $v0, $s7, 0x2
    bne $v0, $zero, .L800AE8F4
     addiu $s5, $s5, 0x78
    lui $at, %hi(sky_picture_on)
    sw $zero, %lo(sky_picture_on)($at)
    lw $ra, 0x34($sp)
    lw $fp, 0x30($sp)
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

# @routine world 800AEA48 DrawWorldClouds
# WHAT IT DOES: Draws the clouds above the horizon of the world map, and the picture in the sky.
# HOW: The clouds are a band 64 high that repeats every 256 and goes sideways when the view turns, faster from a
#      greater distance. Eight points give its two or three pieces: one more when the seam is on the screen. The
#      picture stays at angle 0 and is drawn only when command 848 has turned it on. All is turned with
#      the view's roll.
# Entry: the view's turn. Exit: nothing.
.section .text.DrawWorldClouds, "ax", @progbits
.globl DrawWorldClouds
DrawWorldClouds:
    addiu $sp, $sp, -0x178
    sw $s2, 0x160($sp)
    addu $s2, $a0, $zero
    sw $s4, 0x168($sp)
    addu $s4, $s2, $zero
    sw $ra, 0x170($sp)
    sw $s5, 0x16C($sp)
    sw $s3, 0x164($sp)
    sw $s1, 0x15C($sp)
    jal GetWorldBufferIndex
     sw $s0, 0x158($sp)
    addu $s5, $v0, $zero
    sll $v0, $s5, 4
    subu $v0, $v0, $s5
    sll $v0, $v0, 3
    lui $v1, %hi(sky_cloud_polys)
    addiu $v1, $v1, %lo(sky_cloud_polys)
    jal GetWorldSkyOrderEntry
     addu $s1, $v0, $v1
    addu $s3, $v0, $zero
    beq $s3, $zero, .L800AF078
     nop
    jal GetWorldCurveStart
     nop
    addu $s0, $v0, $zero
    bne $s0, $zero, .L800AEAB8
     nop
    ori $s0, $zero, 0x1
.L800AEAB8:
    jal GetWorldHorizon
     nop
    sra $v1, $s0, 8
    addiu $v1, $v1, 0x2C
    subu $t1, $v0, $v1
    sll $v0, $s2, 16
    lui $a0, %hi(sky_clouds_turn)
    lw $a0, %lo(sky_clouds_turn)($a0)
    sra $v1, $v0, 16
    subu $v0, $v1, $a0
    slti $v0, $v0, 0x801
    bne $v0, $zero, .L800AEAF4
     subu $v0, $a0, $v1
    j .L800AEB04
     addiu $s4, $s2, -0x1000
.L800AEAF4:
    slti $v0, $v0, 0x801
    bne $v0, $zero, .L800AEB08
     sll $v0, $s4, 16
    addiu $s4, $s2, 0x1000
.L800AEB04:
    sll $v0, $s4, 16
.L800AEB08:
    lui $v1, %hi(sky_clouds_turn)
    lw $v1, %lo(sky_clouds_turn)($v1)
    sra $v0, $v0, 16
    subu $v0, $v0, $v1
    mult $v0, $s0
    mflo $v1
    lui $v0, 0x68DB
    ori $v0, $v0, 0x8BAD
    mult $v1, $v0
    lui $a0, %hi(sky_clouds_shift)
    lw $a0, %lo(sky_clouds_shift)($a0)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 12
    subu $v1, $v0, $v1
    subu $a0, $a0, $v1
    lui $at, %hi(sky_clouds_shift)
    sw $a0, %lo(sky_clouds_shift)($at)
    bgez $a0, .L800AEB60
     slti $v0, $a0, 0x100
    j .L800AEB68
     addiu $v0, $a0, 0x100
.L800AEB60:
    bne $v0, $zero, .L800AEB70
     addiu $v0, $a0, -0x100
.L800AEB68:
    lui $at, %hi(sky_clouds_shift)
    sw $v0, %lo(sky_clouds_shift)($at)
.L800AEB70:
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    addu $a0, $a0, $v1
    sll $a0, $a0, 4
    div $zero, $a0, $s0
    bne $s0, $zero, .L800AEB9C
     nop
    break 7
.L800AEB9C:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L800AEBB4
     lui $at, 0x8000
    bne $a0, $at, .L800AEBB4
     nop
    break 6
.L800AEBB4:
    mflo $a0
    addiu $a1, $t1, -0x40
    lui $t0, 0x68DB
    ori $t0, $t0, 0x8BAD
    addiu $a2, $t1, -0x70
    sll $v0, $s4, 20
    subu $v0, $zero, $v0
    sra $v0, $v0, 20
    addiu $v1, $s0, -0x1F4
    mult $v0, $v1
    addiu $v0, $zero, -0xA0
    sh $v0, 0x18($sp)
    sh $v0, 0x10($sp)
    ori $v0, $zero, 0xA0
    sh $v0, 0x48($sp)
    sh $v0, 0x40($sp)
    addu $v0, $t1, $zero
    sh $v0, 0x4A($sp)
    sh $v0, 0x3A($sp)
    sh $v0, 0x2A($sp)
    sh $v0, 0x1A($sp)
    lui $v0, %hi(sky_clouds_shift)
    lhu $v0, %lo(sky_clouds_shift)($v0)
    addiu $a3, $t1, -0x30
    sh $a1, 0x42($sp)
    sh $a1, 0x32($sp)
    sh $a1, 0x22($sp)
    sh $a1, 0x12($sp)
    mflo $a1
    sh $a2, 0x62($sp)
    sh $a2, 0x52($sp)
    mult $a1, $t0
    sh $a3, 0x6A($sp)
    sh $a3, 0x5A($sp)
    sh $zero, 0x72($sp)
    sh $zero, 0x70($sp)
    addiu $v1, $v0, -0x160
    addiu $v0, $v0, -0x60
    sh $v1, 0x28($sp)
    sh $v1, 0x20($sp)
    sh $v0, 0x38($sp)
    sh $v0, 0x30($sp)
    sra $a1, $a1, 31
    mfhi $v0
    sra $v0, $v0, 12
    subu $v0, $v0, $a1
    addiu $v1, $v0, -0x48
    lui $a1, %hi(sky_clouds_turn)
    lw $a1, %lo(sky_clouds_turn)($a1)
    addiu $v0, $v0, 0x48
    sh $v1, 0x58($sp)
    sh $v1, 0x50($sp)
    sh $v0, 0x68($sp)
    sh $v0, 0x60($sp)
    addu $a0, $a0, $a1
    andi $a0, $a0, 0xFFF
    lui $at, %hi(sky_clouds_turn)
    sw $a0, %lo(sky_clouds_turn)($at)
    jal GetWorldViewRoll
     nop
    addiu $a0, $sp, 0x70
    addiu $s0, $sp, 0x138
    addu $a1, $s0, $zero
    jal RotMatrix
     sh $v0, 0x74($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    ori $v0, $zero, 0xA0
    sw $v0, 0x14C($sp)
    ori $v0, $zero, 0x28
    jal SetTransMatrix
     sw $v0, 0x150($sp)
    addu $a1, $zero, $zero
    addiu $a0, $sp, 0x78
    addiu $v1, $sp, 0x10
.L800AECE4:
    addu $t4, $v1, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addu $t4, $a0, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    addiu $a0, $a0, 0x10
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0xC
    bne $v0, $zero, .L800AECE4
     addiu $v1, $v1, 0x8
    lui $v0, %hi(sky_clouds_shift)
    lw $v0, %lo(sky_clouds_shift)($v0)
    nop
    slti $v0, $v0, 0xC0
    beq $v0, $zero, .L800AEDC4
     lui $a0, 0xFF
    lhu $v0, 0x78($sp)
    lui $v1, %hi(sky_clouds_shift)
    lbu $v1, %lo(sky_clouds_shift)($v1)
    sh $v0, 0x8($s1)
    lhu $v0, 0x88($sp)
    nop
    sh $v0, 0x18($s1)
    lhu $v0, 0xB8($sp)
    nop
    sh $v0, 0x10($s1)
    lhu $v0, 0xC8($sp)
    nop
    sh $v0, 0x20($s1)
    lhu $v0, 0x7C($sp)
    nop
    sh $v0, 0xA($s1)
    lhu $v0, 0x8C($sp)
    nop
    sh $v0, 0x1A($s1)
    lhu $v0, 0xBC($sp)
    nop
    sh $v0, 0x12($s1)
    addiu $v0, $zero, -0x40
    subu $v0, $v0, $v1
    lhu $a1, 0xCC($sp)
    lw $v1, 0x0($s1)
    ori $a0, $a0, 0xFFFF
    sb $v0, 0x1C($s1)
    sb $v0, 0xC($s1)
    ori $v0, $zero, 0xFF
    sb $v0, 0x24($s1)
    sb $v0, 0x14($s1)
    sh $a1, 0x22($s1)
    j .L800AEEDC
     lui $a1, 0xFF00
.L800AEDC4:
    lhu $v0, 0x78($sp)
    lui $v1, %hi(sky_clouds_shift)
    lbu $v1, %lo(sky_clouds_shift)($v1)
    sh $v0, 0x8($s1)
    lhu $v0, 0x88($sp)
    nop
    sh $v0, 0x18($s1)
    lhu $v0, 0x98($sp)
    nop
    sh $v0, 0x10($s1)
    lhu $v0, 0xA8($sp)
    nop
    sh $v0, 0x20($s1)
    lhu $v0, 0x7C($sp)
    nop
    sh $v0, 0xA($s1)
    lhu $v0, 0x8C($sp)
    nop
    sh $v0, 0x1A($s1)
    lhu $v0, 0x9C($sp)
    ori $a0, $a0, 0xFFFF
    sh $v0, 0x12($s1)
    addiu $v0, $zero, -0x41
    subu $v0, $v0, $v1
    lhu $a1, 0xAC($sp)
    lw $v1, 0x0($s1)
    ori $a2, $zero, 0xFF
    sb $v0, 0x1C($s1)
    sb $v0, 0xC($s1)
    sb $a2, 0x24($s1)
    sb $a2, 0x14($s1)
    sh $a1, 0x22($s1)
    lui $a1, 0xFF00
    lw $v0, 0x0($s3)
    and $v1, $v1, $a1
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    sw $v1, 0x0($s1)
    lw $v0, 0x0($s3)
    and $v1, $s1, $a0
    and $v0, $v0, $a1
    or $v0, $v0, $v1
    sw $v0, 0x0($s3)
    lhu $v0, 0x98($sp)
    addiu $s1, $s1, 0x28
    sh $v0, 0x8($s1)
    lhu $v0, 0xA8($sp)
    nop
    sh $v0, 0x18($s1)
    lhu $v0, 0xB8($sp)
    nop
    sh $v0, 0x10($s1)
    lhu $v0, 0xC8($sp)
    nop
    sh $v0, 0x20($s1)
    lhu $v0, 0x9C($sp)
    lw $v1, 0x0($s1)
    sh $v0, 0xA($s1)
    lhu $v0, 0xAC($sp)
    nop
    sh $v0, 0x1A($s1)
    lhu $v0, 0xBC($sp)
    nop
    sh $v0, 0x12($s1)
    lhu $v0, 0xCC($sp)
    sb $zero, 0x1C($s1)
    sb $zero, 0xC($s1)
    sb $a2, 0x24($s1)
    sb $a2, 0x14($s1)
    sh $v0, 0x22($s1)
.L800AEEDC:
    lw $v0, 0x0($s3)
    and $v1, $v1, $a1
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    sw $v1, 0x0($s1)
    lw $v0, 0x0($s3)
    and $a0, $s1, $a0
    and $v0, $v0, $a1
    or $v0, $v0, $a0
    sw $v0, 0x0($s3)
    lhu $v0, 0xB8($sp)
    addiu $s1, $s1, 0x28
    sh $v0, 0x8($s1)
    lhu $v0, 0xC8($sp)
    nop
    sh $v0, 0x18($s1)
    lhu $v0, 0xD8($sp)
    nop
    sh $v0, 0x10($s1)
    lhu $v0, 0xE8($sp)
    nop
    sh $v0, 0x20($s1)
    lhu $v0, 0xBC($sp)
    nop
    sh $v0, 0xA($s1)
    lhu $v0, 0xCC($sp)
    nop
    sh $v0, 0x1A($s1)
    lhu $v0, 0xDC($sp)
    lui $a1, 0xFF
    sh $v0, 0x12($s1)
    lhu $v1, 0xEC($sp)
    ori $a1, $a1, 0xFFFF
    sb $zero, 0x1C($s1)
    sb $zero, 0xC($s1)
    lui $v0, %hi(sky_clouds_shift)
    lbu $v0, %lo(sky_clouds_shift)($v0)
    lui $a2, 0xFF00
    sh $v1, 0x22($s1)
    lw $v1, 0x0($s1)
    nor $v0, $zero, $v0
    sb $v0, 0x24($s1)
    sb $v0, 0x14($s1)
    lw $v0, 0x0($s3)
    lui $a0, %hi(sky_picture_on)
    lw $a0, %lo(sky_picture_on)($a0)
    and $v1, $v1, $a2
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    sw $v1, 0x0($s1)
    lw $v0, 0x0($s3)
    and $v1, $s1, $a1
    and $v0, $v0, $a2
    or $v0, $v0, $v1
    beq $a0, $zero, .L800AF078
     sw $v0, 0x0($s3)
    lw $v0, 0x118($sp)
    nop
    blez $v0, .L800AF078
     nop
    lw $v0, 0xF8($sp)
    nop
    slti $v0, $v0, 0x140
    beq $v0, $zero, .L800AF078
     sll $v1, $s5, 2
    addu $v1, $v1, $s5
    sll $v1, $v1, 3
    lui $v0, %hi(sky_picture_polys)
    addiu $v0, $v0, %lo(sky_picture_polys)
    lhu $a0, 0xF8($sp)
    addu $v1, $v1, $v0
    sh $a0, 0x8($v1)
    lhu $v0, 0xFC($sp)
    lw $a0, 0x0($v1)
    sh $v0, 0xA($v1)
    lhu $v0, 0x108($sp)
    nop
    sh $v0, 0x18($v1)
    lhu $v0, 0x10C($sp)
    nop
    sh $v0, 0x1A($v1)
    lhu $v0, 0x118($sp)
    nop
    sh $v0, 0x10($v1)
    lhu $v0, 0x11C($sp)
    nop
    sh $v0, 0x12($v1)
    lhu $v0, 0x128($sp)
    nop
    sh $v0, 0x20($v1)
    lhu $v0, 0x12C($sp)
    nop
    sh $v0, 0x22($v1)
    lw $v0, 0x0($s3)
    and $a0, $a0, $a2
    and $v0, $v0, $a1
    or $a0, $a0, $v0
    sw $a0, 0x0($v1)
    lw $v0, 0x0($s3)
    and $v1, $v1, $a1
    and $v0, $v0, $a2
    or $v0, $v0, $v1
    sw $v0, 0x0($s3)
.L800AF078:
    lw $ra, 0x170($sp)
    lw $s5, 0x16C($sp)
    lw $s4, 0x168($sp)
    lw $s3, 0x164($sp)
    lw $s2, 0x160($sp)
    lw $s1, 0x15C($sp)
    lw $s0, 0x158($sp)
    addiu $sp, $sp, 0x178
    jr $ra
     nop
