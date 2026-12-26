# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_fullcare 801B0044 TakeFullCureLight
# WHAT IT DOES: Takes a free light and gives it its routine.
# HOW: Goes through the list from its start.
# Entry: the routine that draws and moves it. Exit: the light, or 0 when all are in use.
.section .text.TakeFullCureLight, "ax", @progbits
.globl TakeFullCureLight
TakeFullCureLight:
    addu $a2, $zero, $zero
    lui $a3, %hi(full_cure_lights)
    addiu $a3, $a3, %lo(full_cure_lights)
    addu $a1, $zero, $zero
    lui $v1, %hi(full_cure_light_routines)
    addiu $v1, $v1, %lo(full_cure_light_routines)
.L801B005C:
    lw $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L801B0098
     addu $v0, $a3, $zero
    sw $a0, 0x0($v1)
    lui $at, %hi(full_cure_lights)
    addiu $at, $at, %lo(full_cure_lights)
    addu $at, $at, $a1
    sh $zero, 0x0($at)
    lui $at, %hi(D_801E4B9A)
    addiu $at, $at, %lo(D_801E4B9A)
    addu $at, $at, $a1
    sh $zero, 0x0($at)
    j .L801B00B4
     nop
.L801B0098:
    addiu $a3, $a3, 0x1C
    addiu $a1, $a1, 0x1C
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0xC8
    bne $v0, $zero, .L801B005C
     addiu $v1, $v1, 0x4
    addu $v0, $zero, $zero
.L801B00B4:
    jr $ra
     nop

# @routine m_fullcare 801B00BC RunFullCureLights
# WHAT IT DOES: Draws and moves all lights.
# HOW: A light whose state has become -1 is free again. The task ends when no light is left and no other task runs.
# Entry: nothing. Exit: nothing.
.section .text.RunFullCureLights, "ax", @progbits
.globl RunFullCureLights
RunFullCureLights:
    addiu $sp, $sp, -0x30
    sw $s4, 0x20($sp)
    addu $s4, $zero, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $s0, 0x10($sp)
    lui $s0, %hi(full_cure_light_routines)
    addiu $s0, $s0, %lo(full_cure_light_routines)
    sw $s2, 0x18($sp)
    lui $s2, %hi(full_cure_lights)
    addiu $s2, $s2, %lo(full_cure_lights)
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sll $v0, $v0, 5
    addu $s5, $v0, $v1
.L801B0110:
    lw $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L801B0150
     nop
    jalr $v0
     addu $a0, $s2, $zero
    lui $at, %hi(full_cure_lights)
    addiu $at, $at, %lo(full_cure_lights)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L801B014C
     nop
    j .L801B0150
     sw $zero, 0x0($s0)
.L801B014C:
    addiu $s4, $s4, 0x1
.L801B0150:
    addiu $s0, $s0, 0x4
    addiu $s2, $s2, 0x1C
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0xC8
    bne $v0, $zero, .L801B0110
     addiu $s1, $s1, 0x1C
    bne $s4, $zero, .L801B018C
     nop
    lui $v0, %hi(effect_task_count)
    lh $v0, %lo(effect_task_count)($v0)
    nop
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L801B018C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B018C:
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

# @routine m_fullcare 801B01B4 DrawFullCureWave
# WHAT IT DOES: Draws one wave that spreads on the ground.
# HOW: A model that grows and fades for 15 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawFullCureWave, "ax", @progbits
.globl DrawFullCureWave
DrawFullCureWave:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a0, 0x2($s0)
    nop
    slti $v0, $a0, 0xF
    beq $v0, $zero, .L801B0248
     lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    sll $v0, $a0, 12
    mult $v0, $v1
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 3
    sra $v0, $v0, 31
    subu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 7
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x80
    lui $at, %hi(D_801C491A)
    sh $v0, %lo(D_801C491A)($at)
    lui $at, %hi(D_801C4916)
    sh $v0, %lo(D_801C4916)($at)
    lui $at, %hi(full_cure_wave_matrix)
    sh $v0, %lo(full_cure_wave_matrix)($at)
    lui $at, %hi(D_801C4906)
    sh $v1, %lo(D_801C4906)($at)
    j .L801B0254
     nop
.L801B0248:
    addiu $v0, $zero, -0x1
    j .L801B0310
     sh $v0, 0x0($s0)
.L801B0254:
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a2, %hi(full_cure_wave_view)
    lw $a2, %lo(full_cure_wave_view)($a2)
    lh $v0, 0x4($s0)
    lui $a1, %hi(D_801C4920)
    addiu $a1, $a1, %lo(D_801C4920)
    lui $at, %hi(D_801C4924)
    sw $zero, %lo(D_801C4924)($at)
    sw $v0, 0x0($a1)
    lh $v0, 0x8($s0)
    nop
    lui $at, %hi(D_801C4928)
    sw $v0, %lo(D_801C4928)($at)
    jal CompMatrix
     addiu $a1, $a1, -0x14
    lui $a0, %hi(full_cure_wave_view)
    lw $a0, %lo(full_cure_wave_view)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(full_cure_wave_view)
    lw $a0, %lo(full_cure_wave_view)($a0)
    jal SetTransMatrix
     nop
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(full_cure_wave_request)
    addiu $a0, $a0, %lo(full_cure_wave_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(full_cure_packets)
    lw $a3, %lo(full_cure_packets)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(full_cure_packets)
    sw $v0, %lo(full_cure_packets)($at)
    bne $v1, $zero, .L801B0310
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0310:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_fullcare 801B0324 StartFullCureWaves
# WHAT IT DOES: Sends out the waves.
# HOW: One every fifth frame, for 30 frames.
# Entry: nothing; the running task holds the place. Exit: nothing.
.section .text.StartFullCureWaves, "ax", @progbits
.globl StartFullCureWaves
StartFullCureWaves:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B03F8
     addu $s0, $v0, $s1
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
    bne $a0, $zero, .L801B03D0
     nop
    lui $a0, %hi(DrawFullCureWave)
    addiu $a0, $a0, %lo(DrawFullCureWave)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $v0, $v0, $s1
    lwl $v1, 0x7($s0)
    lwr $v1, 0x4($s0)
    lwl $a0, 0xB($s0)
    lwr $a0, 0x8($s0)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
.L801B03D0:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B03F8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B03F8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_fullcare 801B0410 DrawFullCureRisingLight
# WHAT IT DOES: Draws one rising light and moves it on.
# HOW: A sprite that faces the camera. It is bright for 10 frames and gets dark in 5. It rises more slowly from frame to frame.
# Entry: the light. Exit: the packet pointer moves on.
.section .text.DrawFullCureRisingLight, "ax", @progbits
.globl DrawFullCureRisingLight
DrawFullCureRisingLight:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B0470
     ori $v0, $zero, 0x80
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B0490
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    sll $v0, $v0, 7
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x80
.L801B0470:
    lui $at, %hi(D_801C493A)
    sb $v0, %lo(D_801C493A)($at)
    lui $at, %hi(D_801C4939)
    sb $v0, %lo(D_801C4939)($at)
    lui $at, %hi(D_801C4938)
    sb $v0, %lo(D_801C4938)($at)
    j .L801B049C
     addiu $a0, $s0, 0x4
.L801B0490:
    addiu $v0, $zero, -0x1
    j .L801B0514
     sh $v0, 0x0($s0)
.L801B049C:
    lh $a1, 0x14($s0)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $a0, %hi(full_cure_rising_light_request)
    addiu $a0, $a0, %lo(full_cure_rising_light_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(full_cure_packets)
    lw $a3, %lo(full_cure_packets)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(full_cure_packets)
    sw $v0, %lo(full_cure_packets)($at)
    bne $v1, $zero, .L801B0514
     nop
    lhu $v0, 0x2($s0)
    lhu $v1, 0xE($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    lhu $v0, 0x6($s0)
    lh $a0, 0xE($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x6($s0)
    sll $v0, $a0, 5
    subu $v0, $v0, $a0
    sra $v0, $v0, 5
    sh $v0, 0xE($s0)
.L801B0514:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_fullcare 801B0528 StartFullCureRisingLights
# WHAT IT DOES: Lets lights rise from the ground.
# HOW: Three in each of 20 frames, at random points up to 1000 from the place, with a random speed and size.
# Entry: nothing; the running task holds the place. Exit: nothing.
.section .text.StartFullCureRisingLights, "ax", @progbits
.globl StartFullCureRisingLights
StartFullCureRisingLights:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B06A4
     addu $s3, $v0, $v1
    addu $s4, $zero, $zero
.L801B056C:
    lui $a0, %hi(DrawFullCureRisingLight)
    addiu $a0, $a0, %lo(DrawFullCureRisingLight)
    jal TakeFullCureLight
     nop
    jal func_80042BE0
     addu $s2, $v0, $zero
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 6
    subu $s1, $v1, $a0
    sll $v1, $s1, 5
    subu $v1, $v1, $s1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sll $v1, $v1, 3
    jal func_80042BE0
     subu $s1, $v0, $v1
    andi $s0, $v0, 0xFFF
    jal rsin
     addu $a0, $s0, $zero
    mult $s1, $v0
    lhu $v1, 0x4($s3)
    addu $a0, $s0, $zero
    sh $zero, 0x6($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x4($s2)
    mult $s1, $v0
    lhu $v1, 0x8($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042BE0
     sh $v1, 0x8($s2)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xC8
    subu $v0, $zero, $v0
    jal func_80042BE0
     sh $v0, 0xE($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B065C
     addiu $s4, $s4, 0x1
    addiu $v0, $v1, 0x3FF
.L801B065C:
    sra $v0, $v0, 10
    sll $v0, $v0, 10
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x400
    sh $v0, 0x14($s2)
    slti $v0, $s4, 0x3
    bne $v0, $zero, .L801B056C
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x14
    bne $v0, $zero, .L801B06A4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B06A4:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_fullcare 801B06C8 DrawFullCureFallingLight
# WHAT IT DOES: Draws one falling light and moves it on.
# HOW: The light turns about its place at a given distance, and the place falls. It gets bright in 5 frames, stays so for 25 and gets dark in 5.
# Entry: the light. Exit: the packet pointer moves on.
.section .text.DrawFullCureFallingLight, "ax", @progbits
.globl DrawFullCureFallingLight
DrawFullCureFallingLight:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B0710
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    j .L801B075C
     srl $v0, $v0, 5
.L801B0710:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x19
    bne $v0, $zero, .L801B075C
     ori $v0, $zero, 0x80
    addiu $v1, $v1, -0x19
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B077C
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    sll $v0, $v0, 7
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x80
.L801B075C:
    lui $at, %hi(D_801C494A)
    sb $v0, %lo(D_801C494A)($at)
    lui $at, %hi(D_801C4949)
    sb $v0, %lo(D_801C4949)($at)
    lui $at, %hi(D_801C4948)
    sb $v0, %lo(D_801C4948)($at)
    j .L801B0788
     addiu $a0, $s0, 0xC
.L801B077C:
    addiu $v0, $zero, -0x1
    j .L801B0888
     sh $v0, 0x0($s0)
.L801B0788:
    lui $a1, %hi(full_cure_light_work)
    lw $a1, %lo(full_cure_light_work)($a1)
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x8
    lui $a1, %hi(full_cure_light_work)
    lw $a1, %lo(full_cure_light_work)($a1)
    lhu $v0, 0x16($s0)
    addiu $a0, $a1, 0x8
    addu $a2, $a1, $zero
    sh $v0, 0x0($a1)
    sh $zero, 0x4($a1)
    jal ApplyMatrixSV
     sh $zero, 0x2($a1)
    lui $a0, %hi(full_cure_light_work)
    lw $a0, %lo(full_cure_light_work)($a0)
    lhu $v1, 0x4($s0)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lhu $v0, 0x2($a0)
    lhu $v1, 0x6($s0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x2($a0)
    lhu $v0, 0x4($a0)
    lhu $v1, 0x8($s0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($a0)
    lh $a1, 0x14($s0)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $a0, %hi(full_cure_falling_light_request)
    addiu $a0, $a0, %lo(full_cure_falling_light_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(full_cure_packets)
    lw $a3, %lo(full_cure_packets)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(full_cure_packets)
    sw $v0, %lo(full_cure_packets)($at)
    bne $v1, $zero, .L801B0888
     nop
    lhu $v0, 0x2($s0)
    lhu $a0, 0x18($s0)
    lhu $v1, 0xC($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    lhu $v0, 0x6($s0)
    addiu $v1, $v1, 0x12
    sh $v1, 0xC($s0)
    lhu $v1, 0x10($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s0)
    lhu $v0, 0xE($s0)
    addiu $v1, $v1, 0x78
    sh $v1, 0x10($s0)
    addiu $v0, $v0, 0x45
    sh $v0, 0xE($s0)
.L801B0888:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_fullcare 801B089C StartFullCureFallingLights
# WHAT IT DOES: Lets lights fall from above.
# HOW: Three in each of 20 frames, 3000 above random points 500 to 3000 from the place, with a random turn, size, distance and speed.
# Entry: nothing; the running task holds the place. Exit: nothing.
.section .text.StartFullCureFallingLights, "ax", @progbits
.globl StartFullCureFallingLights
StartFullCureFallingLights:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0A90
     addu $s3, $v0, $v1
    addu $s4, $zero, $zero
.L801B08E0:
    lui $a0, %hi(DrawFullCureFallingLight)
    addiu $a0, $a0, %lo(DrawFullCureFallingLight)
    jal TakeFullCureLight
     nop
    jal func_80042BE0
     addu $s2, $v0, $zero
    lui $v1, 0x68DB
    ori $v1, $v1, 0x8BAD
    addu $s1, $v0, $zero
    mult $s1, $v1
    sra $v0, $s1, 31
    mfhi $v1
    sra $v1, $v1, 10
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $s1, $s1, $v0
    jal func_80042BE0
     addiu $s1, $s1, 0x1F4
    andi $s0, $v0, 0xFFF
    jal rsin
     addu $a0, $s0, $zero
    mult $s1, $v0
    addu $a0, $s0, $zero
    lhu $v1, 0x4($s3)
    addiu $v0, $zero, -0xBB8
    sh $v0, 0x6($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x4($s2)
    mult $s1, $v0
    lhu $v1, 0x8($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042BE0
     sh $v1, 0x8($s2)
    andi $v0, $v0, 0xFFF
    jal func_80042BE0
     sh $v0, 0xC($s2)
    andi $v0, $v0, 0xFFF
    jal func_80042BE0
     sh $v0, 0xE($s2)
    andi $v0, $v0, 0xFFF
    jal func_80042BE0
     sh $v0, 0x10($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B09C4
     addiu $s4, $s4, 0x1
    addiu $v0, $v1, 0x3FF
.L801B09C4:
    sra $v0, $v0, 10
    sll $v0, $v0, 10
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x400
    jal func_80042BE0
     sh $v0, 0x14($s2)
    lui $v1, 0xAC76
    ori $v1, $v1, 0x9185
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xA
    jal func_80042BE0
     sh $v0, 0x16($s2)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x23
    sh $v0, 0x18($s2)
    slti $v0, $s4, 0x3
    bne $v0, $zero, .L801B08E0
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x14
    bne $v0, $zero, .L801B0A90
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0A90:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_fullcare 801B0AB4 DrawFullCurePillar
# WHAT IT DOES: Draws the pillar of light.
# HOW: A model that comes out of black in 10 frames, gets thin over 40 and fades in the last 20 of them. Its palette is replaced by the next of
#      the 16 shifted ones in every frame, also while the battle is paused.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawFullCurePillar, "ax", @progbits
.globl DrawFullCurePillar
DrawFullCurePillar:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a0, 0x2($s0)
    nop
    slti $v0, $a0, 0xA
    beq $v0, $zero, .L801B0B34
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $a0, 12
    mult $v1, $v0
    ori $v0, $zero, 0x1000
    sra $v1, $v1, 31
    lui $at, %hi(D_801C4974)
    sh $v0, %lo(D_801C4974)($at)
    lui $at, %hi(full_cure_pillar_matrix)
    sh $v0, %lo(full_cure_pillar_matrix)($at)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v1, $v0, $v1
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
    lui $at, %hi(D_801C495E)
    sh $v0, %lo(D_801C495E)($at)
    j .L801B0BD0
     nop
.L801B0B34:
    addiu $a0, $a0, -0xA
    slti $v0, $a0, 0x28
    beq $v0, $zero, .L801B0BC4
     lui $a1, 0x6666
    ori $a1, $a1, 0x6667
    sll $v1, $a0, 12
    mult $v1, $a1
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 4
    subu $v1, $v0, $v1
    sll $v0, $v1, 12
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x1000
    lui $at, %hi(D_801C4974)
    sh $v0, %lo(D_801C4974)($at)
    lui $at, %hi(full_cure_pillar_matrix)
    sh $v0, %lo(full_cure_pillar_matrix)($at)
    slti $v0, $a0, 0x14
    beq $v0, $zero, .L801B0B9C
     addiu $v1, $a0, -0x14
    lui $at, %hi(D_801C495E)
    sh $zero, %lo(D_801C495E)($at)
    j .L801B0BD0
     nop
.L801B0B9C:
    sll $v1, $v1, 12
    mult $v1, $a1
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v1, $v0, $v1
    lui $at, %hi(D_801C495E)
    sh $v1, %lo(D_801C495E)($at)
    j .L801B0BD0
     nop
.L801B0BC4:
    addiu $v0, $zero, -0x1
    j .L801B0CF0
     sh $v0, 0x0($s0)
.L801B0BD0:
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a2, %hi(full_cure_pillar_view)
    lw $a2, %lo(full_cure_pillar_view)($a2)
    lh $v0, 0x4($s0)
    lui $a1, %hi(D_801C4978)
    addiu $a1, $a1, %lo(D_801C4978)
    lui $at, %hi(D_801C497C)
    sw $zero, %lo(D_801C497C)($at)
    sw $v0, 0x0($a1)
    lh $v0, 0x8($s0)
    nop
    lui $at, %hi(D_801C4980)
    sw $v0, %lo(D_801C4980)($at)
    jal CompMatrix
     addiu $a1, $a1, -0x14
    lui $a0, %hi(full_cure_pillar_view)
    lw $a0, %lo(full_cure_pillar_view)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(full_cure_pillar_view)
    lw $a0, %lo(full_cure_pillar_view)($a0)
    jal SetTransMatrix
     nop
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(full_cure_pillar_request)
    addiu $a0, $a0, %lo(full_cure_pillar_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(full_cure_packets)
    lw $a3, %lo(full_cure_packets)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(full_cure_packets)
    sw $v0, %lo(full_cure_packets)($at)
    bne $v1, $zero, .L801B0CB0
     nop
    lui $a0, %hi(full_cure_pillar_palette_area)
    addiu $a0, $a0, %lo(full_cure_pillar_palette_area)
    lhu $v0, 0x2($s0)
    lui $v1, %hi(full_cure_pillar_palettes)
    addiu $v1, $v1, %lo(full_cure_pillar_palettes)
    addiu $v0, $v0, 0x1
    andi $a1, $v0, 0xF
    sll $a1, $a1, 5
    addu $a1, $a1, $v1
    jal ImageQueueLoad
     sh $v0, 0x2($s0)
    j .L801B0CF0
     nop
.L801B0CB0:
    lui $a0, %hi(full_cure_pillar_palette_area)
    addiu $a0, $a0, %lo(full_cure_pillar_palette_area)
    lui $a1, %hi(full_cure_paused_frames)
    lw $a1, %lo(full_cure_paused_frames)($a1)
    lui $v0, %hi(full_cure_pillar_palettes)
    addiu $v0, $v0, %lo(full_cure_pillar_palettes)
    andi $a1, $a1, 0xF
    sll $a1, $a1, 5
    jal ImageQueueLoad
     addu $a1, $a1, $v0
    lui $v0, %hi(full_cure_paused_frames)
    lw $v0, %lo(full_cure_paused_frames)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(full_cure_paused_frames)
    sw $v0, %lo(full_cure_paused_frames)($at)
.L801B0CF0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_fullcare 801B0D04 RunFullCure
# WHAT IT DOES: Runs FullCure at one target frame by frame.
# HOW: Frame 0 darkens the stage, 5 starts the waves, 10 the rising lights, 15 the falling ones and 25 the pillar. Frame 35 tells the battle of
#      the cure, 75 brings the stage's light back and ends it.
# Entry: nothing; the running task holds the place, and the target's number as its state. Exit: nothing.
.section .text.RunFullCure, "ax", @progbits
.globl RunFullCure
RunFullCure:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0EE0
     addu $s0, $v0, $s1
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B0D68
     ori $a0, $zero, 0x800
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0x5
.L801B0D68:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x5
    bne $v1, $v0, .L801B0DB8
     ori $v0, $zero, 0xA
    lui $a0, %hi(StartFullCureWaves)
    addiu $a0, $a0, %lo(StartFullCureWaves)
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
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0xA
.L801B0DB8:
    bne $v1, $v0, .L801B0DF8
     nop
    lui $a0, %hi(StartFullCureRisingLights)
    addiu $a0, $a0, %lo(StartFullCureRisingLights)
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
.L801B0DF8:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L801B0E48
     ori $v0, $zero, 0x19
    lui $a0, %hi(StartFullCureFallingLights)
    addiu $a0, $a0, %lo(StartFullCureFallingLights)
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
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x19
.L801B0E48:
    bne $v1, $v0, .L801B0E88
     nop
    lui $a0, %hi(DrawFullCurePillar)
    addiu $a0, $a0, %lo(DrawFullCurePillar)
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
.L801B0E88:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x23
    bne $v1, $v0, .L801B0EA4
     nop
    lh $a0, 0x0($s0)
    jal ShowTargetHit
     nop
.L801B0EA4:
    lh $s1, 0x2($s0)
    ori $v0, $zero, 0x4B
    bne $s1, $v0, .L801B0ED0
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x5
    lh $v0, 0x2($s0)
    nop
    bne $v0, $s1, .L801B0ED0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0ED0:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0EE0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_fullcare 801B0F78 SwitchFullCurePacketBuffer
# WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
# HOW: A task that changes between two buffers, as the other one is still being drawn. It ends itself when fewer than three effects' tasks are
#      left.
# Entry: nothing. Exit: the buffer's address in the effect's global.
.section .text.SwitchFullCurePacketBuffer, "ax", @progbits
.globl SwitchFullCurePacketBuffer
SwitchFullCurePacketBuffer:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $a0, $v0, $v1
    lh $v0, 0x2($a0)
    lui $v1, %hi(full_cure_packet_buffers)
    addiu $v1, $v1, %lo(full_cure_packet_buffers)
    sll $v0, $v0, 16
    addu $v0, $v0, $v1
    lui $at, %hi(full_cure_packets)
    sw $v0, %lo(full_cure_packets)($at)
    lhu $v0, 0x2($a0)
    lui $v1, %hi(effect_task_count)
    lh $v1, %lo(effect_task_count)($v1)
    xori $v0, $v0, 0x1
    slti $v1, $v1, 0x3
    beq $v1, $zero, .L801B0FD0
     sh $v0, 0x2($a0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($a0)
.L801B0FD0:
    jr $ra
     nop

# @routine m_fullcare 801B0FD8 MakeFullCurePillarPalettes
# WHAT IT DOES: Makes the 16 palettes of the pillar.
# HOW: Each has the same colours as the one before, shifted by one place.
# Entry: nothing. Exit: nothing.
.section .text.MakeFullCurePillarPalettes, "ax", @progbits
.globl MakeFullCurePillarPalettes
MakeFullCurePillarPalettes:
    lui $a3, %hi(full_cure_pillar_colours)
    addiu $a3, $a3, %lo(full_cure_pillar_colours)
    addu $a1, $zero, $zero
    lui $a2, %hi(full_cure_pillar_palettes)
    addiu $a2, $a2, %lo(full_cure_pillar_palettes)
.L801B0FEC:
    addu $v1, $zero, $zero
    addu $a0, $a2, $zero
.L801B0FF4:
    addu $v0, $v1, $a1
    andi $v0, $v0, 0xF
    sll $v0, $v0, 1
    addu $v0, $v0, $a3
    lhu $v0, 0x0($v0)
    addiu $v1, $v1, 0x1
    sh $v0, 0x0($a0)
    slti $v0, $v1, 0x10
    bne $v0, $zero, .L801B0FF4
     addiu $a0, $a0, 0x2
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x10
    bne $v0, $zero, .L801B0FEC
     addiu $a2, $a2, 0x20
    jr $ra
     nop

# @routine m_fullcare 801B1034 StartFullCureOnTargets
# WHAT IT DOES: Starts the whole effect.
# HOW: The textures, the pillar's palettes, the buffer for drawing commands, the lights, the cure at all targets at once, and the sound.
# Entry: the targets as bits, the caster. Exit: nothing.
.section .text.StartFullCureOnTargets, "ax", @progbits
.globl StartFullCureOnTargets
StartFullCureOnTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(full_cure_textures)
    addiu $a0, $a0, %lo(full_cure_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    jal MakeFullCurePillarPalettes
     nop
    lui $a0, %hi(SwitchFullCurePacketBuffer)
    addiu $a0, $a0, %lo(SwitchFullCurePacketBuffer)
    jal StartEffectTask
     nop
    jal ParticlesClear
     nop
    lui $a0, %hi(RunFullCureLights)
    addiu $a0, $a0, %lo(RunFullCureLights)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartFullCureOnTarget)
    addiu $a3, $a3, %lo(StartFullCureOnTarget)
    jal ForEachTarget
     addu $a2, $zero, $zero
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1FE
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
