# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_dejon 801B0020 DrawRemoveHole
# WHAT IT DOES: Draws the hole in the ground.
# HOW: Two sprites laid flat by a matrix that is written by hand. The palettes with the turning colours are put into video memory one after the
#      other, one a frame, so that the hole seems to spin. It opens for 20 frames, stays 40 and closes in 10.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawRemoveHole, "ax", @progbits
.globl DrawRemoveHole
DrawRemoveHole:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s0, 0x30($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a0, 0x2($s0)
    nop
    slti $v0, $a0, 0x14
    beq $v0, $zero, .L801B0088
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $a0, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 8
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    j .L801B00EC
     subu $v1, $v0, $v1
.L801B0088:
    addiu $a0, $a0, -0x14
    slti $v0, $a0, 0x28
    bne $v0, $zero, .L801B00EC
     ori $v1, $zero, 0x2500
    addiu $a0, $a0, -0x28
    slti $v0, $a0, 0xA
    beq $v0, $zero, .L801B00E0
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $a0, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 8
    subu $v1, $zero, $v1
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    j .L801B00EC
     addiu $v1, $v0, 0x2500
.L801B00E0:
    addiu $v0, $zero, -0x1
    j .L801B0224
     sh $v0, 0x0($s0)
.L801B00EC:
    addu $v0, $v1, $zero
    lui $a1, %hi(remove_hole_matrix)
    addiu $a1, $a1, %lo(remove_hole_matrix)
    lui $at, %hi(D_801C6BD6)
    sh $v0, %lo(D_801C6BD6)($at)
    sh $v0, 0x0($a1)
    subu $v0, $zero, $v1
    lui $at, %hi(D_801C6BD2)
    sh $v0, %lo(D_801C6BD2)($at)
    lh $v0, 0x4($s0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $at, %hi(D_801C6BE0)
    sw $zero, %lo(D_801C6BE0)($at)
    lui $at, %hi(D_801C6BDC)
    sw $v0, %lo(D_801C6BDC)($at)
    lh $v0, 0x8($s0)
    nop
    lui $at, %hi(D_801C6BE4)
    sw $v0, %lo(D_801C6BE4)($at)
    jal CompMatrix
     addiu $a2, $sp, 0x10
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(remove_hole_request)
    addiu $a0, $a0, %lo(remove_hole_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(remove_packet_pointer)
    lw $a3, %lo(remove_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $a0, %hi(remove_hole_top_request)
    addiu $a0, $a0, %lo(remove_hole_top_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $v0, $zero
    lui $at, %hi(remove_packet_pointer)
    sw $a3, %lo(remove_packet_pointer)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $a0, 0x8888
    lhu $v1, 0x2($s0)
    ori $a0, $a0, 0x8889
    sll $v1, $v1, 16
    sra $a1, $v1, 16
    mult $a1, $a0
    lui $at, %hi(remove_packet_pointer)
    sw $v0, %lo(remove_packet_pointer)($at)
    lui $a0, %hi(remove_palette_area)
    addiu $a0, $a0, %lo(remove_palette_area)
    sra $v1, $v1, 31
    mfhi $v0
    addu $v0, $v0, $a1
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    subu $a1, $a1, $v1
    sll $a1, $a1, 16
    sra $a1, $a1, 11
    lui $v0, %hi(remove_hole_palettes)
    addiu $v0, $v0, %lo(remove_hole_palettes)
    jal ImageQueueLoad
     addu $a1, $a1, $v0
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0224
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0224:
    lw $ra, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_dejon 801B0238 DrawRemoveSpark
# WHAT IT DOES: Moves and draws a light that is drawn into the hole.
# HOW: Goes straight to the middle in 27 frames, but is shown higher by half a sine wave, up to 1000, so that it flies in a bow.
# Entry: nothing; in the running task valueC is the size. Exit: the packet pointer moves on.
.section .text.DrawRemoveSpark, "ax", @progbits
.globl DrawRemoveSpark
DrawRemoveSpark:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x2
    bne $v0, $zero, .L801B0280
     sll $v0, $v1, 6
    addiu $v1, $v1, -0x2
    slti $v0, $v1, 0x19
    beq $v0, $zero, .L801B02A0
     ori $v0, $zero, 0x80
.L801B0280:
    lui $at, %hi(D_801C6BFA)
    sb $v0, %lo(D_801C6BFA)($at)
    lui $at, %hi(D_801C6BF9)
    sb $v0, %lo(D_801C6BF9)($at)
    lui $at, %hi(D_801C6BF8)
    sb $v0, %lo(D_801C6BF8)($at)
    j .L801B02AC
     lui $v1, 0x4BDA
.L801B02A0:
    addiu $v0, $zero, -0x1
    j .L801B0390
     sh $v0, 0x0($s0)
.L801B02AC:
    lhu $v0, 0x4($s0)
    nop
    sh $v0, 0x10($sp)
    lh $v0, 0x2($s0)
    ori $v1, $v1, 0x12F7
    sll $v0, $v0, 11
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 3
    jal rsin
     subu $a0, $a0, $v0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lhu $v0, 0x6($s0)
    sra $v1, $v1, 12
    subu $v0, $v0, $v1
    sh $v0, 0x12($sp)
    lhu $v0, 0x8($s0)
    addiu $a0, $sp, 0x10
    sh $v0, 0x14($sp)
    lh $a1, 0x14($s0)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $a0, %hi(remove_spark_request)
    addiu $a0, $a0, %lo(remove_spark_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(remove_packet_pointer)
    lw $a3, %lo(remove_packet_pointer)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(remove_packet_pointer)
    sw $v0, %lo(remove_packet_pointer)($at)
    bne $v1, $zero, .L801B0390
     nop
    lhu $v0, 0x2($s0)
    lhu $v1, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $a1, 0x10($s0)
    addiu $v0, $v0, 0x1
    addu $v1, $v1, $a0
    sh $v0, 0x2($s0)
    lhu $v0, 0x6($s0)
    lhu $a0, 0xE($s0)
    sh $v1, 0x4($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x6($s0)
    sh $v1, 0x8($s0)
.L801B0390:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_dejon 801B03A4 DrawRemoveVortex
# WHAT IT DOES: Draws the vortex, the model that stands on the hole.
# HOW: Gets wider for 20 frames, stays 30 and fades from 128 to 0 in 10; its height stays the same. Turns by 32 a frame.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawRemoveVortex, "ax", @progbits
.globl DrawRemoveVortex
DrawRemoveVortex:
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
    lh $a0, 0x2($s1)
    nop
    slti $v0, $a0, 0x14
    beq $v0, $zero, .L801B0428
     lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    mult $v0, $v1
    ori $v1, $zero, 0x80
    sra $v0, $v0, 31
    lui $at, %hi(D_801C6C22)
    sh $v1, %lo(D_801C6C22)($at)
    mfhi $v1
    sra $v1, $v1, 3
    subu $v1, $v1, $v0
    lui $at, %hi(D_801C6C10)
    sw $v1, %lo(D_801C6C10)($at)
    lui $at, %hi(remove_vortex_scale)
    sw $v1, %lo(remove_vortex_scale)($at)
    j .L801B04C0
     nop
.L801B0428:
    addiu $a0, $a0, -0x14
    slti $v0, $a0, 0x1E
    beq $v0, $zero, .L801B045C
     ori $v0, $zero, 0x3000
    lui $at, %hi(D_801C6C10)
    sw $v0, %lo(D_801C6C10)($at)
    lui $at, %hi(remove_vortex_scale)
    sw $v0, %lo(remove_vortex_scale)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_801C6C22)
    sh $v0, %lo(D_801C6C22)($at)
    j .L801B04C0
     nop
.L801B045C:
    addiu $a0, $a0, -0x1E
    slti $v0, $a0, 0xA
    beq $v0, $zero, .L801B04B4
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $a0, 7
    subu $v1, $zero, $v1
    mult $v1, $v0
    ori $v0, $zero, 0x3000
    sra $v1, $v1, 31
    lui $at, %hi(D_801C6C10)
    sw $v0, %lo(D_801C6C10)($at)
    lui $at, %hi(remove_vortex_scale)
    sw $v0, %lo(remove_vortex_scale)($at)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x80
    lui $at, %hi(D_801C6C22)
    sh $v0, %lo(D_801C6C22)($at)
    j .L801B04C0
     nop
.L801B04B4:
    addiu $v0, $zero, -0x1
    j .L801B0578
     sh $v0, 0x0($s1)
.L801B04C0:
    lui $v1, %hi(D_801C6C02)
    addiu $v1, $v1, %lo(D_801C6C02)
    addiu $a0, $v1, -0x2
    lh $v0, 0x2($s1)
    addiu $a1, $sp, 0x10
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     sh $v0, 0x0($v1)
    lui $a1, %hi(remove_vortex_scale)
    addiu $a1, $a1, %lo(remove_vortex_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addiu $a1, $sp, 0x10
    lh $v0, 0x4($s1)
    addiu $s0, $sp, 0x30
    sw $zero, 0x28($sp)
    sw $v0, 0x24($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(remove_vortex_request)
    addiu $a0, $a0, %lo(remove_vortex_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(remove_packet_pointer)
    lw $a3, %lo(remove_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(remove_packet_pointer)
    sw $v0, %lo(remove_packet_pointer)($at)
    bne $v1, $zero, .L801B0578
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0578:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_dejon 801B0590 PullActorIntoHole
# WHAT IT DOES: Draws one actor into the hole.
# HOW: Over 30 frames the actor gets smaller down to nothing and moves on by the step. Then its place and size are put back and its special
#      look ends.
# Entry: nothing; the running task holds the first place, the step, the first size in valueC and the actor in stepC. Exit: the actor's record.
.section .text.PullActorIntoHole, "ax", @progbits
.globl PullActorIntoHole
PullActorIntoHole:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0804
     addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x1E
    bne $v0, $zero, .L801B0698
     nop
    lh $a0, 0x16($s0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lwl $v1, 0x7($s0)
    lwr $v1, 0x4($s0)
    lwl $a0, 0xB($s0)
    lwr $a0, 0x8($s0)
    lui $at, %hi(D_80151A4F)
    addiu $at, $at, %lo(D_80151A4F)
    addu $at, $at, $v0
    swl $v1, 0x0($at)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    swr $v1, 0x0($at)
    lui $at, %hi(D_80151A53)
    addiu $at, $at, %lo(D_80151A53)
    addu $at, $at, $v0
    swl $a0, 0x0($at)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    swr $a0, 0x0($at)
    lh $a0, 0x16($s0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    lhu $v1, 0x14($s0)
    sll $v0, $v0, 2
    lui $at, %hi(D_801518EA)
    addiu $at, $at, %lo(D_801518EA)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lbu $a0, 0x16($s0)
    jal EndActorSpecialLook
     nop
    addiu $v0, $zero, -0x1
    j .L801B0804
     sh $v0, 0x0($s0)
.L801B0698:
    lh $a2, 0x14($s0)
    nop
    subu $v0, $zero, $a2
    mult $v0, $v1
    mflo $a1
    lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    mult $a1, $v0
    lh $a0, 0x16($s0)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    mfhi $v0
    addu $v0, $v0, $a1
    sra $v0, $v0, 4
    sra $a1, $a1, 31
    subu $v0, $v0, $a1
    addu $a2, $a2, $v0
    lui $at, %hi(D_801518EA)
    addiu $at, $at, %lo(D_801518EA)
    addu $at, $at, $v1
    sh $a2, 0x0($at)
    lh $a0, 0x16($s0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lhu $a0, 0xC($s0)
    nop
    addu $v1, $v1, $a0
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $a0, 0x16($s0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lhu $a0, 0xE($s0)
    nop
    addu $v1, $v1, $a0
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $a0, 0x16($s0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lhu $a0, 0x10($s0)
    nop
    addu $v1, $v1, $a0
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0804:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_dejon 801B0818 RunRemove
# WHAT IT DOES: Runs Remove frame by frame.
# HOW: Frame 0 opens the hole, frame 2 the vortex on it. For 30 frames three lights a frame start at random places around it and are drawn in
#      within 27 frames. In frame 20 every target that the action hits is drawn in too. The task ends at 30.
# Entry: nothing; the targets and their middle are kept in globals. Exit: nothing.
.section .text.RunRemove, "ax", @progbits
.globl RunRemove
RunRemove:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x30
    sw $s0, 0x10($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0C84
     addu $s4, $v0, $s0
    lh $v0, 0x2($s4)
    nop
    bne $v0, $zero, .L801B08AC
     nop
    lui $a0, %hi(DrawRemoveHole)
    addiu $a0, $a0, %lo(DrawRemoveHole)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s0
    lui $a1, %hi(remove_place)
    addiu $a1, $a1, %lo(remove_place)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
.L801B08AC:
    lhu $v0, 0x2($s4)
    nop
    sltiu $v0, $v0, 0x1E
    beq $v0, $zero, .L801B0A88
     nop
    addu $s2, $zero, $zero
    lui $s5, %hi(remove_place)
    addiu $s5, $s5, %lo(remove_place)
    lui $s3, 0x68DB
    ori $s3, $s3, 0x8BAD
    lui $s1, 0x4BDA
    ori $s1, $s1, 0x12F7
.L801B08DC:
    lui $a0, %hi(DrawRemoveSpark)
    addiu $a0, $a0, %lo(DrawRemoveSpark)
    jal StartEffectTask
     addiu $s2, $s2, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $v0, $v1
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 12
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    lhu $a0, 0x0($s5)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x1388
    jal func_80042DA8
     sh $a0, 0x4($s0)
    subu $v0, $zero, $v0
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 11
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x6($s0)
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 12
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    lhu $a0, 0x4($s5)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x1388
    sh $a0, 0x8($s0)
    lh $v1, 0x0($s5)
    lh $v0, 0x4($s0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s1
    lh $a0, 0x6($s0)
    mfhi $v0
    subu $a0, $zero, $a0
    mult $a0, $s1
    sra $v1, $v1, 31
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sra $a0, $a0, 31
    sh $v0, 0xC($s0)
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $a0
    sh $v0, 0xE($s0)
    lh $v1, 0x4($s5)
    lh $v0, 0x8($s0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s1
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x10($s0)
    lui $v1, 0x4EC4
    ori $v1, $v1, 0xEC4F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x500
    sh $v0, 0x14($s0)
    slti $v0, $s2, 0x3
    bne $v0, $zero, .L801B08DC
     nop
.L801B0A88:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B0AEC
     ori $v0, $zero, 0x14
    lui $a0, %hi(DrawRemoveVortex)
    addiu $a0, $a0, %lo(DrawRemoveVortex)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lui $a1, %hi(remove_place)
    addiu $a1, $a1, %lo(remove_place)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    sh $zero, 0x6($s0)
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x14
.L801B0AEC:
    bne $v1, $v0, .L801B0C60
     nop
    addu $s2, $zero, $zero
    lui $s5, %hi(remove_place)
    addiu $s5, $s5, %lo(remove_place)
    lui $s3, 0x8888
    ori $s3, $s3, 0x8889
    addu $s1, $zero, $zero
.L801B0B0C:
    lui $v0, %hi(remove_targets)
    lw $v0, %lo(remove_targets)($v0)
    nop
    srav $v0, $v0, $s2
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0C50
     nop
    lui $v0, %hi(hitTargetMask)
    lh $v0, %lo(hitTargetMask)($v0)
    nop
    srav $v0, $v0, $s2
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0C50
     nop
    lui $a0, %hi(PullActorIntoHole)
    addiu $a0, $a0, %lo(PullActorIntoHole)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lui $at, %hi(D_80151A4F)
    addiu $at, $at, %lo(D_80151A4F)
    addu $at, $at, $s1
    lwl $v0, 0x0($at)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $s1
    lwr $v0, 0x0($at)
    lui $at, %hi(D_80151A53)
    addiu $at, $at, %lo(D_80151A53)
    addu $at, $at, $s1
    lwl $v1, 0x0($at)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $s1
    lwr $v1, 0x0($at)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    lui $at, %hi(D_801518EA)
    addiu $at, $at, %lo(D_801518EA)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    sh $s2, 0x16($s0)
    sh $v0, 0x14($s0)
    lh $v1, 0x0($s5)
    lh $v0, 0x4($s0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s3
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    lh $v1, 0x2($s5)
    lh $v0, 0x6($s0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s3
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0xE($s0)
    lh $v1, 0x4($s5)
    lh $v0, 0x8($s0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s3
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0x10($s0)
.L801B0C50:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0xA
    bne $v0, $zero, .L801B0B0C
     addiu $s1, $s1, 0xB9C
.L801B0C60:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x1E
    bne $v1, $v0, .L801B0C74
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B0C74:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B0C84:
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

# @routine m_dejon 801B0D0C StartRemove
# WHAT IT DOES: Starts the spell Remove.
# HOW: Reads 15 colours of a palette in the textures and writes 15 palettes, in each of which they stand one place further round; the first
#      colour is always clear. The hole lies at the middle of the targets. Loads the textures and starts the task and the sound.
# Entry: the targets as bits. Exit: the targets, their middle, the palettes.
.section .text.StartRemove, "ax", @progbits
.globl StartRemove
StartRemove:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(RemovePacketBufferTask)
    addiu $a0, $a0, %lo(RemovePacketBufferTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    lui $a1, %hi(remove_place)
    addiu $a1, $a1, %lo(remove_place)
    lui $at, %hi(remove_targets)
    sw $s0, %lo(remove_targets)($at)
    jal GetTargetsCentre
     addu $a0, $s0, $zero
    lui $t2, %hi(remove_hole_colours)
    addiu $t2, $t2, %lo(remove_hole_colours)
    addu $a3, $zero, $zero
    lui $t4, %hi(remove_hole_palettes)
    addiu $t4, $t4, %lo(remove_hole_palettes)
    lui $t3, 0x8888
    ori $t3, $t3, 0x8889
    addu $t0, $zero, $zero
.L801B0D64:
    lhu $t1, 0x0($t2)
    addiu $t2, $t2, 0x2
    addu $a1, $zero, $zero
    addu $a2, $t4, $zero
    lui $at, %hi(remove_hole_palettes)
    addiu $at, $at, %lo(remove_hole_palettes)
    addu $at, $at, $t0
    sh $zero, 0x0($at)
.L801B0D84:
    addu $a0, $a1, $a3
    mult $a0, $t3
    addiu $a1, $a1, 0x1
    sra $v1, $a0, 31
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    subu $a0, $a0, $v1
    sll $a0, $a0, 1
    addu $a0, $a0, $a2
    sh $t1, 0x2($a0)
    slti $v0, $a1, 0xF
    bne $v0, $zero, .L801B0D84
     addiu $a2, $a2, 0x20
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0xF
    bne $v0, $zero, .L801B0D64
     addiu $t0, $t0, 0x20
    lui $a0, %hi(remove_textures)
    addiu $a0, $a0, %lo(remove_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(RunRemove)
    addiu $a0, $a0, %lo(RunRemove)
    jal StartEffectTask
     nop
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x40
    jal PlayEffectSound
     ori $a2, $zero, 0x4F
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
