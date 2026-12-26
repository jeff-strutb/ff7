# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_dethfo 801B0074 DrawDeathForceSpark
# WHAT IT DOES: Draws one spark.
# HOW: One of eight pictures of 32 texels that lie side by side, one for each frame; it is a little nearer than its place, by a sixteenth of its
#      size.
# Entry: nothing; the running task holds the place and, in valueD, the size. Exit: the packet pointer moves on.
.section .text.DrawDeathForceSpark, "ax", @progbits
.globl DrawDeathForceSpark
DrawDeathForceSpark:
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
    lh $v0, 0x2($s1)
    lui $s0, %hi(D_801B880C)
    addiu $s0, $s0, %lo(D_801B880C)
    sll $v0, $v0, 5
    sb $v0, 0x0($s0)
    lhu $a2, 0x18($s1)
    addiu $a0, $s1, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 20
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s0, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(death_force_packet_pointer)
    lw $a3, %lo(death_force_packet_pointer)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(death_force_packet_pointer)
    sw $v0, %lo(death_force_packet_pointer)($at)
    slti $v1, $v1, 0x7
    bne $v1, $zero, .L801B0108
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0108:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B012C
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B012C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_dethfo 801B0144 DrawDeathForceLight
# WHAT IT DOES: Draws the turning light and lets sparks go out from it.
# HOW: The model comes out of the dark in 8 frames and goes back into it from frame 16 on. For 20 frames four sparks a frame start at random
#      places as far as the radius away, with a random size from half to one and a half that grows with the radius. Ends after 24 frames.
# Entry: nothing; the running task holds place, turn, size and radius. Exit: the packet pointer moves on.
.section .text.DrawDeathForceLight, "ax", @progbits
.globl DrawDeathForceLight
DrawDeathForceLight:
    addiu $sp, $sp, -0x68
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lhu $v0, 0xC($s2)
    addiu $a0, $sp, 0x10
    sh $v0, 0x10($sp)
    lhu $v0, 0x10($s2)
    addiu $s0, $sp, 0x18
    sh $v0, 0x12($sp)
    lhu $v0, 0x14($s2)
    addu $a1, $s0, $zero
    jal RotMatrix
     sh $v0, 0x14($sp)
    lh $v0, 0x4($s2)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s2)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s2)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x18($s2)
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
    lui $s0, %hi(D_1F800000)
    lui $v0, %hi(death_force_light_model)
    addiu $v0, $v0, %lo(death_force_light_model)
    sw $v0, %lo(D_1F800000)($s0)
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
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B0260
     ori $v0, $zero, 0x1000
    sll $v1, $v1, 9
    j .L801B0274
     subu $v0, $v0, $v1
.L801B0260:
    slti $v0, $v1, 0x10
    bne $v0, $zero, .L801B0280
     addu $a0, $zero, $zero
    addiu $v0, $v1, -0x10
    sll $v0, $v0, 9
.L801B0274:
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    addu $a0, $zero, $zero
.L801B0280:
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(death_force_packet_pointer)
    lw $a3, %lo(death_force_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s2)
    lui $at, %hi(death_force_packet_pointer)
    sw $v0, %lo(death_force_packet_pointer)($at)
    slti $v1, $v1, 0x18
    bne $v1, $zero, .L801B02C8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B02C8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B04A4
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x14
    beq $v0, $zero, .L801B0468
     lui $a0, 0x5D9F
    lh $v0, 0x1A($s2)
    ori $a0, $a0, 0x7391
    sll $v1, $v0, 12
    mult $v1, $a0
    addu $s4, $zero, $zero
    addu $s3, $v0, $zero
    sll $s1, $s3, 1
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 7
    subu $s5, $v0, $v1
.L801B031C:
    lui $a0, %hi(DrawDeathForceSpark)
    addiu $a0, $a0, %lo(DrawDeathForceSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042DA8
     nop
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B0374
     nop
    break 7
.L801B0374:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B038C
     lui $at, 0x8000
    bne $v0, $at, .L801B038C
     nop
    break 6
.L801B038C:
    mfhi $v1
    lhu $v0, 0x4($s0)
    subu $v1, $v1, $s3
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x4($s0)
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B03B4
     nop
    break 7
.L801B03B4:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B03CC
     lui $at, 0x8000
    bne $v0, $at, .L801B03CC
     nop
    break 6
.L801B03CC:
    mfhi $v1
    lhu $v0, 0x6($s0)
    subu $v1, $v1, $s3
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x6($s0)
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B03F4
     nop
    break 7
.L801B03F4:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B040C
     lui $at, 0x8000
    bne $v0, $at, .L801B040C
     nop
    break 6
.L801B040C:
    mfhi $v1
    lhu $v0, 0x8($s0)
    subu $v1, $v1, $s3
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x8($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0434
     addiu $s4, $s4, 0x1
    addiu $v0, $v1, 0xFFF
.L801B0434:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x800
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v0, $s5
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x18($s0)
    slti $v0, $s4, 0x4
    bne $v0, $zero, .L801B031C
     nop
.L801B0468:
    lhu $v0, 0xC($s2)
    lhu $a2, 0x2($s2)
    lhu $v1, 0xE($s2)
    lhu $a0, 0x12($s2)
    lhu $a1, 0x16($s2)
    addu $v0, $v0, $v1
    sh $v0, 0xC($s2)
    lhu $v0, 0x10($s2)
    lhu $v1, 0x14($s2)
    addiu $a2, $a2, 0x1
    sh $a2, 0x2($s2)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x10($s2)
    sh $v1, 0x14($s2)
.L801B04A4:
    lw $ra, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_dethfo 801B0570 DrawDeathForcePicture
# WHAT IT DOES: Draws the picture behind the effect, with its lines moved sideways by a wave.
# HOW: Each of the 166 lines is a sprite of its own that is two lines high and half clear. A command in front of them sets their texture page.
# Entry: height of the wave, 0 for none; angle from one line to the next; angle of the first line; brightness. Exit: the packet pointer moves on.
.section .text.DrawDeathForcePicture, "ax", @progbits
.globl DrawDeathForcePicture
DrawDeathForcePicture:
    addiu $sp, $sp, -0x58
    sw $s7, 0x4C($sp)
    addu $s7, $a0, $zero
    sw $s6, 0x48($sp)
    addu $s6, $a2, $zero
    sll $v0, $a3, 16
    sll $v1, $a3, 8
    addu $v0, $v0, $v1
    addu $v0, $v0, $a3
    sw $s5, 0x44($sp)
    addu $s5, $zero, $zero
    sw $s4, 0x40($sp)
    lui $s4, 0x3FF0
    lui $t0, 0x2
    ori $t0, $t0, 0xA6
    sw $s3, 0x3C($sp)
    addu $s3, $zero, $zero
    sw $s2, 0x38($sp)
    lui $s2, 0xFF
    sw $s1, 0x34($sp)
    lui $s1, %hi(death_force_packet_pointer)
    lw $s1, %lo(death_force_packet_pointer)($s1)
    ori $s2, $s2, 0xFFFF
    sw $fp, 0x50($sp)
    lui $fp, 0xFF00
    sw $ra, 0x54($sp)
    sw $s0, 0x30($sp)
    sw $a1, 0x18($sp)
    sw $v0, 0x20($sp)
    sw $t0, 0x28($sp)
    addiu $s0, $s1, 0x7
.L801B05EC:
    beq $s7, $zero, .L801B0618
     nop
    jal DeathForceSine
     addu $a0, $s6, $zero
    mult $s7, $v0
    lw $t0, 0x18($sp)
    nop
    addu $s6, $s6, $t0
    mflo $v0
    j .L801B061C
     sra $v0, $v0, 12
.L801B0618:
    addu $v0, $zero, $zero
.L801B061C:
    sh $s5, 0x3($s0)
    addiu $s5, $s5, 0x1
    sw $s4, 0x5($s0)
    addiu $s4, $s4, 0x100
    lw $t0, 0x20($sp)
    addiu $s3, $s3, 0x1
    sw $t0, -0x3($s0)
    ori $t0, $zero, 0x4D
    addu $v0, $t0, $v0
    sh $v0, 0x1($s0)
    lw $t0, 0x28($sp)
    ori $v0, $zero, 0x4
    sb $v0, -0x4($s0)
    ori $v0, $zero, 0x66
    sb $v0, 0x0($s0)
    sw $t0, 0x9($s0)
    addiu $s0, $s0, 0x14
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lw $v1, 0x0($s1)
    lw $v0, 0x80($a0)
    and $v1, $v1, $fp
    and $v0, $v0, $s2
    or $v1, $v1, $v0
    sw $v1, 0x0($s1)
    and $v1, $s1, $s2
    lw $v0, 0x80($a0)
    nop
    and $v0, $v0, $fp
    or $v0, $v0, $v1
    sw $v0, 0x80($a0)
    slti $v0, $s3, 0xA6
    bne $v0, $zero, .L801B05EC
     addiu $s1, $s1, 0x14
    addu $a0, $s1, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0xAC
    jal SetDrawMode
     sw $zero, 0x10($sp)
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    lui $a2, 0xFF00
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lw $v1, 0x0($s1)
    lw $v0, 0x80($a1)
    and $v1, $v1, $a2
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    sw $v1, 0x0($s1)
    addiu $v1, $s1, 0xC
    lw $v0, 0x80($a1)
    and $a0, $s1, $a0
    lui $at, %hi(death_force_packet_pointer)
    sw $v1, %lo(death_force_packet_pointer)($at)
    and $v0, $v0, $a2
    or $v0, $v0, $a0
    sw $v0, 0x80($a1)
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

# @routine m_dethfo 801B073C RunDeathForce
# WHAT IT DOES: Runs Death Force at the target.
# HOW: The picture waves strongly at first, stands still from frame 21 to 49 and waves away at the end; it gets bright in 16 frames and dark again
#      from frame 58 on. Frame 21 starts the turning light. The stage gets black in 12 frames and comes back from frame 62 on. The target is hit
#      in frame 55 and the task ends at 70.
# Entry: nothing; the running task holds the target's middle and, in valueD, how far the effect reaches. Exit: the packet pointer moves on.
.section .text.RunDeathForce, "ax", @progbits
.globl RunDeathForce
RunDeathForce:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x15
    beq $v0, $zero, .L801B07A0
     sll $s3, $v1, 7
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $v0, $a0, 4
    jal rcos
     addu $a0, $a0, $v0
    sll $v0, $v0, 7
    j .L801B07CC
     sra $s0, $v0, 12
.L801B07A0:
    slti $v0, $v1, 0x32
    bne $v0, $zero, .L801B07CC
     addu $s0, $zero, $zero
    addiu $v0, $v1, -0x32
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $v0, $a0, 4
    jal rsin
     addu $a0, $a0, $v0
    sll $v0, $v0, 8
    sra $s0, $v0, 12
.L801B07CC:
    lh $a3, 0x2($s1)
    nop
    slti $v0, $a3, 0x10
    bne $v0, $zero, .L801B0804
     sll $s2, $a3, 3
    slti $v0, $a3, 0x3A
    bne $v0, $zero, .L801B0804
     ori $s2, $zero, 0x80
    addiu $v0, $a3, -0x3A
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    ori $v0, $zero, 0x80
    subu $s2, $v0, $v1
.L801B0804:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x15
    bne $v1, $v0, .L801B08B0
     addu $a0, $s0, $zero
    lui $a0, %hi(DrawDeathForceLight)
    addiu $a0, $a0, %lo(DrawDeathForceLight)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lwl $v1, 0x7($s1)
    lwr $v1, 0x4($s1)
    lwl $a0, 0xB($s1)
    lwr $a0, 0x8($s1)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    lui $a1, 0x51EB
    ori $v1, $zero, 0x84
    sh $v1, 0xE($v0)
    ori $v1, $zero, 0x30
    sh $v1, 0x12($v0)
    addiu $v1, $zero, -0x52
    sh $zero, 0xC($v0)
    sh $zero, 0x10($v0)
    sh $zero, 0x14($v0)
    sh $v1, 0x16($v0)
    lh $a0, 0x18($s1)
    ori $a1, $a1, 0x851F
    sll $a0, $a0, 12
    mult $a0, $a1
    sra $a0, $a0, 31
    mfhi $v1
    sra $v1, $v1, 8
    subu $v1, $v1, $a0
    sh $v1, 0x18($v0)
    lhu $v1, 0x18($s1)
    nop
    sh $v1, 0x1A($v0)
    addu $a0, $s0, $zero
.L801B08B0:
    ori $a1, $zero, 0x20
    addu $a2, $s3, $zero
    jal DrawDeathForcePicture
     addu $a3, $s2, $zero
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0xC
    beq $v0, $zero, .L801B08F8
     slti $v0, $v1, 0x3E
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lh $v0, 0x2($s1)
    j .L801B0920
     sll $v1, $v0, 8
.L801B08F8:
    bne $v0, $zero, .L801B0918
     addiu $v0, $v1, -0x3E
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 7
    ori $v0, $zero, 0xC00
    j .L801B091C
     subu $v1, $v0, $v1
.L801B0918:
    ori $v1, $zero, 0xC00
.L801B091C:
    lh $v0, 0x2($s1)
.L801B0920:
    nop
    slti $v0, $v0, 0x46
    bne $v0, $zero, .L801B0938
     addiu $v0, $zero, -0x1
    addu $v1, $zero, $zero
    sh $v0, 0x0($s1)
.L801B0938:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $at, %hi(stage_fade_level)
    sh $v1, %lo(stage_fade_level)($at)
    bne $v0, $zero, .L801B0980
     ori $v0, $zero, 0x37
    lh $v1, 0x2($s1)
    nop
    bne $v1, $v0, .L801B0970
     nop
    lui $a0, %hi(death_force_target)
    lw $a0, %lo(death_force_target)($a0)
    jal ShowTargetHit
     nop
.L801B0970:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0980:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_dethfo 801B09A0 SetUpDeathForce
# WHAT IT DOES: Starts the effect at the target.
# HOW: A task of one frame. The effect reaches 384 further than the target's body, but not over 1900.
# Entry: nothing; the target is kept in a global. Exit: nothing.
.section .text.SetUpDeathForce, "ax", @progbits
.globl SetUpDeathForce
SetUpDeathForce:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(RunDeathForce)
    addiu $a0, $a0, %lo(RunDeathForce)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $s0, 0x10($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $a0, %hi(death_force_target)
    lw $a0, %lo(death_force_target)($a0)
    addu $s0, $v0, $s0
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
    lui $a0, %hi(death_force_target)
    lw $a0, %lo(death_force_target)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    addiu $v1, $v0, 0x180
    slti $v0, $v1, 0x76D
    bne $v0, $zero, .L801B0A78
     nop
    ori $v1, $zero, 0x76C
.L801B0A78:
    sh $v1, 0x18($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_dethfo 801B0A90 BeginDeathForce
# WHAT IT DOES: Starts the enemy skill Death Force.
# HOW: Starts the task of the packet buffer, loads the textures, takes the first of the targets and plays the sound.
# Entry: the targets as bits. Exit: the target and the packet buffer's task in globals.
.section .text.BeginDeathForce, "ax", @progbits
.globl BeginDeathForce
BeginDeathForce:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(DeathForcePacketBufferTask)
    addiu $a0, $a0, %lo(DeathForcePacketBufferTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $a0, %hi(death_force_textures)
    addiu $a0, $a0, %lo(death_force_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(death_force_packet_task)
    sw $v0, %lo(death_force_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $v1, $zero, $zero
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    srav $v0, $s0, $v1
.L801B0AF0:
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0B10
     nop
    addiu $a0, $a0, 0x1
    bne $a0, $a1, .L801B0B10
     nop
    lui $at, %hi(death_force_target)
    sw $v1, %lo(death_force_target)($at)
.L801B0B10:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B0AF0
     srav $v0, $s0, $v1
    lui $a0, %hi(SetUpDeathForce)
    addiu $a0, $a0, %lo(SetUpDeathForce)
    jal StartEffectTask
     nop
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x169
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
