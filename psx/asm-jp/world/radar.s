# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800BC19C InitWorldRadar
# WHAT IT DOES: Makes the polygons of the radar.
# HOW: For each picture buffer: the large map, the small one, six markers for entities and the player's arrow, and the
#      draw modes that go with them. The radar starts switched to the small map.
# Entry: nothing. Exit: nothing.
.section .text.InitWorldRadar, "ax", @progbits
.globl InitWorldRadar
InitWorldRadar:
    addiu $sp, $sp, -0x40
    sw $s1, 0x1C($sp)
    addu $s1, $zero, $zero
    sw $s6, 0x30($sp)
    ori $s6, $zero, 0x1
    sw $s5, 0x2C($sp)
    ori $s5, $zero, 0x2
    sw $s7, 0x34($sp)
    lui $s7, %hi(radar_markers)
    addiu $s7, $s7, %lo(radar_markers)
    sw $s0, 0x18($sp)
    addu $s0, $zero, $zero
    sw $s4, 0x28($sp)
    addu $s4, $zero, $zero
    sw $s3, 0x24($sp)
    addu $s3, $zero, $zero
    sw $s2, 0x20($sp)
    addu $s2, $zero, $zero
    sw $ra, 0x38($sp)
.L800BC1E8:
    lui $v0, %hi(radar_large_polygons)
    addiu $v0, $v0, %lo(radar_large_polygons)
    addu $v0, $s2, $v0
    ori $v1, $zero, 0x9
    sb $v1, 0x3($v0)
    ori $v1, $zero, 0x2E
    jal GetGraphType
     sb $v1, 0x7($v0)
    beq $v0, $s6, .L800BC224
     ori $v0, $zero, 0x2B
    jal GetGraphType
     nop
    bne $v0, $s5, .L800BC224
     ori $v0, $zero, 0x1B
    ori $v0, $zero, 0x2B
.L800BC224:
    lui $at, %hi(D_800C72FA)
    addiu $at, $at, %lo(D_800C72FA)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lui $v0, %hi(radar_small_sprites)
    addiu $v0, $v0, %lo(radar_small_sprites)
    sll $v1, $s3, 2
    addu $v1, $v1, $v0
    ori $v0, $zero, 0x4
    sb $v0, 0x3($v1)
    ori $v0, $zero, 0x66
    jal GetGraphType
     sb $v0, 0x7($v1)
    beq $v0, $s6, .L800BC274
     ori $a3, $zero, 0x29
    jal GetGraphType
     nop
    bne $v0, $s5, .L800BC274
     ori $a3, $zero, 0x19
    ori $a3, $zero, 0x29
.L800BC274:
    sw $zero, 0x10($sp)
    lui $a0, %hi(radar_map_modes)
    addiu $a0, $a0, %lo(radar_map_modes)
    addu $a0, $s0, $a0
    addu $a1, $zero, $zero
    jal SetDrawMode
     ori $a2, $zero, 0x1
    addu $a2, $zero, $zero
    addu $a3, $s4, $zero
    ori $t3, $zero, 0x3
    ori $t2, $zero, 0x76
    ori $t1, $zero, 0x84
    ori $t0, $zero, 0x7CC8
    lui $a1, %hi(radar_marker_colors)
    addiu $a1, $a1, %lo(radar_marker_colors)
    addu $a0, $s7, $zero
.L800BC2B4:
    lw $v1, 0x0($a1)
    addiu $a1, $a1, 0x4
    addu $v0, $a3, $a0
    addiu $a2, $a2, 0x1
    sb $t3, 0x3($v0)
    sb $t1, 0xC($v0)
    sh $t0, 0xE($v0)
    sw $v1, 0x4($v0)
    sb $t2, 0x7($v0)
    slti $v0, $a2, 0x6
    bne $v0, $zero, .L800BC2B4
     addiu $a0, $a0, 0x10
    jal GetGraphType
     nop
    beq $v0, $s6, .L800BC308
     ori $a3, $zero, 0x29
    jal GetGraphType
     nop
    bne $v0, $s5, .L800BC308
     ori $a3, $zero, 0x19
    ori $a3, $zero, 0x29
.L800BC308:
    lui $a0, %hi(radar_marker_modes)
    addiu $a0, $a0, %lo(radar_marker_modes)
    addu $a0, $s0, $a0
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    jal SetDrawMode
     sw $zero, 0x10($sp)
    lui $v1, %hi(radar_arrows)
    addiu $v1, $v1, %lo(radar_arrows)
    sll $v0, $s1, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x6
    sb $v1, 0x3($v0)
    ori $v1, $zero, 0x32
    jal GetGraphType
     sb $v1, 0x7($v0)
    beq $v0, $s6, .L800BC36C
     ori $a3, $zero, 0xA9
    jal GetGraphType
     nop
    bne $v0, $s5, .L800BC36C
     ori $a3, $zero, 0x39
    ori $a3, $zero, 0xA9
.L800BC36C:
    sw $zero, 0x10($sp)
    lui $a0, %hi(radar_arrow_modes)
    addiu $a0, $a0, %lo(radar_arrow_modes)
    addu $a0, $s0, $a0
    addu $a1, $zero, $zero
    jal SetDrawMode
     ori $a2, $zero, 0x1
    addiu $s0, $s0, 0xC
    addiu $s4, $s4, 0x60
    addiu $s3, $s3, 0x5
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L800BC1E8
     addiu $s2, $s2, 0x28
    ori $v0, $zero, 0x8
    lui $at, %hi(kept_radar_mode)
    sw $zero, %lo(kept_radar_mode)($at)
    lui $at, %hi(world_radar_mode)
    sw $zero, %lo(world_radar_mode)($at)
    lui $at, %hi(radar_scale)
    sw $v0, %lo(radar_scale)($at)
    lw $ra, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine world 800BC3F0 DrawWorldRadar
# WHAT IT DOES: Draws the small map or the large one with its markers.
# HOW: In mode 2 nothing is drawn. The first marker is the player, the others are the vehicles of a table while they stand on the
#      map; each blinks by its own beat. When the view can be turned, a triangle from the player's place shows where it
#      looks. All is put in the front of the picture's list, so the map comes last and lies below.
# Entry: the view's angle. Exit: nothing.
.section .text.DrawWorldRadar, "ax", @progbits
.globl DrawWorldRadar
DrawWorldRadar:
    lui $v1, %hi(world_radar_mode)
    lw $v1, %lo(world_radar_mode)($v1)
    addiu $sp, $sp, -0x90
    sw $ra, 0x8C($sp)
    sw $fp, 0x88($sp)
    sw $s7, 0x84($sp)
    sw $s6, 0x80($sp)
    sw $s5, 0x7C($sp)
    sw $s4, 0x78($sp)
    sw $s3, 0x74($sp)
    sw $s2, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    slti $v0, $v1, 0x2
    beq $v0, $zero, .L800BC984
     sh $a0, 0x58($sp)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800BC450
     ori $a0, $zero, 0x8
    jal GetWorldMapKind
     nop
    bne $v0, $zero, .L800BC450
     ori $a0, $zero, 0x8
    ori $a0, $zero, 0x18
.L800BC450:
    lui $at, %hi(radar_scale)
    sw $a0, %lo(radar_scale)($at)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    ori $v1, $zero, 0x13C
    subu $s6, $v1, $v0
    sll $v1, $a0, 3
    ori $v0, $zero, 0xDC
    jal GetWorldBufferIndex
     subu $s7, $v0, $v1
    jal GetPlayerEntityModel
     addu $s5, $v0, $zero
    addu $fp, $v0, $zero
    addu $s1, $zero, $zero
    sll $v0, $s5, 1
    addu $v0, $v0, $s5
    sll $s4, $v0, 5
    lui $s2, 0xFF
    ori $s2, $s2, 0xFFFF
    lui $s3, 0xFF00
.L800BC4A8:
    beq $s1, $zero, .L800BC4E4
     nop
    lui $at, %hi(radar_marker_models)
    addiu $at, $at, %lo(radar_marker_models)
    addu $at, $at, $s1
    lbu $a0, 0x0($at)
    nop
    beq $a0, $fp, .L800BC5C8
     nop
    jal SelectEntityByModel
     nop
    bne $v0, $zero, .L800BC4EC
     nop
    j .L800BC5CC
     addiu $s1, $s1, 0x1
.L800BC4E4:
    jal SelectPlayerEntity
     nop
.L800BC4EC:
    jal GetActiveEntityPosition
     addiu $a0, $sp, 0x28
    lui $a0, %hi(radar_scale)
    lw $a0, %lo(radar_scale)($a0)
    lw $v0, 0x28($sp)
    nop
    mult $a0, $v0
    lui $v1, %hi(radar_markers)
    addiu $v1, $v1, %lo(radar_markers)
    sll $v0, $s1, 4
    addu $v0, $v0, $v1
    addu $s0, $s4, $v0
    mflo $v0
    sra $v0, $v0, 15
    addu $v0, $s6, $v0
    addiu $v0, $v0, -0x4
    sh $v0, 0x8($s0)
    lw $v0, 0x30($sp)
    nop
    mult $a0, $v0
    addiu $a0, $zero, -0x1
    mflo $v0
    sra $v0, $v0, 15
    addu $v0, $s7, $v0
    addiu $v0, $v0, -0x4
    jal VSync
     sh $v0, 0xA($s0)
    sll $v1, $s1, 2
    beq $s1, $zero, .L800BC568
     addu $v0, $v0, $v1
    sra $v0, $v0, 1
.L800BC568:
    andi $v1, $v0, 0x10
    lui $v0, %hi(radar_scale)
    lw $v0, %lo(radar_scale)($v0)
    nop
    slti $v0, $v0, 0x9
    bne $v0, $zero, .L800BC58C
     sll $v0, $v1, 1
    j .L800BC590
     addiu $v0, $v0, 0x4
.L800BC58C:
    addiu $v0, $v1, 0x4
.L800BC590:
    sb $v0, 0xD($s0)
    lui $a0, %hi(world_ordering_table)
    lw $a0, %lo(world_ordering_table)($a0)
    lw $v1, 0x0($s0)
    lw $v0, 0x0($a0)
    and $v1, $v1, $s3
    and $v0, $v0, $s2
    or $v1, $v1, $v0
    sw $v1, 0x0($s0)
    lw $v0, 0x0($a0)
    and $v1, $s0, $s2
    and $v0, $v0, $s3
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
.L800BC5C8:
    addiu $s1, $s1, 0x1
.L800BC5CC:
    slti $v0, $s1, 0x6
    bne $v0, $zero, .L800BC4A8
     sll $v0, $s5, 1
    lui $s3, 0xFF
    ori $s3, $s3, 0xFFFF
    lui $a0, %hi(radar_marker_modes)
    addiu $a0, $a0, %lo(radar_marker_modes)
    addu $v0, $v0, $s5
    sll $v0, $v0, 2
    addu $a0, $v0, $a0
    lui $a1, %hi(world_ordering_table)
    lw $a1, %lo(world_ordering_table)($a1)
    lui $fp, 0xFF00
    sw $v0, 0x60($sp)
    lw $v1, 0x0($a0)
    lw $v0, 0x0($a1)
    and $v1, $v1, $fp
    and $v0, $v0, $s3
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    lw $v0, 0x0($a1)
    and $a0, $a0, $s3
    and $v0, $v0, $fp
    or $v0, $v0, $a0
    jal GetWorldViewMode
     sw $v0, 0x0($a1)
    ori $v1, $zero, 0x2
    beq $v0, $v1, .L800BC654
     addiu $s1, $zero, -0x10
    jal GetWorldViewMode
     nop
    ori $v1, $zero, 0x3
    bne $v0, $v1, .L800BC83C
     nop
.L800BC654:
    addiu $a0, $sp, 0x28
    sll $v0, $s5, 3
    subu $v0, $v0, $s5
    sll $v0, $v0, 2
    lui $v1, %hi(radar_arrows)
    addiu $v1, $v1, %lo(radar_arrows)
    jal GetPlayerEntityPosition
     addu $s2, $v0, $v1
    lui $v1, %hi(radar_scale)
    lw $v1, %lo(radar_scale)($v1)
    lw $v0, 0x28($sp)
    nop
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 15
    addu $v0, $s6, $v0
    sh $v0, 0x8($s2)
    lw $v0, 0x30($sp)
    nop
    mult $v1, $v0
    addiu $a0, $sp, 0x10
    addiu $s0, $sp, 0x38
    addu $a1, $s0, $zero
    mflo $v0
    sra $v0, $v0, 15
    addu $v0, $s7, $v0
    sh $v0, 0xA($s2)
    lhu $t1, 0x58($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x10($sp)
    jal RotMatrix
     sh $t1, 0x14($sp)
    addu $a0, $s0, $zero
    addiu $s4, $sp, 0x18
    addu $a1, $s4, $zero
    sw $zero, 0x20($sp)
    sw $zero, 0x1C($sp)
    jal TransMatrix
     sw $zero, 0x18($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v1, %hi(radar_scale)
    lw $v1, %lo(radar_scale)($v1)
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L800BC718
     addiu $a0, $sp, 0x10
    addiu $s1, $zero, -0x8
.L800BC718:
    sra $v0, $s1, 1
    sh $v0, 0x10($sp)
    sh $s1, 0x12($sp)
    addu $t4, $a0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addu $t4, $s4, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    lhu $v0, 0x8($s2)
    lhu $v1, 0x18($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x10($s2)
    lhu $v0, 0xA($s2)
    lhu $v1, 0x1C($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x12($s2)
    lhu $v0, 0x10($sp)
    nop
    subu $v0, $zero, $v0
    sh $v0, 0x10($sp)
    addu $t4, $a0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addu $t4, $s4, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    lhu $v0, 0x8($s2)
    lhu $v1, 0x18($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x18($s2)
    lhu $v0, 0xA($s2)
    lhu $v1, 0x1C($sp)
    lui $a1, %hi(world_ordering_table)
    lw $a1, %lo(world_ordering_table)($a1)
    addu $v0, $v0, $v1
    lw $v1, 0x0($s2)
    sh $v0, 0x1A($s2)
    lw $v0, 0x0($a1)
    and $v1, $v1, $fp
    and $v0, $v0, $s3
    or $v1, $v1, $v0
    sw $v1, 0x0($s2)
    lw $v1, 0x0($a1)
    and $v0, $s2, $s3
    and $v1, $v1, $fp
    or $v1, $v1, $v0
    sw $v1, 0x0($a1)
    lw $t1, 0x60($sp)
    lui $a0, %hi(radar_arrow_modes)
    addiu $a0, $a0, %lo(radar_arrow_modes)
    addu $a0, $t1, $a0
    lw $v0, 0x0($a0)
    and $v1, $v1, $s3
    and $v0, $v0, $fp
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lw $v0, 0x0($a1)
    and $a0, $a0, $s3
    and $v0, $v0, $fp
    or $v0, $v0, $a0
    sw $v0, 0x0($a1)
.L800BC83C:
    lui $v1, %hi(radar_scale)
    lw $v1, %lo(radar_scale)($v1)
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L800BC8F4
     sll $a0, $v1, 3
    lui $t0, 0xFF
    ori $t0, $t0, 0xFFFF
    sll $a0, $s5, 2
    addu $a0, $a0, $s5
    sll $a0, $a0, 2
    lui $v0, %hi(radar_small_sprites)
    addiu $v0, $v0, %lo(radar_small_sprites)
    addu $a0, $a0, $v0
    lui $a2, %hi(world_ordering_table)
    lw $a2, %lo(world_ordering_table)($a2)
    lw $v1, 0x0($a0)
    lui $a3, 0xFF00
    sh $s6, 0x8($a0)
    sh $s7, 0xA($a0)
    lw $v0, 0x0($a2)
    and $v1, $v1, $a3
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    and $a0, $a0, $t0
    lui $v1, %hi(radar_map_modes)
    addiu $v1, $v1, %lo(radar_map_modes)
    sll $v0, $s5, 1
    addu $v0, $v0, $s5
    sll $v0, $v0, 2
    lw $a1, 0x0($a2)
    addu $v0, $v0, $v1
    and $a1, $a1, $a3
    or $a1, $a1, $a0
    sw $a1, 0x0($a2)
    lw $v1, 0x0($v0)
    and $a1, $a1, $t0
    and $v1, $v1, $a3
    or $v1, $v1, $a1
    sw $v1, 0x0($v0)
    lw $v1, 0x0($a2)
    and $v0, $v0, $t0
    and $v1, $v1, $a3
    or $v1, $v1, $v0
    j .L800BC984
     sw $v1, 0x0($a2)
.L800BC8F4:
    addu $a1, $a0, $v1
    addu $a1, $s6, $a1
    subu $a0, $a0, $v1
    addu $a0, $s7, $a0
    lui $a3, 0xFF
    ori $a3, $a3, 0xFFFF
    sll $v0, $s5, 2
    addu $v0, $v0, $s5
    sll $v0, $v0, 3
    lui $v1, %hi(radar_large_polygons)
    addiu $v1, $v1, %lo(radar_large_polygons)
    addu $v0, $v0, $v1
    sh $a1, 0x10($v0)
    sh $a1, 0x20($v0)
    lui $a1, %hi(world_ordering_table)
    lw $a1, %lo(world_ordering_table)($a1)
    addu $v1, $s6, $zero
    sh $v1, 0x8($v0)
    sh $v1, 0x18($v0)
    addu $v1, $s7, $zero
    sh $a0, 0x1A($v0)
    sh $a0, 0x22($v0)
    lw $a0, 0x0($v0)
    lui $a2, 0xFF00
    sh $v1, 0xA($v0)
    sh $v1, 0x12($v0)
    lw $v1, 0x0($a1)
    and $a0, $a0, $a2
    and $v1, $v1, $a3
    or $a0, $a0, $v1
    sw $a0, 0x0($v0)
    lw $v1, 0x0($a1)
    and $v0, $v0, $a3
    and $v1, $v1, $a2
    or $v1, $v1, $v0
    sw $v1, 0x0($a1)
.L800BC984:
    lw $ra, 0x8C($sp)
    lw $fp, 0x88($sp)
    lw $s7, 0x84($sp)
    lw $s6, 0x80($sp)
    lw $s5, 0x7C($sp)
    lw $s4, 0x78($sp)
    lw $s3, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine world 800BC9B8 SetWorldRadarMode
# WHAT IT DOES: Chooses between the small map, the large one and none.
# HOW: The choice is also kept for later, unless the player is in the airship.
# Entry: 0 the small one, 1 the large one, 2 none. Exit: nothing.
.section .text.SetWorldRadarMode, "ax", @progbits
.globl SetWorldRadarMode
SetWorldRadarMode:
    addiu $sp, $sp, -0x18
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sw $ra, 0x10($sp)
    lui $at, %hi(world_radar_mode)
    sw $a0, %lo(world_radar_mode)($at)
    jal GetPlayerEntityModel
     nop
    ori $v1, $zero, 0x3
    beq $v0, $v1, .L800BC9F8
     nop
    lui $v0, %hi(world_radar_mode)
    lw $v0, %lo(world_radar_mode)($v0)
    nop
    lui $at, %hi(kept_radar_mode)
    sw $v0, %lo(kept_radar_mode)($at)
.L800BC9F8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800BCA08 GetWorldRadarMode
# WHAT IT DOES: Gives which map is shown.
# HOW: Reads world_radar_mode.
# Entry: nothing. Exit: 0 the small one, 1 the large one, 2 none.
.section .text.GetWorldRadarMode, "ax", @progbits
.globl GetWorldRadarMode
GetWorldRadarMode:
    lui $v0, %hi(world_radar_mode)
    lh $v0, %lo(world_radar_mode)($v0)
    jr $ra
     nop

# @routine world 800BCA18 RestoreWorldRadarMode
# WHAT IT DOES: Takes the large map of the airship away when the player gets off.
# HOW: Goes back to the kept choice.
# Entry: nothing. Exit: nothing.
.section .text.RestoreWorldRadarMode, "ax", @progbits
.globl RestoreWorldRadarMode
RestoreWorldRadarMode:
    lui $v1, %hi(world_radar_mode)
    lw $v1, %lo(world_radar_mode)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800BCA40
     nop
    lui $v0, %hi(kept_radar_mode)
    lw $v0, %lo(kept_radar_mode)($v0)
    nop
    lui $at, %hi(world_radar_mode)
    sw $v0, %lo(world_radar_mode)($at)
.L800BCA40:
    jr $ra
     nop
