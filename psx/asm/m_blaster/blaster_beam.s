# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_blaster 801B0778 DrawBlasterTrailRing
# WHAT IT DOES: Draws a ring that the shot leaves behind.
# HOW: Shows from frame 2 on, turned the way the shot goes. Shrinks by 800 a frame and fades. Ends at 10.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawBlasterTrailRing, "ax", @progbits
.globl DrawBlasterTrailRing
DrawBlasterTrailRing:
    addiu $sp, $sp, -0x70
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801B08AC
     nop
    lui $a0, %hi(blaster_trail_ring_turn)
    addiu $a0, $a0, %lo(blaster_trail_ring_turn)
    jal RotMatrixYXZ
     addiu $a1, $sp, 0x10
    lui $a0, %hi(blaster_way_matrix)
    addiu $a0, $a0, %lo(blaster_way_matrix)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    addiu $a0, $sp, 0x10
    lh $v1, 0x2($s1)
    addiu $a1, $sp, 0x50
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    ori $v1, $zero, 0x2000
    subu $v1, $v1, $v0
    sw $v1, 0x58($sp)
    sw $v1, 0x54($sp)
    jal ScaleMatrix
     sw $v1, 0x50($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $t0, %hi(D_801D9912)
    addiu $t0, $t0, %lo(D_801D9912)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v1, 0x2($s1)
    lui $a3, %hi(blaster_next_packet)
    lw $a3, %lo(blaster_next_packet)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    jal DrawEffectModel
     sh $v0, 0x0($t0)
    lui $at, %hi(blaster_next_packet)
    sw $v0, %lo(blaster_next_packet)($at)
.L801B08AC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B08E4
     ori $v1, $zero, 0xA
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B08E4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B08E4:
    lw $ra, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_blaster 801B08FC DrawBlasterBeam
# WHAT IT DOES: Draws the beam from the muzzle to the shot.
# HOW: One model twice, the second time half as thick. For six frames it gets longer and thinner; then it fades. Ends at 10.
# Entry: nothing; the running task holds the place and in valueD the length. Exit: the packet pointer moves on.
.section .text.DrawBlasterBeam, "ax", @progbits
.globl DrawBlasterBeam
DrawBlasterBeam:
    addiu $sp, $sp, -0x88
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x84($sp)
    sw $fp, 0x80($sp)
    sw $s7, 0x7C($sp)
    sw $s6, 0x78($sp)
    sw $s5, 0x74($sp)
    sw $s4, 0x70($sp)
    sw $s3, 0x6C($sp)
    sw $s2, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    addu $fp, $v0, $v1
    lh $s1, 0x2($fp)
    nop
    slti $v0, $s1, 0x7
    bne $v0, $zero, .L801B0958
     lui $s5, 0x2AAA
    ori $s1, $zero, 0x6
.L801B0958:
    lui $s6, %hi(blaster_beam_turn)
    addiu $s6, $s6, %lo(blaster_beam_turn)
    addu $a0, $s6, $zero
    jal RotMatrixYXZ
     addiu $a1, $sp, 0x10
    lui $s7, %hi(blaster_way_matrix)
    addiu $s7, $s7, %lo(blaster_way_matrix)
    addu $a0, $s7, $zero
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    sll $v1, $s1, 10
    ori $v0, $zero, 0x4000
    subu $v0, $v0, $v1
    sw $v0, 0x58($sp)
    sw $v0, 0x50($sp)
    lh $v0, 0x18($fp)
    nop
    mult $v0, $s1
    mflo $v1
    ori $s5, $s5, 0xAAAB
    mult $v1, $s5
    addiu $a0, $sp, 0x10
    addiu $s3, $sp, 0x50
    addu $a1, $s3, $zero
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    jal ScaleMatrix
     sw $v0, 0x54($sp)
    lui $s4, %hi(battle_camera_matrix)
    addiu $s4, $s4, %lo(battle_camera_matrix)
    addu $a0, $s4, $zero
    lh $v0, 0x4($fp)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($fp)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($fp)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $t0, %hi(D_801D9926)
    addiu $t0, $t0, %lo(D_801D9926)
    addiu $s2, $t0, -0xA
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    ori $v0, $zero, 0x1000
    lui $a3, %hi(blaster_next_packet)
    lw $a3, %lo(blaster_next_packet)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v1, %hi(blaster_beam_brightness)
    lh $v1, %lo(blaster_beam_brightness)($v1)
    addiu $a1, $a1, 0x70
    sll $v1, $v1, 7
    subu $v0, $v0, $v1
    jal DrawEffectModel
     sh $v0, 0x0($t0)
    addu $a0, $s6, $zero
    lui $at, %hi(blaster_next_packet)
    sw $v0, %lo(blaster_next_packet)($at)
    jal RotMatrixYXZ
     addiu $a1, $sp, 0x10
    addu $a0, $s7, $zero
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    sll $v1, $s1, 9
    ori $v0, $zero, 0x2000
    subu $v0, $v0, $v1
    sw $v0, 0x58($sp)
    sw $v0, 0x50($sp)
    lh $v0, 0x18($fp)
    nop
    mult $v0, $s1
    mflo $v1
    mult $v1, $s5
    addiu $a0, $sp, 0x10
    addu $a1, $s3, $zero
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    jal ScaleMatrix
     sw $v0, 0x54($sp)
    lh $v0, 0x4($fp)
    addu $a0, $s4, $zero
    sw $v0, 0x24($sp)
    lh $v0, 0x6($fp)
    addiu $a1, $sp, 0x10
    sw $v0, 0x28($sp)
    lh $v0, 0x8($fp)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(blaster_next_packet)
    lw $a3, %lo(blaster_next_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(blaster_next_packet)
    sw $v0, %lo(blaster_next_packet)($at)
    bne $v1, $zero, .L801B0B90
     nop
    lh $v0, 0x2($fp)
    nop
    slti $v0, $v0, 0x7
    bne $v0, $zero, .L801B0B6C
     ori $v1, $zero, 0xA
    lui $v0, %hi(blaster_beam_brightness)
    lhu $v0, %lo(blaster_beam_brightness)($v0)
    nop
    addiu $v0, $v0, -0x2
    lui $at, %hi(blaster_beam_brightness)
    sh $v0, %lo(blaster_beam_brightness)($at)
.L801B0B6C:
    lhu $v0, 0x2($fp)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($fp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0B90
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($fp)
.L801B0B90:
    lw $ra, 0x84($sp)
    lw $fp, 0x80($sp)
    lw $s7, 0x7C($sp)
    lw $s6, 0x78($sp)
    lw $s5, 0x74($sp)
    lw $s4, 0x70($sp)
    lw $s3, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine m_blaster 801B0BC4 DrawBlasterShot
# WHAT IT DOES: Draws the shot itself on its way to the target.
# HOW: Its place is the distance it has gone, turned the way the shot points. Three models and a light that flickers. In its first five frames it
#      leaves a ring behind. It arrives after six frames, fades, and ends at 10.
# Entry: nothing; the running task holds the muzzle's place and in valueD the distance. Exit: the packet pointer moves on.
.section .text.DrawBlasterShot, "ax", @progbits
.globl DrawBlasterShot
DrawBlasterShot:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $sp, $sp, -0x70
    sw $s4, 0x68($sp)
    lui $s4, %hi(effect_tasks)
    addiu $s4, $s4, %lo(effect_tasks)
    sw $ra, 0x6C($sp)
    sw $s3, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $s4
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x7
    bne $v0, $zero, .L801B0C10
     nop
    ori $v1, $zero, 0x6
.L801B0C10:
    lui $s3, %hi(blaster_shot_place)
    addiu $s3, $s3, %lo(blaster_shot_place)
    sh $zero, 0x0($s3)
    lui $at, %hi(D_801D99E2)
    sh $zero, %lo(D_801D99E2)($at)
    lh $v0, 0x18($s2)
    nop
    mult $v0, $v1
    mflo $v1
    lui $v0, 0x2AAA
    ori $v0, $v0, 0xAAAB
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D99E4)
    sh $v0, %lo(D_801D99E4)($at)
    lh $v0, 0x4($s2)
    lui $s0, %hi(D_801D9A00)
    addiu $s0, $s0, %lo(D_801D9A00)
    sw $v0, 0x0($s0)
    lh $v0, 0x6($s2)
    addiu $s0, $s0, -0x14
    lui $at, %hi(D_801D9A04)
    sw $v0, %lo(D_801D9A04)($at)
    lh $v0, 0x8($s2)
    nop
    lui $at, %hi(D_801D9A08)
    sw $v0, %lo(D_801D9A08)($at)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s3, $zero
    addu $a1, $s3, $zero
    jal RotTransSV
     addiu $a2, $sp, 0x50
    lui $a0, %hi(blaster_shot_turn)
    addiu $a0, $a0, %lo(blaster_shot_turn)
    jal RotMatrixYXZ
     addiu $a1, $sp, 0x10
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lui $a1, %hi(blaster_shot_size)
    addiu $a1, $a1, %lo(blaster_shot_size)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addiu $a1, $sp, 0x10
    addiu $s0, $sp, 0x30
    lh $v0, 0x0($s3)
    lui $v1, %hi(D_801D99E2)
    lh $v1, %lo(D_801D99E2)($v1)
    lui $a3, %hi(D_801D99E4)
    lh $a3, %lo(D_801D99E4)($a3)
    addu $a2, $s0, $zero
    sw $v0, 0x24($sp)
    sw $v1, 0x28($sp)
    jal CompMatrix
     sw $a3, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $s1, %hi(D_801D9952)
    addiu $s1, $s1, %lo(D_801D9952)
    lui $v1, %hi(blaster_shot_brightness)
    lh $v1, %lo(blaster_shot_brightness)($v1)
    ori $v0, $zero, 0x1000
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    jal SetFarColor
     sh $v0, 0x0($s1)
    addiu $s0, $s1, -0xA
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(blaster_next_packet)
    lw $a3, %lo(blaster_next_packet)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(blaster_shot_model_first)
    addiu $v0, $v0, %lo(blaster_shot_model_first)
    sw $v0, -0xA($s1)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(blaster_shot_model_second)
    addiu $v0, $v0, %lo(blaster_shot_model_second)
    lui $at, %hi(blaster_next_packet)
    sw $a3, %lo(blaster_next_packet)($at)
    sw $v0, -0xA($s1)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(blaster_shot_model_third)
    addiu $v0, $v0, %lo(blaster_shot_model_third)
    lui $at, %hi(blaster_next_packet)
    sw $a3, %lo(blaster_next_packet)($at)
    sw $v0, -0xA($s1)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s3, $zero
    ori $a1, $zero, 0x3000
    lui $at, %hi(blaster_next_packet)
    sw $v0, %lo(blaster_next_packet)($at)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $a1, %hi(D_801D995C)
    addiu $a1, $a1, %lo(D_801D995C)
    addiu $a0, $a1, -0x4
    ori $a2, $zero, 0xC
    lui $v1, %hi(blaster_shot_brightness)
    lh $v1, %lo(blaster_shot_brightness)($v1)
    lui $a3, %hi(blaster_next_packet)
    lw $a3, %lo(blaster_next_packet)($a3)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_801D995E)
    sb $v0, %lo(D_801D995E)($at)
    lui $at, %hi(D_801D995D)
    sb $v0, %lo(D_801D995D)($at)
    sb $v0, 0x0($a1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x2($s2)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    lui $at, %hi(D_801D9960)
    sh $v1, %lo(D_801D9960)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(blaster_next_packet)
    sw $v0, %lo(blaster_next_packet)($at)
    bne $v1, $zero, .L801B0F2C
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x5
    beq $v0, $zero, .L801B0EDC
     nop
    lui $a0, %hi(DrawBlasterTrailRing)
    addiu $a0, $a0, %lo(DrawBlasterTrailRing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x0($s3)
    addu $v0, $v0, $s4
    sh $v1, 0x4($v0)
    lui $v1, %hi(D_801D99E2)
    lhu $v1, %lo(D_801D99E2)($v1)
    nop
    sh $v1, 0x6($v0)
    lui $v1, %hi(D_801D99E4)
    lhu $v1, %lo(D_801D99E4)($v1)
    nop
    sh $v1, 0x8($v0)
.L801B0EDC:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x7
    bne $v0, $zero, .L801B0F08
     ori $v1, $zero, 0xA
    lui $v0, %hi(blaster_shot_brightness)
    lhu $v0, %lo(blaster_shot_brightness)($v0)
    nop
    addiu $v0, $v0, -0x2
    lui $at, %hi(blaster_shot_brightness)
    sh $v0, %lo(blaster_shot_brightness)($at)
.L801B0F08:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0F2C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0F2C:
    lw $ra, 0x6C($sp)
    lw $s4, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_blaster 801B0F50 DrawBlasterFireball
# WHAT IT DOES: Draws the ball of fire at the target.
# HOW: Its size swells and sinks with half a sine wave. A model that stays, a second that is another of eight in each frame, and a light that
#      flickers. Ends at 40.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawBlasterFireball, "ax", @progbits
.globl DrawBlasterFireball
DrawBlasterFireball:
    addiu $sp, $sp, -0x78
    addiu $a0, $sp, 0x50
    addiu $a1, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sh $zero, 0x54($sp)
    sh $zero, 0x52($sp)
    sh $zero, 0x50($sp)
    sll $v1, $v1, 5
    jal RotMatrixYXZ
     addu $s1, $v1, $v0
    lh $v0, 0x2($s1)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $v0, $a0, 4
    jal rsin
     addu $a0, $a0, $v0
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x58
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 12
    sra $v1, $v1, 12
    sw $v1, 0x60($sp)
    sw $v1, 0x5C($sp)
    jal ScaleMatrix
     sw $v1, 0x58($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $s0, %hi(blaster_fireball_request)
    addiu $s0, $s0, %lo(blaster_fireball_request)
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(blaster_next_packet)
    lw $a3, %lo(blaster_next_packet)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(blaster_fireball_model)
    addiu $v0, $v0, %lo(blaster_fireball_model)
    sw $v0, 0x0($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    addu $a3, $v0, $zero
    lui $at, %hi(blaster_next_packet)
    sw $a3, %lo(blaster_next_packet)($at)
    bgez $v1, .L801B1074
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x7
.L801B1074:
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    sra $v0, $v0, 3
    sll $v0, $v0, 3
    subu $v0, $v1, $v0
    sll $v0, $v0, 16
    sra $v0, $v0, 14
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $at, %hi(blaster_fireball_shapes)
    addiu $at, $at, %lo(blaster_fireball_shapes)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, 0x0($a0)
    addiu $a0, $s1, 0x4
    ori $a1, $zero, 0x3000
    lui $at, %hi(blaster_next_packet)
    sw $v0, %lo(blaster_next_packet)($at)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $t0, %hi(D_801D99A4)
    addiu $t0, $t0, %lo(D_801D99A4)
    addiu $a0, $t0, -0x8
    ori $a2, $zero, 0xC
    lui $a3, %hi(blaster_next_packet)
    lw $a3, %lo(blaster_next_packet)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x2($s1)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    jal DrawEffectSpriteFrame
     sh $v1, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(blaster_next_packet)
    sw $v0, %lo(blaster_next_packet)($at)
    bne $v1, $zero, .L801B1154
     ori $v1, $zero, 0x28
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1154
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1154:
    lw $ra, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop
