# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wep3 801B0510 DrawEmeraldBeamFlash
# WHAT IT DOES: Draws the flash at the eye when the first shot is near.
# HOW: It faces the camera and grows faster in every frame, up to 7 times its size. It goes dark from frame 1 on and ends after frame 6. While the
#      battle is paused it is drawn but does not go on.
# Entry: nothing; the running task is the flash: valueC is its size. Exit: the packet pointer moves on.
.section .text.DrawEmeraldBeamFlash, "ax", @progbits
.globl DrawEmeraldBeamFlash
DrawEmeraldBeamFlash:
    addiu $sp, $sp, -0x60
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lhu $a2, 0x14($s0)
    addiu $a0, $s0, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 20
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $v0, %hi(emerald_flash_model)
    addiu $v0, $v0, %lo(emerald_flash_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x88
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
    lh $v0, 0x2($s0)
    nop
    blez $v0, .L801B05BC
     addiu $v0, $v0, -0x1
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 6
    subu $v0, $v0, $v1
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B05BC:
    addu $a0, $zero, $zero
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
    lh $v1, 0x2($s0)
    lui $at, %hi(emerald_beam_packets)
    sw $v0, %lo(emerald_beam_packets)($at)
    slti $v1, $v1, 0x6
    bne $v1, $zero, .L801B0608
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0608:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0668
     nop
    lhu $v0, 0x14($s0)
    lhu $v1, 0x16($s0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x7001
    bne $v0, $zero, .L801B0648
     ori $v0, $zero, 0x7000
    sh $v0, 0x14($s0)
.L801B0648:
    lhu $a0, 0x2($s0)
    lhu $v1, 0x16($s0)
    addiu $a0, $a0, 0x1
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    addu $v1, $v1, $v0
    sh $v1, 0x16($s0)
    sh $a0, 0x2($s0)
.L801B0668:
    lw $ra, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_wep3 801B0B4C DrawEmeraldBeamLine
# WHAT IT DOES: Draws one line of light that shoots out of the eye.
# HOW: The sprite is turned from its own axis to the line's direction. The line gets wider for 5 frames and then narrower, and longer all the time.
#      It ends after frame 10. While the battle is paused it is drawn but does not go on.
# Entry: nothing; the running task is the line. Exit: the packet pointer moves on.
.section .text.DrawEmeraldBeamLine, "ax", @progbits
.globl DrawEmeraldBeamLine
DrawEmeraldBeamLine:
    addiu $sp, $sp, -0x70
    lui $a0, %hi(emerald_line_axis)
    addiu $a0, $a0, %lo(emerald_line_axis)
    addiu $a1, $sp, 0x40
    sw $s0, 0x60($sp)
    addiu $s0, $sp, 0x50
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s1, 0x64($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lw $v0, 0x4($s1)
    lw $v1, 0x8($s1)
    lw $a3, 0xC($s1)
    lw $t0, 0x10($s1)
    sw $v0, 0x40($sp)
    sw $v1, 0x44($sp)
    sw $a3, 0x48($sp)
    sw $t0, 0x4C($sp)
    jal AngleBetweenVectors
     addu $a2, $s0, $zero
    addu $a0, $v0, $zero
    addiu $a1, $sp, 0x10
    jal BuildAxisAngleMatrix
     addu $a2, $s0, $zero
    lui $v0, %hi(emerald_beam_eye)
    lh $v0, %lo(emerald_beam_eye)($v0)
    lui $v1, %hi(D_801EB6CA)
    lh $v1, %lo(D_801EB6CA)($v1)
    lui $a0, %hi(D_801EB6CC)
    lh $a0, %lo(D_801EB6CC)($a0)
    sw $v0, 0x24($sp)
    sw $v1, 0x28($sp)
    sw $a0, 0x2C($sp)
    lh $v0, 0x14($s1)
    addiu $a1, $sp, 0x30
    sw $v0, 0x38($sp)
    sw $v0, 0x30($sp)
    lh $v0, 0x18($s1)
    addiu $a0, $sp, 0x10
    jal ScaleMatrix
     sw $v0, 0x34($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addiu $a1, $sp, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(emerald_line_request)
    addiu $a0, $a0, %lo(emerald_line_request)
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
    slti $v1, $v1, 0xA
    bne $v1, $zero, .L801B0C64
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0C64:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0D1C
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x5
    beq $v0, $zero, .L801B0CA4
     nop
    lhu $v0, 0x14($s1)
    lhu $v1, 0x16($s1)
    nop
    addu $v0, $v0, $v1
    j .L801B0CD4
     sh $v0, 0x14($s1)
.L801B0CA4:
    lhu $v0, 0x14($s1)
    lhu $a0, 0x16($s1)
    lhu $v1, 0x16($s1)
    subu $v0, $v0, $a0
    sh $v0, 0x14($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 21
    lh $a0, 0x14($s1)
    addu $v1, $v1, $v0
    bgez $a0, .L801B0CD4
     sh $v1, 0x16($s1)
    sh $zero, 0x14($s1)
.L801B0CD4:
    lhu $v0, 0x18($s1)
    lhu $v1, 0x1A($s1)
    lhu $a0, 0x1A($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x18($s1)
    sll $v0, $a0, 16
    sra $v0, $v0, 21
    lh $v1, 0x18($s1)
    addu $a0, $a0, $v0
    slti $v1, $v1, 0x7001
    bne $v1, $zero, .L801B0D0C
     sh $a0, 0x1A($s1)
    ori $v0, $zero, 0x7000
    sh $v0, 0x18($s1)
.L801B0D0C:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0D1C:
    lw $ra, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_wep3 801B0D34 DrawEmeraldBeamBall
# WHAT IT DOES: Draws one of the balls of light that gather at the eye.
# HOW: It waits its own number of frames first. It turns about x and z, slower in every frame, and grows until its last growing frame. It fades from
#      frame 36 on and ends after frame 44. While the battle is paused it is drawn but does not go on.
# Entry: nothing; the running task is the ball: target is its wait, step.vx and step.vz are its turns, step.vy and step.pad what they change by,
#        valueC its size and otherActor the frame in which it stops growing. Exit: the packet pointer moves on.
.section .text.DrawEmeraldBeamBall, "ax", @progbits
.globl DrawEmeraldBeamBall
DrawEmeraldBeamBall:
    addiu $sp, $sp, -0x60
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x1C($s1)
    nop
    blez $v0, .L801B0D88
     addu $v1, $v0, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0F60
     addiu $v0, $v1, -0x1
    j .L801B0F60
     sh $v0, 0x1C($s1)
.L801B0D88:
    addiu $a0, $sp, 0x10
    lhu $v0, 0xC($s1)
    addiu $s0, $sp, 0x18
    sh $zero, 0x12($sp)
    sh $v0, 0x10($sp)
    lhu $v0, 0x10($s1)
    addu $a1, $s0, $zero
    jal RotMatrix
     sh $v0, 0x14($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x14($s1)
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
    lui $v0, %hi(emerald_ball_model)
    addiu $v0, $v0, %lo(emerald_ball_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x8
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x24
    bne $v0, $zero, .L801B0E7C
     lui $a0, 0x1F80
    addiu $v1, $v1, -0x24
    sll $v1, $v1, 4
    ori $v0, $zero, 0x80
    subu $v0, $v0, $v1
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B0E7C:
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(emerald_beam_packets)
    lw $a3, %lo(emerald_beam_packets)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(emerald_beam_packets)
    sw $v0, %lo(emerald_beam_packets)($at)
    slti $v1, $v1, 0x2C
    bne $v1, $zero, .L801B0EB4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0EB4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0F60
     nop
    lhu $v0, 0xC($s1)
    lhu $v1, 0xE($s1)
    lhu $a0, 0x12($s1)
    addu $v0, $v0, $v1
    lhu $v1, 0x10($s1)
    sh $v0, 0xC($s1)
    lhu $v0, 0xE($s1)
    addu $v1, $v1, $a0
    addiu $v0, $v0, -0x1
    sh $v0, 0xE($s1)
    sll $v0, $v0, 16
    bgtz $v0, .L801B0F04
     sh $v1, 0x10($s1)
    ori $v0, $zero, 0x1
    sh $v0, 0xE($s1)
.L801B0F04:
    lhu $v0, 0x12($s1)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x12($s1)
    sll $v0, $v0, 16
    bgtz $v0, .L801B0F24
     ori $v0, $zero, 0x1
    sh $v0, 0x12($s1)
.L801B0F24:
    lh $v0, 0x2($s1)
    lh $v1, 0x1E($s1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B0F50
     nop
    lhu $v0, 0x14($s1)
    lhu $v1, 0x16($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s1)
.L801B0F50:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0F60:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_wep3 801B1514 StartEmeraldBeamLines
# WHAT IT DOES: Starts the lines of light around the eye.
# HOW: For 27 frames one to four lines begin in every frame, the most in the middle of that time. Each goes in a direction of its own and grows by
#      its own step. Nothing happens while the battle is paused.
# Entry: nothing. Exit: the lines' tasks run.
.section .text.StartEmeraldBeamLines, "ax", @progbits
.globl StartEmeraldBeamLines
StartEmeraldBeamLines:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x30
    sw $ra, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    bne $v0, $zero, .L801B16C8
     sw $s0, 0x18($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lhu $v0, 0x2($s4)
    nop
    sll $a0, $v0, 16
    sra $v1, $a0, 16
    slti $v0, $v1, 0xD
    bne $v0, $zero, .L801B157C
     sra $v0, $a0, 18
    ori $v0, $zero, 0x1A
    subu $v0, $v0, $v1
    sra $v0, $v0, 2
.L801B157C:
    addiu $s2, $v0, 0x1
    beq $s2, $zero, .L801B16A0
     nop
    blez $s2, .L801B16A0
     addu $s1, $zero, $zero
    lui $s3, 0x6666
    ori $s3, $s3, 0x6667
.L801B1598:
    lui $a0, %hi(DrawEmeraldBeamLine)
    addiu $a0, $a0, %lo(DrawEmeraldBeamLine)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $v0, $v1
    addu $v1, $v0, $zero
    bgez $v1, .L801B15D0
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B15D0:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    jal func_80042DA8
     sw $v0, 0x4($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B15F8
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B15F8:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    jal func_80042DA8
     sw $v0, 0x8($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B161C
     addiu $a0, $s0, 0x4
    addiu $v0, $v1, 0x7FF
.L801B161C:
    sra $v0, $v0, 11
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addu $a1, $a0, $zero
    jal func_8003A08C
     sw $v0, 0xC($s0)
    jal func_80042DA8
     addiu $s1, $s1, 0x1
    mult $v0, $s3
    ori $a1, $zero, 0x17C0
    sra $v1, $v0, 31
    mfhi $a2
    sra $a0, $a2, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xA00
    mult $v0, $a1
    mflo $v0
    sra $a1, $v0, 12
    mult $a1, $s3
    sh $zero, 0x18($s0)
    sh $zero, 0x14($s0)
    sra $v0, $v0, 31
    mfhi $a2
    sra $v1, $a2, 1
    subu $v1, $v1, $v0
    slt $v0, $s1, $s2
    sh $v1, 0x16($s0)
    bne $v0, $zero, .L801B1598
     sh $v1, 0x1A($s0)
.L801B16A0:
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x1A
    bne $v0, $zero, .L801B16B8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B16B8:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B16C8:
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
