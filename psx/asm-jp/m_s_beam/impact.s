# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_s_beam 801B0E84 DrawSatelliteBeamColumn
# WHAT IT DOES: Draws the column of light that hits a place.
# HOW: A model that stands upright and is turned about that axis to the camera, then moved along the line of sight by the task's own
#      amount. It has its full width for 10 frames, gets thinner for 5 and ends.
# Entry: nothing; the running task holds the place, the turn in step and, in valueD, how far it moves to the camera. Exit: the packet pointer
#      moves on.
.section .text.DrawSatelliteBeamColumn, "ax", @progbits
.globl DrawSatelliteBeamColumn
DrawSatelliteBeamColumn:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B0EEC
     lui $s0, %hi(D_1F80001C)
    ori $v0, $zero, 0x800
    lui $at, %hi(D_1F800028)
    sw $v0, %lo(D_1F800028)($at)
    sw $v0, 0x0($s2)
    lui $at, %hi(D_1F800024)
    sw $v0, %lo(D_1F800024)($at)
    j .L801B0F4C
     addiu $a0, $s1, 0xC
.L801B0EEC:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B0F3C
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 11
    subu $v1, $zero, $v1
    mult $v1, $v0
    ori $v0, $zero, 0x800
    sra $v1, $v1, 31
    lui $at, %hi(D_1F800024)
    sw $v0, %lo(D_1F800024)($at)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x800
    lui $at, %hi(D_1F800028)
    sw $v0, %lo(D_1F800028)($at)
    j .L801B0F48
     sw $v0, 0x0($s2)
.L801B0F3C:
    addiu $v0, $zero, -0x1
    j .L801B1068
     sh $v0, 0x0($s1)
.L801B0F48:
    addiu $a0, $s1, 0xC
.L801B0F4C:
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    lh $v0, 0x4($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, %lo(D_1F800014)($s0)
    lh $v0, 0x6($s1)
    addu $a1, $s0, $zero
    sw $v0, %lo(D_1F800018)($s0)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, %lo(D_1F80001C)($s0)
    jal OrthonormalizeFromSecondColumn
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal ScaleMatrix
     addu $a1, $s2, $zero
    ori $a0, $s0, 0x14
    jal func_80039EC4
     addu $a1, $s2, $zero
    lh $v1, 0x18($s1)
    lw $v0, 0x0($s2)
    nop
    mult $v1, $v0
    lw $v1, %lo(D_1F800014)($s0)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sw $v1, %lo(D_1F800014)($s0)
    lh $v1, 0x18($s1)
    lw $v0, 0x4($s2)
    nop
    mult $v1, $v0
    lw $v1, %lo(D_1F800018)($s0)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sw $v1, %lo(D_1F800018)($s0)
    lh $v1, 0x18($s1)
    lw $v0, 0x8($s2)
    nop
    mult $v1, $v0
    addu $a0, $s0, $zero
    lw $v1, %lo(D_1F80001C)($s0)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    jal SetRotMatrix
     sw $v1, %lo(D_1F80001C)($s0)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(satellite_column_request)
    addiu $a0, $a0, %lo(satellite_column_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(satellite_packet_pointer)
    lw $a3, %lo(satellite_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(satellite_packet_pointer)
    sw $v0, %lo(satellite_packet_pointer)($at)
    bne $v1, $zero, .L801B1068
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B1068:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_s_beam 801B1084 DrawSatelliteBeamBlast
# WHAT IT DOES: Draws the blast where the column hits the ground.
# HOW: Two models that grow for 20 frames and get darker after the fifth, then a third one twice as large with a turn of its own.
# Entry: nothing; the running task holds the place and the turn in step. Exit: the packet pointer moves on.
.section .text.DrawSatelliteBeamBlast, "ax", @progbits
.globl DrawSatelliteBeamBlast
DrawSatelliteBeamBlast:
    addiu $sp, $sp, -0x30
    sw $s4, 0x20($sp)
    lui $s4, 0x1F80
    ori $s4, $s4, 0x20
    sw $s5, 0x24($sp)
    lui $s5, 0x1F80
    ori $s5, $s5, 0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B10F0
     lui $s3, %hi(D_1F80001C)
    lui $at, %hi(D_801C55A2)
    sh $zero, %lo(D_801C55A2)($at)
    j .L801B113C
     lui $v0, 0x6666
.L801B10F0:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L801B1130
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    lui $at, %hi(D_801C55A2)
    sh $v0, %lo(D_801C55A2)($at)
    j .L801B113C
     lui $v0, 0x6666
.L801B1130:
    addiu $v0, $zero, -0x1
    j .L801B12DC
     sh $v0, 0x0($s2)
.L801B113C:
    lh $v1, 0x2($s2)
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    addiu $a0, $s2, 0xC
    addu $a1, $s3, $zero
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sw $v0, 0x8($s4)
    sw $v0, 0x4($s4)
    jal RotMatrixYXZ
     sw $v0, 0x0($s4)
    lh $v0, 0x4($s2)
    nop
    sw $v0, %lo(D_1F800014)($s3)
    lh $v0, 0x6($s2)
    addu $a0, $s3, $zero
    sw $v0, %lo(D_1F800018)($s3)
    lh $v0, 0x8($s2)
    addu $a1, $s4, $zero
    jal ScaleMatrix
     sw $v0, %lo(D_1F80001C)($s3)
    lui $s1, %hi(battle_camera_matrix)
    addiu $s1, $s1, %lo(battle_camera_matrix)
    addu $a0, $s1, $zero
    addu $a1, $s3, $zero
    jal CompMatrix
     addu $a2, $s5, $zero
    jal SetRotMatrix
     addu $a0, $s5, $zero
    jal SetTransMatrix
     addu $a0, $s5, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $s0, %hi(satellite_blast_request)
    addiu $s0, $s0, %lo(satellite_blast_request)
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(satellite_packet_pointer)
    lw $a3, %lo(satellite_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(satellite_blast_first_mesh)
    addiu $v0, $v0, %lo(satellite_blast_first_mesh)
    sw $v0, 0x0($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(satellite_blast_second_mesh)
    addiu $v0, $v0, %lo(satellite_blast_second_mesh)
    lui $at, %hi(satellite_packet_pointer)
    sw $a3, %lo(satellite_packet_pointer)($at)
    sw $v0, 0x0($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $a0, %hi(satellite_blast_turn)
    addiu $a0, $a0, %lo(satellite_blast_turn)
    lui $at, %hi(satellite_packet_pointer)
    sw $v0, %lo(satellite_packet_pointer)($at)
    jal RotMatrixYXZ
     addu $a1, $s3, $zero
    addu $a0, $s3, $zero
    lw $v0, 0x0($s4)
    addu $a1, $s4, $zero
    sll $v0, $v0, 1
    sw $v0, 0x8($a1)
    sw $v0, 0x4($a1)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
    addu $a0, $s1, $zero
    addu $a1, $s3, $zero
    jal CompMatrix
     addu $a2, $s5, $zero
    jal SetRotMatrix
     addu $a0, $s5, $zero
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(satellite_packet_pointer)
    lw $a3, %lo(satellite_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(satellite_blast_turning_mesh)
    addiu $v0, $v0, %lo(satellite_blast_turning_mesh)
    sw $v0, 0x0($a0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(satellite_packet_pointer)
    sw $v0, %lo(satellite_packet_pointer)($at)
    bne $v1, $zero, .L801B12DC
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B12DC:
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

# @routine m_s_beam 801B1304 DrawSatelliteBeamRing
# WHAT IT DOES: Draws one ring of the pile that rises over the place that was hit.
# HOW: A model that gets darker for 3 frames and ends.
# Entry: nothing; the running task holds the place and the size in stepC. Exit: the packet pointer moves on.
.section .text.DrawSatelliteBeamRing, "ax", @progbits
.globl DrawSatelliteBeamRing
DrawSatelliteBeamRing:
    addiu $sp, $sp, -0x20
    lui $a0, 0x5555
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    ori $a0, $a0, 0x5556
    sll $v1, $v1, 12
    mult $v1, $a0
    lui $s0, %hi(D_801C55BA)
    addiu $s0, $s0, %lo(D_801C55BA)
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x0($s0)
    lhu $v0, 0x16($s1)
    lui $a1, %hi(satellite_ring_matrix)
    addiu $a1, $a1, %lo(satellite_ring_matrix)
    lui $at, %hi(D_801C55D0)
    sh $v0, %lo(D_801C55D0)($at)
    lui $at, %hi(D_801C55C8)
    sh $v0, %lo(D_801C55C8)($at)
    sh $v0, 0x0($a1)
    lh $v0, 0x4($s1)
    nop
    lui $at, %hi(D_801C55D4)
    sw $v0, %lo(D_801C55D4)($at)
    lh $v0, 0x6($s1)
    nop
    lui $at, %hi(D_801C55D8)
    sw $v0, %lo(D_801C55D8)($at)
    lh $v0, 0x8($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $at, %hi(D_801C55DC)
    sw $v0, %lo(D_801C55DC)($at)
    jal CompMatrix
     lui $a2, 0x1F80
    jal SetRotMatrix
     lui $a0, 0x1F80
    jal SetTransMatrix
     lui $a0, 0x1F80
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addiu $a0, $s0, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(satellite_packet_pointer)
    lw $a3, %lo(satellite_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(satellite_packet_pointer)
    sw $v0, %lo(satellite_packet_pointer)($at)
    bne $v1, $zero, .L801B1434
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L801B1434
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1434:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_s_beam 801B144C StartSatelliteBeamRings
# WHAT IT DOES: Starts the rings, each higher and larger than the one before.
# HOW: One ring in each of 13 frames, 100 up each time. The last two begin a frame or two later in their own course, so that they are darker.
# Entry: nothing; the running task holds the place. Exit: nothing.
.section .text.StartSatelliteBeamRings, "ax", @progbits
.globl StartSatelliteBeamRings
StartSatelliteBeamRings:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1538
     addu $s0, $v0, $s1
    lui $a0, %hi(DrawSatelliteBeamRing)
    addiu $a0, $a0, %lo(DrawSatelliteBeamRing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lui $a0, 0x4EC4
    lh $v0, 0x2($s0)
    ori $a0, $a0, 0xEC4F
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 10
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x400
    sh $v0, 0x16($a2)
    lh $v0, 0x2($s0)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0xB
    bne $v0, $zero, .L801B1508
     addiu $v0, $v1, -0xA
    sh $v0, 0x2($a2)
.L801B1508:
    lhu $v1, 0x6($s0)
    lhu $v0, 0x2($s0)
    addiu $v1, $v1, -0x64
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xD
    bne $v0, $zero, .L801B1538
     sh $v1, 0x6($s0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B1538:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_s_beam 801B1550 DrawSatelliteBeamSplinter
# WHAT IT DOES: Draws one splinter that is thrown out and moves it on.
# HOW: A sprite that turns about two axes, solid for 10 frames, then half clear and darker for 5. Each frame takes a sixteenth of its speed away
#      and lets it fall faster.
# Entry: nothing; the running task holds the place, the step and, in stepC and valueD, how fast it turns. Exit: the packet pointer moves on.
.section .text.DrawSatelliteBeamSplinter, "ax", @progbits
.globl DrawSatelliteBeamSplinter
DrawSatelliteBeamSplinter:
    addiu $sp, $sp, -0x20
    lui $a0, 0x1F80
    ori $a0, $a0, 0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B15AC
     lui $s1, %hi(D_1F80001C)
    lui $v0, 0x2C80
    ori $v0, $v0, 0x8080
    lui $at, %hi(D_801C55E4)
    sw $v0, %lo(D_801C55E4)($at)
    j .L801B1618
     nop
.L801B15AC:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B160C
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    subu $v1, $zero, $v1
    mult $v1, $v0
    ori $v0, $zero, 0x2E
    sra $v1, $v1, 31
    lui $at, %hi(D_801C55E7)
    sb $v0, %lo(D_801C55E7)($at)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x80
    lui $at, %hi(D_801C55E6)
    sb $v0, %lo(D_801C55E6)($at)
    lui $at, %hi(D_801C55E5)
    sb $v0, %lo(D_801C55E5)($at)
    lui $at, %hi(D_801C55E4)
    sb $v0, %lo(D_801C55E4)($at)
    j .L801B1618
     nop
.L801B160C:
    addiu $v0, $zero, -0x1
    j .L801B1748
     sh $v0, 0x0($s0)
.L801B1618:
    lhu $v1, 0x2($s0)
    lhu $v0, 0x16($s0)
    nop
    mult $v1, $v0
    mflo $v0
    sh $v0, 0x0($a0)
    lhu $v1, 0x2($s0)
    lhu $v0, 0x18($s0)
    nop
    mult $v1, $v0
    addu $a1, $s1, $zero
    sh $zero, 0x4($a0)
    mflo $v0
    jal RotMatrixYXZ
     sh $v0, 0x2($a0)
    lh $v0, 0x4($s0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, %lo(D_1F800014)($s1)
    lh $v0, 0x6($s0)
    addu $a1, $s1, $zero
    sw $v0, %lo(D_1F800018)($s1)
    lh $v0, 0x8($s0)
    addu $a2, $s1, $zero
    jal CompMatrix
     sw $v0, %lo(D_1F80001C)($s1)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $a0, %hi(satellite_splinter_request)
    addiu $a0, $a0, %lo(satellite_splinter_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(satellite_packet_pointer)
    lw $a3, %lo(satellite_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(satellite_packet_pointer)
    sw $v0, %lo(satellite_packet_pointer)($at)
    bne $v1, $zero, .L801B1748
     nop
    lhu $v0, 0x2($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    lhu $v0, 0x4($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0x10($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s0)
    lhu $v0, 0x8($s0)
    lh $a0, 0xC($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    sll $v0, $a0, 4
    subu $v0, $v0, $a0
    lh $v1, 0xE($s0)
    sra $v0, $v0, 4
    sh $v0, 0xC($s0)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sra $v0, $v0, 4
    lh $v1, 0x10($s0)
    addiu $v0, $v0, 0x3C
    sh $v0, 0xE($s0)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sra $v0, $v0, 4
    sh $v0, 0x10($s0)
.L801B1748:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_s_beam 801B1760 DrawSatelliteBeamGroundGlow
# WHAT IT DOES: Draws the glow that spreads over the ground from the place that was hit.
# HOW: A model that gets eight times as wide in 10 frames while its fade value goes from 128 towards 0. It goes into the farthest list, so that all
#      else is drawn over it.
# Entry: nothing; the running task holds the place and the size in stepC. Exit: the packet pointer moves on.
.section .text.DrawSatelliteBeamGroundGlow, "ax", @progbits
.globl DrawSatelliteBeamGroundGlow
DrawSatelliteBeamGroundGlow:
    addiu $sp, $sp, -0x20
    lui $a0, 0x6666
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    ori $a0, $a0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $a0
    lui $s0, %hi(D_801C55F6)
    addiu $s0, $s0, %lo(D_801C55F6)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $a0, $v0, $v1
    sll $v0, $a0, 7
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x80
    sh $v0, 0x0($s0)
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 9
    sra $v0, $v0, 12
    lh $v1, 0x16($s1)
    addiu $a0, $v0, 0x200
    mult $v1, $a0
    lui $a1, %hi(satellite_glow_matrix)
    addiu $a1, $a1, %lo(satellite_glow_matrix)
    lui $a2, %hi(satellite_glow_work)
    lw $a2, %lo(satellite_glow_work)($a2)
    mflo $v0
    srl $v0, $v0, 12
    lui $at, %hi(D_801C560C)
    sh $v0, %lo(D_801C560C)($at)
    lui $at, %hi(D_801C5604)
    sh $v0, %lo(D_801C5604)($at)
    sh $v0, 0x0($a1)
    lh $v0, 0x4($s1)
    lui $at, %hi(D_801C5614)
    sw $zero, %lo(D_801C5614)($at)
    lui $at, %hi(D_801C5610)
    sw $v0, %lo(D_801C5610)($at)
    lh $v0, 0x8($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $at, %hi(D_801C5618)
    sw $v0, %lo(D_801C5618)($at)
    jal CompMatrix
     nop
    lui $a0, %hi(satellite_glow_work)
    lw $a0, %lo(satellite_glow_work)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(satellite_glow_work)
    lw $a0, %lo(satellite_glow_work)($a0)
    jal SetTransMatrix
     nop
    addiu $a0, $s0, -0xA
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(satellite_packet_pointer)
    lw $a3, %lo(satellite_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x406C
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(satellite_packet_pointer)
    sw $v0, %lo(satellite_packet_pointer)($at)
    bne $v1, $zero, .L801B18C0
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B18C0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B18C0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_s_beam 801B18D8 RunSatelliteBeamImpact
# WHAT IT DOES: Runs what happens at one place that is hit.
# HOW: Frame 0 starts the column on the ground. Frame 1 starts the blast, the rings, 15 splinters thrown up at random angles and the glow on the
#      ground, shows the hit if a target stands there, and ends the task.
# Entry: nothing; the running task holds the place and, in valueC, the target's number or -1. Exit: nothing.
.section .text.RunSatelliteBeamImpact, "ax", @progbits
.globl RunSatelliteBeamImpact
RunSatelliteBeamImpact:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x30
    sw $s3, 0x1C($sp)
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1B7C
     addu $s2, $v0, $s3
    lui $s4, 0x1F80
    ori $s4, $s4, 0x8
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B198C
     lui $s1, %hi(D_1F800000)
    lui $a0, %hi(DrawSatelliteBeamColumn)
    addiu $a0, $a0, %lo(DrawSatelliteBeamColumn)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s3
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    lui $v1, %hi(satellite_column_lean)
    lhu $v1, %lo(satellite_column_lean)($v1)
    addiu $v0, $zero, -0x3E8
    sh $zero, 0x6($s0)
    sh $zero, 0xE($s0)
    sh $zero, 0x10($s0)
    sh $v0, 0x18($s0)
    sh $v1, 0xC($s0)
.L801B198C:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B1B6C
     nop
    lui $a0, %hi(DrawSatelliteBeamBlast)
    addiu $a0, $a0, %lo(DrawSatelliteBeamBlast)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s3
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    lui $a0, %hi(StartSatelliteBeamRings)
    addiu $a0, $a0, %lo(StartSatelliteBeamRings)
    sh $zero, 0xC($s0)
    sh $zero, 0xE($s0)
    jal StartEffectTask
     sh $zero, 0x10($s0)
    sll $v0, $v0, 5
    addu $s0, $v0, $s3
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    addu $s3, $zero, $zero
.L801B1A18:
    lui $a0, %hi(DrawSatelliteBeamSplinter)
    addiu $a0, $a0, %lo(DrawSatelliteBeamSplinter)
    jal StartEffectTask
     addiu $s3, $s3, 0x1
    sll $v0, $v0, 5
    lui $s5, %hi(effect_tasks)
    addiu $s5, $s5, %lo(effect_tasks)
    addu $s0, $v0, $s5
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042BE0
     sh $zero, %lo(D_1F800000)($s1)
    andi $v0, $v0, 0xFFF
    jal func_80042BE0
     sh $v0, %lo(D_1F800002)($s1)
    addu $a0, $s1, $zero
    addu $a1, $s4, $zero
    andi $v0, $v0, 0x1FF
    addiu $v0, $v0, 0x200
    subu $v0, $zero, $v0
    jal RotMatrixYXZ
     sh $v0, %lo(D_1F800004)($s1)
    jal func_80042BE0
     nop
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    mult $v0, $v1
    addu $a0, $s4, $zero
    addu $a1, $s1, $zero
    sra $a2, $v0, 31
    sh $zero, %lo(D_1F800002)($s1)
    sh $zero, %lo(D_1F800004)($s1)
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $a2
    sll $a2, $v1, 2
    addu $a2, $a2, $v1
    sll $v1, $a2, 4
    subu $v1, $v1, $a2
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1F4
    addiu $a2, $s0, 0xC
    jal ApplyMatrixSV
     sh $v0, %lo(D_1F800000)($s1)
    jal func_80042BE0
     nop
    andi $v0, $v0, 0x3F
    jal func_80042BE0
     sh $v0, 0x16($s0)
    andi $v0, $v0, 0x3F
    sh $v0, 0x18($s0)
    slti $v0, $s3, 0xF
    bne $v0, $zero, .L801B1A18
     nop
    lui $a0, %hi(DrawSatelliteBeamGroundGlow)
    addiu $a0, $a0, %lo(DrawSatelliteBeamGroundGlow)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s5
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    ori $v0, $zero, 0x2000
    sh $v0, 0x16($s0)
    lh $a0, 0x14($s2)
    addiu $v0, $zero, -0x1
    beq $a0, $v0, .L801B1B68
     addiu $v0, $zero, -0x1
    jal ShowTargetHit
     nop
    addiu $v0, $zero, -0x1
.L801B1B68:
    sh $v0, 0x0($s2)
.L801B1B6C:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B1B7C:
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

# @routine m_s_beam 801B1BA4 DrawSatelliteBeamStray
# WHAT IT DOES: Draws the thin column of a shot beside the targets.
# HOW: Like the column that hits, but a quarter as wide; it has its full width for 5 frames, gets thinner for 5 and ends.
# Entry: nothing; the running task holds the place, the turn in step and, in valueD, how far it moves to the camera. Exit: the packet pointer
#      moves on.
.section .text.DrawSatelliteBeamStray, "ax", @progbits
.globl DrawSatelliteBeamStray
DrawSatelliteBeamStray:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B1C10
     lui $s0, %hi(D_1F80001C)
    ori $v0, $zero, 0x200
    lui $at, %hi(D_1F800028)
    sw $v0, %lo(D_1F800028)($at)
    sw $v0, 0x0($s2)
    ori $v0, $zero, 0x800
    lui $at, %hi(D_1F800024)
    sw $v0, %lo(D_1F800024)($at)
    j .L801B1C70
     addiu $a0, $s1, 0xC
.L801B1C10:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B1C60
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 9
    subu $v1, $zero, $v1
    mult $v1, $v0
    ori $v0, $zero, 0x800
    sra $v1, $v1, 31
    lui $at, %hi(D_1F800024)
    sw $v0, %lo(D_1F800024)($at)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x200
    lui $at, %hi(D_1F800028)
    sw $v0, %lo(D_1F800028)($at)
    j .L801B1C6C
     sw $v0, 0x0($s2)
.L801B1C60:
    addiu $v0, $zero, -0x1
    j .L801B1D8C
     sh $v0, 0x0($s1)
.L801B1C6C:
    addiu $a0, $s1, 0xC
.L801B1C70:
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    lh $v0, 0x4($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, %lo(D_1F800014)($s0)
    lh $v0, 0x6($s1)
    addu $a1, $s0, $zero
    sw $v0, %lo(D_1F800018)($s0)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, %lo(D_1F80001C)($s0)
    jal OrthonormalizeFromSecondColumn
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal ScaleMatrix
     addu $a1, $s2, $zero
    ori $a0, $s0, 0x14
    jal func_80039EC4
     addu $a1, $s2, $zero
    lh $v1, 0x18($s1)
    lw $v0, 0x0($s2)
    nop
    mult $v1, $v0
    lw $v1, %lo(D_1F800014)($s0)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sw $v1, %lo(D_1F800014)($s0)
    lh $v1, 0x18($s1)
    lw $v0, 0x4($s2)
    nop
    mult $v1, $v0
    lw $v1, %lo(D_1F800018)($s0)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sw $v1, %lo(D_1F800018)($s0)
    lh $v1, 0x18($s1)
    lw $v0, 0x8($s2)
    nop
    mult $v1, $v0
    addu $a0, $s0, $zero
    lw $v1, %lo(D_1F80001C)($s0)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    jal SetRotMatrix
     sw $v1, %lo(D_1F80001C)($s0)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(satellite_thin_column_request)
    addiu $a0, $a0, %lo(satellite_thin_column_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(satellite_packet_pointer)
    lw $a3, %lo(satellite_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(satellite_packet_pointer)
    sw $v0, %lo(satellite_packet_pointer)($at)
    bne $v1, $zero, .L801B1D8C
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B1D8C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_s_beam 801B1DA8 StartSatelliteBeamStrays
# WHAT IT DOES: Lets thin columns come down at random places round the targets.
# HOW: Every third frame starts one with a small glow on the ground under it. It ends after 33 frames.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.StartSatelliteBeamStrays, "ax", @progbits
.globl StartSatelliteBeamStrays
StartSatelliteBeamStrays:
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
    bne $v1, $zero, .L801B1F58
     addu $s2, $v0, $s3
    lui $v1, 0x5555
    lhu $v0, 0x2($s2)
    ori $v1, $v1, 0x5556
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    mult $a0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    bne $a0, $zero, .L801B1F30
     nop
    lui $a0, %hi(DrawSatelliteBeamStray)
    addiu $a0, $a0, %lo(DrawSatelliteBeamStray)
    jal StartEffectTask
     lui $s1, 0x576
    sll $s0, $v0, 5
    jal func_80042BE0
     addu $s0, $s0, $s3
    ori $s1, $s1, 0x19F1
    mult $v0, $s1
    lui $a1, %hi(satellite_targets_middle)
    lhu $a1, %lo(satellite_targets_middle)($a1)
    sra $v1, $v0, 31
    sh $zero, 0x6($s0)
    addiu $a1, $a1, -0xBB8
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s0)
    mult $v0, $s1
    lui $a0, %hi(DrawSatelliteBeamGroundGlow)
    addiu $a0, $a0, %lo(DrawSatelliteBeamGroundGlow)
    lui $a2, %hi(D_801C5634)
    lhu $a2, %lo(D_801C5634)($a2)
    lui $a1, %hi(satellite_column_lean)
    lhu $a1, %lo(satellite_column_lean)($a1)
    addiu $v1, $zero, -0x12C
    sh $v1, 0x18($s0)
    sra $v1, $v0, 31
    sh $zero, 0xE($s0)
    sh $zero, 0x10($s0)
    addiu $a2, $a2, -0xBB8
    sh $a1, 0xC($s0)
    mfhi $a1
    sra $a1, $a1, 7
    subu $a1, $a1, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    jal StartEffectTask
     sh $a2, 0x8($s0)
    sll $v0, $v0, 5
    addu $v0, $v0, $s3
    lwl $v1, 0x7($s0)
    lwr $v1, 0x4($s0)
    lwl $a0, 0xB($s0)
    lwr $a0, 0x8($s0)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    ori $v1, $zero, 0x800
    sh $v1, 0x16($v0)
.L801B1F30:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x21
    bne $v0, $zero, .L801B1F58
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1F58:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_s_beam 801B1F78 StartSatelliteBeamImpact
# WHAT IT DOES: Starts one hit of the beam, at an actor or beside the targets.
# HOW: If the actor is a target, the place is under its middle. If not, it is a random place round the targets, and nobody is hit.
# Entry: an actor's number. Exit: nothing.
.section .text.StartSatelliteBeamImpact, "ax", @progbits
.globl StartSatelliteBeamImpact
StartSatelliteBeamImpact:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    lui $a0, %hi(RunSatelliteBeamImpact)
    addiu $a0, $a0, %lo(RunSatelliteBeamImpact)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    lui $a0, %hi(effect_tasks)
    addiu $a0, $a0, %lo(effect_tasks)
    lui $v1, %hi(satellite_targets)
    lw $v1, %lo(satellite_targets)($v1)
    nop
    srav $v1, $v1, $s1
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B201C
     addu $s2, $v0, $a0
    addu $a0, $s1, $zero
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $s1
    sll $s0, $s0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s2, 0x4
    sh $zero, 0x6($s2)
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    sh $s1, 0x14($s2)
    j .L801B20D0
     sh $v0, 0x18($s2)
.L801B201C:
    jal func_80042BE0
     lui $s0, 0x576
    ori $s0, $s0, 0x19F1
    mult $v0, $s0
    lui $a1, %hi(satellite_targets_middle)
    lhu $a1, %lo(satellite_targets_middle)($a1)
    sra $v1, $v0, 31
    sh $zero, 0x6($s2)
    addiu $a1, $a1, -0xBB8
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s2)
    mult $v0, $s0
    lui $a1, %hi(D_801C5634)
    lhu $a1, %lo(D_801C5634)($a1)
    ori $v1, $zero, 0x3E8
    sh $v1, 0x18($s2)
    addiu $v1, $zero, -0x1
    sh $v1, 0x14($s2)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0xBB8
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    sh $a1, 0x8($s2)
.L801B20D0:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
