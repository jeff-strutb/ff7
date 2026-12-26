# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_timedmg 801B0020 ProjectTimeDamageCentre
# WHAT IT DOES: Finds where the disc's middle stands on the screen.
# HOW: Projects the point with the battle's camera and then moves it as far as needed for the whole disc to fit into the picture.
# Entry: the point, where to put the place on the screen. Exit: that place.
.section .text.ProjectTimeDamageCentre, "ax", @progbits
.globl ProjectTimeDamageCentre
ProjectTimeDamageCentre:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x20($sp)
    addu $s2, $a1, $zero
    sw $s0, 0x18($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    sw $ra, 0x24($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s1, $zero
    addu $a1, $s2, $zero
    addiu $a2, $sp, 0x10
    jal RotTransPers
     addiu $a3, $sp, 0x14
    lh $a0, 0x0($s2)
    lui $v1, %hi(time_damage_disc_radius)
    lw $v1, %lo(time_damage_disc_radius)($v1)
    nop
    slt $v0, $a0, $v1
    beq $v0, $zero, .L801B0094
     ori $a1, $zero, 0x13F
    lui $v0, %hi(time_damage_disc_radius)
    lhu $v0, %lo(time_damage_disc_radius)($v0)
    j .L801B00B8
     sh $v0, 0x0($s2)
.L801B0094:
    subu $v0, $a1, $v1
    slt $v0, $v0, $a0
    beq $v0, $zero, .L801B00B8
     nop
    lui $v0, %hi(time_damage_disc_radius)
    lhu $v0, %lo(time_damage_disc_radius)($v0)
    nop
    subu $v0, $a1, $v0
    sh $v0, 0x0($s2)
.L801B00B8:
    lh $a0, 0x2($s2)
    lui $v1, %hi(time_damage_disc_radius)
    lw $v1, %lo(time_damage_disc_radius)($v1)
    nop
    slt $v0, $a0, $v1
    beq $v0, $zero, .L801B00E4
     ori $a1, $zero, 0xA6
    lui $v0, %hi(time_damage_disc_radius)
    lhu $v0, %lo(time_damage_disc_radius)($v0)
    j .L801B0108
     sh $v0, 0x2($s2)
.L801B00E4:
    subu $v0, $a1, $v1
    slt $v0, $v0, $a0
    beq $v0, $zero, .L801B0108
     nop
    lui $v0, %hi(time_damage_disc_radius)
    lhu $v0, %lo(time_damage_disc_radius)($v0)
    nop
    subu $v0, $a1, $v0
    sh $v0, 0x2($s2)
.L801B0108:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_timedmg 801B0124 DrawTimeDamageDisc
# WHAT IT DOES: Draws the disc.
# HOW: Puts the tiles' corners round the middle and links all the tiles in one go. Black triangles that fill the circle go in front of them in the
#      list, so they are drawn first, and the command that copies the piece of the picture goes in front of those. The triangles take their
#      angles from the counter of the loop before, which stands at 16, so all of them lie in one place.
# Entry: the middle of the disc on the screen. Exit: nothing.
.section .text.DrawTimeDamageDisc, "ax", @progbits
.globl DrawTimeDamageDisc
DrawTimeDamageDisc:
    addiu $sp, $sp, -0x30
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    addu $t1, $zero, $zero
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s0, 0x10($sp)
.L801B0154:
    addu $t0, $zero, $zero
    addu $a3, $t1, $zero
    addu $a2, $t1, $zero
    addu $a1, $zero, $zero
.L801B0164:
    addiu $t0, $t0, 0x1
    lui $v1, %hi(battle_frame_side)
    lw $v1, %lo(battle_frame_side)($v1)
    lui $a0, %hi(battle_frame_side)
    lw $a0, %lo(battle_frame_side)($a0)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(time_damage_tiles)
    addiu $at, $at, %lo(time_damage_tiles)
    addu $at, $at, $a2
    lw $v1, 0x0($at)
    addu $v0, $v0, $a1
    lhu $v1, 0x0($v1)
    addu $v0, $v0, $a3
    addu $v1, $v1, $s1
    lui $at, %hi(D_801B3200)
    addiu $at, $at, %lo(D_801B3200)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    lui $at, %hi(time_damage_tiles)
    addiu $at, $at, %lo(time_damage_tiles)
    addu $at, $at, $a2
    lw $v1, 0x0($at)
    addu $v0, $v0, $a3
    lhu $v1, 0x2($v1)
    lui $a0, %hi(battle_frame_side)
    lw $a0, %lo(battle_frame_side)($a0)
    addu $v1, $v1, $s2
    lui $at, %hi(D_801B3202)
    addiu $at, $at, %lo(D_801B3202)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    lui $at, %hi(D_801B31EC)
    addiu $at, $at, %lo(D_801B31EC)
    addu $at, $at, $a2
    lw $v1, 0x0($at)
    addu $v0, $v0, $a3
    lhu $v1, 0x0($v1)
    lui $a0, %hi(battle_frame_side)
    lw $a0, %lo(battle_frame_side)($a0)
    addu $v1, $v1, $s1
    lui $at, %hi(D_801B3208)
    addiu $at, $at, %lo(D_801B3208)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    lui $at, %hi(D_801B31EC)
    addiu $at, $at, %lo(D_801B31EC)
    addu $at, $at, $a2
    lw $v1, 0x0($at)
    addu $v0, $v0, $a3
    lhu $v1, 0x2($v1)
    lui $a0, %hi(battle_frame_side)
    lw $a0, %lo(battle_frame_side)($a0)
    addu $v1, $v1, $s2
    lui $at, %hi(D_801B320A)
    addiu $at, $at, %lo(D_801B320A)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    lui $at, %hi(D_801B31F0)
    addiu $at, $at, %lo(D_801B31F0)
    addu $at, $at, $a2
    lw $v1, 0x0($at)
    addu $v0, $v0, $a3
    lhu $v1, 0x0($v1)
    lui $a0, %hi(battle_frame_side)
    lw $a0, %lo(battle_frame_side)($a0)
    addu $v1, $v1, $s1
    lui $at, %hi(D_801B3210)
    addiu $at, $at, %lo(D_801B3210)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    lui $at, %hi(D_801B31F0)
    addiu $at, $at, %lo(D_801B31F0)
    addu $at, $at, $a2
    lw $v1, 0x0($at)
    addu $v0, $v0, $a3
    lhu $v1, 0x2($v1)
    lui $a0, %hi(battle_frame_side)
    lw $a0, %lo(battle_frame_side)($a0)
    addu $v1, $v1, $s2
    lui $at, %hi(D_801B3212)
    addiu $at, $at, %lo(D_801B3212)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    addu $v1, $v1, $a3
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    lui $at, %hi(D_801B31F4)
    addiu $at, $at, %lo(D_801B31F4)
    addu $at, $at, $a2
    lw $v0, 0x0($at)
    addu $a0, $a0, $a1
    lhu $v0, 0x0($v0)
    addiu $a1, $a1, 0x60
    addu $v0, $v0, $s1
    lui $at, %hi(D_801B3218)
    addiu $at, $at, %lo(D_801B3218)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801B31F4)
    addiu $at, $at, %lo(D_801B31F4)
    addu $at, $at, $a2
    lw $v0, 0x0($at)
    addu $a0, $a0, $a3
    lhu $v0, 0x2($v0)
    nop
    addu $v0, $v0, $s2
    lui $at, %hi(D_801B321A)
    addiu $at, $at, %lo(D_801B321A)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    slti $v0, $t0, 0x10
    bne $v0, $zero, .L801B0164
     addiu $a2, $a2, 0x60
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x10
    bne $v0, $zero, .L801B0154
     addiu $t1, $t1, 0x600
    addu $s3, $zero, $zero
    sll $s5, $t0, 8
    addiu $v0, $t0, 0x1
    sll $s4, $v0, 8
    addu $s0, $zero, $zero
.L801B03C0:
    lui $v1, %hi(battle_frame_side)
    lw $v1, %lo(battle_frame_side)($v1)
    addu $a0, $s5, $zero
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $v1, %hi(battle_frame_side)
    lw $v1, %lo(battle_frame_side)($v1)
    addu $v0, $s0, $v0
    lui $at, %hi(D_801B9A74)
    addiu $at, $at, %lo(D_801B9A74)
    addu $at, $at, $v0
    sh $s1, 0x0($at)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    addu $v0, $s0, $v0
    lui $at, %hi(D_801B9A76)
    addiu $at, $at, %lo(D_801B9A76)
    addu $at, $at, $v0
    sh $s2, 0x0($at)
    jal rsin
     nop
    lui $v1, %hi(time_damage_disc_radius)
    lw $v1, %lo(time_damage_disc_radius)($v1)
    nop
    mult $v0, $v1
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    addu $v1, $s0, $v1
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $s1
    lui $at, %hi(D_801B9A78)
    addiu $at, $at, %lo(D_801B9A78)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal rcos
     addu $a0, $s5, $zero
    lui $v1, %hi(time_damage_disc_radius)
    lw $v1, %lo(time_damage_disc_radius)($v1)
    nop
    mult $v0, $v1
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    addu $v1, $s0, $v1
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $s2
    lui $at, %hi(D_801B9A7A)
    addiu $at, $at, %lo(D_801B9A7A)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal rsin
     addu $a0, $s4, $zero
    lui $v1, %hi(time_damage_disc_radius)
    lw $v1, %lo(time_damage_disc_radius)($v1)
    nop
    mult $v0, $v1
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    addu $v1, $s0, $v1
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $s1
    lui $at, %hi(D_801B9A7C)
    addiu $at, $at, %lo(D_801B9A7C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal rcos
     addu $a0, $s4, $zero
    lui $v1, %hi(time_damage_disc_radius)
    lw $v1, %lo(time_damage_disc_radius)($v1)
    nop
    mult $v0, $v1
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    addiu $s3, $s3, 0x1
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    addu $v1, $s0, $v1
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $s2
    lui $at, %hi(D_801B9A7E)
    addiu $at, $at, %lo(D_801B9A7E)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    slti $v0, $s3, 0x10
    bne $v0, $zero, .L801B03C0
     addiu $s0, $s0, 0x14
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    lui $v1, %hi(battle_frame_side)
    lw $v1, %lo(battle_frame_side)($v1)
    addiu $a0, $a0, 0x4088
    sll $a1, $v0, 2
    addu $a1, $a1, $v0
    sll $a1, $a1, 3
    lui $v0, %hi(D_801B31F8)
    addiu $v0, $v0, %lo(D_801B31F8)
    addu $a1, $a1, $v0
    sll $a2, $v1, 2
    addu $a2, $a2, $v1
    sll $a2, $a2, 3
    addiu $v0, $v0, 0x5FA0
    jal AddPrims
     addu $a2, $a2, $v0
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    lui $v1, %hi(battle_frame_side)
    lw $v1, %lo(battle_frame_side)($v1)
    addiu $a0, $a0, 0x4088
    sll $a1, $v0, 2
    addu $a1, $a1, $v0
    sll $a1, $a1, 6
    lui $v0, %hi(time_damage_triangles)
    addiu $v0, $v0, %lo(time_damage_triangles)
    addu $a1, $a1, $v0
    sll $a2, $v1, 2
    addu $a2, $a2, $v1
    sll $a2, $a2, 6
    addiu $v0, $v0, 0x12C
    jal AddPrims
     addu $a2, $a2, $v0
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    lui $s0, %hi(time_damage_picture_moves)
    addiu $s0, $s0, %lo(time_damage_picture_moves)
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    jal SetPictureMove
     addu $a0, $a0, $s0
    lui $v1, %hi(battle_frame_side)
    lw $v1, %lo(battle_frame_side)($v1)
    lui $t0, %hi(battle_frame_side)
    lw $t0, %lo(battle_frame_side)($t0)
    lui $a3, %hi(battle_frame_side)
    lw $a3, %lo(battle_frame_side)($a3)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    lui $a2, %hi(time_damage_disc_radius)
    lhu $a2, %lo(time_damage_disc_radius)($a2)
    addiu $a0, $a0, 0x4088
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 3
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v1, $s1, $a2
    lui $at, %hi(D_801B9CF8)
    addiu $at, $at, %lo(D_801B9CF8)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    sll $v1, $t0, 1
    addu $v1, $v1, $t0
    sll $v1, $v1, 3
    subu $a2, $s2, $a2
    xori $a3, $a3, 0x1
    sll $v0, $a3, 4
    subu $v0, $v0, $a3
    sll $v0, $v0, 4
    addu $a2, $a2, $v0
    lui $at, %hi(D_801B9CFA)
    addiu $at, $at, %lo(D_801B9CFA)
    addu $at, $at, $v1
    sh $a2, 0x0($at)
    jal AddPrim
     addu $a1, $a1, $s0
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_timedmg 801B06E0 ShapeTimeDamageDisc
# WHAT IT DOES: Bends the disc.
# HOW: Each corner is put back on its ring, moved towards or away from the viewer by its share of the bulge, and projected. Waves then run over
#      the disc: a sine of the distance from the middle moves the corner in or out.
# Entry: how far the middle bulges, where the waves stand, how strong they are, 0 for none. Exit: the corners of the tiles.
.section .text.ShapeTimeDamageDisc, "ax", @progbits
.globl ShapeTimeDamageDisc
ShapeTimeDamageDisc:
    addiu $sp, $sp, -0x60
    sw $s7, 0x54($sp)
    lui $s7, %hi(D_1F800004)
    sw $s1, 0x3C($sp)
    lui $s1, 0x1F80
    ori $s1, $s1, 0x8
    sw $ra, 0x5C($sp)
    sw $fp, 0x58($sp)
    sw $s6, 0x50($sp)
    sw $s5, 0x4C($sp)
    sw $s4, 0x48($sp)
    sw $s3, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s0, 0x38($sp)
    sw $a0, 0x20($sp)
    sw $a1, 0x28($sp)
    jal ReadGeomScreen
     sw $a2, 0x30($sp)
    lui $s0, %hi(D_801B3184)
    addiu $s0, $s0, %lo(D_801B3184)
    sll $v0, $v0, 2
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x14
    jal ReadGeomOffset
     sw $v0, 0x0($s0)
    addiu $s0, $s0, -0x1C
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $s5, $zero, $zero
    lui $fp, %hi(time_damage_bulge_shares)
    addiu $fp, $fp, %lo(time_damage_bulge_shares)
.L801B0764:
    lui $v0, %hi(time_damage_disc_radius)
    lw $v0, %lo(time_damage_disc_radius)($v0)
    nop
    mult $s5, $v0
    mflo $v0
    bgez $v0, .L801B0784
     addu $s3, $zero, $zero
    addiu $v0, $v0, 0xF
.L801B0784:
    sra $s6, $v0, 4
    sll $s2, $s5, 6
    addu $s4, $fp, $zero
.L801B0790:
    sll $s0, $s3, 8
    jal rsin
     addu $a0, $s0, $zero
    mult $s6, $v0
    addu $a0, $s0, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal rcos
     sh $v0, %lo(D_1F800000)($s7)
    mult $s6, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, %lo(D_1F800002)($s7)
    lw $v0, 0x0($s4)
    lw $t0, 0x20($sp)
    nop
    mult $t0, $v0
    addu $a0, $s7, $zero
    addu $a1, $s1, $zero
    addiu $a2, $sp, 0x18
    addiu $a3, $sp, 0x1C
    mflo $v0
    sra $v0, $v0, 12
    jal RotTransPers
     sh $v0, %lo(D_1F800004)($s7)
    lw $t0, 0x30($sp)
    nop
    beq $t0, $zero, .L801B08CC
     addiu $s4, $s4, 0x4
    lhu $v0, 0x0($s1)
    lhu $v1, 0x10($sp)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($s1)
    lh $v0, 0x0($s1)
    nop
    mult $v0, $v0
    lhu $v1, 0x2($s1)
    lhu $v0, 0x14($sp)
    nop
    subu $v1, $v1, $v0
    mflo $a1
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x2($s1)
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    addu $a0, $a0, $v0
    lw $t0, 0x28($sp)
    sll $a0, $a0, 2
    jal rsin
     addu $a0, $a0, $t0
    lw $t0, 0x30($sp)
    nop
    mult $v0, $t0
    lh $v0, 0x0($s1)
    mflo $a0
    sra $a0, $a0, 12
    addiu $a0, $a0, 0x1000
    mult $v0, $a0
    lhu $v0, 0x2($s1)
    mflo $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v0, $a0
    lhu $v0, 0x10($sp)
    sra $v1, $v1, 12
    addu $v1, $v1, $v0
    sh $v1, 0x0($s1)
    lhu $v1, 0x14($sp)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    sh $v0, 0x2($s1)
.L801B08CC:
    lhu $v0, 0x0($s1)
    lhu $v1, 0x10($sp)
    nop
    subu $v0, $v0, $v1
    lui $at, %hi(time_damage_points)
    addiu $at, $at, %lo(time_damage_points)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lhu $v0, 0x2($s1)
    lhu $v1, 0x14($sp)
    addiu $s3, $s3, 0x1
    subu $v0, $v0, $v1
    lui $at, %hi(D_801B91EA)
    addiu $at, $at, %lo(D_801B91EA)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    slti $v0, $s3, 0x10
    bne $v0, $zero, .L801B0790
     addiu $s2, $s2, 0x4
    addiu $s5, $s5, 0x1
    slti $v0, $s5, 0x10
    bne $v0, $zero, .L801B0764
     addiu $fp, $fp, 0x40
    lw $ra, 0x5C($sp)
    lw $fp, 0x58($sp)
    lw $s7, 0x54($sp)
    lw $s6, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_timedmg 801B095C BuildTimeDamageDisc
# WHAT IT DOES: Builds the disc.
# HOW: The corners stand on 17 rings of 16. A corner's share of the bulge falls with the square from the middle to the edge. Each tile keeps its
#      four corners and takes its place in the texture from them. The commands of one picture are linked with each other here, so that they need
#      only be put into the order as one list later. The texture is the piece of the screen that is copied in every frame.
# Entry: nothing. Exit: the disc's tables.
.section .text.BuildTimeDamageDisc, "ax", @progbits
.globl BuildTimeDamageDisc
BuildTimeDamageDisc:
    addiu $sp, $sp, -0x50
    sw $s7, 0x44($sp)
    addu $s7, $zero, $zero
    sw $s6, 0x40($sp)
    lui $s6, %hi(time_damage_bulge_shares)
    addiu $s6, $s6, %lo(time_damage_bulge_shares)
    sw $ra, 0x4C($sp)
    sw $fp, 0x48($sp)
    sw $s5, 0x3C($sp)
    sw $s4, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
.L801B0994:
    lui $v1, %hi(time_damage_disc_radius)
    lw $v1, %lo(time_damage_disc_radius)($v1)
    nop
    mult $s7, $v1
    mflo $v0
    bgez $v0, .L801B09B4
     addu $s2, $zero, $zero
    addiu $v0, $v0, 0xF
.L801B09B4:
    sra $s5, $v0, 4
    subu $v0, $v1, $s5
    sll $v0, $v0, 12
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B09D0
     nop
    break 7
.L801B09D0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B09E8
     lui $at, 0x8000
    bne $v0, $at, .L801B09E8
     nop
    break 6
.L801B09E8:
    mflo $s3
    nop
    mult $s3, $s3
    addu $s4, $s6, $zero
    sll $s1, $s7, 6
    mflo $v0
    sra $s3, $v0, 12
.L801B0A04:
    sll $s0, $s2, 8
    jal rsin
     addu $a0, $s0, $zero
    mult $s5, $v0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(time_damage_points)
    addiu $at, $at, %lo(time_damage_points)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal rcos
     addu $a0, $s0, $zero
    mult $s5, $v0
    addiu $s2, $s2, 0x1
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801B91EA)
    addiu $at, $at, %lo(D_801B91EA)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    sw $s3, 0x0($s4)
    addiu $s4, $s4, 0x4
    slti $v0, $s2, 0x10
    bne $v0, $zero, .L801B0A04
     addiu $s1, $s1, 0x4
    addiu $s7, $s7, 0x1
    slti $v0, $s7, 0x11
    bne $v0, $zero, .L801B0994
     addiu $s6, $s6, 0x40
    addu $s7, $zero, $zero
    lui $s3, %hi(time_damage_disc_radius)
    addiu $s3, $s3, %lo(time_damage_disc_radius)
    ori $t0, $zero, 0x80
    sw $zero, 0x10($sp)
.L801B0A8C:
    addu $s2, $zero, $zero
    sll $a2, $s7, 6
    addu $a3, $zero, $zero
.L801B0A98:
    lui $v0, %hi(time_damage_tiles)
    addiu $v0, $v0, %lo(time_damage_tiles)
    addu $v0, $a3, $v0
    sll $a0, $s2, 2
    lw $t1, 0x10($sp)
    addiu $v1, $s2, 0x1
    addu $s1, $t1, $v0
    lui $t1, %hi(time_damage_points)
    addiu $t1, $t1, %lo(time_damage_points)
    addu $v0, $a0, $t1
    addu $v0, $a2, $v0
    sw $v0, 0x0($s1)
    bgez $v1, .L801B0AD4
     addu $v0, $v1, $zero
    addiu $v0, $s2, 0x10
.L801B0AD4:
    addu $fp, $zero, $zero
    addiu $s6, $zero, -0x50
    addu $s0, $s1, $zero
    ori $s5, $zero, 0x10
    sra $v0, $v0, 4
    sll $v0, $v0, 4
    subu $v0, $v1, $v0
    sll $v0, $v0, 2
    lui $t1, %hi(time_damage_points)
    addiu $t1, $t1, %lo(time_damage_points)
    addu $v1, $v0, $t1
    addu $v1, $a2, $v1
    lui $t1, %hi(D_801B9228)
    addiu $t1, $t1, %lo(D_801B9228)
    sw $v1, 0x4($s1)
    addu $v1, $a0, $t1
    addu $v1, $a2, $v1
    addu $v0, $v0, $t1
    addu $v0, $a2, $v0
    sw $v1, 0x8($s1)
    sw $v0, 0xC($s1)
.L801B0B28:
    addu $s4, $s1, $s5
    addu $a0, $s4, $zero
    sw $a2, 0x18($sp)
    sw $a3, 0x1C($sp)
    jal SetPolyFT4
     sw $t0, 0x20($sp)
    lw $v0, 0x0($s1)
    nop
    lbu $v1, 0x0($v0)
    lbu $v0, 0x0($s3)
    nop
    addu $v1, $v1, $v0
    sb $v1, 0x1C($s0)
    lw $v0, 0x0($s1)
    nop
    lbu $v1, 0x2($v0)
    lbu $v0, 0x0($s3)
    nop
    addu $v1, $v1, $v0
    sb $v1, 0x1D($s0)
    lw $v0, 0x4($s1)
    nop
    lbu $v1, 0x0($v0)
    lbu $v0, 0x0($s3)
    nop
    addu $v1, $v1, $v0
    sb $v1, 0x24($s0)
    lw $v0, 0x4($s1)
    nop
    lbu $v1, 0x2($v0)
    lbu $v0, 0x0($s3)
    nop
    addu $v1, $v1, $v0
    sb $v1, 0x25($s0)
    lw $v0, 0x8($s1)
    nop
    lbu $v1, 0x0($v0)
    lbu $v0, 0x0($s3)
    nop
    addu $v1, $v1, $v0
    sb $v1, 0x2C($s0)
    lw $v0, 0x8($s1)
    nop
    lbu $v1, 0x2($v0)
    lbu $v0, 0x0($s3)
    nop
    addu $v1, $v1, $v0
    sb $v1, 0x2D($s0)
    lw $v0, 0xC($s1)
    nop
    lbu $v1, 0x0($v0)
    lbu $v0, 0x0($s3)
    nop
    addu $v1, $v1, $v0
    sb $v1, 0x34($s0)
    lw $v0, 0xC($s1)
    lw $t0, 0x20($sp)
    lbu $v1, 0x0($s3)
    lbu $v0, 0x2($v0)
    sb $t0, 0x16($s0)
    addu $v0, $v0, $v1
    sb $v0, 0x35($s0)
    ori $v0, $zero, 0x10C
    sb $t0, 0x15($s0)
    sb $t0, 0x14($s0)
    sh $v0, 0x26($s0)
    lw $a2, 0x18($sp)
    lw $a3, 0x1C($sp)
    bne $s7, $zero, .L801B0C48
     addu $a0, $s1, $s6
    beq $s2, $zero, .L801B0C68
     nop
.L801B0C48:
    addu $a1, $s4, $zero
    sw $a2, 0x18($sp)
    sw $a3, 0x1C($sp)
    jal CatPrim
     sw $t0, 0x20($sp)
    lw $t0, 0x20($sp)
    lw $a3, 0x1C($sp)
    lw $a2, 0x18($sp)
.L801B0C68:
    addiu $s6, $s6, 0x28
    addiu $s0, $s0, 0x28
    addiu $fp, $fp, 0x1
    slti $v0, $fp, 0x2
    bne $v0, $zero, .L801B0B28
     addiu $s5, $s5, 0x28
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x10
    bne $v0, $zero, .L801B0A98
     addiu $a3, $a3, 0x60
    addiu $s7, $s7, 0x1
    lw $t1, 0x10($sp)
    slti $v0, $s7, 0x10
    addiu $t1, $t1, 0x600
    bne $v0, $zero, .L801B0A8C
     sw $t1, 0x10($sp)
    addu $s7, $zero, $zero
    addu $s5, $zero, $zero
    lui $t1, %hi(time_damage_triangles)
    addiu $t1, $t1, %lo(time_damage_triangles)
    addiu $fp, $t1, -0x14
    addu $s6, $zero, $zero
.L801B0CC0:
    addu $s2, $zero, $zero
    addu $s4, $fp, $zero
    addu $s1, $s6, $zero
    lui $s3, %hi(time_damage_triangles)
    addiu $s3, $s3, %lo(time_damage_triangles)
.L801B0CD4:
    addu $s0, $s6, $s3
    jal SetPolyF3
     addu $a0, $s0, $zero
    lui $t1, %hi(time_damage_triangles)
    addiu $t1, $t1, %lo(time_damage_triangles)
    addu $v0, $s1, $t1
    sb $zero, 0x6($v0)
    sb $zero, 0x5($v0)
    lui $at, %hi(D_801B9A70)
    addiu $at, $at, %lo(D_801B9A70)
    addu $at, $at, $s1
    sb $zero, 0x0($at)
    beq $s2, $zero, .L801B0D18
     addiu $s1, $s1, 0x14
    addu $a0, $s4, $zero
    jal CatPrim
     addu $a1, $s0, $zero
.L801B0D18:
    addiu $s4, $s4, 0x14
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x10
    bne $v0, $zero, .L801B0CD4
     addiu $s3, $s3, 0x14
    lui $s0, %hi(time_damage_picture_moves)
    addiu $s0, $s0, %lo(time_damage_picture_moves)
    addu $s0, $s5, $s0
    jal SetPictureMove
     addu $a0, $s0, $zero
    addiu $fp, $fp, 0x140
    addiu $s6, $s6, 0x140
    addiu $s7, $s7, 0x1
    lui $v1, %hi(time_damage_disc_width)
    lhu $v1, %lo(time_damage_disc_width)($v1)
    ori $v0, $zero, 0x300
    lui $at, %hi(D_801B9CFC)
    addiu $at, $at, %lo(D_801B9CFC)
    addu $at, $at, $s5
    sh $v0, 0x0($at)
    slti $v0, $s7, 0x2
    lui $at, %hi(D_801B9CFE)
    addiu $at, $at, %lo(D_801B9CFE)
    addu $at, $at, $s5
    sh $zero, 0x0($at)
    addiu $v1, $v1, 0x1
    sh $v1, 0x16($s0)
    lui $at, %hi(D_801B9D00)
    addiu $at, $at, %lo(D_801B9D00)
    addu $at, $at, $s5
    sh $v1, 0x0($at)
    bne $v0, $zero, .L801B0CC0
     addiu $s5, $s5, 0x18
    lw $ra, 0x4C($sp)
    lw $fp, 0x48($sp)
    lw $s7, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_timedmg 801B0DD0 RunTimeDamageDisc
# WHAT IT DOES: Runs the disc.
# HOW: It bulges for ten frames, stays for five, and goes flat again in five while the waves grow. The waves run inwards for 15 more and die away in
#      ten.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.RunTimeDamageDisc, "ax", @progbits
.globl RunTimeDamageDisc
RunTimeDamageDisc:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x2($s0)
    nop
    slti $v0, $a1, 0xA
    beq $v0, $zero, .L801B0E20
     addu $a2, $a1, $zero
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    j .L801B0E30
     sll $a0, $v0, 1
.L801B0E20:
    addiu $a1, $a1, -0xA
    slti $v0, $a1, 0x5
    beq $v0, $zero, .L801B0E3C
     ori $a0, $zero, 0x5DC
.L801B0E30:
    addu $a3, $zero, $zero
    j .L801B0F1C
     addu $a2, $zero, $zero
.L801B0E3C:
    addiu $a1, $a1, -0x5
    slti $v0, $a1, 0x5
    beq $v0, $zero, .L801B0EAC
     lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 4
    subu $v0, $v0, $a1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $zero, $v0
    mult $v0, $v1
    mfhi $a0
    sll $a1, $a1, 9
    mult $a1, $v1
    sra $v0, $v0, 31
    subu $v1, $zero, $a2
    sll $a3, $v1, 9
    sra $a0, $a0, 1
    subu $a0, $a0, $v0
    addiu $a0, $a0, 0x5DC
    sra $a1, $a1, 31
    mfhi $v0
    sra $v0, $v0, 1
    j .L801B0F1C
     subu $a2, $v0, $a1
.L801B0EAC:
    addiu $a1, $a1, -0x5
    slti $v0, $a1, 0xF
    beq $v0, $zero, .L801B0ECC
     addu $a0, $zero, $zero
    subu $v0, $zero, $a2
    sll $a3, $v0, 9
    j .L801B0F1C
     ori $a2, $zero, 0x200
.L801B0ECC:
    addiu $a1, $a1, -0xF
    slti $v0, $a1, 0xA
    beq $v0, $zero, .L801B0F10
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $a1, 9
    subu $v1, $zero, $v1
    mult $v1, $v0
    addu $a0, $zero, $zero
    subu $v0, $zero, $a2
    sll $a3, $v0, 9
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    j .L801B0F1C
     addiu $a2, $v0, 0x200
.L801B0F10:
    addiu $v0, $zero, -0x1
    j .L801B0F60
     sh $v0, 0x0($s0)
.L801B0F1C:
    jal ShapeTimeDamageDisc
     addu $a1, $a3, $zero
    lui $a0, %hi(time_damage_centre)
    lh $a0, %lo(time_damage_centre)($a0)
    lui $a1, %hi(D_801B9A6A)
    lh $a1, %lo(D_801B9A6A)($a1)
    jal DrawTimeDamageDisc
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0F60
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0F60:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
