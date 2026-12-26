# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_odin1 801B4654 DrawOdinLanceCentreModel
# WHAT IT DOES: Draws the model in the middle of the summon's place, for 185 frames.
# HOW: It grows to three quarters of its size in 15 frames, stays, and goes in 60 frames.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawOdinLanceCentreModel, "ax", @progbits
.globl DrawOdinLanceCentreModel
DrawOdinLanceCentreModel:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L801B46B8
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $a0, $v0, $v1
    sll $v0, $a0, 1
    j .L801B4708
     addu $v0, $v0, $a0
.L801B46B8:
    addiu $v1, $v1, -0xF
    slti $v0, $v1, 0x6E
    bne $v0, $zero, .L801B4720
     ori $v0, $zero, 0xC00
    addiu $v1, $v1, -0x6E
    slti $v0, $v1, 0x3C
    beq $v0, $zero, .L801B4714
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 5
    sra $v1, $v1, 31
    subu $a0, $v0, $v1
    ori $v1, $zero, 0x1000
    subu $v1, $v1, $a0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
.L801B4708:
    sll $v0, $v0, 10
    j .L801B4720
     sra $v0, $v0, 12
.L801B4714:
    addiu $v0, $zero, -0x1
    j .L801B47CC
     sh $v0, 0x0($s0)
.L801B4720:
    lui $a0, %hi(odin_lance_view_matrix)
    addiu $a0, $a0, %lo(odin_lance_view_matrix)
    lui $a1, %hi(odin_lance_centre_matrix)
    addiu $a1, $a1, %lo(odin_lance_centre_matrix)
    lui $a2, %hi(odin_lance_centre_work)
    lw $a2, %lo(odin_lance_centre_work)($a2)
    lui $at, %hi(D_801F29D0)
    sh $v0, %lo(D_801F29D0)($at)
    lui $at, %hi(D_801F29C8)
    sh $v0, %lo(D_801F29C8)($at)
    jal CompMatrix
     sh $v0, 0x0($a1)
    lui $a0, %hi(odin_lance_centre_work)
    lw $a0, %lo(odin_lance_centre_work)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(odin_lance_centre_work)
    lw $a0, %lo(odin_lance_centre_work)($a0)
    jal SetTransMatrix
     nop
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(odin_lance_centre_request)
    addiu $a0, $a0, %lo(odin_lance_centre_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawOdinLanceDarkeningMesh
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B47CC
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B47CC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_odin1 801B47E0 DrawOdinLanceSkyRay
# WHAT IT DOES: Draws one ray of light out of the open sky.
# HOW: A quad, dark at one end, that gets bright in five frames and dark in five. All rays have the tilt the summon's timetable gives.
# Entry: nothing; the running task has the place, the turn (step), the size (valueC), the frame, and in its state the frame of the section it
#        began in: the ray ends with the section. Exit: the packet pointer moves on.
.section .text.DrawOdinLanceSkyRay, "ax", @progbits
.globl DrawOdinLanceSkyRay
DrawOdinLanceSkyRay:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    lui $s0, %hi(battle_packet_pointer)
    lw $s0, %lo(battle_packet_pointer)($s0)
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B484C
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v1, $v0, $v1
    sll $v0, $v1, 8
    subu $v0, $v0, $v1
    j .L801B4888
     srl $v0, $v0, 12
.L801B484C:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B4A18
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v1, $v0, $v1
    sll $v0, $v1, 8
    subu $v0, $v1, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x1
.L801B4888:
    sb $v0, 0x1C($s0)
    sb $v0, 0x14($s0)
    sb $v0, 0x1D($s0)
    sb $v0, 0x15($s0)
    sb $v0, 0x1E($s0)
    sb $v0, 0x16($s0)
    lui $a1, %hi(odin_lance_sky_ray_work)
    lw $a1, %lo(odin_lance_sky_ray_work)($a1)
    lui $v0, %hi(odin_lance_ray_tilt)
    lhu $v0, %lo(odin_lance_ray_tilt)($v0)
    addiu $a0, $s1, 0xC
    jal RotMatrixYXZ
     sh $v0, 0x10($s1)
    lui $a0, %hi(odin_lance_sky_ray_work)
    lw $a0, %lo(odin_lance_sky_ray_work)($a0)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x14($a0)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x18($a0)
    lh $v0, 0x8($s1)
    nop
    sw $v0, 0x1C($a0)
    lh $v0, 0x14($s1)
    addiu $a1, $a0, 0x20
    sw $v0, 0x28($a0)
    sw $v0, 0x24($a0)
    jal ScaleMatrix
     sw $v0, 0x20($a0)
    lui $a1, %hi(odin_lance_sky_ray_work)
    lw $a1, %lo(odin_lance_sky_ray_work)($a1)
    lui $a0, %hi(odin_lance_view_matrix)
    addiu $a0, $a0, %lo(odin_lance_view_matrix)
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(odin_lance_sky_ray_work)
    lw $a0, %lo(odin_lance_sky_ray_work)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(odin_lance_sky_ray_work)
    lw $a0, %lo(odin_lance_sky_ray_work)($a0)
    jal SetTransMatrix
     nop
    lui $a0, %hi(odin_lance_sky_ray_corners)
    addiu $a0, $a0, %lo(odin_lance_sky_ray_corners)
    addiu $a1, $a0, 0x8
    addiu $a2, $a0, 0x10
    addiu $v0, $s0, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $s0, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s0, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s0, 0x20
    lui $v1, %hi(odin_lance_sky_ray_work)
    lw $v1, %lo(odin_lance_sky_ray_work)($v1)
    addiu $a3, $a0, 0x18
    sw $v0, 0x1C($sp)
    addiu $v0, $v1, 0x34
    addiu $v1, $v1, 0x38
    sw $v0, 0x20($sp)
    jal RotAverage4
     sw $v1, 0x24($sp)
    lui $v1, %hi(odin_lance_sky_ray_work)
    lw $v1, %lo(odin_lance_sky_ray_work)($v1)
    nop
    sw $v0, 0x30($v1)
    lw $v0, 0x38($v1)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B49DC
     addu $a1, $s0, $zero
    lui $v0, 0x3A00
    sw $v0, 0xC($s0)
    sw $v0, 0x4($s0)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $v0, 0x800
    sw $v0, 0x0($s0)
    jal AddPrim
     addiu $a0, $a0, 0x4084
    addiu $v0, $s0, 0x24
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B49DC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B4A20
     nop
    lhu $v0, 0x2($s1)
    lh $v1, 0x0($s1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $v0, $v0, $v1
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L801B4A20
     nop
.L801B4A18:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B4A20:
    lw $ra, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_odin1 801B4A38 DrawOdinLanceFallRay
# WHAT IT DOES: Draws one ray of light round the falling lance.
# HOW: A triangle, bright at its point, that gets bright in five frames and dark in five.
# Entry: nothing; the running task has the place, the turn (step), the size (valueC), half the width at the far end (stepC), the frame, and in
#        its state the frame of the section it began in: the ray ends with the section. Exit: the packet pointer moves on.
.section .text.DrawOdinLanceFallRay, "ax", @progbits
.globl DrawOdinLanceFallRay
DrawOdinLanceFallRay:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    lui $s0, %hi(battle_packet_pointer)
    lw $s0, %lo(battle_packet_pointer)($s0)
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B4AA4
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v1, $v0, $v1
    sll $v0, $v1, 8
    subu $v0, $v0, $v1
    j .L801B4AE0
     sra $v0, $v0, 12
.L801B4AA4:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B4C6C
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v1, $v0, $v1
    sll $v0, $v1, 8
    subu $v0, $v1, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x1
.L801B4AE0:
    sb $v0, 0x4($s0)
    sb $v0, 0x5($s0)
    sb $v0, 0x6($s0)
    lui $a1, %hi(odin_lance_fall_ray_work)
    lw $a1, %lo(odin_lance_fall_ray_work)($a1)
    jal RotMatrixYXZ
     addiu $a0, $s1, 0xC
    lui $a0, %hi(odin_lance_fall_ray_work)
    lw $a0, %lo(odin_lance_fall_ray_work)($a0)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x14($a0)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x18($a0)
    lh $v0, 0x8($s1)
    nop
    sw $v0, 0x1C($a0)
    lh $v0, 0x14($s1)
    addiu $a1, $a0, 0x20
    sw $v0, 0x28($a0)
    sw $v0, 0x24($a0)
    jal ScaleMatrix
     sw $v0, 0x20($a0)
    lui $a1, %hi(odin_lance_fall_ray_work)
    lw $a1, %lo(odin_lance_fall_ray_work)($a1)
    lui $a0, %hi(odin_lance_view_matrix)
    addiu $a0, $a0, %lo(odin_lance_view_matrix)
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(odin_lance_fall_ray_work)
    lw $a0, %lo(odin_lance_fall_ray_work)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(odin_lance_fall_ray_work)
    lw $a0, %lo(odin_lance_fall_ray_work)($a0)
    jal SetTransMatrix
     nop
    lui $v1, %hi(D_801F2A14)
    addiu $v1, $v1, %lo(D_801F2A14)
    addiu $a0, $v1, -0xC
    addiu $a1, $v1, -0x4
    lhu $v0, 0x16($s1)
    addiu $a2, $v1, 0x4
    subu $v0, $zero, $v0
    sh $v0, 0x0($v1)
    lhu $a3, 0x16($s1)
    lui $v1, %hi(odin_lance_fall_ray_work)
    lw $v1, %lo(odin_lance_fall_ray_work)($v1)
    addiu $v0, $s0, 0x10
    sw $v0, 0x10($sp)
    addiu $v0, $s0, 0x18
    sw $v0, 0x14($sp)
    addiu $v0, $v1, 0x34
    addiu $v1, $v1, 0x38
    lui $at, %hi(D_801F2A1C)
    sh $a3, %lo(D_801F2A1C)($at)
    addiu $a3, $s0, 0x8
    sw $v0, 0x18($sp)
    jal RotTransPers3
     sw $v1, 0x1C($sp)
    lui $v1, %hi(odin_lance_fall_ray_work)
    lw $v1, %lo(odin_lance_fall_ray_work)($v1)
    nop
    sw $v0, 0x30($v1)
    lw $v0, 0x38($v1)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B4C30
     addu $a1, $s0, $zero
    ori $v0, $zero, 0x32
    sb $v0, 0x7($s0)
    lui $v0, 0x3200
    sw $v0, 0xC($s0)
    sw $v0, 0x14($s0)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $v0, 0x600
    sw $v0, 0x0($s0)
    jal AddPrim
     addiu $a0, $a0, 0x4084
    addiu $v0, $s0, 0x1C
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B4C30:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B4C74
     nop
    lhu $v0, 0x2($s1)
    lh $v1, 0x0($s1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $v0, $v0, $v1
    slti $v0, $v0, 0x19
    bne $v0, $zero, .L801B4C74
     nop
.L801B4C6C:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B4C74:
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_odin1 801B4DBC FlashOdinLanceLightning
# WHAT IT DOES: A task that lets lightning light up the whole view at the frames of a table.
# HOW: Each flash is a clear tile behind everything, bright in its first frame, half as bright in its second.
# Entry: nothing; the running task counts the frames, and its state is the next flash. Exit: nothing.
.section .text.FlashOdinLanceLightning, "ax", @progbits
.globl FlashOdinLanceLightning
FlashOdinLanceLightning:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x0($s0)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(odin_lance_lightning_times)
    addiu $at, $at, %lo(odin_lance_lightning_times)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L801B4E24
     nop
    lui $v0, %hi(odin_lance_lightning_brightness)
    lw $v0, %lo(odin_lance_lightning_brightness)($v0)
    nop
    bne $v0, $zero, .L801B4E5C
     addiu $v0, $zero, -0x1
    j .L801B4F1C
     sh $v0, 0x0($s0)
.L801B4E24:
    lh $v0, 0x2($s0)
    nop
    bne $v0, $v1, .L801B4E48
     ori $v1, $zero, 0xFFFF
    lhu $v0, 0x0($s0)
    lui $at, %hi(odin_lance_lightning_brightness)
    sw $v1, %lo(odin_lance_lightning_brightness)($at)
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($s0)
.L801B4E48:
    lui $v0, %hi(odin_lance_lightning_brightness)
    lw $v0, %lo(odin_lance_lightning_brightness)($v0)
    nop
    beq $v0, $zero, .L801B4EF8
     nop
.L801B4E5C:
    lui $a2, %hi(odin_lance_lightning_tiles)
    addiu $a2, $a2, %lo(odin_lance_lightning_tiles)
    lui $v0, %hi(odin_lance_lightning_brightness)
    lw $v0, %lo(odin_lance_lightning_brightness)($v0)
    lui $a0, %hi(odin_lance_lightning_side)
    lw $a0, %lo(odin_lance_lightning_side)($a0)
    srl $v0, $v0, 8
    sll $a0, $a0, 4
    addu $v1, $a0, $a2
    sb $v0, 0x6($v1)
    sb $v0, 0x5($v1)
    lui $at, %hi(D_801F2A44)
    addiu $at, $at, %lo(D_801F2A44)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    lui $a1, %hi(odin_lance_lightning_side)
    lw $a1, %lo(odin_lance_lightning_side)($a1)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    sll $a1, $a1, 4
    addiu $a0, $a0, 0x4084
    jal AddPrim
     addu $a1, $a1, $a2
    lui $v0, %hi(odin_lance_lightning_side)
    lw $v0, %lo(odin_lance_lightning_side)($v0)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(odin_lance_lightning_side)
    sw $v0, %lo(odin_lance_lightning_side)($at)
    lui $v0, %hi(odin_lance_lightning_brightness)
    lw $v0, %lo(odin_lance_lightning_brightness)($v0)
    addiu $v1, $zero, -0x8000
    addu $v0, $v0, $v1
    lui $at, %hi(odin_lance_lightning_brightness)
    sw $v0, %lo(odin_lance_lightning_brightness)($at)
    bgez $v0, .L801B4EF8
     nop
    lui $at, %hi(odin_lance_lightning_brightness)
    sw $zero, %lo(odin_lance_lightning_brightness)($at)
.L801B4EF8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B4F1C
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B4F1C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_odin1 801B4F30 LightOdinLanceStage
# WHAT IT DOES: A task that brings the stage from the dark through white back to its own colours, for 65 frames.
# HOW: One number goes from dark (above 0) to white (below 0) in 15 frames, stays for ten, and goes to 0 in 40.
# Entry: nothing; the running task counts the frames. Exit: the stage's colour and how far it goes to it.
.section .text.LightOdinLanceStage, "ax", @progbits
.globl LightOdinLanceStage
LightOdinLanceStage:
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B5080
     addu $a1, $v0, $v1
    lh $v1, 0x2($a1)
    nop
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L801B4FA4
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v1, $v0, $v1
    sll $v0, $v1, 9
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    j .L801B5004
     addiu $v1, $v0, 0xFF0
.L801B4FA4:
    addiu $v1, $v1, -0xF
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B4FBC
     addiu $v1, $v1, -0xA
    j .L801B5004
     addiu $v1, $zero, -0x1000
.L801B4FBC:
    slti $v0, $v1, 0x28
    bne $v0, $zero, .L801B4FDC
     lui $v0, 0x6666
    addiu $v0, $zero, -0x1
    lui $at, %hi(stage_fade_level)
    sh $zero, %lo(stage_fade_level)($at)
    j .L801B5080
     sh $v0, 0x0($a1)
.L801B4FDC:
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 4
    subu $v1, $v0, $v1
    sll $v0, $v1, 12
    sra $v0, $v0, 12
    addiu $v1, $v0, -0x1000
.L801B5004:
    blez $v1, .L801B5034
     ori $v0, $zero, 0x10
    lui $at, %hi(stage_colour_red)
    sb $v0, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_green)
    sb $v0, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_fade_level)
    sh $v1, %lo(stage_fade_level)($at)
    j .L801B505C
     nop
.L801B5034:
    ori $v0, $zero, 0xFF
    lui $at, %hi(stage_colour_red)
    sb $v0, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_green)
    sb $v0, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $v0, %lo(stage_colour_blue)($at)
    subu $v0, $zero, $v1
    lui $at, %hi(stage_fade_level)
    sh $v0, %lo(stage_fade_level)($at)
.L801B505C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B5080
     nop
    lhu $v0, 0x2($a1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($a1)
.L801B5080:
    jr $ra
     nop
