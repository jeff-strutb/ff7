# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut0 801B2888 DrawBahamutZeroEarthTask
# WHAT IT DOES: Draws the Earth and the layer over it that turns by itself.
# HOW: Two models at three times their size. From frame 110 to 200 both are all black, so that only the shape stands before the stars; in the
#      next 55 frames their colours come back.
# Entry: nothing; the running task counts the frames and holds both turns (place and step). Exit: the packet pointer moves on.
.section .text.DrawBahamutZeroEarthTask, "ax", @progbits
.globl DrawBahamutZeroEarthTask
DrawBahamutZeroEarthTask:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $a0, 0x2($s1)
    nop
    slti $v0, $a0, 0x6E
    bne $v0, $zero, .L801B2930
     nop
    addiu $a0, $a0, -0x6E
    slti $v0, $a0, 0x5A
    bne $v0, $zero, .L801B2908
     ori $v0, $zero, 0x1000
    addiu $a0, $a0, -0x5A
    slti $v0, $a0, 0x37
    beq $v0, $zero, .L801B2920
     lui $v1, 0x94F
    ori $v1, $v1, 0x2095
    sll $v0, $a0, 12
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
.L801B2908:
    lui $at, %hi(D_801FCC12)
    sh $v0, %lo(D_801FCC12)($at)
    lui $at, %hi(D_801FCC02)
    sh $v0, %lo(D_801FCC02)($at)
    j .L801B2950
     nop
.L801B2920:
    addiu $a0, $a0, -0x37
    slti $v0, $a0, 0x127
    beq $v0, $zero, .L801B2948
     addiu $v0, $zero, -0x1
.L801B2930:
    lui $at, %hi(D_801FCC12)
    sh $zero, %lo(D_801FCC12)($at)
    lui $at, %hi(D_801FCC02)
    sh $zero, %lo(D_801FCC02)($at)
    j .L801B2950
     nop
.L801B2948:
    j .L801B2AD0
     sh $v0, 0x0($s1)
.L801B2950:
    lui $a1, %hi(earth_work)
    lw $a1, %lo(earth_work)($a1)
    addiu $a0, $s1, 0x4
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x10
    lui $v0, %hi(earth_work)
    lw $v0, %lo(earth_work)($v0)
    lui $a1, %hi(earth_scale)
    addiu $a1, $a1, %lo(earth_scale)
    addiu $a0, $v0, 0x10
    sw $zero, 0x2C($v0)
    sw $zero, 0x28($v0)
    jal ScaleMatrix
     sw $zero, 0x24($v0)
    lui $s0, %hi(bahamut_zero_view)
    addiu $s0, $s0, %lo(bahamut_zero_view)
    lui $a1, %hi(earth_work)
    lw $a1, %lo(earth_work)($a1)
    addu $a0, $s0, $zero
    addiu $a1, $a1, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(earth_work)
    lw $a0, %lo(earth_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(earth_work)
    lw $a0, %lo(earth_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(earth_request)
    addiu $a0, $a0, %lo(earth_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4060
    lui $a1, %hi(earth_work)
    lw $a1, %lo(earth_work)($a1)
    addiu $a0, $s1, 0xC
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x10
    lui $v0, %hi(earth_work)
    lw $v0, %lo(earth_work)($v0)
    lui $a1, %hi(earth_layer_scale)
    addiu $a1, $a1, %lo(earth_layer_scale)
    addiu $a0, $v0, 0x10
    sw $zero, 0x2C($v0)
    sw $zero, 0x28($v0)
    jal ScaleMatrix
     sw $zero, 0x24($v0)
    lui $a1, %hi(earth_work)
    lw $a1, %lo(earth_work)($a1)
    addu $a0, $s0, $zero
    addiu $a1, $a1, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(earth_work)
    lw $a0, %lo(earth_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(earth_work)
    lw $a0, %lo(earth_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(earth_layer_request)
    addiu $a0, $a0, %lo(earth_layer_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x405C
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B2AD0
     nop
    lhu $v0, 0x2($s1)
    lhu $a0, 0x6($s1)
    lhu $v1, 0xE($s1)
    addiu $v0, $v0, 0x1
    addiu $v1, $v1, -0x4
    sh $v0, 0x2($s1)
    sh $a0, 0x6($s1)
    sh $v1, 0xE($s1)
.L801B2AD0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_vahamut0 801B2AE8 DrawBahamutZeroStarsTask
# WHAT IT DOES: Draws the stars for 550 frames.
# HOW: A model behind everything else. It turns with the view but keeps its place before the camera.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawBahamutZeroStarsTask, "ax", @progbits
.globl DrawBahamutZeroStarsTask
DrawBahamutZeroStarsTask:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(bahamut_zero_view)
    addiu $a0, $a0, %lo(bahamut_zero_view)
    sw $s0, 0x10($sp)
    lui $s0, %hi(stars_matrix)
    addiu $s0, $s0, %lo(stars_matrix)
    addu $a1, $s0, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a2, %hi(stars_work)
    lw $a2, %lo(stars_work)($a2)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v0, $v0, 5
    jal MulMatrix0
     addu $s1, $v0, $v1
    lui $a0, %hi(stars_work)
    lw $a0, %lo(stars_work)($a0)
    lui $a1, %hi(stars_scale)
    addiu $a1, $a1, %lo(stars_scale)
    jal ScaleMatrixL
     nop
    lui $a0, %hi(stars_work)
    lw $a0, %lo(stars_work)($a0)
    jal SetRotMatrix
     nop
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(stars_request)
    addiu $a0, $a0, %lo(stars_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x406C
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B2BC4
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x226
    bne $v0, $zero, .L801B2BC4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B2BC4:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_vahamut0 801B2C9C DrawBahamutZeroNebulaeTask
# WHAT IT DOES: Draws the pictures of the sky behind the stars' model for 550 frames: a pattern that fills the screen and three clouds of
#               gas.
# HOW: The way the camera looks is worked out as two angles, in units of half a degree of 2048 to the turn. The pattern of 256 by 256
#      is laid six times beside itself and moved by the angles; the clouds are moved the same way and come round again every 768.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawBahamutZeroNebulaeTask, "ax", @progbits
.globl DrawBahamutZeroNebulaeTask
DrawBahamutZeroNebulaeTask:
    addiu $sp, $sp, -0x38
    ori $v0, $zero, 0x1000
    lui $a1, %hi(D_801FD124)
    addiu $a1, $a1, %lo(D_801FD124)
    lui $v1, %hi(nebula_work)
    lw $v1, %lo(nebula_work)($v1)
    lui $a2, %hi(current_effect_task)
    lh $a2, %lo(current_effect_task)($a2)
    addiu $a0, $a1, -0x8
    sw $ra, 0x30($sp)
    sw $s7, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sh $v0, 0x18($v1)
    sh $zero, 0x1A($v1)
    sh $zero, 0x1C($v1)
    sh $zero, 0x1E($v1)
    lhu $v0, 0x0($a1)
    addu $s4, $zero, $zero
    sh $v0, 0x20($v1)
    lui $v0, %hi(D_801FD126)
    lhu $v0, %lo(D_801FD126)($v0)
    lui $s3, 0x2AAA
    sh $zero, 0x24($v1)
    subu $v0, $zero, $v0
    sh $v0, 0x22($v1)
    lui $v0, %hi(D_801FD126)
    lhu $v0, %lo(D_801FD126)($v0)
    sll $a2, $a2, 5
    sh $v0, 0x26($v1)
    lhu $v0, 0x0($a1)
    addiu $a1, $v1, 0x18
    sh $v0, 0x28($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal MulMatrix2
     addu $s7, $a2, $v0
    lui $v0, %hi(nebula_work)
    lw $v0, %lo(nebula_work)($v0)
    ori $s3, $s3, 0xAAAB
    lh $a0, 0x28($v0)
    lh $a1, 0x1C($v0)
    jal ratan2
     addu $s1, $zero, $zero
    sll $v0, $v0, 11
    sra $s6, $v0, 12
    lui $v1, %hi(nebula_work)
    lw $v1, %lo(nebula_work)($v1)
    lui $a1, %hi(D_801FD120)
    lh $a1, %lo(D_801FD120)($a1)
    addiu $a0, $v1, 0x8
    sw $a1, 0x8($v1)
    sw $zero, 0xC($v1)
    lui $a2, %hi(D_801FD12C)
    lh $a2, %lo(D_801FD12C)($a2)
    addu $a1, $a0, $zero
    jal func_8003A08C
     sw $a2, 0x10($v1)
    addu $a0, $v0, $zero
    lui $at, %hi(view_length)
    sw $a0, %lo(view_length)($at)
    jal SquareRoot0
     addu $s2, $zero, $zero
    lui $a0, %hi(D_801FD126)
    lh $a0, %lo(D_801FD126)($a0)
    jal ratan2
     addu $a1, $v0, $zero
    andi $t1, $s6, 0xFF
    sll $v0, $v0, 11
    sra $s5, $v0, 12
    andi $t2, $s5, 0xFF
    lui $s0, %hi(sky_pattern_picture)
    addiu $s0, $s0, %lo(sky_pattern_picture)
    addu $a0, $s0, $zero
    lui $a2, %hi(battle_packet_pointer)
    lw $a2, %lo(battle_packet_pointer)($a2)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    subu $v0, $zero, $t1
    sh $v0, 0x0($s0)
    subu $v0, $zero, $t2
    lui $at, %hi(D_801FCC82)
    sh $v0, %lo(D_801FCC82)($at)
    jal DrawBahamutZeroBackdropSprite
     addiu $a1, $a1, 0x4068
    addu $a2, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x0($s0)
    addu $a0, $s0, $zero
    lui $at, %hi(battle_packet_pointer)
    sw $a2, %lo(battle_packet_pointer)($at)
    addiu $a1, $a1, 0x4068
    addiu $v0, $v0, 0x100
    jal DrawBahamutZeroBackdropSprite
     sh $v0, 0x0($s0)
    addu $a2, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x0($s0)
    addu $a0, $s0, $zero
    lui $at, %hi(battle_packet_pointer)
    sw $a2, %lo(battle_packet_pointer)($at)
    addiu $a1, $a1, 0x4068
    addiu $v0, $v0, 0x100
    jal DrawBahamutZeroBackdropSprite
     sh $v0, 0x0($s0)
    addu $a2, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(D_801FCC82)
    lhu $v0, %lo(D_801FCC82)($v0)
    addu $a0, $s0, $zero
    lui $at, %hi(battle_packet_pointer)
    sw $a2, %lo(battle_packet_pointer)($at)
    addiu $v0, $v0, 0x100
    lui $at, %hi(D_801FCC82)
    sh $v0, %lo(D_801FCC82)($at)
    jal DrawBahamutZeroBackdropSprite
     addiu $a1, $a1, 0x4068
    addu $a2, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x0($s0)
    addu $a0, $s0, $zero
    lui $at, %hi(battle_packet_pointer)
    sw $a2, %lo(battle_packet_pointer)($at)
    addiu $a1, $a1, 0x4068
    addiu $v0, $v0, -0x100
    jal DrawBahamutZeroBackdropSprite
     sh $v0, 0x0($s0)
    addu $a0, $s0, $zero
    addu $a2, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x0($a0)
    lui $at, %hi(battle_packet_pointer)
    sw $a2, %lo(battle_packet_pointer)($at)
    addiu $a1, $a1, 0x4068
    addiu $v0, $v0, -0x100
    jal DrawBahamutZeroBackdropSprite
     sh $v0, 0x0($a0)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B2EF0:
    lui $at, %hi(nebula_places)
    addiu $at, $at, %lo(nebula_places)
    addu $at, $at, $s2
    lh $v0, 0x0($at)
    nop
    subu $t1, $v0, $s6
    mult $t1, $s3
    sra $v1, $t1, 31
    mfhi $v0
    sra $v0, $v0, 7
    subu $v0, $v0, $v1
    sll $t0, $v0, 1
    addu $t0, $t0, $v0
    sll $t0, $t0, 8
    subu $t0, $t1, $t0
    addiu $t0, $t0, 0x300
    mult $t0, $s3
    lui $at, %hi(D_801FCCD2)
    addiu $at, $at, %lo(D_801FCCD2)
    addu $at, $at, $s2
    lh $v0, 0x0($at)
    mfhi $t1
    subu $t2, $v0, $s5
    mult $t2, $s3
    lui $a0, %hi(nebula_pictures)
    addiu $a0, $a0, %lo(nebula_pictures)
    addu $a0, $s1, $a0
    addiu $s4, $s4, 0x1
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a2, %hi(battle_packet_pointer)
    lw $a2, %lo(battle_packet_pointer)($a2)
    addiu $a1, $a1, 0x4064
    sra $v1, $t2, 31
    mfhi $v0
    sra $v0, $v0, 7
    subu $v0, $v0, $v1
    sll $a3, $v0, 1
    addu $a3, $a3, $v0
    sll $a3, $a3, 8
    subu $a3, $t2, $a3
    addiu $a3, $a3, 0x300
    mult $a3, $s3
    sra $t1, $t1, 7
    sra $v0, $t0, 31
    subu $t1, $t1, $v0
    sll $v0, $t1, 1
    addu $v0, $v0, $t1
    sll $v0, $v0, 8
    subu $t0, $t0, $v0
    addiu $t1, $t0, -0x80
    sra $v0, $a3, 31
    lui $at, %hi(nebula_pictures)
    addiu $at, $at, %lo(nebula_pictures)
    addu $at, $at, $s1
    sh $t1, 0x0($at)
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 8
    subu $a3, $a3, $v0
    addiu $t2, $a3, -0x80
    lui $at, %hi(D_801FCC96)
    addiu $at, $at, %lo(D_801FCC96)
    addu $at, $at, $s1
    sh $t2, 0x0($at)
    jal DrawBahamutZeroBackdropSprite
     addiu $s2, $s2, 0x4
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    slti $v0, $s4, 0x3
    bne $v0, $zero, .L801B2EF0
     addiu $s1, $s1, 0x14
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3058
     nop
    lhu $v0, 0x2($s7)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s7)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x226
    bne $v0, $zero, .L801B3058
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s7)
.L801B3058:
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

# @routine m_vahamut0 801B3088 DrawBahamutZeroFirstSunTask
# WHAT IT DOES: Draws the first glow of the sun as it comes out from behind the Earth.
# HOW: A flat model turned to the camera. It moves up and to the side of the screen for 30 frames, softly, and stays for 80.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawBahamutZeroFirstSunTask, "ax", @progbits
.globl DrawBahamutZeroFirstSunTask
DrawBahamutZeroFirstSunTask:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(first_sun_place)
    addiu $a0, $a0, %lo(first_sun_place)
    ori $a1, $zero, 0x2800
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    jal PlaceBahamutZeroSprite
     addu $s1, $v0, $v1
    lh $a0, 0x2($s1)
    addu $s0, $v0, $zero
    slti $v0, $a0, 0x1E
    beq $v0, $zero, .L801B3164
     lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    sll $v0, $a0, 12
    mult $v0, $v1
    ori $a1, $zero, 0x180
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 4
    sra $v0, $v0, 31
    jal EaseBahamutZeroProgress
     subu $a0, $a0, $v0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $zero, $v1
    sra $v1, $v1, 12
    lw $a0, 0x14($s0)
    lw $a1, 0x18($s0)
    addiu $a0, $a0, -0x190
    addu $a0, $a0, $v1
    addiu $a1, $a1, -0x1F4
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $v1, $v1, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $zero, $v1
    sra $v1, $v1, 12
    addu $a1, $a1, $v1
    sw $a0, 0x14($s0)
    j .L801B3198
     sw $a1, 0x18($s0)
.L801B3164:
    addiu $a0, $a0, -0x1E
    slti $v0, $a0, 0x50
    beq $v0, $zero, .L801B3190
     addiu $v0, $zero, -0x1
    lw $v0, 0x14($s0)
    lw $v1, 0x18($s0)
    addiu $v0, $v0, -0x384
    addiu $v1, $v1, -0x4B0
    sw $v0, 0x14($s0)
    j .L801B3198
     sw $v1, 0x18($s0)
.L801B3190:
    j .L801B31F4
     sh $v0, 0x0($s1)
.L801B3198:
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(first_sun_request)
    addiu $a0, $a0, %lo(first_sun_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4060
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B31F4
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B31F4:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_vahamut0 801B320C DrawBahamutZeroSecondSunTask
# WHAT IT DOES: Draws the second glow of the sun.
# HOW: Like the first, but larger and farther out. It moves for 60 frames and stays for 44.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawBahamutZeroSecondSunTask, "ax", @progbits
.globl DrawBahamutZeroSecondSunTask
DrawBahamutZeroSecondSunTask:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(second_sun_place)
    addiu $a0, $a0, %lo(second_sun_place)
    ori $a1, $zero, 0x3000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    jal PlaceBahamutZeroSprite
     addu $s1, $v0, $v1
    lh $a0, 0x2($s1)
    addu $s0, $v0, $zero
    slti $v0, $a0, 0x3C
    beq $v0, $zero, .L801B32F0
     lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    sll $v0, $a0, 12
    mult $v0, $v1
    ori $a1, $zero, 0x180
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 5
    sra $v0, $v0, 31
    jal EaseBahamutZeroProgress
     subu $a0, $a0, $v0
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    subu $v1, $zero, $v1
    sra $v1, $v1, 12
    lw $a0, 0x14($s0)
    lw $a1, 0x18($s0)
    addiu $a0, $a0, -0x4B0
    addu $a0, $a0, $v1
    addiu $a1, $a1, -0xBB8
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $zero, $v1
    sra $v1, $v1, 12
    addu $a1, $a1, $v1
    sw $a0, 0x14($s0)
    j .L801B3324
     sw $a1, 0x18($s0)
.L801B32F0:
    addiu $a0, $a0, -0x3C
    slti $v0, $a0, 0x2C
    beq $v0, $zero, .L801B331C
     addiu $v0, $zero, -0x1
    lw $v0, 0x14($s0)
    lw $v1, 0x18($s0)
    addiu $v0, $v0, -0x992
    addiu $v1, $v1, -0x1194
    sw $v0, 0x14($s0)
    j .L801B3324
     sw $v1, 0x18($s0)
.L801B331C:
    j .L801B3380
     sh $v0, 0x0($s1)
.L801B3324:
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(second_sun_request)
    addiu $a0, $a0, %lo(second_sun_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4060
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B3380
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B3380:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_vahamut0 801B3398 DrawBahamutZeroLensFlareTask
# WHAT IT DOES: Draws the row of light spots the sun makes in the lens.
# HOW: Five sprites on a slanting line. They run out from the sun in three frames and go dark in 22.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawBahamutZeroLensFlareTask, "ax", @progbits
.globl DrawBahamutZeroLensFlareTask
DrawBahamutZeroLensFlareTask:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s7, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lh $v1, 0x2($s4)
    nop
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L801B340C
     lui $v0, 0x5555
    ori $v0, $v0, 0x5556
    sll $v1, $v1, 12
    mult $v1, $v0
    addu $s0, $zero, $zero
    sra $v1, $v1, 31
    mfhi $v0
    j .L801B3448
     subu $s3, $v0, $v1
.L801B340C:
    addiu $v1, $v1, -0x3
    slti $v0, $v1, 0x16
    bne $v0, $zero, .L801B3428
     lui $v0, 0x2E8B
    addiu $v0, $zero, -0x1
    j .L801B35C0
     sh $v0, 0x0($s4)
.L801B3428:
    ori $v0, $v0, 0xA2E9
    sll $v1, $v1, 12
    mult $v1, $v0
    ori $s3, $zero, 0x1000
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $s0, $v0, $v1
.L801B3448:
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(lens_flare_colour)
    addiu $a0, $a0, %lo(lens_flare_colour)
    addu $a1, $s0, $zero
    lui $s0, %hi(D_801FCD28)
    addiu $s0, $s0, %lo(D_801FCD28)
    jal DpqColor
     addu $a2, $s0, $zero
    lui $a0, %hi(lens_flare_place)
    addiu $a0, $a0, %lo(lens_flare_place)
    ori $a1, $zero, 0x2000
    jal PlaceBahamutZeroSprite
     addu $a2, $zero, $zero
    ori $a0, $zero, 0x280
    addiu $s5, $s0, -0x4
    lui $s0, %hi(D_801FCD12)
    addiu $s0, $s0, %lo(D_801FCD12)
    addu $s2, $v0, $zero
    lui $v1, %hi(lens_flare_matrix)
    lw $v1, %lo(lens_flare_matrix)($v1)
    lw $v0, 0x1C($s2)
    addu $s1, $zero, $zero
    jal rsin
     sw $v0, 0x1C($v1)
    ori $a0, $zero, 0x280
    jal rcos
     addu $s7, $v0, $zero
    addu $s6, $v0, $zero
.L801B34C4:
    lh $v0, 0x0($s0)
    nop
    mult $v0, $s7
    mflo $v0
    sra $v0, $v0, 12
    mult $v0, $s3
    lw $v1, 0x14($s2)
    lui $a0, %hi(lens_flare_matrix)
    lw $a0, %lo(lens_flare_matrix)($a0)
    addiu $v1, $v1, -0x6A4
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sw $v1, 0x14($a0)
    lh $v0, 0x0($s0)
    nop
    mult $v0, $s6
    mflo $v0
    sra $v0, $v0, 12
    mult $v0, $s3
    lw $v1, 0x18($s2)
    addiu $s0, $s0, 0x4
    addiu $v1, $v1, -0x1194
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal SetTransMatrix
     sw $v1, 0x18($a0)
    addu $a0, $s5, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(lens_flares)
    addiu $at, $at, %lo(lens_flares)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    addiu $s1, $s1, 0x4
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(lens_flare_colour)
    addiu $at, $at, %lo(lens_flare_colour)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x4084
    jal DrawEffectSpriteFrame
     sw $v0, 0x0($s5)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lui $v0, %hi(D_801FCD26)
    addiu $v0, $v0, %lo(D_801FCD26)
    slt $v0, $s0, $v0
    bne $v0, $zero, .L801B34C4
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B35C0
     nop
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B35C0:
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

# @routine m_vahamut0 801B35F0 StartBahamutZeroSunTask
# WHAT IT DOES: Starts the three parts of the sun.
# HOW: The first glow at once, the second in frame 6, the spots in the lens in frame 23. Then it ends.
# Entry: nothing; the running task counts the frames. Exit: sun_start_frame counts what has started.
.section .text.StartBahamutZeroSunTask, "ax", @progbits
.globl StartBahamutZeroSunTask
StartBahamutZeroSunTask:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B36F4
     addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B3658
     nop
    lui $a0, %hi(DrawBahamutZeroFirstSunTask)
    addiu $a0, $a0, %lo(DrawBahamutZeroFirstSunTask)
    jal StartEffectTask
     nop
    lui $v0, %hi(sun_start_frame)
    lw $v0, %lo(sun_start_frame)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(sun_start_frame)
    sw $v0, %lo(sun_start_frame)($at)
.L801B3658:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x6
    bne $v1, $v0, .L801B3698
     ori $v0, $zero, 0x17
    lui $a0, %hi(DrawBahamutZeroSecondSunTask)
    addiu $a0, $a0, %lo(DrawBahamutZeroSecondSunTask)
    jal StartEffectTask
     nop
    lui $v0, %hi(sun_start_frame)
    lw $v0, %lo(sun_start_frame)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(sun_start_frame)
    sw $v0, %lo(sun_start_frame)($at)
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x17
.L801B3698:
    bne $v1, $v0, .L801B36C8
     nop
    lui $a0, %hi(DrawBahamutZeroLensFlareTask)
    addiu $a0, $a0, %lo(DrawBahamutZeroLensFlareTask)
    jal StartEffectTask
     nop
    lui $v0, %hi(sun_start_frame)
    lw $v0, %lo(sun_start_frame)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(sun_start_frame)
    sw $v0, %lo(sun_start_frame)($at)
.L801B36C8:
    lui $v0, %hi(sun_start_frame)
    lw $v0, %lo(sun_start_frame)($v0)
    nop
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L801B36E4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B36E4:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B36F4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
