# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kujata 801B7668 BuildKjataWaveMesh
# WHAT IT DOES: Builds the mesh of the wave.
# HOW: 33 rings of 16 points round the summon's place, all flat. The texture's middle is the mesh's middle, so the picture
#      of the ground lies on it as the ground itself does.
# Entry: nothing. Exit: the mesh.
.section .text.BuildKjataWaveMesh, "ax", @progbits
.globl BuildKjataWaveMesh
BuildKjataWaveMesh:
    addiu $sp, $sp, -0x58
    sw $s6, 0x48($sp)
    addu $s6, $zero, $zero
    ori $t1, $zero, 0x1080
    sw $t1, 0x20($sp)
    ori $t1, $zero, 0x80
    sw $ra, 0x54($sp)
    sw $fp, 0x50($sp)
    sw $s7, 0x4C($sp)
    sw $s5, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    sw $t1, 0x28($sp)
.L801B76A8:
    sll $s4, $s6, 2
    addiu $s5, $s4, 0x4
    slti $v0, $s5, 0x80
    bne $v0, $zero, .L801B76C0
     addu $s1, $zero, $zero
    ori $s5, $zero, 0x7F
.L801B76C0:
    sll $t1, $s6, 7
    sw $t1, 0x10($sp)
    lw $t1, 0x28($sp)
    addu $fp, $zero, $zero
    sw $t1, 0x18($sp)
.L801B76D4:
    addiu $a0, $s1, 0x1
    addu $a2, $a0, $zero
    lui $a3, %hi(wave_mesh)
    lw $a3, %lo(wave_mesh)($a3)
    lw $t1, 0x20($sp)
    sll $t0, $s1, 3
    addu $v0, $t1, $a3
    lw $t1, 0x10($sp)
    addu $a1, $v0, $fp
    addu $v1, $t1, $a3
    addu $v0, $v1, $t0
    bgez $a0, .L801B770C
     sw $v0, 0x0($a1)
    addiu $a2, $s1, 0x10
.L801B770C:
    sll $s2, $s1, 8
    sll $s3, $a0, 8
    addu $s0, $a1, $zero
    sra $v0, $a2, 4
    sll $v0, $v0, 4
    subu $v0, $a0, $v0
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    sw $v1, 0x4($s0)
    lw $t1, 0x18($sp)
    addu $s7, $zero, $zero
    addu $a0, $t1, $a3
    addu $v1, $a0, $t0
    addu $a0, $a0, $v0
    sw $v1, 0x8($s0)
    sw $a0, 0xC($s0)
.L801B774C:
    addu $a0, $s2, $zero
    lui $v0, 0x900
    jal rsin
     sw $v0, 0x10($s0)
    mult $s4, $v0
    addu $a0, $s2, $zero
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x80
    jal rcos
     sb $v0, 0x1C($s0)
    mult $s4, $v0
    addu $a0, $s3, $zero
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x80
    jal rsin
     sb $v0, 0x1D($s0)
    mult $s4, $v0
    addu $a0, $s3, $zero
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x80
    jal rcos
     sb $v0, 0x24($s0)
    mult $s4, $v0
    addu $a0, $s2, $zero
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x80
    jal rsin
     sb $v0, 0x25($s0)
    mult $s5, $v0
    addu $a0, $s2, $zero
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x80
    jal rcos
     sb $v0, 0x2C($s0)
    mult $s5, $v0
    addu $a0, $s3, $zero
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x80
    jal rsin
     sb $v0, 0x2D($s0)
    mult $s5, $v0
    addu $a0, $s3, $zero
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x80
    jal rcos
     sb $v0, 0x34($s0)
    mult $s5, $v0
    addiu $s7, $s7, 0x1
    ori $v0, $zero, 0x12C
    sh $v0, 0x26($s0)
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x80
    sb $v0, 0x35($s0)
    slti $v0, $s7, 0x2
    bne $v0, $zero, .L801B774C
     addiu $s0, $s0, 0x28
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x10
    bne $v0, $zero, .L801B76D4
     addiu $fp, $fp, 0x60
    lw $t1, 0x20($sp)
    addiu $s6, $s6, 0x1
    addiu $t1, $t1, 0x600
    sw $t1, 0x20($sp)
    lw $t1, 0x28($sp)
    slti $v0, $s6, 0x20
    addiu $t1, $t1, 0x80
    bne $v0, $zero, .L801B76A8
     sw $t1, 0x28($sp)
    addu $s6, $zero, $zero
    addu $s3, $zero, $zero
.L801B7888:
    slti $v0, $s6, 0x20
    beq $v0, $zero, .L801B7898
     ori $s4, $zero, 0x2FA0
    sll $s4, $s3, 7
.L801B7898:
    addu $s1, $zero, $zero
    sll $s0, $s6, 7
.L801B78A0:
    sll $s2, $s1, 8
    jal rsin
     addu $a0, $s2, $zero
    mult $s4, $v0
    lui $v1, %hi(wave_mesh)
    lw $v1, %lo(wave_mesh)($v1)
    addu $a0, $s2, $zero
    addu $v1, $v1, $s0
    sh $zero, 0x2($v1)
    mflo $v0
    sra $v0, $v0, 12
    jal rcos
     sh $v0, 0x0($v1)
    subu $v1, $zero, $s4
    mult $v1, $v0
    lui $v1, %hi(wave_mesh)
    lw $v1, %lo(wave_mesh)($v1)
    addiu $s1, $s1, 0x1
    addu $v1, $v1, $s0
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x1388
    sh $v0, 0x4($v1)
    slti $v0, $s1, 0x10
    bne $v0, $zero, .L801B78A0
     addiu $s0, $s0, 0x8
    addiu $s6, $s6, 0x1
    slti $v0, $s6, 0x21
    bne $v0, $zero, .L801B7888
     addiu $s3, $s3, 0x3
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

# @routine m_kujata 801B794C PushKjataWave
# WHAT IT DOES: Moves the wave one ring out and gives the middle a new height.
# HOW: Goes through the rings from the outermost to the first, and each takes the heights of the ring inside it. All
#      points of the innermost ring then get the new height.
# Entry: the height. Exit: nothing.
.section .text.PushKjataWave, "ax", @progbits
.globl PushKjataWave
PushKjataWave:
    ori $t0, $zero, 0x20
    lui $t2, %hi(wave_mesh)
    lw $t2, %lo(wave_mesh)($t2)
    ori $t1, $zero, 0xF80
.L801B795C:
    addu $a3, $zero, $zero
    addu $a2, $t1, $zero
    sll $a1, $t0, 7
.L801B7968:
    addu $v0, $t2, $a2
    addiu $a2, $a2, 0x8
    addu $v1, $t2, $a1
    lhu $v0, 0x2($v0)
    addiu $a3, $a3, 0x1
    sh $v0, 0x2($v1)
    slti $v0, $a3, 0x10
    bne $v0, $zero, .L801B7968
     addiu $a1, $a1, 0x8
    addiu $t0, $t0, -0x1
    bgtz $t0, .L801B795C
     addiu $t1, $t1, -0x80
    lui $v0, %hi(wave_mesh)
    lw $v0, %lo(wave_mesh)($v0)
    ori $t0, $zero, 0xF
    addiu $v0, $v0, 0x78
.L801B79A8:
    sh $a0, 0x2($v0)
    addiu $t0, $t0, -0x1
    bgez $t0, .L801B79A8
     addiu $v0, $v0, -0x8
    jr $ra
     nop

# @routine m_kujata 801B79C0 RunKjataGroundWave
# WHAT IT DOES: Lets the ground go up and down in waves that run out from the summon.
# HOW: Waits 13 frames; the first of them makes the picture of the ground and the mesh. Then the middle moves for 30
#      frames, less and less, and for 32 more the last waves run out. The mesh has two sets of packets, as one is still
#      being drawn while the other is filled.
# Entry: nothing. Exit: the task ends itself.
.section .text.RunKjataGroundWave, "ax", @progbits
.globl RunKjataGroundWave
RunKjataGroundWave:
    addiu $sp, $sp, -0x50
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x4C($sp)
    sw $s6, 0x48($sp)
    sw $s5, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    sll $v0, $v0, 5
    addu $s6, $v0, $v1
    lh $s2, 0x2($s6)
    nop
    slti $v0, $s2, 0xD
    beq $v0, $zero, .L801B7A30
     nop
    bne $s2, $zero, .L801B7CAC
     nop
    jal PrepareKjataGroundPicture
     nop
    jal BuildKjataWaveMesh
     nop
    j .L801B7CAC
     nop
.L801B7A30:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B7B14
     addu $s1, $zero, $zero
    addiu $s2, $s2, -0xD
    slti $v0, $s2, 0x1E
    beq $v0, $zero, .L801B7ADC
     lui $v0, 0x8888
.L801B7A54:
    ori $v0, $v0, 0x8889
    addu $v1, $s2, $s1
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 2
    addu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $zero, $s0
    sra $s0, $s0, 12
    jal rsin
     addiu $s0, $s0, 0x3E8
    addiu $v0, $v0, 0x1000
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    subu $v0, $zero, $v0
    mult $v0, $s0
    addiu $s1, $s1, 0x1
    mflo $a0
    jal PushKjataWave
     sra $a0, $a0, 12
    blez $s1, .L801B7A54
     lui $v0, 0x8888
    j .L801B7B14
     addu $s1, $zero, $zero
.L801B7ADC:
    addiu $s2, $s2, -0x1E
    slti $v0, $s2, 0x20
    beq $v0, $zero, .L801B7B08
     addu $s1, $zero, $zero
.L801B7AEC:
    jal PushKjataWave
     addu $a0, $zero, $zero
    addiu $s1, $s1, 0x1
    blez $s1, .L801B7AEC
     nop
    j .L801B7B14
     addu $s1, $zero, $zero
.L801B7B08:
    addiu $v0, $zero, -0x1
    j .L801B7CD0
     sh $v0, 0x0($s6)
.L801B7B14:
    lui $a0, %hi(stage_colour_red)
    lbu $a0, %lo(stage_colour_red)($a0)
    lui $a1, %hi(stage_colour_green)
    lbu $a1, %lo(stage_colour_green)($a1)
    lui $a2, %hi(stage_colour_blue)
    lbu $a2, %lo(stage_colour_blue)($a2)
    jal SetFarColor
     ori $s5, $zero, 0x1080
    lui $a0, %hi(wave_colour)
    addiu $a0, $a0, %lo(wave_colour)
    lui $a1, %hi(stage_fade_level)
    lh $a1, %lo(stage_fade_level)($a1)
    jal DpqColor
     addiu $a2, $sp, 0x28
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    lui $s0, %hi(summon_view)
    addiu $s0, $s0, %lo(summon_view)
    lw $v0, 0x28($sp)
    addu $a0, $s0, $zero
    and $v0, $v0, $v1
    lui $v1, 0x2C00
    or $v0, $v0, $v1
    jal SetRotMatrix
     sw $v0, 0x28($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
.L801B7B80:
    addu $s3, $zero, $zero
    addu $s4, $s5, $zero
    addu $s2, $zero, $zero
.L801B7B8C:
    lui $v0, %hi(wave_mesh)
    lw $v0, %lo(wave_mesh)($v0)
    lui $v1, %hi(wave_packet_set)
    lw $v1, %lo(wave_packet_set)($v1)
    addu $v0, $s4, $v0
    addu $s0, $v0, $s2
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addiu $v0, $v0, 0x10
    addu $v0, $s0, $v0
    addiu $v1, $v0, 0x8
    sw $v1, 0x10($sp)
    addiu $v1, $v0, 0x10
    sw $v1, 0x14($sp)
    addiu $v1, $v0, 0x18
    sw $v1, 0x18($sp)
    lui $v1, %hi(wave_work)
    lw $v1, %lo(wave_work)($v1)
    addiu $v0, $v0, 0x20
    sw $v0, 0x1C($sp)
    addiu $v0, $v1, 0x4
    addiu $v1, $v1, 0x8
    sw $v0, 0x20($sp)
    sw $v1, 0x24($sp)
    lw $a0, 0x0($s0)
    lw $a1, 0x4($s0)
    lw $a2, 0x8($s0)
    lw $a3, 0xC($s0)
    jal RotAverage4
     nop
    lui $a0, %hi(wave_work)
    lw $a0, %lo(wave_work)($a0)
    nop
    sw $v0, 0x0($a0)
    lw $v0, 0x8($a0)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B7C74
     addiu $s2, $s2, 0x60
    lui $v0, %hi(wave_packet_set)
    lw $v0, %lo(wave_packet_set)($v0)
    lw $v1, 0x28($sp)
    sll $a1, $v0, 2
    addu $a1, $a1, $v0
    sll $a1, $a1, 3
    addu $v0, $a1, $s0
    addiu $a1, $a1, 0x10
    addu $a1, $s0, $a1
    sw $v1, 0x14($v0)
    lw $a0, 0x0($a0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
.L801B7C74:
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x10
    bne $v0, $zero, .L801B7B8C
     nop
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x20
    bne $v0, $zero, .L801B7B80
     addiu $s5, $s5, 0x600
    lui $v0, %hi(wave_packet_set)
    lw $v0, %lo(wave_packet_set)($v0)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(wave_packet_set)
    sw $v0, %lo(wave_packet_set)($at)
.L801B7CAC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B7CD0
     nop
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s6)
.L801B7CD0:
    lw $ra, 0x4C($sp)
    lw $s6, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_kujata 801B7CFC RunKjataWaveRider
# WHAT IT DOES: Lets one actor go up and down with the ground for 75 frames.
# HOW: Its distance from the summon gives the ring it stands on; the height is taken between two rings. While it is off
#      its own height it has no shadow. The task's state is the actor; its place keeps the actor's height and flags.
# Entry: nothing. Exit: the actor's height and flags are as before; the task ends itself.
.section .text.RunKjataWaveRider, "ax", @progbits
.globl RunKjataWaveRider
RunKjataWaveRider:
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
    lh $a0, 0x0($s1)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(battleModels)
    addiu $v1, $v1, %lo(battleModels)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    nop
    bne $a0, $zero, .L801B7F0C
     addu $s0, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B7D8C
     nop
    lhu $v0, 0x16A($s0)
    nop
    sh $v0, 0x6($s1)
    lbu $v0, 0x25($s0)
    nop
    sh $v0, 0x4($s1)
.L801B7D8C:
    lui $a0, %hi(summon_space)
    addiu $a0, $a0, %lo(summon_space)
    lui $a1, %hi(wave_rider_work)
    lw $a1, %lo(wave_rider_work)($a1)
    addiu $v0, $zero, -0x1388
    addu $a2, $a1, $zero
    sh $zero, 0x2($a1)
    sh $zero, 0x0($a1)
    jal ApplyMatrixSV
     sh $v0, 0x4($a1)
    lui $a3, %hi(wave_rider_work)
    lw $a3, %lo(wave_rider_work)($a3)
    lh $v1, 0x168($s0)
    lui $a2, %hi(D_801EFC9C)
    lw $a2, %lo(D_801EFC9C)($a2)
    addiu $a0, $a3, 0x8
    lh $v0, 0x0($a3)
    addu $a1, $a0, $zero
    sw $zero, 0xC($a3)
    addu $v0, $v0, $a2
    subu $v1, $v1, $v0
    sw $v1, 0x8($a3)
    lh $v1, 0x4($a3)
    lui $a2, %hi(D_801EFCA4)
    lw $a2, %lo(D_801EFCA4)($a2)
    lh $v0, 0x16C($s0)
    addu $v1, $v1, $a2
    subu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, 0x10($a3)
    jal SquareRoot0
     addu $a0, $v0, $zero
    lui $a1, 0x2AAA
    ori $a1, $a1, 0xAAAB
    mult $v0, $a1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 7
    subu $v0, $v0, $v1
    sll $v0, $v0, 12
    mult $v0, $a1
    sra $v0, $v0, 31
    ori $v1, $zero, 0x1000
    lui $a1, %hi(wave_mesh)
    lw $a1, %lo(wave_mesh)($a1)
    mfhi $a2
    sra $a2, $a2, 6
    subu $a2, $a2, $v0
    sll $v0, $a0, 7
    addu $v0, $a1, $v0
    lh $v0, 0x2($v0)
    subu $v1, $v1, $a2
    mult $v0, $v1
    addiu $a0, $a0, 0x1
    sll $a0, $a0, 7
    addu $a1, $a1, $a0
    mflo $v0
    lh $v1, 0x2($a1)
    nop
    mult $v1, $a2
    mflo $v1
    addu $v0, $v0, $v1
    sra $v0, $v0, 12
    sh $v0, 0x16A($s0)
    sll $v0, $v0, 16
    lh $v1, 0x6($s1)
    sra $v0, $v0, 16
    beq $v0, $v1, .L801B7EC0
     nop
    lbu $v0, 0x25($s0)
    nop
    ori $v0, $v0, 0x10
    sb $v0, 0x25($s0)
.L801B7EC0:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x4B
    bne $v0, $zero, .L801B7F0C
     nop
    lhu $v0, 0x6($s1)
    lbu $v1, 0x25($s0)
    sh $v0, 0x16A($s0)
    lbu $v0, 0x4($s1)
    andi $v1, $v1, 0xEF
    andi $v0, $v0, 0x10
    or $v1, $v1, $v0
    addiu $v0, $zero, -0x1
    sb $v1, 0x25($s0)
    sh $v0, 0x0($s1)
.L801B7F0C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
