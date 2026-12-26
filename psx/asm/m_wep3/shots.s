# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wep3 801B048C AddEmeraldBeamTailPoint
# WHAT IT DOES: Adds a place to the tail of a shot.
# HOW: The tail is a ring. When it is full the oldest place goes. The numbers of the newest place and the one before it are kept.
# Entry: the tail and the place; the tail keeps its address only. Exit: the tail.
.section .text.AddEmeraldBeamTailPoint, "ax", @progbits
.globl AddEmeraldBeamTailPoint
AddEmeraldBeamTailPoint:
    addu $a2, $a0, $zero
    lw $t1, 0x4($a2)
    lw $a0, 0x0($a2)
    lw $t0, 0x8($a2)
    lw $v1, 0x10($a2)
    addu $a3, $a0, $zero
    sll $v0, $a3, 2
    addiu $a3, $a3, 0x1
    sw $v1, 0x14($a2)
    lw $v1, 0xC($a2)
    addu $v0, $v0, $a2
    sw $a0, 0x10($a2)
    sw $a1, 0x18($v0)
    slt $v0, $a3, $v1
    bne $v0, $zero, .L801B04D0
     addiu $t0, $t0, 0x1
    addu $a3, $zero, $zero
.L801B04D0:
    slt $v0, $t0, $v1
    bne $v0, $zero, .L801B04E0
     nop
    addu $t0, $v1, $zero
.L801B04E0:
    bne $a3, $t1, .L801B04FC
     nop
    addiu $t1, $t1, 0x1
    slt $v0, $t1, $v1
    bne $v0, $zero, .L801B04FC
     addiu $t0, $t0, -0x1
    addu $t1, $zero, $zero
.L801B04FC:
    sw $a3, 0x0($a2)
    sw $t1, 0x4($a2)
    sw $t0, 0x8($a2)
    jr $ra
     sw $v1, 0xC($a2)

# @routine m_wep3 801B067C DrawEmeraldBeamExplosion
# WHAT IT DOES: Draws one explosion.
# HOW: It waits its own number of frames first. Then the sprite shows a new picture in every frame and ends after frame 15. While the battle is
#      paused it is drawn but does not go on.
# Entry: nothing; the running task is the explosion: target is its wait and valueC its size. Exit: the packet pointer moves on.
.section .text.DrawEmeraldBeamExplosion, "ax", @progbits
.globl DrawEmeraldBeamExplosion
DrawEmeraldBeamExplosion:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x1C($s1)
    nop
    blez $v0, .L801B06D0
     addu $v1, $v0, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B075C
     addiu $v0, $v1, -0x1
    j .L801B075C
     sh $v0, 0x1C($s1)
.L801B06D0:
    lhu $v0, 0x2($s1)
    lui $s0, %hi(D_801D3688)
    addiu $s0, $s0, %lo(D_801D3688)
    sh $v0, 0x0($s0)
    lhu $a2, 0x14($s1)
    addiu $a0, $s1, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(emerald_beam_packets)
    lw $a3, %lo(emerald_beam_packets)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(emerald_beam_packets)
    sw $v0, %lo(emerald_beam_packets)($at)
    slti $v1, $v1, 0xF
    bne $v1, $zero, .L801B0738
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0738:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B075C
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B075C:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_wep3 801B0774 DrawEmeraldBeamShotBall
# WHAT IT DOES: Moves one shot and draws it with its tail.
# HOW: A ball is drawn at every place of the tail, the oldest first, and each is a third larger than the one before. The shot moves for 8 frames and
#      ends after frame 11. While the battle is paused it is drawn but does not move.
# Entry: nothing; the running task is the shot: valueD is the number of its tail. Exit: the packet pointer moves on.
.section .text.DrawEmeraldBeamShotBall, "ax", @progbits
.globl DrawEmeraldBeamShotBall
DrawEmeraldBeamShotBall:
    addiu $sp, $sp, -0x48
    sw $s2, 0x30($sp)
    ori $s2, $zero, 0xC80
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s4, 0x38($sp)
    addu $s4, $zero, $zero
    sw $ra, 0x40($sp)
    sw $s5, 0x3C($sp)
    sw $s3, 0x34($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x18($s0)
    lui $v0, %hi(emerald_shot_tails)
    addiu $v0, $v0, %lo(emerald_shot_tails)
    sll $a0, $v1, 6
    addu $s3, $a0, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $v1, %hi(emerald_shot_places)
    addiu $v1, $v1, %lo(emerald_shot_places)
    lw $a0, 0x8($s3)
    lw $s1, 0x4($s3)
    blez $a0, .L801B0880
     addu $s5, $v0, $v1
.L801B07EC:
    lw $v0, 0xC($s3)
    nop
    slt $v0, $s1, $v0
    bne $v0, $zero, .L801B0804
     nop
    addu $s1, $zero, $zero
.L801B0804:
    sll $a1, $s2, 16
    sra $a1, $a1, 16
    sll $v0, $s1, 2
    addu $v0, $v0, $s3
    sra $a2, $s2, 4
    lw $a0, 0x18($v0)
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $a0, %hi(emerald_shot_request)
    addiu $a0, $a0, %lo(emerald_shot_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(emerald_beam_packets)
    lw $a3, %lo(emerald_beam_packets)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $s2, $v1
    addiu $s1, $s1, 0x1
    lw $v1, 0x8($s3)
    addiu $s4, $s4, 0x1
    lui $at, %hi(emerald_beam_packets)
    sw $v0, %lo(emerald_beam_packets)($at)
    sra $v0, $s2, 31
    slt $v1, $s4, $v1
    mfhi $t0
    subu $v0, $t0, $v0
    bne $v1, $zero, .L801B07EC
     addu $s2, $s2, $v0
.L801B0880:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0xB
    bne $v0, $zero, .L801B0898
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0898:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0944
     nop
    lw $v0, 0x0($s3)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $s5
    lwl $v1, 0x7($s0)
    lwr $v1, 0x4($s0)
    lwl $a0, 0xB($s0)
    lwr $a0, 0x8($s0)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lw $a1, 0x0($s3)
    addu $a0, $s3, $zero
    sll $a1, $a1, 3
    jal AddEmeraldBeamTailPoint
     addu $a1, $s5, $a1
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L801B0934
     nop
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x6($s0)
    sh $v1, 0x8($s0)
.L801B0934:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0944:
    lw $ra, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine m_wep3 801B096C DrawEmeraldBeamRing
# WHAT IT DOES: Draws one ring of light that grows out of the eye.
# HOW: The ring is turned from its own axis to the direction of the beam. It grows faster in every frame, goes dark from frame 4 on and ends after
#      frame 10. While the battle is paused it is drawn but does not go on.
# Entry: nothing; the running task is the ring: valueC is its size. Exit: the packet pointer moves on.
.section .text.DrawEmeraldBeamRing, "ax", @progbits
.globl DrawEmeraldBeamRing
DrawEmeraldBeamRing:
    addiu $sp, $sp, -0x68
    lui $a0, %hi(emerald_ring_axis)
    addiu $a0, $a0, %lo(emerald_ring_axis)
    lui $a1, %hi(emerald_beam_direction)
    addiu $a1, $a1, %lo(emerald_beam_direction)
    sw $s1, 0x5C($sp)
    addiu $s1, $sp, 0x48
    addu $a2, $s1, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    jal AngleBetweenVectors
     addu $s2, $v0, $v1
    addu $a0, $v0, $zero
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s1, $zero
    lh $v0, 0x4($s2)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s2)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s2)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x14($s2)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(emerald_ring_model)
    addiu $v0, $v0, %lo(emerald_ring_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0xA8
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x4
    bne $v0, $zero, .L801B0AA4
     addu $a0, $zero, $zero
    addiu $v0, $v1, -0x4
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $a0, $v1, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    lui $at, %hi(D_1F80000A)
    sh $v1, %lo(D_1F80000A)($at)
    addu $a0, $zero, $zero
.L801B0AA4:
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(emerald_beam_packets)
    lw $a3, %lo(emerald_beam_packets)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s2)
    lui $at, %hi(emerald_beam_packets)
    sw $v0, %lo(emerald_beam_packets)($at)
    slti $v1, $v1, 0xA
    bne $v1, $zero, .L801B0AEC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0AEC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0B30
     nop
    lhu $a1, 0x2($s2)
    lhu $v0, 0x14($s2)
    lhu $a0, 0x16($s2)
    lhu $v1, 0x16($s2)
    addiu $a1, $a1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0x14($s2)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    addu $v1, $v1, $v0
    sh $v1, 0x16($s2)
    sh $a1, 0x2($s2)
.L801B0B30:
    lw $ra, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_wep3 801B10EC RunEmeraldBeamShot
# WHAT IT DOES: The timetable of one shot: it leaves the eye, and explosions follow where it hits.
# HOW: In frame 0 the shot begins with an empty tail, and every second shot also makes a ring. In frame 11 three explosions of about 3 times their
#      size begin around the place of the hit, and the timetable ends. Nothing happens while the battle is paused.
# Entry: nothing; the running task is the timetable: place is where the shot hits and target the number of its tail. Exit: the tasks of the shot, the
#        ring and the explosions.
.section .text.RunEmeraldBeamShot, "ax", @progbits
.globl RunEmeraldBeamShot
RunEmeraldBeamShot:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B14F0
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $s2
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B1320
     nop
    lhu $v0, 0x1C($s1)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B119C
     nop
    lui $a0, %hi(DrawEmeraldBeamRing)
    addiu $a0, $a0, %lo(DrawEmeraldBeamRing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s2
    lui $a1, %hi(emerald_beam_eye)
    addiu $a1, $a1, %lo(emerald_beam_eye)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    ori $v0, $zero, 0x61D
    sh $v0, 0x16($s0)
    sh $v0, 0x14($s0)
.L801B119C:
    lui $a0, %hi(DrawEmeraldBeamShotBall)
    addiu $a0, $a0, %lo(DrawEmeraldBeamShotBall)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $t1, $v0, $s2
    lui $a1, %hi(emerald_beam_eye)
    addiu $a1, $a1, %lo(emerald_beam_eye)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x7($t1)
    swr $v0, 0x4($t1)
    swl $v1, 0xB($t1)
    swr $v1, 0x8($t1)
    lh $v1, 0x4($s1)
    lh $v0, 0x4($t1)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B11F8
     nop
    addiu $v0, $v0, 0x7
.L801B11F8:
    sra $v0, $v0, 3
    sh $v0, 0xC($t1)
    lh $v1, 0x6($s1)
    lh $v0, 0x6($t1)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B121C
     nop
    addiu $v0, $v0, 0x7
.L801B121C:
    sra $v0, $v0, 3
    sh $v0, 0xE($t1)
    lh $v1, 0x8($s1)
    lh $v0, 0x8($t1)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B1240
     nop
    addiu $v0, $v0, 0x7
.L801B1240:
    sra $v0, $v0, 3
    sh $v0, 0x10($t1)
    ori $v0, $zero, 0xC80
    sh $v0, 0x14($t1)
    lhu $v0, 0x1C($s1)
    lui $a1, %hi(emerald_shot_tails)
    addiu $a1, $a1, %lo(emerald_shot_tails)
    sh $v0, 0x18($t1)
    sll $v0, $v0, 16
    sra $v0, $v0, 10
    addu $v1, $v0, $a1
    sw $zero, 0x8($v1)
    sw $zero, 0x4($v1)
    lui $at, %hi(emerald_shot_tails)
    addiu $at, $at, %lo(emerald_shot_tails)
    addu $at, $at, $v0
    sw $zero, 0x0($at)
    lh $v0, 0x18($t1)
    ori $v1, $zero, 0x6
    sll $v0, $v0, 6
    lui $at, %hi(D_801EB6F4)
    addiu $at, $at, %lo(D_801EB6F4)
    addu $at, $at, $v0
    sw $v1, 0x0($at)
    lh $v0, 0x18($t1)
    addiu $v1, $zero, -0x1
    sll $v0, $v0, 6
    lui $at, %hi(D_801EB6F8)
    addiu $at, $at, %lo(D_801EB6F8)
    addu $at, $at, $v0
    sw $v1, 0x0($at)
    lh $v1, 0x18($t1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $v1, %hi(emerald_shot_places)
    addiu $v1, $v1, %lo(emerald_shot_places)
    addu $v0, $v0, $v1
    lwl $a0, 0x7($t1)
    lwr $a0, 0x4($t1)
    lwl $a2, 0xB($t1)
    lwr $a2, 0x8($t1)
    swl $a0, 0x3($v0)
    swr $a0, 0x0($v0)
    swl $a2, 0x7($v0)
    swr $a2, 0x4($v0)
    lh $v0, 0x18($t1)
    nop
    sll $a0, $v0, 6
    addu $a0, $a0, $a1
    sll $a1, $v0, 2
    addu $a1, $a1, $v0
    sll $a1, $a1, 4
    jal AddEmeraldBeamTailPoint
     addu $a1, $a1, $v1
.L801B1320:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0xB
    bne $v1, $v0, .L801B14C8
     nop
    ori $s4, $zero, 0x30C0
    addu $s3, $zero, $zero
    lui $s2, 0x1B4E
    ori $s2, $s2, 0x81B5
.L801B1340:
    lui $a0, %hi(DrawEmeraldBeamExplosion)
    addiu $a0, $a0, %lo(DrawEmeraldBeamExplosion)
    jal StartEffectTask
     addiu $s3, $s3, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042DA8
     nop
    mult $v0, $s2
    lhu $a2, 0x4($s0)
    sra $v1, $v0, 31
    addiu $a2, $a2, 0x258
    mfhi $a3
    sra $a1, $a3, 7
    subu $a1, $a1, $v1
    sll $a0, $a1, 2
    addu $a0, $a0, $a1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    subu $a2, $a2, $v0
    jal func_80042DA8
     sh $a2, 0x4($s0)
    mult $v0, $s2
    lhu $a2, 0x6($s0)
    sra $v1, $v0, 31
    addiu $a2, $a2, 0x258
    mfhi $a3
    sra $a1, $a3, 7
    subu $a1, $a1, $v1
    sll $a0, $a1, 2
    addu $a0, $a0, $a1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    subu $a2, $a2, $v0
    jal func_80042DA8
     sh $a2, 0x6($s0)
    mult $v0, $s2
    lhu $a2, 0x8($s0)
    sra $v1, $v0, 31
    addiu $a2, $a2, 0x258
    mfhi $a3
    sra $a1, $a3, 7
    subu $a1, $a1, $v1
    sll $a0, $a1, 2
    addu $a0, $a0, $a1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    subu $a2, $a2, $v0
    jal func_80042DA8
     sh $a2, 0x8($s0)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a3
    sra $a0, $a3, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xC00
    mult $s4, $v0
    mflo $a3
    sra $v0, $a3, 12
    jal func_80042DA8
     sh $v0, 0x14($s0)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $a3
    subu $a0, $a3, $a0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    sh $v0, 0x1C($s0)
    slti $v0, $s3, 0x3
    bne $v0, $zero, .L801B1340
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B14C8:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B14E0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B14E0:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B14F0:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
