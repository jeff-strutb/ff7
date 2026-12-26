# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut 801B14F8 DrawBahamutFlash
# WHAT IT DOES: Draws one light in the sky.
# HOW: A sprite turned to the camera that gets brighter for four frames and darker for four more. A task with a state other than 0 would
#      take a second animation, but none is started that way.
# Entry: nothing; the running task holds the place and the size (valueC). Exit: the packet pointer moves on.
.section .text.DrawBahamutFlash, "ax", @progbits
.globl DrawBahamutFlash
DrawBahamutFlash:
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
    lui $v0, 0x1F80
    lui $at, %hi(sky_light_request)
    sw $v0, %lo(sky_light_request)($at)
    slti $v0, $v1, 0x4
    bne $v0, $zero, .L801B1560
     sll $v0, $v1, 5
    addiu $v1, $v1, -0x4
    slti $v0, $v1, 0x4
    beq $v0, $zero, .L801B1580
     sll $v0, $v1, 7
    subu $v0, $zero, $v0
    bgez $v0, .L801B1558
     nop
    addiu $v0, $v0, 0x3
.L801B1558:
    sra $v0, $v0, 2
    addiu $v0, $v0, -0x80
.L801B1560:
    lui $at, %hi(D_1F800006)
    sb $v0, %lo(D_1F800006)($at)
    lui $at, %hi(D_1F800005)
    sb $v0, %lo(D_1F800005)($at)
    lui $at, %hi(D_1F800004)
    sb $v0, %lo(D_1F800004)($at)
    j .L801B158C
     nop
.L801B1580:
    addiu $v0, $zero, -0x1
    j .L801B1620
     sh $v0, 0x0($s0)
.L801B158C:
    lui $a1, %hi(sky_light_other_animation)
    addiu $a1, $a1, %lo(sky_light_other_animation)
    lh $v0, 0x0($s0)
    lui $v1, %hi(sky_light_request)
    lw $v1, %lo(sky_light_request)($v1)
    bne $v0, $zero, .L801B15B0
     addiu $a0, $s0, 0x4
    lui $a1, %hi(sky_light_animation)
    addiu $a1, $a1, %lo(sky_light_animation)
.L801B15B0:
    ori $v0, $zero, 0x2E
    sb $v0, 0x7($v1)
    lui $v0, %hi(sky_light_request)
    lw $v0, %lo(sky_light_request)($v0)
    sw $a1, 0x0($v1)
    sh $zero, 0x8($v0)
    lh $a1, 0x14($s0)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    ori $a2, $zero, 0xC
    lui $a0, %hi(sky_light_request)
    lw $a0, %lo(sky_light_request)($a0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B1620
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B1620:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_vahamut 801B1634 StartBahamutFlashes
# WHAT IT DOES: Lets lights flash in the sky for 41 frames.
# HOW: Two in each frame, 20000 above the place of the summon and up to 1000 to each side, with random sizes.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.StartBahamutFlashes, "ax", @progbits
.globl StartBahamutFlashes
StartBahamutFlashes:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B17D8
     addu $s5, $v0, $v1
    lui $s3, %hi(D_1F800004)
    lui $s1, 0x1F80
    ori $s1, $s1, 0x8
    lui $s6, 0x1F80
    ori $s6, $s6, 0x18
    lui $s0, %hi(summon_space)
    addiu $s0, $s0, %lo(summon_space)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $s2, $zero, $zero
    lui $s4, 0x1062
    ori $s4, $s4, 0x4DD3
.L801B16B4:
    lui $a0, %hi(DrawBahamutFlash)
    addiu $a0, $a0, %lo(DrawBahamutFlash)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s0, $v0, $v1
    mult $v0, $s4
    addiu $v1, $zero, -0x4E20
    sh $v1, %lo(D_1F800002)($s3)
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x3E8
    jal func_80042BE0
     sh $v0, %lo(D_1F800000)($s3)
    mult $v0, $s4
    addu $a0, $s3, $zero
    sra $v1, $v0, 31
    addu $a2, $s6, $zero
    mfhi $a1
    sra $a1, $a1, 7
    subu $a1, $a1, $v1
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x3E8
    addu $a1, $s1, $zero
    jal RotTrans
     sh $v0, %lo(D_1F800004)($s3)
    lhu $v0, 0x0($s1)
    nop
    sh $v0, 0x4($s0)
    lhu $v0, 0x4($s1)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s1)
    jal func_80042BE0
     sh $v0, 0x8($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1790
     addiu $s2, $s2, 0x1
    addiu $v0, $v1, 0xFFF
.L801B1790:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x1000
    sh $v0, 0x14($s0)
    slti $v0, $s2, 0x2
    bne $v0, $zero, .L801B16B4
     nop
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x29
    bne $v0, $zero, .L801B17D8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B17D8:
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

# @routine m_vahamut 801B1804 SkyOpenPrepare
# WHAT IT DOES: Works out how far each point of the sky moves in a frame while it opens.
# HOW: A fortieth of the way from the closed shape to the open one. The closed sky is flat, the open one a hollow that rises in its middle.
#      It opens for 30 frames only, so it stops at three quarters.
# Entry: nothing. Exit: the steps sky_point_steps.
.section .text.SkyOpenPrepare, "ax", @progbits
.globl SkyOpenPrepare
SkyOpenPrepare:
    lui $a2, 0x6666
    ori $a2, $a2, 0x6667
    lui $a1, %hi(D_801D403C)
    addiu $a1, $a1, %lo(D_801D403C)
    addu $a0, $zero, $zero
.L801B1818:
    lui $at, %hi(sky_open_shape)
    addiu $at, $at, %lo(sky_open_shape)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    lh $v0, 0x0($a1)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a2
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 4
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D5D56)
    addiu $at, $at, %lo(D_801D5D56)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    lui $at, %hi(sky_point_steps)
    addiu $at, $at, %lo(sky_point_steps)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lh $v0, 0x2($a1)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a2
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 4
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D5D58)
    addiu $at, $at, %lo(D_801D5D58)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    lui $at, %hi(D_801EF362)
    addiu $at, $at, %lo(D_801EF362)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lh $v0, 0x4($a1)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a2
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 4
    subu $v0, $v0, $v1
    lui $at, %hi(D_801EF364)
    addiu $at, $at, %lo(D_801EF364)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    addiu $a0, $a0, 0x8
    slti $v0, $a0, 0x908
    bne $v0, $zero, .L801B1818
     addiu $a1, $a1, 0x8
    jr $ra
     nop

# @routine m_vahamut 801B18F0 DrawBahamutSky
# WHAT IT DOES: Draws the sky above the summon and opens it.
# HOW: The same model is drawn twice, 100 apart in height and turning opposite ways, at twice its size: the upper one solid
#      and at the farthest depth, the lower one half clear. It comes out of the dark from frame 10 to 35, stays for 50 frames and goes dark
#      again in 60. From frame 35 on its points move for 30 frames.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawBahamutSky, "ax", @progbits
.globl DrawBahamutSky
DrawBahamutSky:
    addiu $sp, $sp, -0x38
    sw $s5, 0x24($sp)
    lui $s5, 0x1F80
    ori $s5, $s5, 0x20
    sw $fp, 0x30($sp)
    lui $fp, 0x1F80
    ori $fp, $fp, 0x40
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s7, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s6, $v0, $v1
    lh $v0, 0x2($s6)
    nop
    bne $v0, $zero, .L801B195C
     lui $s7, %hi(D_1F800018)
    jal SkyOpenPrepare
     nop
.L801B195C:
    lh $v1, 0x2($s6)
    nop
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B1A00
     ori $v0, $zero, 0x1000
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0x19
    beq $v0, $zero, .L801B19A8
     lui $v0, 0x51EB
    ori $v0, $v0, 0x851F
    sll $v1, $v1, 12
    subu $v1, $zero, $v1
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    j .L801B1A00
     addiu $v0, $v0, 0x1000
.L801B19A8:
    addiu $v1, $v1, -0x19
    slti $v0, $v1, 0x32
    beq $v0, $zero, .L801B19C8
     addiu $v1, $v1, -0x32
    lui $at, %hi(D_801EF12E)
    sh $zero, %lo(D_801EF12E)($at)
    j .L801B1A08
     nop
.L801B19C8:
    slti $v0, $v1, 0x3C
    bne $v0, $zero, .L801B19E0
     lui $v0, 0x8888
    addiu $v0, $zero, -0x1
    j .L801B1C14
     sh $v0, 0x0($s6)
.L801B19E0:
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 5
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
.L801B1A00:
    lui $at, %hi(D_801EF12E)
    sh $v0, %lo(D_801EF12E)($at)
.L801B1A08:
    lui $s2, %hi(D_801EF136)
    addiu $s2, $s2, %lo(D_801EF136)
    addiu $s4, $s2, -0x2
    addu $a0, $s4, $zero
    addiu $v0, $zero, -0x4E84
    sw $zero, %lo(D_1F800014)($s7)
    sw $v0, %lo(D_1F800018)($s7)
    sw $zero, %lo(D_1F80001C)($s7)
    lh $v0, 0x2($s6)
    addu $a1, $s7, $zero
    sll $v0, $v0, 4
    jal RotMatrixYXZ
     sh $v0, 0x0($s2)
    addu $a0, $s7, $zero
    addu $a1, $fp, $zero
    ori $s0, $zero, 0x2000
    sw $s0, 0x8($fp)
    sw $s0, 0x4($fp)
    jal ScaleMatrix
     sw $s0, 0x0($fp)
    lui $a0, %hi(summon_space)
    addiu $a0, $a0, %lo(summon_space)
    addu $a1, $s7, $zero
    jal CompMatrix
     addu $a2, $s5, $zero
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s5, $zero
    jal CompMatrix
     addu $a2, $s5, $zero
    jal SetRotMatrix
     addu $a0, $s5, $zero
    jal SetTransMatrix
     addu $a0, $s5, $zero
    lui $s1, %hi(D_801EF128)
    addiu $s1, $s1, %lo(D_801EF128)
    addiu $s3, $s1, -0x4
    addu $a0, $s3, $zero
    addu $a2, $zero, $zero
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $v0, $zero, 0xA0
    sw $v0, 0x0($s1)
    jal DrawEffectModel
     addiu $a1, $a1, 0x406C
    addu $a0, $s4, $zero
    addiu $v1, $zero, -0x4E20
    sw $v1, %lo(D_1F800018)($s7)
    lh $v1, 0x2($s6)
    addu $a1, $s7, $zero
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    sll $v1, $v1, 4
    subu $v1, $zero, $v1
    jal RotMatrixYXZ
     sh $v1, 0x0($s2)
    addu $a0, $s7, $zero
    addu $a1, $fp, $zero
    sw $s0, 0x8($a1)
    sw $s0, 0x4($a1)
    jal ScaleMatrix
     sw $s0, 0x0($a1)
    lui $a0, %hi(summon_view)
    addiu $a0, $a0, %lo(summon_view)
    addu $a1, $s7, $zero
    jal CompMatrix
     addu $a2, $s5, $zero
    jal SetRotMatrix
     addu $a0, $s5, $zero
    jal SetTransMatrix
     addu $a0, $s5, $zero
    addu $a0, $s3, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $v0, $zero, 0xA8
    sw $v0, 0x0($s1)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B1C14
     nop
    lh $v1, 0x2($s6)
    nop
    slti $v0, $v1, 0x23
    bne $v0, $zero, .L801B1C04
     addiu $v1, $v1, -0x23
    slti $v0, $v1, 0x1E
    beq $v0, $zero, .L801B1C04
     nop
    lui $a0, %hi(D_801D403C)
    addiu $a0, $a0, %lo(D_801D403C)
    addu $a1, $zero, $zero
.L801B1B98:
    lhu $v0, 0x0($a0)
    lui $at, %hi(sky_point_steps)
    addiu $at, $at, %lo(sky_point_steps)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lhu $v0, 0x2($a0)
    lui $at, %hi(D_801EF362)
    addiu $at, $at, %lo(D_801EF362)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x2($a0)
    lhu $v0, 0x4($a0)
    lui $at, %hi(D_801EF364)
    addiu $at, $at, %lo(D_801EF364)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    addiu $a1, $a1, 0x8
    addu $v0, $v0, $v1
    sh $v0, 0x4($a0)
    slti $v0, $a1, 0x908
    bne $v0, $zero, .L801B1B98
     addiu $a0, $a0, 0x8
.L801B1C04:
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s6)
.L801B1C14:
    lw $ra, 0x34($sp)
    lw $fp, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
