# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800AF0A0 SetMeteorShown
# WHAT IT DOES: Shows or hides Meteor in the sky.
# HOW: Keeps the switch DrawWorldClouds looks at.
# Entry: 1 or 0. Exit: sky_picture_on.
.section .text.SetMeteorShown, "ax", @progbits
.globl SetMeteorShown
SetMeteorShown:
    lui $at, %hi(sky_picture_on)
    sw $a0, %lo(sky_picture_on)($at)
    jr $ra
     nop

# @routine world 800AF0B0 ResetWorldPoints
# WHAT IT DOES: Turns all special places off and sets the usual light.
# HOW: Clears the switch and the height of the sixteen records; none is chosen.
# Entry: nothing. Exit: nothing.
.section .text.ResetWorldPoints, "ax", @progbits
.globl ResetWorldPoints
ResetWorldPoints:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addu $a0, $zero, $zero
    addu $v1, $zero, $zero
.L800AF0C0:
    lui $at, %hi(D_8010B18B)
    addiu $at, $at, %lo(D_8010B18B)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8010B17C)
    addiu $at, $at, %lo(D_8010B17C)
    addu $at, $at, $v1
    sw $zero, 0x0($at)
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x10
    bne $v0, $zero, .L800AF0C0
     addiu $v1, $v1, 0x24
    lui $at, %hi(world_point_chosen)
    sw $zero, %lo(world_point_chosen)($at)
    jal SetUsualWorldLight
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800AF110 SetUsualWorldLight
# WHAT IT DOES: Sets the usual light of the world map.
# HOW: Under water, map 2, the light has its own direction and the shade is darker and more blue.
# Entry: nothing. Exit: the geometry processor's light, colour, back colour and far colour.
.section .text.SetUsualWorldLight, "ax", @progbits
.globl SetUsualWorldLight
SetUsualWorldLight:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    jal GetWorldMapKind
     sw $s0, 0x10($sp)
    lui $a0, %hi(world_light_directions)
    addiu $a0, $a0, %lo(world_light_directions)
    ori $s0, $zero, 0x2
    bne $v0, $s0, .L800AF13C
     nop
    lui $a0, %hi(water_light_directions)
    addiu $a0, $a0, %lo(water_light_directions)
.L800AF13C:
    jal SetLightMatrix
     nop
    jal GetWorldMapKind
     nop
    bne $v0, $s0, .L800AF164
     ori $a0, $zero, 0x40
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x20
    j .L800AF16C
     ori $a2, $zero, 0x30
.L800AF164:
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x40
.L800AF16C:
    jal SetBackColor
     nop
    lui $a0, %hi(world_light_colours)
    addiu $a0, $a0, %lo(world_light_colours)
    jal SetColorMatrix
     nop
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800AF1A8 SelectWorldPoint
# WHAT IT DOES: Chooses the special place the next settings are for.
# HOW: Keeps the address of its record. A number that is not 0 to 15 changes nothing.
# Entry: the number, and 1 or 0 to turn it on or off, -1 to leave that. Exit: world_point_chosen.
.section .text.SelectWorldPoint, "ax", @progbits
.globl SelectWorldPoint
SelectWorldPoint:
    sltiu $v0, $a0, 0x10
    beq $v0, $zero, .L800AF1E0
     sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(world_points)
    addiu $v1, $v1, %lo(world_points)
    addu $v1, $v0, $v1
    lui $at, %hi(world_point_chosen)
    sw $v1, %lo(world_point_chosen)($at)
    addiu $v0, $zero, -0x1
    beq $a1, $v0, .L800AF1E0
     nop
    sb $a1, 0x13($v1)
.L800AF1E0:
    jr $ra
     nop

# @routine world 800AF1E8 SetWorldPointMesh
# WHAT IT DOES: Sets the mesh the chosen place lies in.
# HOW: The mesh is the part of x and z above the low 13 bits. Outside the map nothing is changed.
# Entry: column and row of the mesh. Exit: nothing.
.section .text.SetWorldPointMesh, "ax", @progbits
.globl SetWorldPointMesh
SetWorldPointMesh:
    lui $a2, %hi(world_point_chosen)
    lw $a2, %lo(world_point_chosen)($a2)
    nop
    beq $a2, $zero, .L800AF244
     sltiu $v0, $a0, 0x24
    beq $v0, $zero, .L800AF244
     sltiu $v0, $a1, 0x1C
    beq $v0, $zero, .L800AF244
     nop
    lw $v0, 0x0($a2)
    lw $v1, 0x8($a2)
    andi $v0, $v0, 0x1FFF
    andi $v1, $v1, 0x1FFF
    sw $v0, 0x0($a2)
    sw $v1, 0x8($a2)
    lw $v1, 0x0($a2)
    sll $v0, $a0, 13
    or $v0, $v0, $v1
    lw $v1, 0x8($a2)
    sw $v0, 0x0($a2)
    sll $v0, $a1, 13
    or $v0, $v0, $v1
    sw $v0, 0x8($a2)
.L800AF244:
    jr $ra
     nop

# @routine world 800AF24C SetWorldPointOffset
# WHAT IT DOES: Sets where in its mesh the chosen place lies.
# HOW: Changes the low 13 bits of x and z.
# Entry: x and z in the mesh. Exit: nothing.
.section .text.SetWorldPointOffset, "ax", @progbits
.globl SetWorldPointOffset
SetWorldPointOffset:
    lui $a2, %hi(world_point_chosen)
    lw $a2, %lo(world_point_chosen)($a2)
    nop
    beq $a2, $zero, .L800AF29C
     addu $a3, $a0, $zero
    addiu $a0, $zero, -0x2000
    lw $v0, 0x0($a2)
    lw $v1, 0x8($a2)
    and $v0, $v0, $a0
    and $v1, $v1, $a0
    sw $v0, 0x0($a2)
    sw $v1, 0x8($a2)
    lw $v1, 0x0($a2)
    andi $v0, $a3, 0x1FFF
    or $v0, $v0, $v1
    lw $v1, 0x8($a2)
    sw $v0, 0x0($a2)
    andi $v0, $a1, 0x1FFF
    or $v0, $v0, $v1
    sw $v0, 0x8($a2)
.L800AF29C:
    jr $ra
     nop

# @routine world 800AF2A4 SetWorldPointLight
# WHAT IT DOES: Sets the colour of the light at the chosen place.
# HOW: Writes the three parts to the chosen record.
# Entry: red, green, blue. Exit: nothing.
.section .text.SetWorldPointLight, "ax", @progbits
.globl SetWorldPointLight
SetWorldPointLight:
    lui $v0, %hi(world_point_chosen)
    lw $v0, %lo(world_point_chosen)($v0)
    nop
    beq $v0, $zero, .L800AF2DC
     nop
    sb $a0, 0x10($v0)
    lui $v0, %hi(world_point_chosen)
    lw $v0, %lo(world_point_chosen)($v0)
    nop
    sb $a1, 0x11($v0)
    lui $v0, %hi(world_point_chosen)
    lw $v0, %lo(world_point_chosen)($v0)
    nop
    sb $a2, 0x12($v0)
.L800AF2DC:
    jr $ra
     nop

# @routine world 800AF2E4 SetWorldPointFadeRange
# WHAT IT DOES: Sets over what distance the chosen place's colours fade in.
# HOW: Writes it to the chosen record.
# Entry: the distance in units of 0x400. Exit: nothing.
.section .text.SetWorldPointFadeRange, "ax", @progbits
.globl SetWorldPointFadeRange
SetWorldPointFadeRange:
    lui $v0, %hi(world_point_chosen)
    lw $v0, %lo(world_point_chosen)($v0)
    nop
    beq $v0, $zero, .L800AF2FC
     nop
    sw $a0, 0x1C($v0)
.L800AF2FC:
    jr $ra
     nop

# @routine world 800AF304 SetWorldPointRadius
# WHAT IT DOES: Sets the distance within which the chosen place's colours are full.
# HOW: Writes it to the chosen record.
# Entry: the distance in units of 0x400. Exit: nothing.
.section .text.SetWorldPointRadius, "ax", @progbits
.globl SetWorldPointRadius
SetWorldPointRadius:
    lui $v0, %hi(world_point_chosen)
    lw $v0, %lo(world_point_chosen)($v0)
    nop
    beq $v0, $zero, .L800AF31C
     nop
    sw $a0, 0x20($v0)
.L800AF31C:
    jr $ra
     nop

# @routine world 800AF324 SetWorldPointSkyTop
# WHAT IT DOES: Sets the upper colour of the sky at the chosen place.
# HOW: Writes the three parts to the chosen record.
# Entry: red, green, blue. Exit: nothing.
.section .text.SetWorldPointSkyTop, "ax", @progbits
.globl SetWorldPointSkyTop
SetWorldPointSkyTop:
    lui $v0, %hi(world_point_chosen)
    lw $v0, %lo(world_point_chosen)($v0)
    nop
    beq $v0, $zero, .L800AF35C
     nop
    sb $a0, 0x14($v0)
    lui $v0, %hi(world_point_chosen)
    lw $v0, %lo(world_point_chosen)($v0)
    nop
    sb $a1, 0x15($v0)
    lui $v0, %hi(world_point_chosen)
    lw $v0, %lo(world_point_chosen)($v0)
    nop
    sb $a2, 0x16($v0)
.L800AF35C:
    jr $ra
     nop

# @routine world 800AF364 SetWorldPointSkyBottom
# WHAT IT DOES: Sets the lower colour of the sky at the chosen place.
# HOW: Writes the three parts to the chosen record.
# Entry: red, green, blue. Exit: nothing.
.section .text.SetWorldPointSkyBottom, "ax", @progbits
.globl SetWorldPointSkyBottom
SetWorldPointSkyBottom:
    lui $v0, %hi(world_point_chosen)
    lw $v0, %lo(world_point_chosen)($v0)
    nop
    beq $v0, $zero, .L800AF39C
     nop
    sb $a0, 0x18($v0)
    lui $v0, %hi(world_point_chosen)
    lw $v0, %lo(world_point_chosen)($v0)
    nop
    sb $a1, 0x19($v0)
    lui $v0, %hi(world_point_chosen)
    lw $v0, %lo(world_point_chosen)($v0)
    nop
    sb $a2, 0x1A($v0)
.L800AF39C:
    jr $ra
     nop

# @routine world 800AF3A4 UpdateWorldPointLight
# WHAT IT DOES: Sets the colours of light and sky for this frame by the special places nearby.
# HOW: For each place that is on and in reach, the usual colours and its own are mixed by the distance beyond its
#      radius. The light goes to the geometry processor, the sky to the polygon of this picture buffer. The sky's
#      parts stop at 255. When none is in reach, all is as usual. The sky is dithered only while a place is in
#      reach and no radius is entered.
# Entry: the place to compare with. Exit: nothing.
.section .text.UpdateWorldPointLight, "ax", @progbits
.globl UpdateWorldPointLight
UpdateWorldPointLight:
    addiu $sp, $sp, -0x70
    sw $s7, 0x64($sp)
    addu $s7, $zero, $zero
    sw $ra, 0x6C($sp)
    sw $fp, 0x68($sp)
    sw $s6, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sw $a0, 0x38($sp)
    jal GetWorldBufferIndex
     sw $zero, 0x40($sp)
    addu $fp, $v0, $zero
    sll $v0, $fp, 3
    addu $v0, $v0, $fp
    sll $v0, $v0, 2
    lui $v1, %hi(sky_colour_polys)
    addiu $v1, $v1, %lo(sky_colour_polys)
    addu $s4, $v0, $v1
    addu $s6, $zero, $zero
    addu $s5, $zero, $zero
.L800AF404:
    lui $v0, %hi(world_points)
    addiu $v0, $v0, %lo(world_points)
    addu $s2, $s5, $v0
    lbu $v0, 0x13($s2)
    nop
    beq $v0, $zero, .L800AF8CC
     nop
    lw $a0, 0x38($sp)
    jal GetWorldDistance
     addu $a1, $s2, $zero
    lw $v1, 0x20($s2)
    nop
    sll $v1, $v1, 10
    subu $s1, $v0, $v1
    bgez $s1, .L800AF450
     nop
    addu $s1, $zero, $zero
    ori $t0, $zero, 0x1
    sw $t0, 0x40($sp)
.L800AF450:
    lw $v0, 0x1C($s2)
    nop
    sll $s0, $v0, 10
    slt $v0, $s1, $s0
    beq $v0, $zero, .L800AF8CC
     subu $s3, $s0, $s1
    lui $v0, %hi(world_light_colours)
    lh $v0, %lo(world_light_colours)($v0)
    nop
    mult $s1, $v0
    mflo $a0
    div $zero, $a0, $s0
    bne $s0, $zero, .L800AF48C
     nop
    break 7
.L800AF48C:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L800AF4A4
     lui $at, 0x8000
    bne $a0, $at, .L800AF4A4
     nop
    break 6
.L800AF4A4:
    mflo $a0
    lbu $v0, 0x10($s2)
    nop
    mult $s3, $v0
    mflo $v0
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    div $zero, $v1, $s0
    bne $s0, $zero, .L800AF4D0
     nop
    break 7
.L800AF4D0:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L800AF4E8
     lui $at, 0x8000
    bne $v1, $at, .L800AF4E8
     nop
    break 6
.L800AF4E8:
    mflo $v1
    lui $v0, %hi(D_800C684E)
    lh $v0, %lo(D_800C684E)($v0)
    nop
    mult $s1, $v0
    mflo $a2
    div $zero, $a2, $s0
    bne $s0, $zero, .L800AF510
     nop
    break 7
.L800AF510:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L800AF528
     lui $at, 0x8000
    bne $a2, $at, .L800AF528
     nop
    break 6
.L800AF528:
    mflo $a2
    addu $a0, $a0, $v1
    sh $a0, 0x18($sp)
    lbu $v0, 0x11($s2)
    nop
    mult $s3, $v0
    mflo $v0
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    div $zero, $v1, $s0
    bne $s0, $zero, .L800AF55C
     nop
    break 7
.L800AF55C:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L800AF574
     lui $at, 0x8000
    bne $v1, $at, .L800AF574
     nop
    break 6
.L800AF574:
    mflo $v1
    lui $v0, %hi(D_800C6854)
    lh $v0, %lo(D_800C6854)($v0)
    nop
    mult $s1, $v0
    mflo $a1
    div $zero, $a1, $s0
    bne $s0, $zero, .L800AF59C
     nop
    break 7
.L800AF59C:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L800AF5B4
     lui $at, 0x8000
    bne $a1, $at, .L800AF5B4
     nop
    break 6
.L800AF5B4:
    mflo $a1
    addu $a2, $a2, $v1
    sh $a2, 0x1E($sp)
    lbu $v0, 0x12($s2)
    nop
    mult $s3, $v0
    mflo $v1
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    div $zero, $v0, $s0
    bne $s0, $zero, .L800AF5E8
     nop
    break 7
.L800AF5E8:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L800AF600
     lui $at, 0x8000
    bne $v0, $at, .L800AF600
     nop
    break 6
.L800AF600:
    mflo $v0
    addiu $a0, $sp, 0x18
    addu $a1, $a1, $v0
    jal SetColorMatrix
     sh $a1, 0x24($sp)
    lui $v0, %hi(sky_colour_top)
    lbu $v0, %lo(sky_colour_top)($v0)
    nop
    mult $s1, $v0
    mflo $v1
    lbu $v0, 0x14($s2)
    nop
    mult $s3, $v0
    mflo $v0
    addu $v1, $v1, $v0
    div $zero, $v1, $s0
    bne $s0, $zero, .L800AF64C
     nop
    break 7
.L800AF64C:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L800AF664
     lui $at, 0x8000
    bne $v1, $at, .L800AF664
     nop
    break 6
.L800AF664:
    mflo $v1
    nop
    sltiu $v0, $v1, 0x100
    bne $v0, $zero, .L800AF67C
     ori $s7, $zero, 0x1
    ori $v1, $zero, 0xFF
.L800AF67C:
    addu $v0, $v1, $zero
    sb $v0, 0xC($s4)
    sb $v0, 0x4($s4)
    lui $v0, %hi(D_800C6769)
    lbu $v0, %lo(D_800C6769)($v0)
    nop
    mult $s1, $v0
    mflo $v1
    lbu $v0, 0x15($s2)
    nop
    mult $s3, $v0
    mflo $v0
    addu $v1, $v1, $v0
    div $zero, $v1, $s0
    bne $s0, $zero, .L800AF6C0
     nop
    break 7
.L800AF6C0:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L800AF6D8
     lui $at, 0x8000
    bne $v1, $at, .L800AF6D8
     nop
    break 6
.L800AF6D8:
    mflo $v1
    nop
    sltiu $v0, $v1, 0x100
    bne $v0, $zero, .L800AF6F4
     addu $v0, $v1, $zero
    ori $v1, $zero, 0xFF
    addu $v0, $v1, $zero
.L800AF6F4:
    sb $v0, 0xD($s4)
    sb $v0, 0x5($s4)
    lui $v0, %hi(D_800C676A)
    lbu $v0, %lo(D_800C676A)($v0)
    nop
    mult $s1, $v0
    mflo $v1
    lbu $v0, 0x16($s2)
    nop
    mult $s3, $v0
    mflo $v0
    addu $v1, $v1, $v0
    div $zero, $v1, $s0
    bne $s0, $zero, .L800AF734
     nop
    break 7
.L800AF734:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L800AF74C
     lui $at, 0x8000
    bne $v1, $at, .L800AF74C
     nop
    break 6
.L800AF74C:
    mflo $v1
    nop
    sltiu $v0, $v1, 0x100
    bne $v0, $zero, .L800AF768
     addu $v0, $v1, $zero
    ori $v1, $zero, 0xFF
    addu $v0, $v1, $zero
.L800AF768:
    sb $v0, 0xE($s4)
    sb $v0, 0x6($s4)
    lui $v0, %hi(sky_colour_bottom)
    lbu $v0, %lo(sky_colour_bottom)($v0)
    nop
    mult $s1, $v0
    mflo $v1
    lbu $v0, 0x18($s2)
    nop
    mult $s3, $v0
    mflo $v0
    addu $v1, $v1, $v0
    div $zero, $v1, $s0
    bne $s0, $zero, .L800AF7A8
     nop
    break 7
.L800AF7A8:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L800AF7C0
     lui $at, 0x8000
    bne $v1, $at, .L800AF7C0
     nop
    break 6
.L800AF7C0:
    mflo $v1
    nop
    sltiu $v0, $v1, 0x100
    bne $v0, $zero, .L800AF7DC
     addu $v0, $v1, $zero
    ori $v1, $zero, 0xFF
    addu $v0, $v1, $zero
.L800AF7DC:
    sb $v0, 0x1C($s4)
    sb $v0, 0x14($s4)
    lui $v0, %hi(D_800C676D)
    lbu $v0, %lo(D_800C676D)($v0)
    nop
    mult $s1, $v0
    mflo $v1
    lbu $v0, 0x19($s2)
    nop
    mult $s3, $v0
    mflo $v0
    addu $v1, $v1, $v0
    div $zero, $v1, $s0
    bne $s0, $zero, .L800AF81C
     nop
    break 7
.L800AF81C:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L800AF834
     lui $at, 0x8000
    bne $v1, $at, .L800AF834
     nop
    break 6
.L800AF834:
    mflo $v1
    nop
    sltiu $v0, $v1, 0x100
    bne $v0, $zero, .L800AF850
     addu $v0, $v1, $zero
    ori $v1, $zero, 0xFF
    addu $v0, $v1, $zero
.L800AF850:
    sb $v0, 0x1D($s4)
    sb $v0, 0x15($s4)
    lui $v0, %hi(D_800C676E)
    lbu $v0, %lo(D_800C676E)($v0)
    nop
    mult $s1, $v0
    mflo $v1
    lbu $v0, 0x1A($s2)
    nop
    mult $s3, $v0
    mflo $v0
    addu $v1, $v1, $v0
    div $zero, $v1, $s0
    bne $s0, $zero, .L800AF890
     nop
    break 7
.L800AF890:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L800AF8A8
     lui $at, 0x8000
    bne $v1, $at, .L800AF8A8
     nop
    break 6
.L800AF8A8:
    mflo $v1
    nop
    sltiu $v0, $v1, 0x100
    bne $v0, $zero, .L800AF8C4
     addu $v0, $v1, $zero
    ori $v1, $zero, 0xFF
    addu $v0, $v1, $zero
.L800AF8C4:
    sb $v0, 0x1E($s4)
    sb $v0, 0x16($s4)
.L800AF8CC:
    addiu $s6, $s6, 0x1
    slti $v0, $s6, 0x10
    bne $v0, $zero, .L800AF404
     addiu $s5, $s5, 0x24
    bne $s7, $zero, .L800AF900
     addu $a2, $zero, $zero
    lui $a0, %hi(world_light_colours)
    addiu $a0, $a0, %lo(world_light_colours)
    jal SetColorMatrix
     nop
    jal ResetWorldSky
     nop
    addu $a2, $zero, $zero
.L800AF900:
    sll $v0, $fp, 1
    addu $v0, $v0, $fp
    sll $v0, $v0, 2
    lui $v1, %hi(sky_colour_draw_modes)
    addiu $v1, $v1, %lo(sky_colour_draw_modes)
    beq $s7, $zero, .L800AF928
     addu $a0, $v0, $v1
    lw $t0, 0x40($sp)
    nop
    sltiu $a2, $t0, 0x1
.L800AF928:
    sw $zero, 0x10($sp)
    addu $a1, $zero, $zero
    jal SetDrawMode
     addu $a3, $zero, $zero
    lw $ra, 0x6C($sp)
    lw $fp, 0x68($sp)
    lw $s7, 0x64($sp)
    lw $s6, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine world 800AF96C GetSelectedPointDistance
# WHAT IT DOES: Gives the distance from a place to the chosen special place.
# HOW: Calls GetWorldDistance with the two places.
# Entry: the place. Exit: the distance; 0 when none is chosen.
.section .text.GetSelectedPointDistance, "ax", @progbits
.globl GetSelectedPointDistance
GetSelectedPointDistance:
    lui $a1, %hi(world_point_chosen)
    lw $a1, %lo(world_point_chosen)($a1)
    addiu $sp, $sp, -0x18
    bne $a1, $zero, .L800AF988
     sw $ra, 0x10($sp)
    j .L800AF990
     addu $v0, $zero, $zero
.L800AF988:
    jal GetWorldDistance
     nop
.L800AF990:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800AF9A0 GetSelectedPointAngle
# WHAT IT DOES: Gives the angle from a place to the chosen special place.
# HOW: Calls GetAngleToWorldPoint with the two places.
# Entry: the place. Exit: the angle; 0 when none is chosen.
.section .text.GetSelectedPointAngle, "ax", @progbits
.globl GetSelectedPointAngle
GetSelectedPointAngle:
    lui $a1, %hi(world_point_chosen)
    lw $a1, %lo(world_point_chosen)($a1)
    addiu $sp, $sp, -0x18
    beq $a1, $zero, .L800AF9C8
     sw $ra, 0x10($sp)
    jal GetAngleToWorldPoint
     nop
    sll $v0, $v0, 16
    j .L800AF9CC
     sra $v0, $v0, 16
.L800AF9C8:
    addu $v0, $zero, $zero
.L800AF9CC:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
