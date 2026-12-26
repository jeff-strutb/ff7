# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_s_beam 801B0028 DrawSatelliteBeamCrosshair
# WHAT IT DOES: Draws the crosshair, one upright and one level line, and moves it to its target.
# HOW: In 5 frames the place goes from where the last sight was to the target, with lines over the whole screen. In 5 more the lines shrink to 16
#      points each way. Then the crosshair stays until the whole sight ends. The lines are cut off at the edges of the picture.
# Entry: nothing; the running task holds the place, the target's place in step and, in state, when it was started. Exit: the packet pointer
#      moves on.
.section .text.DrawSatelliteBeamCrosshair, "ax", @progbits
.globl DrawSatelliteBeamCrosshair
DrawSatelliteBeamCrosshair:
    addiu $sp, $sp, -0x30
    sw $s6, 0x28($sp)
    lui $s6, 0x1F80
    ori $s6, $s6, 0x8
    sw $s5, 0x24($sp)
    lui $s5, 0x1F80
    ori $s5, $s5, 0xC
    sw $s3, 0x1C($sp)
    lui $s3, 0x1F80
    ori $s3, $s3, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s4, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $a1, 0x2($s1)
    nop
    slti $v0, $a1, 0x5
    beq $v0, $zero, .L801B0150
     lui $s4, %hi(D_1F800000)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    sll $v0, $a1, 12
    mult $v0, $v1
    sra $v0, $v0, 31
    lh $v1, 0xC($s1)
    mfhi $a0
    sra $a0, $a0, 1
    subu $a0, $a0, $v0
    mult $v1, $a0
    ori $a2, $zero, 0x1000
    mflo $v1
    lh $v0, 0x4($s1)
    subu $a2, $a2, $a0
    mult $v0, $a2
    mflo $v0
    addu $v1, $v1, $v0
    srl $v1, $v1, 12
    sh $v1, %lo(D_1F800000)($s4)
    lh $v0, 0xE($s1)
    nop
    mult $v0, $a0
    mflo $a1
    lh $v0, 0x6($s1)
    nop
    mult $v0, $a2
    sh $v1, 0x4($s1)
    mflo $v0
    addu $a1, $a1, $v0
    srl $a1, $a1, 12
    lui $at, %hi(D_1F800002)
    sh $a1, %lo(D_1F800002)($at)
    lh $v0, 0x10($s1)
    nop
    mult $v0, $a0
    mflo $v1
    lh $v0, 0x8($s1)
    nop
    mult $v0, $a2
    ori $s2, $zero, 0x140
    sh $a1, 0x6($s1)
    mflo $v0
    addu $v1, $v1, $v0
    srl $v1, $v1, 12
    lui $at, %hi(D_1F800004)
    sh $v1, %lo(D_1F800004)($at)
    j .L801B0218
     sh $v1, 0x8($s1)
.L801B0150:
    addiu $a0, $a1, -0x5
    slti $v0, $a0, 0x5
    beq $v0, $zero, .L801B01C0
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $zero, $v1
    mult $v1, $v0
    lhu $v0, 0xC($s1)
    nop
    sh $v0, %lo(D_1F800000)($s4)
    lhu $v0, 0xE($s1)
    nop
    lui $at, %hi(D_1F800002)
    sh $v0, %lo(D_1F800002)($at)
    lhu $v0, 0x10($s1)
    sra $v1, $v1, 31
    lui $at, %hi(D_1F800004)
    sh $v0, %lo(D_1F800004)($at)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    j .L801B0218
     addiu $s2, $v0, 0x140
.L801B01C0:
    lh $v0, 0x0($s1)
    nop
    addu $v0, $v0, $a1
    slti $v0, $v0, 0x41
    beq $v0, $zero, .L801B020C
     ori $s2, $zero, 0x10
    lhu $v0, 0xC($s1)
    nop
    sh $v0, %lo(D_1F800000)($s4)
    lhu $v0, 0xE($s1)
    nop
    lui $at, %hi(D_1F800002)
    sh $v0, %lo(D_1F800002)($at)
    lhu $v0, 0x10($s1)
    nop
    lui $at, %hi(D_1F800004)
    sh $v0, %lo(D_1F800004)($at)
    j .L801B0218
     nop
.L801B020C:
    addiu $v0, $zero, -0x1
    j .L801B0374
     sh $v0, 0x0($s1)
.L801B0218:
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s4, $zero
    addu $a1, $s3, $zero
    addu $a2, $s6, $zero
    jal RotTransPers
     addu $a3, $s5, $zero
    lw $v0, 0x0($s5)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B0350
     lui $s4, 0x40FF
    ori $s4, $s4, 0xFFFF
    lui $s0, %hi(satellite_packet_pointer)
    lw $s0, %lo(satellite_packet_pointer)($s0)
    lui $s5, 0x300
    sw $s5, 0x0($s0)
    sw $s4, 0x4($s0)
    lhu $v0, 0x0($s3)
    nop
    sh $v0, 0xC($s0)
    sh $v0, 0x8($s0)
    lhu $v0, 0x2($s3)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $s2
    bgez $v0, .L801B02A0
     nop
    addu $v0, $zero, $zero
.L801B02A0:
    sh $v0, 0xA($s0)
    lhu $v0, 0x2($s3)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $v1, $v0, $s2
    slti $v0, $v1, 0xA7
    bne $v0, $zero, .L801B02C8
     addu $a1, $s0, $zero
    ori $v1, $zero, 0xA6
.L801B02C8:
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    sh $v1, 0xE($s0)
    addiu $s0, $s0, 0x10
    jal AddPrim
     addiu $a0, $a0, 0x4084
    sw $s5, 0x0($s0)
    sw $s4, 0x4($s0)
    lhu $v0, 0x2($s3)
    nop
    sh $v0, 0xE($s0)
    sh $v0, 0xA($s0)
    lh $v0, 0x0($s3)
    nop
    subu $v0, $v0, $s2
    bgez $v0, .L801B0310
     nop
    addu $v0, $zero, $zero
.L801B0310:
    sh $v0, 0x8($s0)
    lh $v0, 0x0($s3)
    nop
    addu $v1, $v0, $s2
    slti $v0, $v1, 0x141
    bne $v0, $zero, .L801B0330
     addu $a1, $s0, $zero
    ori $v1, $zero, 0x140
.L801B0330:
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    sh $v1, 0xC($s0)
    jal AddPrim
     addiu $a0, $a0, 0x4084
    addiu $v0, $s0, 0x10
    lui $at, %hi(satellite_packet_pointer)
    sw $v0, %lo(satellite_packet_pointer)($at)
.L801B0350:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0374
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0374:
    lw $ra, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_s_beam 801B03A0 DrawSatelliteBeamCorners
# WHAT IT DOES: Draws the four corners round the target.
# HOW: One model is drawn four times, mirrored, at the target's point on the screen. The corners close in for 5 frames, stay for 2, blink for 6 and
#      then stay until the whole sight ends.
# Entry: nothing; the running task holds the target's place and, in state, when it was started. Exit: the packet pointer moves on.
.section .text.DrawSatelliteBeamCorners, "ax", @progbits
.globl DrawSatelliteBeamCorners
DrawSatelliteBeamCorners:
    addiu $sp, $sp, -0x40
    sw $s1, 0x1C($sp)
    lui $s1, 0x1F80
    ori $s1, $s1, 0x4
    sw $s4, 0x28($sp)
    lui $s4, 0x1F80
    ori $s4, $s4, 0x8
    sw $s2, 0x20($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0xC
    sw $s3, 0x24($sp)
    lui $s3, 0x1F80
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x38($sp)
    sw $s7, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s6, $v0, $v1
    lh $a0, 0x2($s6)
    ori $s3, $s3, 0x10
    slti $v0, $a0, 0x5
    beq $v0, $zero, .L801B046C
     addu $a1, $a0, $zero
    lui $a1, 0x6666
    ori $a1, $a1, 0x6667
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    subu $v0, $zero, $v0
    mult $v0, $a1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    mfhi $a0
    sll $v1, $v1, 2
    subu $v1, $zero, $v1
    mult $v1, $a1
    sra $v0, $v0, 31
    sra $a0, $a0, 1
    subu $a0, $a0, $v0
    addiu $s7, $a0, 0x50
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    j .L801B04D8
     addiu $s5, $v0, 0x3C
.L801B046C:
    addiu $v1, $a0, -0x5
    slti $v0, $v1, 0x2
    bne $v0, $zero, .L801B04D4
     addu $s7, $zero, $zero
    addiu $v1, $a0, -0x7
    slti $v0, $v1, 0x6
    beq $v0, $zero, .L801B04B0
     andi $v0, $v1, 0x1
    beq $v0, $zero, .L801B04D8
     addu $s5, $zero, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B06FC
     addiu $v0, $a1, 0x1
    j .L801B06FC
     sh $v0, 0x2($s6)
.L801B04B0:
    lh $v0, 0x0($s6)
    nop
    addu $v0, $v0, $a0
    slti $v0, $v0, 0x41
    bne $v0, $zero, .L801B04D4
     addu $s7, $zero, $zero
    addiu $v0, $zero, -0x1
    j .L801B06FC
     sh $v0, 0x0($s6)
.L801B04D4:
    addu $s5, $zero, $zero
.L801B04D8:
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s6, 0x4
    addu $a1, $s4, $zero
    lui $a2, 0x1F80
    jal RotTransPers
     addu $a3, $s1, $zero
    lw $v0, 0x0($s1)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B06D8
     addu $a0, $s2, $zero
    jal ReadGeomOffset
     addu $a1, $s3, $zero
    lhu $a1, 0x0($s3)
    lui $s3, %hi(D_801C5528)
    addiu $s3, $s3, %lo(D_801C5528)
    lhu $v0, 0x0($s4)
    lhu $a0, 0x0($s2)
    lhu $v1, 0x2($s4)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0x0($s4)
    sh $v1, 0x2($s4)
    lh $v1, 0x0($s4)
    lhu $v0, 0x2($s4)
    addu $v1, $v1, $s7
    sll $v1, $v1, 3
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $s5
    sll $v0, $v0, 3
    sw $v1, 0x0($s3)
    lui $at, %hi(D_801C552C)
    sw $v0, %lo(D_801C552C)($at)
    jal ReadGeomScreen
     addiu $s1, $s3, -0x14
    addu $a0, $s1, $zero
    sll $v0, $v0, 3
    lui $s0, %hi(D_801C5508)
    addiu $s0, $s0, %lo(D_801C5508)
    lui $at, %hi(D_801C5530)
    sw $v0, %lo(D_801C5530)($at)
    ori $v0, $zero, 0xA0
    jal SetRotMatrix
     sw $v0, 0x0($s0)
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addiu $s2, $s0, -0x4
    addu $a0, $s2, $zero
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(satellite_packet_pointer)
    lw $a3, %lo(satellite_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4084
    lh $v1, 0x0($s4)
    addu $a0, $s1, $zero
    lui $at, %hi(satellite_packet_pointer)
    sw $v0, %lo(satellite_packet_pointer)($at)
    lw $v0, 0x0($s0)
    subu $v1, $v1, $s7
    sll $v1, $v1, 3
    ori $v0, $v0, 0x1
    sw $v1, 0x0($s3)
    jal SetTransMatrix
     sw $v0, 0x0($s0)
    addu $a0, $s2, $zero
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(satellite_packet_pointer)
    lw $a3, %lo(satellite_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4084
    lhu $v1, 0x2($s4)
    addu $a0, $s1, $zero
    lui $at, %hi(satellite_packet_pointer)
    sw $v0, %lo(satellite_packet_pointer)($at)
    lw $v0, 0x0($s0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    addu $v1, $v1, $s5
    sll $v1, $v1, 3
    ori $v0, $v0, 0x2
    lui $at, %hi(D_801C552C)
    sw $v1, %lo(D_801C552C)($at)
    jal SetRotMatrix
     sw $v0, 0x0($s0)
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addu $a0, $s2, $zero
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(satellite_packet_pointer)
    lw $a3, %lo(satellite_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4084
    lh $v1, 0x0($s4)
    addu $a0, $s1, $zero
    lui $at, %hi(satellite_packet_pointer)
    sw $v0, %lo(satellite_packet_pointer)($at)
    addu $v1, $v1, $s7
    sll $v1, $v1, 3
    sw $v1, 0x0($s3)
    lw $v0, 0x0($s0)
    addiu $v1, $zero, -0x2
    and $v0, $v0, $v1
    jal SetRotMatrix
     sw $v0, 0x0($s0)
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addu $a0, $s2, $zero
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(satellite_packet_pointer)
    lw $a3, %lo(satellite_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4084
    lui $at, %hi(satellite_packet_pointer)
    sw $v0, %lo(satellite_packet_pointer)($at)
.L801B06D8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B06FC
     nop
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s6)
.L801B06FC:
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

# @routine m_s_beam 801B072C DrawSatelliteBeamMarks
# WHAT IT DOES: Draws the two marks that close in on the target from opposite sides.
# HOW: Two pictures of one sprite. In 5 frames they come from a random distance to the target's point on the screen, on a slight curve, and shrink
#      to half their size. Then they stay until the whole sight ends.
# Entry: nothing; the running task holds the target's place, the distance in step and, in state, when it was started. Exit: the packet
#      pointer moves on.
.section .text.DrawSatelliteBeamMarks, "ax", @progbits
.globl DrawSatelliteBeamMarks
DrawSatelliteBeamMarks:
    addiu $sp, $sp, -0x40
    lui $t0, 0x1F80
    ori $t0, $t0, 0x4
    sw $s2, 0x20($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x8
    sw $s3, 0x24($sp)
    lui $s3, 0x1F80
    ori $s3, $s3, 0xC
    sw $fp, 0x38($sp)
    lui $fp, 0x1F80
    ori $fp, $fp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x3C($sp)
    sw $s7, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sw $t0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lh $s0, 0x2($s4)
    nop
    slti $v0, $s0, 0x5
    beq $v0, $zero, .L801B085C
     lui $s6, %hi(D_1F800002)
    lh $a3, 0xC($s4)
    nop
    subu $v0, $zero, $a3
    mult $v0, $s0
    mflo $a1
    lui $s1, 0x6666
    ori $s1, $s1, 0x6667
    mult $a1, $s1
    lh $a2, 0xE($s4)
    mfhi $v1
    subu $v0, $zero, $a2
    mult $v0, $s0
    mflo $a0
    mult $a0, $s1
    mfhi $v0
    sll $s0, $s0, 11
    mult $s0, $s1
    sra $a1, $a1, 31
    sra $v1, $v1, 1
    subu $v1, $v1, $a1
    addu $s5, $a3, $v1
    sra $a0, $a0, 31
    sra $v0, $v0, 1
    subu $v0, $v0, $a0
    addu $s7, $a2, $v0
    sra $v0, $s0, 31
    mfhi $a0
    sra $a0, $a0, 1
    jal rsin
     subu $a0, $a0, $v0
    subu $s0, $zero, $s0
    mult $s0, $s1
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    sra $v1, $v1, 12
    subu $s5, $s5, $v1
    sra $s0, $s0, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $s0
    j .L801B087C
     addiu $v0, $v0, 0x1000
.L801B085C:
    lh $v0, 0x0($s4)
    nop
    addu $v0, $v0, $s0
    slti $v0, $v0, 0x41
    beq $v0, $zero, .L801B089C
     addu $s5, $zero, $zero
    addu $s7, $zero, $zero
    ori $v0, $zero, 0x800
.L801B087C:
    lui $at, %hi(D_801C5550)
    sh $v0, %lo(D_801C5550)($at)
    lui $at, %hi(D_801C5548)
    sh $v0, %lo(D_801C5548)($at)
    lui $at, %hi(satellite_mark_matrix)
    sh $v0, %lo(satellite_mark_matrix)($at)
    j .L801B08A8
     nop
.L801B089C:
    addiu $v0, $zero, -0x1
    j .L801B0A28
     sh $v0, 0x0($s4)
.L801B08A8:
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s4, 0x4
    addu $a1, $s6, $zero
    lw $a2, 0x10($sp)
    jal RotTransPers
     addu $a3, $s2, $zero
    lw $v0, 0x0($s2)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B0A04
     addu $a0, $s3, $zero
    jal ReadGeomOffset
     addu $a1, $fp, $zero
    lui $s2, %hi(D_801C5554)
    addiu $s2, $s2, %lo(D_801C5554)
    lhu $v0, %lo(D_1F800000)($s6)
    lhu $a0, 0x0($s3)
    lhu $v1, %lo(D_1F800002)($s6)
    lhu $a1, 0x0($fp)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, %lo(D_1F800000)($s6)
    sh $v1, %lo(D_1F800002)($s6)
    lh $v1, %lo(D_1F800000)($s6)
    lhu $v0, %lo(D_1F800002)($s6)
    addu $v1, $v1, $s5
    sll $v1, $v1, 3
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $v0, $v0, $s7
    sll $v0, $v0, 3
    sw $v1, 0x0($s2)
    lui $at, %hi(D_801C5558)
    sw $v0, %lo(D_801C5558)($at)
    jal ReadGeomScreen
     addiu $s0, $s2, -0x14
    sll $v0, $v0, 3
    lui $at, %hi(D_801C555C)
    sw $v0, %lo(D_801C555C)($at)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s1, %hi(D_801C553C)
    addiu $s1, $s1, %lo(D_801C553C)
    addiu $s3, $s1, -0x8
    addu $a0, $s3, $zero
    lui $a3, %hi(satellite_packet_pointer)
    lw $a3, %lo(satellite_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a2, $zero, $zero
    sh $zero, 0x0($s1)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x4084
    lh $v1, %lo(D_1F800000)($s6)
    lui $at, %hi(satellite_packet_pointer)
    sw $v0, %lo(satellite_packet_pointer)($at)
    lhu $v0, %lo(D_1F800002)($s6)
    subu $v1, $v1, $s5
    sll $v1, $v1, 3
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $s7
    sll $v0, $v0, 3
    sw $v1, 0x0($s2)
    lui $at, %hi(D_801C5558)
    sw $v0, %lo(D_801C5558)($at)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s3, $zero
    addu $a2, $zero, $zero
    lui $a3, %hi(satellite_packet_pointer)
    lw $a3, %lo(satellite_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $v0, $zero, 0x1
    sh $v0, 0x0($s1)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x4084
    lui $at, %hi(satellite_packet_pointer)
    sw $v0, %lo(satellite_packet_pointer)($at)
.L801B0A04:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0A28
     nop
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B0A28:
    lw $ra, 0x3C($sp)
    lw $fp, 0x38($sp)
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

# @routine m_s_beam 801B0A5C StartSatelliteBeamSight
# WHAT IT DOES: Puts together the sight for one target.
# HOW: Frame 0 starts the crosshair at a fixed place in front of the camera, taken back into the world through the camera's matrix. Frame 5
#      starts the corners and the two marks, the marks at a random distance, and ends the task.
# Entry: nothing; the running task holds the target's place and, in state, when it was started. Exit: nothing.
.section .text.StartSatelliteBeamSight, "ax", @progbits
.globl StartSatelliteBeamSight
StartSatelliteBeamSight:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0CA8
     addu $s0, $v0, $s3
    lui $s2, 0x1F80
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B0B68
     ori $s2, $s2, 0x20
    lui $a0, %hi(DrawSatelliteBeamCrosshair)
    addiu $a0, $a0, %lo(DrawSatelliteBeamCrosshair)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s3
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lhu $v0, 0x0($s0)
    lhu $v1, 0x2($s0)
    lui $a1, 0x1F80
    addu $v0, $v0, $v1
    jal TransposeMatrix
     sh $v0, 0x0($s1)
    lui $a0, 0x1F80
    lui $a1, 0x1F80
    lui $v0, %hi(satellite_place)
    lhu $v0, %lo(satellite_place)($v0)
    lui $v1, %hi(D_800FAA4C)
    lhu $v1, %lo(D_800FAA4C)($v1)
    ori $a1, $a1, 0x20
    subu $v0, $v0, $v1
    sh $v0, 0x0($s2)
    lui $v0, %hi(D_801C5562)
    lhu $v0, %lo(D_801C5562)($v0)
    lui $a2, %hi(D_800FAA50)
    lhu $a2, %lo(D_800FAA50)($a2)
    lui $v1, %hi(D_801C5564)
    lhu $v1, %lo(D_801C5564)($v1)
    lui $a3, %hi(D_800FAA54)
    lhu $a3, %lo(D_800FAA54)($a3)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    lui $at, %hi(D_1F800022)
    sh $v0, %lo(D_1F800022)($at)
    lui $at, %hi(D_1F800024)
    sh $v1, %lo(D_1F800024)($at)
    jal ApplyMatrixSV
     addiu $a2, $s1, 0x4
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0xF($s1)
    swr $v0, 0xC($s1)
    swl $v1, 0x13($s1)
    swr $v1, 0x10($s1)
.L801B0B68:
    lh $s2, 0x2($s0)
    ori $v0, $zero, 0x5
    bne $s2, $v0, .L801B0C98
     nop
    lui $a0, %hi(DrawSatelliteBeamCorners)
    addiu $a0, $a0, %lo(DrawSatelliteBeamCorners)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x0($s0)
    lhu $a0, 0x2($s0)
    addu $s1, $v0, $s3
    addu $v1, $v1, $a0
    sh $v1, 0x0($s1)
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    lh $v0, 0x2($s0)
    nop
    bne $v0, $s2, .L801B0C98
     nop
    lui $a0, %hi(DrawSatelliteBeamMarks)
    addiu $a0, $a0, %lo(DrawSatelliteBeamMarks)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x0($s0)
    lhu $a0, 0x2($s0)
    addu $s1, $v0, $s3
    addu $v1, $v1, $a0
    sh $v1, 0x0($s1)
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    jal func_80042BE0
     nop
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x50
    jal func_80042BE0
     sh $v0, 0xC($s1)
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 1
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x3C
    sh $v0, 0xE($s1)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0C98:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0CA8:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_s_beam 801B0CC8 RunSatelliteBeamAiming
# WHAT IT DOES: Lets the sight find all targets, one after the other.
# HOW: Each frame puts a rectangle over the picture, between two changes of the drawing mode. Every fifth frame the next target in the bits
#      gets a sight of its own. It ends after 65 frames.
# Entry: nothing; the running task keeps the number of the next actor to look at in state. Exit: nothing.
.section .text.RunSatelliteBeamAiming, "ax", @progbits
.globl RunSatelliteBeamAiming
RunSatelliteBeamAiming:
    addiu $sp, $sp, -0x20
    ori $a1, $zero, 0x20
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    addiu $a0, $a0, 0x4088
    sll $v0, $v0, 5
    jal ChangeTexturePage
     addu $s0, $v0, $v1
    lui $v0, %hi(satellite_dark_tiles)
    addiu $v0, $v0, %lo(satellite_dark_tiles)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $a1, %hi(battle_frame_side)
    lw $a1, %lo(battle_frame_side)($a1)
    addiu $a0, $a0, 0x4088
    sll $a1, $a1, 4
    jal AddPrim
     addu $a1, $a1, $v0
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    ori $a1, $zero, 0x40
    jal ChangeTexturePage
     addiu $a0, $a0, 0x4088
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0E70
     ori $v0, $zero, 0x1
    lh $a3, 0x0($s0)
    lui $a2, %hi(satellite_targets)
    lw $a2, %lo(satellite_targets)($a2)
    sllv $v0, $v0, $a3
    slt $v0, $a2, $v0
    bne $v0, $zero, .L801B0E48
     addu $a1, $a3, $zero
    lui $v1, 0x6666
    lhu $v0, 0x2($s0)
    ori $v1, $v1, 0x6667
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    mult $a0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    bne $a0, $zero, .L801B0E48
     srav $v0, $a2, $a3
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B0DD4
     nop
.L801B0DB8:
    addiu $v0, $a1, 0x1
    addu $v1, $v0, $zero
    sh $v1, 0x0($s0)
    srav $v0, $a2, $v0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0DB8
     addu $a1, $v1, $zero
.L801B0DD4:
    lui $a0, %hi(StartSatelliteBeamSight)
    addiu $a0, $a0, %lo(StartSatelliteBeamSight)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x2($s0)
    addu $v0, $v0, $v1
    sh $a0, 0x0($v0)
    lh $a0, 0x0($s0)
    nop
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $v0, 0x4
    lhu $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($s0)
.L801B0E48:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x41
    bne $v0, $zero, .L801B0E60
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0E60:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0E70:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
