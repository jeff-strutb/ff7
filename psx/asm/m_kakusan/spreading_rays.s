# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kakusan 801B0580 DrawKakusanDisc
# WHAT IT DOES: Draws the disc of light on the ground under the ball.
# HOW: A flat sprite with three pictures by turns. It gets darker in the last of its 40 frames.
# Entry: nothing; the running task holds place and turn. Exit: the packet pointer moves on.
.section .text.DrawKakusanDisc, "ax", @progbits
.globl DrawKakusanDisc
DrawKakusanDisc:
    addiu $sp, $sp, -0x68
    addu $a1, $zero, $zero
    addiu $a2, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
.L801B05B0:
    sll $v0, $a1, 16
    addiu $a0, $a1, 0x1
    addu $a1, $a0, $zero
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    addu $v1, $a2, $v1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    slti $a0, $a0, 0x3
    sh $zero, 0x4($v1)
    sh $zero, 0x2($v1)
    bne $a0, $zero, .L801B05B0
     sh $zero, 0x0($v1)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    addiu $a1, $sp, 0x24
    jal RotTrans
     addiu $a2, $sp, 0x50
    addiu $a0, $sp, 0x10
    addu $a1, $s0, $zero
    ori $v0, $zero, 0x2000
    sh $v0, 0x20($sp)
    sh $v0, 0x18($sp)
    jal MulMatrix
     sh $v0, 0x10($sp)
    addiu $a0, $s1, 0xC
    addiu $s0, $sp, 0x30
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    addiu $a0, $sp, 0x10
    jal MulMatrix
     addu $a1, $s0, $zero
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $a1, 0x5555
    lui $v0, %hi(kakusan_disc_light)
    lbu $v0, %lo(kakusan_disc_light)($v0)
    lui $a0, %hi(D_801D1814)
    addiu $a0, $a0, %lo(D_801D1814)
    sll $v0, $v0, 4
    lui $at, %hi(D_801D1816)
    sb $v0, %lo(D_801D1816)($at)
    lui $at, %hi(D_801D1815)
    sb $v0, %lo(D_801D1815)($at)
    sb $v0, 0x0($a0)
    lhu $v1, 0x2($s1)
    ori $a1, $a1, 0x5556
    sll $v1, $v1, 16
    sra $t0, $v1, 16
    mult $t0, $a1
    ori $a2, $zero, 0xC
    addiu $a0, $a0, -0x4
    lui $a3, %hi(kakusan_packet_pointer)
    lw $a3, %lo(kakusan_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    subu $t0, $t0, $v1
    lui $at, %hi(D_801D1818)
    sh $t0, %lo(D_801D1818)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(kakusan_packet_pointer)
    sw $v0, %lo(kakusan_packet_pointer)($at)
    bne $v1, $zero, .L801B0744
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x21
    bne $v0, $zero, .L801B0720
     ori $v1, $zero, 0x28
    lui $v0, %hi(kakusan_disc_light)
    lw $v0, %lo(kakusan_disc_light)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(kakusan_disc_light)
    sw $v0, %lo(kakusan_disc_light)($at)
.L801B0720:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0744
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0744:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_kakusan 801B075C DrawKakusanRay
# WHAT IT DOES: Draws one ray.
# HOW: One of two sprites, turned a little away from the way to the targets and as long as three quarters of it. A table gives its pictures; at the
#      end of the table the last four are shown over and over. It gets darker in the last eight of its 40 frames.
# Entry: nothing; the running task holds place, turn (step), length (valueD), which sprite (stepC) and which picture (valueC). Exit: the packet
#        pointer moves on.
.section .text.DrawKakusanRay, "ax", @progbits
.globl DrawKakusanRay
DrawKakusanRay:
    addiu $sp, $sp, -0x98
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x94($sp)
    sw $s2, 0x90($sp)
    sw $s1, 0x8C($sp)
    sw $s0, 0x88($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x20
    bne $v0, $zero, .L801B07A8
     ori $s2, $zero, 0x8
    ori $v0, $zero, 0x28
    subu $s2, $v0, $v1
.L801B07A8:
    addiu $a0, $s1, 0xC
    addiu $s0, $sp, 0x20
    jal RotMatrix
     addu $a1, $s0, $zero
    lui $a0, %hi(kakusan_way_matrix)
    addiu $a0, $a0, %lo(kakusan_way_matrix)
    addu $a1, $s0, $zero
    jal MulMatrix0
     addu $a2, $s0, $zero
    addu $a0, $s0, $zero
    lui $v1, %hi(D_801D1830)
    addiu $v1, $v1, %lo(D_801D1830)
    addiu $a1, $v1, -0x4
    lh $a2, 0x18($s1)
    ori $v0, $zero, 0x3000
    lui $at, %hi(D_801D1834)
    sw $v0, %lo(D_801D1834)($at)
    sw $v0, -0x4($v1)
    jal ScaleMatrix
     sw $a2, 0x0($v1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addu $a1, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x60
    sw $v0, 0x38($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x3C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v1, %hi(kakusan_ray_animation_b)
    addiu $v1, $v1, %lo(kakusan_ray_animation_b)
    lh $v0, 0x16($s1)
    lui $a0, %hi(kakusan_ray_request)
    addiu $a0, $a0, %lo(kakusan_ray_request)
    bne $v0, $zero, .L801B085C
     sll $t0, $s2, 16
    lui $v1, %hi(kakusan_ray_animation_a)
    addiu $v1, $v1, %lo(kakusan_ray_animation_a)
.L801B085C:
    srl $t0, $t0, 12
    ori $a2, $zero, 0xC
    sw $v1, 0x0($a0)
    lh $v1, 0x16($s1)
    lh $v0, 0x14($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $v1, $v1, 2
    lui $at, %hi(kakusan_ray_picture_lists)
    addiu $at, $at, %lo(kakusan_ray_picture_lists)
    addu $at, $at, $v1
    lw $v1, 0x0($at)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v0, 0x0($v0)
    lui $at, %hi(D_801D1826)
    sb $t0, %lo(D_801D1826)($at)
    lui $at, %hi(D_801D1825)
    sb $t0, %lo(D_801D1825)($at)
    lui $at, %hi(D_801D1824)
    sb $t0, %lo(D_801D1824)($at)
    lui $at, %hi(D_801D1828)
    sh $v0, %lo(D_801D1828)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B093C
     nop
    lh $v0, 0x16($s1)
    nop
    bne $v0, $zero, .L801B08F4
     ori $a0, $zero, 0xC
    ori $a0, $zero, 0x14
.L801B08F4:
    lhu $v1, 0x14($s1)
    nop
    addiu $v0, $v1, 0x1
    sh $v0, 0x14($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $a0, .L801B0918
     addiu $v0, $v1, -0x3
    sh $v0, 0x14($s1)
.L801B0918:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B093C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B093C:
    lw $ra, 0x94($sp)
    lw $s2, 0x90($sp)
    lw $s1, 0x8C($sp)
    lw $s0, 0x88($sp)
    addiu $sp, $sp, 0x98
    jr $ra
     nop

# @routine m_kakusan 801B0958 DrawKakusanBall
# WHAT IT DOES: Draws the ball of light.
# HOW: One of four models by turns and a sprite with two pictures over it. Both get darker in the last of the 40 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawKakusanBall, "ax", @progbits
.globl DrawKakusanBall
DrawKakusanBall:
    addiu $sp, $sp, -0x60
    lui $a0, %hi(kakusan_ball_turn)
    addiu $a0, $a0, %lo(kakusan_ball_turn)
    sw $s0, 0x50($sp)
    addiu $s0, $sp, 0x30
    addu $a1, $s0, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s1, $v0, $v1
    lui $a1, %hi(kakusan_ball_scale)
    addiu $a1, $a1, %lo(kakusan_ball_scale)
    jal ScaleMatrix
     addu $a0, $s0, $zero
    lh $v0, 0x4($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x44($sp)
    lh $v0, 0x6($s1)
    addu $a1, $s0, $zero
    sw $v0, 0x48($sp)
    lh $v0, 0x8($s1)
    addiu $a2, $sp, 0x10
    jal CompMatrix
     sw $v0, 0x4C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $v0, %hi(kakusan_ball_light)
    lhu $v0, %lo(kakusan_ball_light)($v0)
    lui $t0, %hi(D_801D189A)
    addiu $t0, $t0, %lo(D_801D189A)
    sll $v0, $v0, 4
    sh $v0, 0x0($t0)
    lh $v1, 0x2($s1)
    addiu $a0, $t0, -0xA
    bgez $v1, .L801B0A0C
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x3
.L801B0A0C:
    ori $a2, $zero, 0xC
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    sll $v0, $v0, 16
    sra $v0, $v0, 14
    lui $a3, %hi(kakusan_packet_pointer)
    lw $a3, %lo(kakusan_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $at, %hi(kakusan_ball_models)
    addiu $at, $at, %lo(kakusan_ball_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, -0xA($t0)
    addiu $a0, $s1, 0x4
    ori $a1, $zero, 0x2000
    lui $at, %hi(kakusan_packet_pointer)
    sw $v0, %lo(kakusan_packet_pointer)($at)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801D1888)
    addiu $v1, $v1, %lo(D_801D1888)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lui $v0, %hi(kakusan_ball_light)
    lbu $v0, %lo(kakusan_ball_light)($v0)
    lui $a3, %hi(kakusan_packet_pointer)
    lw $a3, %lo(kakusan_packet_pointer)($a3)
    sll $v0, $v0, 4
    lui $at, %hi(D_801D188A)
    sb $v0, %lo(D_801D188A)($at)
    lui $at, %hi(D_801D1889)
    sb $v0, %lo(D_801D1889)($at)
    sb $v0, 0x0($v1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x2($s1)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    lui $at, %hi(D_801D188C)
    sh $v1, %lo(D_801D188C)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(kakusan_packet_pointer)
    sw $v0, %lo(kakusan_packet_pointer)($at)
    bne $v1, $zero, .L801B0B44
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x21
    bne $v0, $zero, .L801B0B20
     ori $v1, $zero, 0x28
    lui $v0, %hi(kakusan_ball_light)
    lhu $v0, %lo(kakusan_ball_light)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(kakusan_ball_light)
    sh $v0, %lo(kakusan_ball_light)($at)
.L801B0B20:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0B44
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0B44:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_kakusan 801B0B5C DrawKakusanFlash
# WHAT IT DOES: Draws the flash that opens the attack.
# HOW: A sprite that lies along the way to the targets, stretched to its length, one picture for each frame. It ends after the last picture.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawKakusanFlash, "ax", @progbits
.globl DrawKakusanFlash
DrawKakusanFlash:
    addiu $sp, $sp, -0x70
    lui $a0, %hi(kakusan_flash_turn)
    addiu $a0, $a0, %lo(kakusan_flash_turn)
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    jal RotMatrix
     addu $s1, $v0, $v1
    lui $a0, %hi(kakusan_way_matrix)
    addiu $a0, $a0, %lo(kakusan_way_matrix)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lui $v0, 0x1062
    lui $v1, %hi(kakusan_distance)
    lh $v1, %lo(kakusan_distance)($v1)
    ori $v0, $v0, 0x4DD3
    sll $v1, $v1, 12
    mult $v1, $v0
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x50
    ori $v0, $zero, 0x4000
    sra $v1, $v1, 31
    sw $v0, 0x58($sp)
    sw $v0, 0x54($sp)
    mfhi $v0
    sra $v0, $v0, 7
    subu $v0, $v0, $v1
    jal ScaleMatrix
     sw $v0, 0x50($sp)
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
    lui $v1, %hi(D_801D18D4)
    addiu $v1, $v1, %lo(D_801D18D4)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0C9C
     nop
    lhu $v0, 0x2($s1)
    lui $v1, %hi(kakusan_flash_animation)
    lw $v1, %lo(kakusan_flash_animation)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0C9C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0C9C:
    lw $ra, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_kakusan 801B0CB4 RunKakusan
# WHAT IT DOES: Runs the attack against all targets.
# HOW: Frame 0 starts twenty rays, the flash, the ball, and the disc on the ground, which is turned to the targets. Each of the first 40 frames
#      starts a burst at every target, 400 to 800 from its middle in a random direction. Frame 40 marks and shows the hit on every target and plays
#      the sound. Frame 50 gives the stage its light back and is the end.
# Entry: nothing; the running task holds the ball's place. Exit: nothing.
.section .text.RunKakusan, "ax", @progbits
.globl RunKakusan
RunKakusan:
    addiu $sp, $sp, -0x60
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B1168
     addu $s3, $v0, $v1
    lh $v0, 0x2($s3)
    nop
    bne $v0, $zero, .L801B0F38
     slti $v0, $v0, 0x28
    addu $s2, $zero, $zero
    lui $s1, 0x51EB
    ori $s1, $s1, 0x851F
.L801B0D14:
    lui $a0, %hi(DrawKakusanRay)
    addiu $a0, $a0, %lo(DrawKakusanRay)
    jal StartEffectTask
     ori $s5, $zero, 0x400
    lui $a1, 0x1062
    lui $a0, %hi(kakusan_distance)
    lh $a0, %lo(kakusan_distance)($a0)
    ori $a1, $a1, 0x4DD3
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 11
    mult $v1, $a1
    sll $v0, $v0, 5
    lui $s4, %hi(effect_tasks)
    addiu $s4, $s4, %lo(effect_tasks)
    lhu $a0, 0x4($s3)
    addu $s0, $v0, $s4
    sh $a0, 0x4($s0)
    lhu $v0, 0x6($s3)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s3)
    sra $v1, $v1, 31
    sh $v0, 0x8($s0)
    mfhi $v0
    sra $v0, $v0, 7
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x18($s0)
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xC8
    jal func_80042DA8
     sh $v0, 0xC($s0)
    mult $v0, $s1
    sra $v1, $v0, 31
    sh $s5, 0x10($s0)
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x338
    jal func_80042DA8
     sh $v0, 0xE($s0)
    addu $a1, $v0, $zero
    bgez $a1, .L801B0E0C
     sll $v1, $s2, 16
    addiu $v0, $a1, 0x7
.L801B0E0C:
    addiu $a0, $s2, 0x1
    addu $s2, $a0, $zero
    sra $v0, $v0, 3
    sll $v0, $v0, 3
    subu $v0, $a1, $v0
    sh $v0, 0x14($s0)
    sra $v0, $v1, 16
    srl $v1, $v1, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    slti $a0, $a0, 0x14
    bne $a0, $zero, .L801B0D14
     sh $v0, 0x16($s0)
    lui $a0, %hi(DrawKakusanFlash)
    addiu $a0, $a0, %lo(DrawKakusanFlash)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s3)
    addu $s0, $v0, $s4
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s3)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s3)
    lui $a0, %hi(DrawKakusanBall)
    addiu $a0, $a0, %lo(DrawKakusanBall)
    jal StartEffectTask
     sh $v0, 0x8($s0)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s3)
    addu $s0, $v0, $s4
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s3)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s3)
    lui $a0, %hi(DrawKakusanDisc)
    addiu $a0, $a0, %lo(DrawKakusanDisc)
    jal StartEffectTask
     sh $v0, 0x8($s0)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s3)
    addu $s0, $v0, $s4
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s3)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s3)
    nop
    sh $v0, 0x8($s0)
    lhu $v0, 0x4($s3)
    sh $zero, 0x6($s0)
    sh $v0, 0x4($s0)
    lhu $v0, 0x8($s3)
    sh $s5, 0xC($s0)
    sh $v0, 0x8($s0)
    lui $v1, %hi(kakusan_targets_center)
    lh $v1, %lo(kakusan_targets_center)($v1)
    lh $a0, 0x4($s3)
    lui $v0, %hi(D_801E98F0)
    lh $v0, %lo(D_801E98F0)($v0)
    lh $a1, 0x8($s3)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    sh $v0, 0xE($s0)
    sh $zero, 0x10($s0)
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x28
.L801B0F38:
    beq $v0, $zero, .L801B10C4
     nop
    addu $s2, $zero, $zero
.L801B0F44:
    lui $v1, %hi(kakusan_targets)
    lh $v1, %lo(kakusan_targets)($v1)
    sll $v0, $s2, 16
    sra $s1, $v0, 16
    srav $v1, $v1, $s1
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B10AC
     addiu $v0, $s2, 0x1
    lui $a0, %hi(DrawKakusanSpark)
    addiu $a0, $a0, %lo(DrawKakusanSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    addu $a0, $s1, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    sh $zero, 0x30($sp)
    jal func_80042DA8
     sh $zero, 0x32($sp)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x190
    jal func_80042DA8
     sh $v0, 0x34($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B101C
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B101C:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0x38($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B103C
     addiu $a0, $sp, 0x38
    addiu $v0, $v1, 0xFFF
.L801B103C:
    addiu $a1, $sp, 0x10
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x3A($sp)
    jal RotMatrix
     sh $zero, 0x3C($sp)
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x30
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    lhu $v0, 0x4($s0)
    lhu $v1, 0x30($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x32($sp)
    nop
    addu $v0, $v0, $v1
    lhu $v1, 0x8($s0)
    sh $v0, 0x6($s0)
    lhu $a0, 0x34($sp)
    ori $v0, $zero, 0x1
    sh $v0, 0x16($s0)
    addu $v1, $v1, $a0
    sh $v1, 0x8($s0)
    addiu $v0, $s2, 0x1
.L801B10AC:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0F44
     nop
.L801B10C4:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x28
    bne $v1, $v0, .L801B1138
     nop
    addu $s2, $zero, $zero
.L801B10D8:
    lui $v1, %hi(kakusan_targets)
    lh $v1, %lo(kakusan_targets)($v1)
    sll $v0, $s2, 16
    sra $s0, $v0, 16
    srav $v1, $v1, $s0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B1114
     addiu $v0, $s2, 0x1
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x3A
    jal StartHitMarkScaled
     ori $a2, $zero, 0x1000
    jal ShowTargetHit
     addu $a0, $s0, $zero
    addiu $v0, $s2, 0x1
.L801B1114:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B10D8
     ori $a0, $zero, 0x95
    addiu $a1, $zero, -0x1
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B1138:
    lhu $v0, 0x2($s3)
    ori $v1, $zero, 0x32
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1168
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x14
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B1168:
    lw $ra, 0x58($sp)
    lw $s5, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_kakusan 801B1190 StartKakusanTask
# WHAT IT DOES: Starts the attack.
# HOW: Starts the task for the drawing memory and sends the pictures to the texture memory. One task runs the attack for all targets, from the
#      tenth part in the attacker's list. The way from there to the middle of the targets gives the rays' direction and length. Then it plays the
#      sound and darkens the stage.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartKakusanTask, "ax", @progbits
.globl StartKakusanTask
StartKakusanTask:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s2, 0x20($sp)
    addu $s2, $a1, $zero
    lui $a0, %hi(KakusanPacketBufferTask)
    addiu $a0, $a0, %lo(KakusanPacketBufferTask)
    sw $ra, 0x24($sp)
    jal StartEffectTask
     sw $s1, 0x1C($sp)
    lui $a0, %hi(kakusan_textures)
    addiu $a0, $a0, %lo(kakusan_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(RunKakusan)
    addiu $a0, $a0, %lo(RunKakusan)
    lui $at, %hi(kakusan_targets)
    sh $s0, %lo(kakusan_targets)($at)
    jal StartEffectTask
     sll $s0, $s0, 16
    addu $a0, $s2, $zero
    sll $a1, $s2, 1
    addu $a1, $a1, $s2
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $s2
    sll $v1, $v1, 2
    sll $s1, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s1, $s1, $v0
    lui $at, %hi(D_80151918)
    addiu $at, $at, %lo(D_80151918)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    sra $a0, $s0, 16
    lui $s0, %hi(kakusan_targets_center)
    addiu $s0, $s0, %lo(kakusan_targets_center)
    jal GetTargetsAimCentre
     addu $a1, $s0, $zero
    lhu $v0, 0x0($s0)
    lhu $v1, 0x4($s1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lui $v0, %hi(D_801E98EE)
    lhu $v0, %lo(D_801E98EE)($v0)
    lhu $v1, 0x6($s1)
    addiu $a0, $sp, 0x10
    subu $v0, $v0, $v1
    sh $v0, 0x12($sp)
    lui $v0, %hi(D_801E98F0)
    lhu $v0, %lo(D_801E98F0)($v0)
    lhu $v1, 0x8($s1)
    lui $a1, %hi(kakusan_way_matrix)
    addiu $a1, $a1, %lo(kakusan_way_matrix)
    subu $v0, $v0, $v1
    jal BuildDirectionMatrix
     sh $v0, 0x14($sp)
    lh $v0, 0x10($sp)
    nop
    mult $v0, $v0
    mflo $v1
    lh $v0, 0x12($sp)
    nop
    mult $v0, $v0
    mflo $a0
    lh $v0, 0x14($sp)
    nop
    mult $v0, $v0
    addu $v1, $v1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $v1, $a0
    ori $a0, $zero, 0x131
    addu $a1, $s2, $zero
    lui $at, %hi(kakusan_distance)
    sh $v0, %lo(kakusan_distance)($at)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    ori $a0, $zero, 0xC00
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
