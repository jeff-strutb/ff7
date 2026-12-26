# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_s_beam 801B20EC RunSatelliteBeam
# WHAT IT DOES: Runs Satellite Beam's timetable.
# HOW: Frame 18 starts the search for the targets and its sound. Frame 90 lets the beam come down for every enemy's place, 5 frames apart,
#      starts the shots beside the targets and ends the task.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.RunSatelliteBeam, "ax", @progbits
.globl RunSatelliteBeam
RunSatelliteBeam:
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
    bne $v1, $zero, .L801B21A8
     addu $s0, $v0, $s1
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x12
    bne $v1, $v0, .L801B2164
     ori $v0, $zero, 0x5A
    lui $a0, %hi(RunSatelliteBeamAiming)
    addiu $a0, $a0, %lo(RunSatelliteBeamAiming)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $v0, $v0, $s1
    sh $zero, 0x0($v0)
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x40
    jal PlayEffectSound
     ori $a2, $zero, 0x246
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x5A
.L801B2164:
    bne $v1, $v0, .L801B2198
     ori $a0, $zero, 0x3F0
    addu $a1, $zero, $zero
    lui $a3, %hi(StartSatelliteBeamImpact)
    addiu $a3, $a3, %lo(StartSatelliteBeamImpact)
    jal ForEachTarget
     ori $a2, $zero, 0x5
    lui $a0, %hi(StartSatelliteBeamStrays)
    addiu $a0, $a0, %lo(StartSatelliteBeamStrays)
    jal StartEffectTask
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B2198:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B21A8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_s_beam 801B2220 StartSatelliteBeam
# WHAT IT DOES: Starts Barret's limit break Satellite Beam.
# HOW: Keeps the targets, a length that grows by 5 for each of them, and their middle, sends the pictures to the texture memory and starts the tasks
#      for the packet buffers and the timetable. The columns lean to one side or the other, by the way the attacker looks.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartSatelliteBeam, "ax", @progbits
.globl StartSatelliteBeam
StartSatelliteBeam:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    sw $ra, 0x18($sp)
    lui $at, %hi(satellite_targets)
    sw $s0, %lo(satellite_targets)($at)
    jal CountTargets
     addu $s1, $a1, $zero
    lui $a1, %hi(satellite_targets_middle)
    addiu $a1, $a1, %lo(satellite_targets_middle)
    addiu $v0, $v0, -0x1
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    addiu $v1, $v1, 0x17
    lui $at, %hi(satellite_aiming_frames)
    sw $v1, %lo(satellite_aiming_frames)($at)
    jal GetTargetsCentre
     addu $a0, $s0, $zero
    lui $a0, %hi(satellite_beam_textures)
    addiu $a0, $a0, %lo(satellite_beam_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(SatelliteBeamPacketBufferTask)
    addiu $a0, $a0, %lo(SatelliteBeamPacketBufferTask)
    jal StartEffectTask
     nop
    lui $a0, %hi(RunSatelliteBeam)
    addiu $a0, $a0, %lo(RunSatelliteBeam)
    jal StartEffectTask
     nop
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x400
    slti $v0, $v0, 0x800
    beq $v0, $zero, .L801B22E8
     ori $v1, $zero, 0x100
    addiu $v1, $zero, -0x100
.L801B22E8:
    lui $at, %hi(satellite_column_lean)
    sw $v1, %lo(satellite_column_lean)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
