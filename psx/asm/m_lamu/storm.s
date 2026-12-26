# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_lamu 801B1090 DrawRamuhBoltFrame
# WHAT IT DOES: Draws one frame of an animated sprite whose pieces are measured in units of 8.
# HOW: Steps over the frames before it. Each piece is a textured quad in the plane of the matrix that is set; it can be mirrored, and it can
#      be larger on the screen than in the texture. A piece with a corner too far out is left out.
# Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets. The table
#        given is not used, the battle's own is. Exit: the place behind the last packet.
.section .text.DrawRamuhBoltFrame, "ax", @progbits
.globl DrawRamuhBoltFrame
DrawRamuhBoltFrame:
    addiu $sp, $sp, -0x80
    addu $t0, $a0, $zero
    sw $s2, 0x60($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x300
    sw $s3, 0x64($sp)
    addu $s3, $a3, $zero
    sw $s5, 0x6C($sp)
    addu $s5, $zero, $zero
    sw $ra, 0x7C($sp)
    sw $fp, 0x78($sp)
    sw $s7, 0x74($sp)
    sw $s6, 0x70($sp)
    sw $s4, 0x68($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sw $a2, 0x30($sp)
    lw $v0, 0x0($t0)
    lhu $a0, 0x8($t0)
    nop
    blez $a0, .L801B110C
     addiu $s4, $v0, 0x8
.L801B10E8:
    lh $v0, 0x2($s4)
    addiu $s5, $s5, 0x1
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addiu $v1, $v1, 0x4
    slt $v0, $s5, $a0
    bne $v0, $zero, .L801B10E8
     addu $s4, $s4, $v1
.L801B110C:
    lh $t1, 0x2($s4)
    addiu $s4, $s4, 0x4
    addu $s5, $zero, $zero
    blez $t1, .L801B1368
     sw $t1, 0x38($sp)
    lui $fp, 0xFF
    ori $fp, $fp, 0xFFFF
    addiu $s1, $s4, 0xA
    addiu $s0, $s3, 0x1D
.L801B1130:
    addiu $a1, $s2, 0x8
    addiu $a2, $s2, 0x10
    addiu $a3, $s2, 0x18
    lbu $a0, 0x6($s1)
    lhu $v0, -0x6($s1)
    lbu $v1, 0x8($s1)
    sll $v0, $v0, 3
    sh $v0, 0x10($s2)
    sh $v0, 0x0($s2)
    lhu $v0, -0x6($s1)
    addu $s6, $a0, $zero
    addu $v0, $a0, $v0
    sll $v0, $v0, 3
    sh $v0, 0x18($s2)
    sh $v0, 0x8($s2)
    lhu $v0, -0x4($s1)
    addu $s7, $v1, $zero
    sll $v0, $v0, 3
    sh $v0, 0xA($s2)
    sh $v0, 0x2($s2)
    lhu $a0, -0x4($s1)
    addiu $v0, $s3, 0x8
    sh $zero, 0x1C($s2)
    sh $zero, 0x14($s2)
    sh $zero, 0xC($s2)
    sh $zero, 0x4($s2)
    sw $v0, 0x10($sp)
    addiu $v0, $s3, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s3, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s3, 0x20
    sw $v0, 0x1C($sp)
    addiu $v0, $sp, 0x28
    sw $v0, 0x20($sp)
    addiu $v0, $sp, 0x2C
    sw $v0, 0x24($sp)
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $a0, $s2, $zero
    sh $v1, 0x1A($s2)
    sh $v1, 0x12($s2)
    jal RotAverage4
     sw $t0, 0x50($sp)
    addu $a1, $v0, $zero
    lui $v1, 0x6
    lw $v0, 0x2C($sp)
    lw $t0, 0x50($sp)
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B1350
     lui $v0, 0x900
    sw $v0, 0x0($s3)
    lw $v0, 0x4($t0)
    nop
    sw $v0, -0x19($s0)
    lhu $v0, 0x4($s1)
    nop
    sh $v0, -0xF($s0)
    lhu $v0, 0x2($s1)
    nop
    sh $v0, -0x7($s0)
    lh $a0, 0x0($s4)
    nop
    andi $v0, $a0, 0x200
    beq $v0, $zero, .L801B1248
     sw $a0, 0x2C($sp)
    lhu $v0, 0x6($s1)
    lhu $v1, 0x8($s1)
    srl $s6, $v0, 8
    srl $s7, $v1, 8
.L801B1248:
    andi $v0, $a0, 0x1
    beq $v0, $zero, .L801B1278
     nop
    lbu $v0, -0x2($s1)
    nop
    addu $v0, $s6, $v0
    addiu $v0, $v0, -0x1
    sb $v0, -0x1($s0)
    sb $v0, -0x11($s0)
    lbu $v0, -0x2($s1)
    j .L801B1298
     sb $v0, 0x7($s0)
.L801B1278:
    lbu $v0, -0x2($s1)
    nop
    sb $v0, -0x1($s0)
    sb $v0, -0x11($s0)
    lbu $v0, -0x2($s1)
    nop
    addu $v0, $s6, $v0
    sb $v0, 0x7($s0)
.L801B1298:
    sb $v0, -0x9($s0)
    lw $v0, 0x2C($sp)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L801B12D4
     nop
    lbu $v0, 0x0($s1)
    nop
    addu $v0, $s7, $v0
    addiu $v0, $v0, -0x1
    sb $v0, -0x8($s0)
    sb $v0, -0x10($s0)
    lbu $v0, 0x0($s1)
    j .L801B12F4
     sb $v0, 0x8($s0)
.L801B12D4:
    lbu $v0, 0x0($s1)
    nop
    sb $v0, -0x8($s0)
    sb $v0, -0x10($s0)
    lbu $v0, 0x0($s1)
    nop
    addu $v0, $s7, $v0
    sb $v0, 0x8($s0)
.L801B12F4:
    sb $v0, 0x0($s0)
    addiu $s0, $s0, 0x28
    ori $a0, $zero, 0xE
    lw $t1, 0x30($sp)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lw $v1, 0x0($s3)
    subu $a0, $a0, $t1
    srav $a0, $a1, $a0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    lui $a1, 0xFF00
    lw $v0, 0x70($a0)
    and $v1, $v1, $a1
    and $v0, $v0, $fp
    or $v1, $v1, $v0
    sw $v1, 0x0($s3)
    and $v1, $s3, $fp
    lw $v0, 0x70($a0)
    addiu $s3, $s3, 0x28
    and $v0, $v0, $a1
    or $v0, $v0, $v1
    sw $v0, 0x70($a0)
.L801B1350:
    addiu $s1, $s1, 0x14
    lw $t1, 0x38($sp)
    addiu $s5, $s5, 0x1
    slt $v0, $s5, $t1
    bne $v0, $zero, .L801B1130
     addiu $s4, $s4, 0x14
.L801B1368:
    addu $v0, $s3, $zero
    lw $ra, 0x7C($sp)
    lw $fp, 0x78($sp)
    lw $s7, 0x74($sp)
    lw $s6, 0x70($sp)
    lw $s5, 0x6C($sp)
    lw $s4, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine m_lamu 801B13A0 DrawRamuhBurstFrame
# WHAT IT DOES: Draws one frame of an animated sprite whose pieces are measured in units of 32.
# HOW: Steps over the frames before it. Each piece is a textured quad in the plane of the matrix that is set; it can be mirrored, and it can
#      be larger on the screen than in the texture. A piece with a corner too far out is left out.
# Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets. The table
#        given is not used, the battle's own is. Exit: the place behind the last packet.
.section .text.DrawRamuhBurstFrame, "ax", @progbits
.globl DrawRamuhBurstFrame
DrawRamuhBurstFrame:
    addiu $sp, $sp, -0x80
    addu $t0, $a0, $zero
    sw $s2, 0x60($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x300
    sw $s3, 0x64($sp)
    addu $s3, $a3, $zero
    sw $s5, 0x6C($sp)
    addu $s5, $zero, $zero
    sw $ra, 0x7C($sp)
    sw $fp, 0x78($sp)
    sw $s7, 0x74($sp)
    sw $s6, 0x70($sp)
    sw $s4, 0x68($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sw $a2, 0x30($sp)
    lw $v0, 0x0($t0)
    lhu $a0, 0x8($t0)
    nop
    blez $a0, .L801B141C
     addiu $s4, $v0, 0x8
.L801B13F8:
    lh $v0, 0x2($s4)
    addiu $s5, $s5, 0x1
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addiu $v1, $v1, 0x4
    slt $v0, $s5, $a0
    bne $v0, $zero, .L801B13F8
     addu $s4, $s4, $v1
.L801B141C:
    lh $t1, 0x2($s4)
    addiu $s4, $s4, 0x4
    addu $s5, $zero, $zero
    blez $t1, .L801B1678
     sw $t1, 0x38($sp)
    lui $fp, 0xFF
    ori $fp, $fp, 0xFFFF
    addiu $s1, $s4, 0xA
    addiu $s0, $s3, 0x1D
.L801B1440:
    addiu $a1, $s2, 0x8
    addiu $a2, $s2, 0x10
    addiu $a3, $s2, 0x18
    lbu $a0, 0x6($s1)
    lhu $v0, -0x6($s1)
    lbu $v1, 0x8($s1)
    sll $v0, $v0, 5
    sh $v0, 0x10($s2)
    sh $v0, 0x0($s2)
    lhu $v0, -0x6($s1)
    addu $s6, $a0, $zero
    addu $v0, $a0, $v0
    sll $v0, $v0, 5
    sh $v0, 0x18($s2)
    sh $v0, 0x8($s2)
    lhu $v0, -0x4($s1)
    addu $s7, $v1, $zero
    sll $v0, $v0, 5
    sh $v0, 0xA($s2)
    sh $v0, 0x2($s2)
    lhu $a0, -0x4($s1)
    addiu $v0, $s3, 0x8
    sh $zero, 0x1C($s2)
    sh $zero, 0x14($s2)
    sh $zero, 0xC($s2)
    sh $zero, 0x4($s2)
    sw $v0, 0x10($sp)
    addiu $v0, $s3, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s3, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s3, 0x20
    sw $v0, 0x1C($sp)
    addiu $v0, $sp, 0x28
    sw $v0, 0x20($sp)
    addiu $v0, $sp, 0x2C
    sw $v0, 0x24($sp)
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    addu $a0, $s2, $zero
    sh $v1, 0x1A($s2)
    sh $v1, 0x12($s2)
    jal RotAverage4
     sw $t0, 0x50($sp)
    addu $a1, $v0, $zero
    lui $v1, 0x6
    lw $v0, 0x2C($sp)
    lw $t0, 0x50($sp)
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B1660
     lui $v0, 0x900
    sw $v0, 0x0($s3)
    lw $v0, 0x4($t0)
    nop
    sw $v0, -0x19($s0)
    lhu $v0, 0x4($s1)
    nop
    sh $v0, -0xF($s0)
    lhu $v0, 0x2($s1)
    nop
    sh $v0, -0x7($s0)
    lh $a0, 0x0($s4)
    nop
    andi $v0, $a0, 0x200
    beq $v0, $zero, .L801B1558
     sw $a0, 0x2C($sp)
    lhu $v0, 0x6($s1)
    lhu $v1, 0x8($s1)
    srl $s6, $v0, 8
    srl $s7, $v1, 8
.L801B1558:
    andi $v0, $a0, 0x1
    beq $v0, $zero, .L801B1588
     nop
    lbu $v0, -0x2($s1)
    nop
    addu $v0, $s6, $v0
    addiu $v0, $v0, -0x1
    sb $v0, -0x1($s0)
    sb $v0, -0x11($s0)
    lbu $v0, -0x2($s1)
    j .L801B15A8
     sb $v0, 0x7($s0)
.L801B1588:
    lbu $v0, -0x2($s1)
    nop
    sb $v0, -0x1($s0)
    sb $v0, -0x11($s0)
    lbu $v0, -0x2($s1)
    nop
    addu $v0, $s6, $v0
    sb $v0, 0x7($s0)
.L801B15A8:
    sb $v0, -0x9($s0)
    lw $v0, 0x2C($sp)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L801B15E4
     nop
    lbu $v0, 0x0($s1)
    nop
    addu $v0, $s7, $v0
    addiu $v0, $v0, -0x1
    sb $v0, -0x8($s0)
    sb $v0, -0x10($s0)
    lbu $v0, 0x0($s1)
    j .L801B1604
     sb $v0, 0x8($s0)
.L801B15E4:
    lbu $v0, 0x0($s1)
    nop
    sb $v0, -0x8($s0)
    sb $v0, -0x10($s0)
    lbu $v0, 0x0($s1)
    nop
    addu $v0, $s7, $v0
    sb $v0, 0x8($s0)
.L801B1604:
    sb $v0, 0x0($s0)
    addiu $s0, $s0, 0x28
    ori $a0, $zero, 0xE
    lw $t1, 0x30($sp)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lw $v1, 0x0($s3)
    subu $a0, $a0, $t1
    srav $a0, $a1, $a0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    lui $a1, 0xFF00
    lw $v0, 0x70($a0)
    and $v1, $v1, $a1
    and $v0, $v0, $fp
    or $v1, $v1, $v0
    sw $v1, 0x0($s3)
    and $v1, $s3, $fp
    lw $v0, 0x70($a0)
    addiu $s3, $s3, 0x28
    and $v0, $v0, $a1
    or $v0, $v0, $v1
    sw $v0, 0x70($a0)
.L801B1660:
    addiu $s1, $s1, 0x14
    lw $t1, 0x38($sp)
    addiu $s5, $s5, 0x1
    slt $v0, $s5, $t1
    bne $v0, $zero, .L801B1440
     addiu $s4, $s4, 0x14
.L801B1678:
    addu $v0, $s3, $zero
    lw $ra, 0x7C($sp)
    lw $fp, 0x78($sp)
    lw $s7, 0x74($sp)
    lw $s6, 0x70($sp)
    lw $s5, 0x6C($sp)
    lw $s4, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine m_lamu 801B16B0 ShakeRamuhCamera
# WHAT IT DOES: A task that shakes the camera from side to side.
# HOW: The eye and the point it looks at move one way in one frame and the other way in the next.
# Entry: nothing; the running task's state is how far they move, and -1 ends it. Exit: nothing.
.section .text.ShakeRamuhCamera, "ax", @progbits
.globl ShakeRamuhCamera
ShakeRamuhCamera:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $a1, $v0, $v1
    lhu $v0, 0x2($a1)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B1710
     nop
    lui $a0, %hi(camera_eye)
    addiu $a0, $a0, %lo(camera_eye)
    lhu $v0, 0x0($a0)
    lhu $v1, 0x0($a1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lui $a0, %hi(camera_target)
    addiu $a0, $a0, %lo(camera_target)
    lhu $v0, 0x0($a0)
    lhu $v1, 0x0($a1)
    j .L801B1744
     addu $v0, $v0, $v1
.L801B1710:
    lui $a0, %hi(camera_eye)
    addiu $a0, $a0, %lo(camera_eye)
    lhu $v0, 0x0($a0)
    lhu $v1, 0x0($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lui $a0, %hi(camera_target)
    addiu $a0, $a0, %lo(camera_target)
    lhu $v0, 0x0($a0)
    lhu $v1, 0x0($a1)
    nop
    subu $v0, $v0, $v1
.L801B1744:
    sh $v0, 0x0($a0)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B176C
     nop
    lhu $v0, 0x2($a1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($a1)
.L801B176C:
    jr $ra
     nop

# @routine m_lamu 801B1774 SetRamuhCameraShake
# WHAT IT DOES: Sets how strongly the camera shakes.
# HOW: Starts the task that shakes it when there is none yet. The task's state is the strength.
# Entry: the strength; 0 ends the shaking. Exit: the task in ramuh_camera_shake.
.section .text.SetRamuhCameraShake, "ax", @progbits
.globl SetRamuhCameraShake
SetRamuhCameraShake:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $s0, $zero, .L801B17D4
     sw $ra, 0x14($sp)
    lui $v0, %hi(ramuh_camera_shake)
    lw $v0, %lo(ramuh_camera_shake)($v0)
    nop
    bne $v0, $zero, .L801B17CC
     nop
    lui $a0, %hi(ShakeRamuhCamera)
    addiu $a0, $a0, %lo(ShakeRamuhCamera)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(ramuh_camera_shake)
    sw $v0, %lo(ramuh_camera_shake)($at)
    lui $v0, %hi(ramuh_camera_shake)
    lw $v0, %lo(ramuh_camera_shake)($v0)
.L801B17CC:
    j .L801B17EC
     sh $s0, 0x0($v0)
.L801B17D4:
    lui $v1, %hi(ramuh_camera_shake)
    lw $v1, %lo(ramuh_camera_shake)($v1)
    nop
    beq $v1, $zero, .L801B17EC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($v1)
.L801B17EC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_lamu 801B1800 DrawRamuhGroundSpark
# WHAT IT DOES: A task that draws a spark where the lightning strikes.
# HOW: Eight pictures side by side in the texture, one for each frame, at the height of the place ramuh_strike_place points to.
# Entry: nothing; the running task has the place. Exit: nothing.
.section .text.DrawRamuhGroundSpark, "ax", @progbits
.globl DrawRamuhGroundSpark
DrawRamuhGroundSpark:
    addiu $sp, $sp, -0x20
    ori $a1, $zero, 0x4000
    addiu $a2, $zero, -0x80
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(ramuh_strike_place)
    lw $a0, %lo(ramuh_strike_place)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x2($a0)
    lui $s0, %hi(D_801E7CA0)
    addiu $s0, $s0, %lo(D_801E7CA0)
    sh $v0, 0x6($s1)
    lh $v0, 0x2($s1)
    addiu $a0, $s1, 0x4
    sll $v0, $v0, 5
    jal PlaceScaledBillboard
     sb $v0, 0x0($s0)
    addiu $a0, $s0, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B18BC
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L801B18BC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B18BC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_lamu 801B18D4 DrawRamuhStrike
# WHAT IT DOES: A task that draws one bolt of the storm at the place ramuh_strike_place points to.
# HOW: The bolt stands in the summon's space with the task's turn and is then turned to the camera. Four pictures follow each other backwards.
# Entry: nothing; the running task has the turn, and in frame the number of frames it still lasts. Exit: nothing.
.section .text.DrawRamuhStrike, "ax", @progbits
.globl DrawRamuhStrike
DrawRamuhStrike:
    addiu $sp, $sp, -0x18
    lui $a1, 0x1F80
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal RotMatrixYXZ
     addiu $a0, $s0, 0xC
    lui $v0, %hi(ramuh_strike_place)
    lw $v0, %lo(ramuh_strike_place)($v0)
    nop
    lh $v1, 0x0($v0)
    lui $a0, %hi(ramuh_scene_matrix)
    addiu $a0, $a0, %lo(ramuh_scene_matrix)
    lui $at, %hi(D_1F800014)
    sw $v1, %lo(D_1F800014)($at)
    lh $v1, 0x2($v0)
    lui $a1, 0x1F80
    lui $at, %hi(D_1F800018)
    sw $v1, %lo(D_1F800018)($at)
    lh $v0, 0x4($v0)
    nop
    lui $at, %hi(D_1F80001C)
    sw $v0, %lo(D_1F80001C)($at)
    jal CompMatrix
     lui $a2, 0x1F80
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, 0x1F80
    jal CompMatrix
     lui $a2, 0x1F80
    jal OrthonormalizeFromSecondColumn
     lui $a0, 0x1F80
    lui $a1, %hi(ramuh_strike_scale)
    addiu $a1, $a1, %lo(ramuh_strike_scale)
    jal ScaleMatrix
     lui $a0, 0x1F80
    jal SetRotMatrix
     lui $a0, 0x1F80
    jal SetTransMatrix
     lui $a0, 0x1F80
    lui $t0, %hi(D_801E7CB4)
    addiu $t0, $t0, %lo(D_801E7CB4)
    addiu $a0, $t0, -0x8
    ori $a2, $zero, 0xC
    ori $v0, $zero, 0x3
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v1, 0x2($s0)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    andi $v1, $v1, 0x3
    subu $v0, $v0, $v1
    jal DrawRamuhBoltFrame
     sh $v0, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B19FC
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    bne $v0, $zero, .L801B19FC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B19FC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_lamu 801B1A10 RunRamuhStorm
# WHAT IT DOES: A task that keeps the storm going for 157 frames.
# HOW: A bolt with a turn of its own in every frame, and a spark near the place it strikes in every fourth one.
# Entry: nothing. Exit: the tasks it starts.
.section .text.RunRamuhStorm, "ax", @progbits
.globl RunRamuhStorm
RunRamuhStorm:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $sp, $sp, -0x30
    sw $s3, 0x24($sp)
    lui $s3, 0x1F80
    sw $s0, 0x18($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $s2, 0x20($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $s0
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    ori $s3, $s3, 0x8
    sw $ra, 0x28($sp)
    bne $v0, $zero, .L801B1C04
     sw $s1, 0x1C($sp)
    lui $a0, %hi(DrawRamuhStrike)
    addiu $a0, $a0, %lo(DrawRamuhStrike)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    sh $zero, 0x8($s1)
    sh $zero, 0x6($s1)
    jal func_80042DA8
     sh $zero, 0x4($s1)
    andi $v0, $v0, 0x3FF
    addiu $v0, $v0, -0x200
    sh $v0, 0xC($s1)
    jal func_80042DA8
     sh $zero, 0xE($s1)
    andi $v0, $v0, 0x3FF
    addiu $v0, $v0, -0x200
    sh $v0, 0x10($s1)
    ori $v0, $zero, 0x3
    sh $v0, 0x2($s1)
    lhu $v0, 0x2($s2)
    nop
    andi $v0, $v0, 0x3
    bne $v0, $zero, .L801B1BDC
     nop
    lui $a0, %hi(DrawRamuhGroundSpark)
    addiu $a0, $a0, %lo(DrawRamuhGroundSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    jal func_80042DA8
     addu $s1, $v0, $s0
    lui $s0, 0x51EB
    ori $s0, $s0, 0x851F
    mult $v0, $s0
    sra $v1, $v0, 31
    lui $a1, %hi(ramuh_strike_place)
    lw $a1, %lo(ramuh_strike_place)($a1)
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lhu $a0, 0x0($a1)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x32
    lui $at, %hi(D_1F800000)
    sh $a0, %lo(D_1F800000)($at)
    lhu $v0, 0x2($a1)
    nop
    lui $at, %hi(D_1F800002)
    sh $v0, %lo(D_1F800002)($at)
    jal func_80042DA8
     nop
    mult $v0, $s0
    lui $s0, %hi(ramuh_scene_matrix)
    addiu $s0, $s0, %lo(ramuh_scene_matrix)
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 5
    subu $a1, $a1, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    lui $a1, %hi(ramuh_strike_place)
    lw $a1, %lo(ramuh_strike_place)($a1)
    sll $v1, $v1, 2
    lhu $a1, 0x4($a1)
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0x32
    lui $at, %hi(D_1F800004)
    sh $a1, %lo(D_1F800004)($at)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x1F80
    lui $a1, 0x1F80
    ori $a1, $a1, 0x8
    jal RotTrans
     addiu $a2, $sp, 0x10
    lhu $v0, 0x0($s3)
    nop
    sh $v0, 0x4($s1)
    lui $v0, %hi(D_1F80000C)
    lhu $v0, %lo(D_1F80000C)($v0)
    nop
    sh $v0, 0x6($s1)
    lui $v0, %hi(D_1F800010)
    lhu $v0, %lo(D_1F800010)($v0)
    nop
    sh $v0, 0x8($s1)
.L801B1BDC:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x9D
    bne $v0, $zero, .L801B1C04
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1C04:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
