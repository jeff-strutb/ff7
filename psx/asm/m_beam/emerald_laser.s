# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_beam 801B007C StartEmeraldLaserSecondColour
# WHAT IT DOES: Starts the laser in its second colour.
# HOW: The mark for the second colour stays set for the whole attack. The colour is kept until the next start.
# Entry: the targets as bits, the attacker. Exit: the mark in the effect's global.
.section .text.StartEmeraldLaserSecondColour, "ax", @progbits
.globl StartEmeraldLaserSecondColour
StartEmeraldLaserSecondColour:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x1
    sw $ra, 0x10($sp)
    lui $at, %hi(emerald_second_colour)
    sw $v0, %lo(emerald_second_colour)($at)
    jal StartEmeraldLaserTasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_beam 801B04C0 DrawEmeraldLaserBubble
# WHAT IT DOES: Draws one bubble that flies away from the target and moves it on.
# HOW: It flies slower to the sides and faster upwards in every frame, by an eighth. It gets darker from frame 10 on and ends after frame 16. While
#      the battle is paused it is drawn but does not move.
# Entry: nothing; the running task holds the place, the step and, in valueC, the size. Exit: the packet pointer moves on.
.section .text.DrawEmeraldLaserBubble, "ax", @progbits
.globl DrawEmeraldLaserBubble
DrawEmeraldLaserBubble:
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
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B0518
     addiu $v0, $v1, -0xA
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    addiu $v0, $zero, -0x80
    j .L801B051C
     subu $v0, $v0, $v1
.L801B0518:
    ori $v0, $zero, 0x80
.L801B051C:
    lui $s0, %hi(D_801C79EC)
    addiu $s0, $s0, %lo(D_801C79EC)
    lui $at, %hi(D_801C79EE)
    sb $v0, %lo(D_801C79EE)($at)
    lui $at, %hi(D_801C79ED)
    sb $v0, %lo(D_801C79ED)($at)
    sb $v0, 0x0($s0)
    lhu $a2, 0x14($s1)
    addiu $a0, $s1, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s0, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(emerald_packet_pointer)
    lw $a3, %lo(emerald_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(emerald_packet_pointer)
    sw $v0, %lo(emerald_packet_pointer)($at)
    slti $v1, $v1, 0x10
    bne $v1, $zero, .L801B0590
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0590:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B061C
     nop
    lhu $a2, 0x2($s1)
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s1)
    lhu $v0, 0x8($s1)
    lhu $a0, 0x10($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lhu $v1, 0xC($s1)
    addiu $a2, $a2, 0x1
    sh $a2, 0x2($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x8($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    lhu $a0, 0xE($s1)
    subu $v1, $v1, $v0
    sh $v1, 0xC($s1)
    lhu $v1, 0x10($s1)
    sll $v0, $a0, 16
    sra $v0, $v0, 19
    addu $a0, $a0, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    subu $v1, $v1, $v0
    sh $a0, 0xE($s1)
    sh $v1, 0x10($s1)
.L801B061C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_beam 801B0634 DrawEmeraldLaserExplosion
# WHAT IT DOES: Draws one explosion at the target.
# HOW: It waits its own number of frames first. Then the sprite shows a new picture in every frame, in the colour of the attack, and ends after
#      frame 15. While the battle is paused it is drawn but does not go on.
# Entry: nothing; the running task is the explosion. Exit: the packet pointer moves on.
.section .text.DrawEmeraldLaserExplosion, "ax", @progbits
.globl DrawEmeraldLaserExplosion
DrawEmeraldLaserExplosion:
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
    lh $v0, 0x14($s1)
    nop
    blez $v0, .L801B0688
     addu $v1, $v0, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B075C
     addiu $v0, $v1, -0x1
    j .L801B075C
     sh $v0, 0x14($s1)
.L801B0688:
    lui $v0, %hi(emerald_second_colour)
    lw $v0, %lo(emerald_second_colour)($v0)
    nop
    beq $v0, $zero, .L801B06B8
     ori $v0, $zero, 0x80
    lui $at, %hi(D_801C79F8)
    sb $v0, %lo(D_801C79F8)($at)
    ori $v0, $zero, 0x70
    lui $at, %hi(D_801C79F9)
    sb $v0, %lo(D_801C79F9)($at)
    j .L801B06C8
     ori $v0, $zero, 0x20
.L801B06B8:
    lui $at, %hi(D_801C79F8)
    sb $v0, %lo(D_801C79F8)($at)
    lui $at, %hi(D_801C79F9)
    sb $v0, %lo(D_801C79F9)($at)
.L801B06C8:
    lui $at, %hi(D_801C79FA)
    sb $v0, %lo(D_801C79FA)($at)
    lhu $v0, 0x2($s1)
    lui $s0, %hi(D_801C79FC)
    addiu $s0, $s0, %lo(D_801C79FC)
    sh $v0, 0x0($s0)
    lhu $a2, 0xC($s1)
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
    lui $a3, %hi(emerald_packet_pointer)
    lw $a3, %lo(emerald_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(emerald_packet_pointer)
    sw $v0, %lo(emerald_packet_pointer)($at)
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

# @routine m_beam 801B0774 DrawEmeraldLaserBeam
# WHAT IT DOES: Draws the beam from the attacker to the target.
# HOW: The model is turned from its own axis to the beam's way over the ground, and from there up or down to the target. Then it is turned about its
#      length so that it shows its flat side to the camera: the way from the beam's nearest point to the camera gives that angle, and the cross
#      product its sign. It is as long as the distance and grows to that in the first 3 frames. It goes to black from frame 4 on and ends after
#      frame 10. While the battle is paused it is drawn but does not go on.
# Entry: nothing; the running task is the beam. Exit: the packet pointer moves on.
.section .text.DrawEmeraldLaserBeam, "ax", @progbits
.globl DrawEmeraldLaserBeam
DrawEmeraldLaserBeam:
    addiu $sp, $sp, -0xD8
    sw $s0, 0xB0($sp)
    addiu $s0, $sp, 0x70
    addu $a0, $s0, $zero
    sw $s2, 0xB8($sp)
    lui $s2, %hi(emerald_target_place)
    addiu $s2, $s2, %lo(emerald_target_place)
    sw $s5, 0xC4($sp)
    lui $s5, %hi(emerald_attacker_place)
    addiu $s5, $s5, %lo(emerald_attacker_place)
    sw $ra, 0xD4($sp)
    sw $fp, 0xD0($sp)
    sw $s7, 0xCC($sp)
    sw $s6, 0xC8($sp)
    sw $s4, 0xC0($sp)
    sw $s3, 0xBC($sp)
    sw $s1, 0xB4($sp)
    lh $v0, 0x0($s2)
    lh $v1, 0x0($s5)
    addu $a1, $s0, $zero
    sw $zero, 0x74($sp)
    subu $v0, $v0, $v1
    sw $v0, 0x70($sp)
    lui $v0, %hi(D_801DFA18)
    lh $v0, %lo(D_801DFA18)($v0)
    lh $a2, 0x4($s5)
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    subu $v0, $v0, $a2
    sll $v1, $v1, 5
    sw $v0, 0x78($sp)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal func_8003A08C
     addu $s6, $v1, $v0
    lui $a0, %hi(emerald_beam_axis)
    addiu $a0, $a0, %lo(emerald_beam_axis)
    addu $a1, $s0, $zero
    addiu $s3, $sp, 0x80
    jal AngleBetweenVectors
     addu $a2, $s3, $zero
    addu $a0, $v0, $zero
    addiu $s7, $sp, 0x40
    addu $a1, $s7, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s3, $zero
    addu $a0, $s3, $zero
    lh $v0, 0x0($s2)
    lh $v1, 0x0($s5)
    addu $a1, $s3, $zero
    subu $v0, $v0, $v1
    sw $v0, 0x80($sp)
    lui $v0, %hi(D_801DFA16)
    lh $v0, %lo(D_801DFA16)($v0)
    lh $a2, 0x2($s5)
    lui $v1, %hi(D_801DFA18)
    lh $v1, %lo(D_801DFA18)($v1)
    lh $a3, 0x4($s5)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    sw $v0, 0x84($sp)
    jal func_8003A08C
     sw $v1, 0x88($sp)
    addu $a0, $s0, $zero
    addu $a1, $s3, $zero
    addiu $s1, $sp, 0x90
    addu $a2, $s1, $zero
    jal AngleBetweenVectors
     addu $fp, $v0, $zero
    addu $a0, $v0, $zero
    addiu $s4, $sp, 0x20
    addu $a1, $s4, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s1, $zero
    addu $a0, $s4, $zero
    jal MulMatrix2
     addu $a1, $s7, $zero
    lui $t1, %hi(camera_eye)
    addiu $t1, $t1, %lo(camera_eye)
    lh $a3, 0x0($s2)
    lh $v0, 0x0($s5)
    lh $t0, 0x0($t1)
    subu $a3, $a3, $v0
    subu $t0, $t0, $v0
    mult $a3, $t0
    lui $a1, %hi(D_801DFA16)
    lh $a1, %lo(D_801DFA16)($a1)
    lui $a2, %hi(D_80158D02)
    lh $a2, %lo(D_80158D02)($a2)
    lh $v0, 0x2($s5)
    mflo $t3
    subu $a1, $a1, $v0
    subu $a2, $a2, $v0
    mult $a1, $a2
    lh $a0, 0x4($s5)
    lui $v1, %hi(D_80158D04)
    lh $v1, %lo(D_80158D04)($v1)
    lui $v0, %hi(D_801DFA18)
    lh $v0, %lo(D_801DFA18)($v0)
    mflo $t2
    subu $v1, $v1, $a0
    subu $v0, $v0, $a0
    mult $v0, $v1
    sw $a3, 0xA0($sp)
    sw $t0, 0x90($sp)
    sw $v1, 0x98($sp)
    sw $a1, 0xA4($sp)
    sw $a2, 0x94($sp)
    sw $v0, 0xA8($sp)
    lwl $v0, 0x3($s5)
    lwr $v0, 0x0($s5)
    lwl $v1, 0x7($s5)
    lwr $v1, 0x4($s5)
    swl $v0, 0x1B($sp)
    swr $v0, 0x18($sp)
    swl $v1, 0x1F($sp)
    swr $v1, 0x1C($sp)
    addu $v0, $t3, $t2
    lw $v1, 0x80($sp)
    mflo $t5
    addu $v0, $v0, $t5
    sra $s2, $v0, 12
    mult $s2, $v1
    mflo $t2
    lw $v0, 0x84($sp)
    nop
    mult $s2, $v0
    addu $a0, $s1, $zero
    addu $a1, $s1, $zero
    mflo $a3
    lw $v0, 0x88($sp)
    lhu $a2, 0x1A($sp)
    mult $s2, $v0
    lhu $v1, 0x18($sp)
    sra $v0, $t2, 12
    addu $v1, $v1, $v0
    sra $v0, $a3, 12
    addu $a2, $a2, $v0
    sh $v1, 0x18($sp)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sh $a2, 0x1A($sp)
    sll $a2, $a2, 16
    lhu $a3, 0x1C($sp)
    mflo $t0
    sra $v0, $t0, 12
    addu $a3, $a3, $v0
    sh $a3, 0x1C($sp)
    lh $v0, 0x0($t1)
    sra $a2, $a2, 16
    subu $v0, $v0, $v1
    sw $v0, 0x90($sp)
    lui $v0, %hi(D_80158D02)
    lh $v0, %lo(D_80158D02)($v0)
    sll $a3, $a3, 16
    subu $v0, $v0, $a2
    sw $v0, 0x94($sp)
    lui $v0, %hi(D_80158D04)
    lh $v0, %lo(D_80158D04)($v0)
    sra $a3, $a3, 16
    subu $v0, $v0, $a3
    jal func_8003A08C
     sw $v0, 0x98($sp)
    lui $a0, %hi(emerald_beam_flat_side)
    addiu $a0, $a0, %lo(emerald_beam_flat_side)
    addu $a1, $s1, $zero
    addiu $s0, $sp, 0xA0
    jal AngleBetweenVectors
     addu $a2, $s0, $zero
    addu $s2, $v0, $zero
    addu $a0, $s3, $zero
    addu $a1, $s1, $zero
    jal OuterProduct12
     addu $a2, $s0, $zero
    lw $v0, 0xA4($sp)
    nop
    blez $v0, .L801B0A40
     nop
    subu $s2, $zero, $s2
.L801B0A40:
    addiu $a0, $sp, 0x10
    addu $a1, $s4, $zero
    sh $s2, 0x10($sp)
    sh $zero, 0x12($sp)
    jal RotMatrix
     sh $zero, 0x14($sp)
    addu $a0, $s7, $zero
    lh $v0, 0x0($s5)
    lh $v1, 0x2($s5)
    lh $a2, 0x4($s5)
    addu $a1, $s4, $zero
    sw $v0, 0x34($sp)
    sw $v1, 0x38($sp)
    jal MulMatrix2
     sw $a2, 0x3C($sp)
    jal SquareRoot0
     addu $a0, $fp, $zero
    lui $v1, 0x55F2
    ori $v1, $v1, 0xE7FF
    sll $v0, $v0, 12
    mult $v0, $v1
    sra $v0, $v0, 31
    lh $a0, 0x2($s6)
    mfhi $t4
    sra $v1, $t4, 9
    subu $s2, $v1, $v0
    slti $v0, $a0, 0x3
    beq $v0, $zero, .L801B0AD0
     lui $v0, 0x5555
    ori $v0, $v0, 0x5556
    mult $s2, $v0
    mfhi $t4
    sra $v0, $s2, 31
    subu $v0, $t4, $v0
    mult $v0, $a0
    mflo $s2
.L801B0AD0:
    addu $a0, $s4, $zero
    sw $s2, 0x60($sp)
    lh $v0, 0xC($s6)
    addiu $a1, $sp, 0x60
    sw $v0, 0x68($sp)
    jal ScaleMatrix
     sw $v0, 0x64($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s4, $zero
    jal CompMatrix
     addu $a2, $s4, $zero
    jal SetRotMatrix
     addu $a0, $s4, $zero
    jal SetTransMatrix
     addu $a0, $s4, $zero
    lui $v0, %hi(emerald_second_colour)
    lw $v0, %lo(emerald_second_colour)($v0)
    lui $v1, %hi(emerald_beam_model)
    addiu $v1, $v1, %lo(emerald_beam_model)
    beq $v0, $zero, .L801B0B30
     ori $v0, $zero, 0x88
    lui $v1, %hi(emerald_beam_model_second_colour)
    addiu $v1, $v1, %lo(emerald_beam_model_second_colour)
.L801B0B30:
    lui $at, %hi(D_1F800000)
    sw $v1, %lo(D_1F800000)($at)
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
    lh $v1, 0x2($s6)
    nop
    slti $v0, $v1, 0x4
    bne $v0, $zero, .L801B0BA0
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
.L801B0BA0:
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(emerald_packet_pointer)
    lw $a3, %lo(emerald_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s6)
    lui $at, %hi(emerald_packet_pointer)
    sw $v0, %lo(emerald_packet_pointer)($at)
    slti $v1, $v1, 0xA
    bne $v1, $zero, .L801B0BE8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s6)
.L801B0BE8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0C0C
     nop
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s6)
.L801B0C0C:
    lw $ra, 0xD4($sp)
    lw $fp, 0xD0($sp)
    lw $s7, 0xCC($sp)
    lw $s6, 0xC8($sp)
    lw $s5, 0xC4($sp)
    lw $s4, 0xC0($sp)
    lw $s3, 0xBC($sp)
    lw $s2, 0xB8($sp)
    lw $s1, 0xB4($sp)
    lw $s0, 0xB0($sp)
    addiu $sp, $sp, 0xD8
    jr $ra
     nop

# @routine m_beam 801B0C40 DrawEmeraldLaserLight
# WHAT IT DOES: Draws the light that gathers at the attacker.
# HOW: It faces the camera. In the first 6 frames it shrinks and comes out of black; from frame 10 on it goes back, and it ends after frame 16. While
#      the battle is paused it is drawn but does not go on.
# Entry: nothing; the running task is the light. Exit: the packet pointer moves on.
.section .text.DrawEmeraldLaserLight, "ax", @progbits
.globl DrawEmeraldLaserLight
DrawEmeraldLaserLight:
    addiu $sp, $sp, -0x68
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lhu $a2, 0xC($s0)
    lui $a0, %hi(emerald_attacker_place)
    addiu $a0, $a0, %lo(emerald_attacker_place)
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $v1, %hi(emerald_light_model)
    addiu $v1, $v1, %lo(emerald_light_model)
    lui $v0, %hi(emerald_second_colour)
    lw $v0, %lo(emerald_second_colour)($v0)
    nop
    beq $v0, $zero, .L801B0CAC
     lui $s1, %hi(D_1F800000)
    lui $v1, %hi(emerald_light_model_second_colour)
    addiu $v1, $v1, %lo(emerald_light_model_second_colour)
.L801B0CAC:
    ori $v0, $zero, 0x88
    sw $v1, %lo(D_1F800000)($s1)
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
    lh $a0, 0x2($s0)
    nop
    slti $v0, $a0, 0x6
    beq $v0, $zero, .L801B0D14
     sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v1, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    ori $v1, $zero, 0x1000
    j .L801B0D3C
     subu $v1, $v1, $v0
.L801B0D14:
    slti $v0, $a0, 0xA
    bne $v0, $zero, .L801B0D44
     addiu $v0, $a0, -0xA
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $a0, $v1, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
.L801B0D3C:
    lui $at, %hi(D_1F80000A)
    sh $v1, %lo(D_1F80000A)($at)
.L801B0D44:
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(emerald_packet_pointer)
    lw $a3, %lo(emerald_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s0)
    lui $at, %hi(emerald_packet_pointer)
    sw $v0, %lo(emerald_packet_pointer)($at)
    slti $v1, $v1, 0x10
    bne $v1, $zero, .L801B0D90
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0D90:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0E04
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x6
    beq $v0, $zero, .L801B0DF4
     lui $v1, 0x38E3
    lhu $a1, 0xE($s0)
    ori $v1, $v1, 0x8E39
    sll $a0, $a1, 16
    sra $v0, $a0, 16
    mult $v0, $v1
    lhu $v0, 0xC($s0)
    lhu $v1, 0xE($s0)
    sra $a0, $a0, 31
    subu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    mfhi $t0
    sra $v0, $t0, 1
    subu $v0, $v0, $a0
    subu $a1, $a1, $v0
    sh $a1, 0xE($s0)
.L801B0DF4:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0E04:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_beam 801B0E1C RunEmeraldLaser
# WHAT IT DOES: Runs the laser frame by frame.
# HOW: The place of the attacker is taken again in every frame, also while the battle is paused. Frame 1 starts the light, frame 6 the beam, frame 16
#      three explosions around the target, and frames 18 to 21 ten bubbles each that fly off in a circle. The sounds come in the frames 7 and 16.
#      Frame 26 tells the battle of the hit, frame 40 ends the task.
# Entry: nothing. Exit: the attacker's place and the direction of the beam in the effect's globals.
.section .text.RunEmeraldLaser, "ax", @progbits
.globl RunEmeraldLaser
RunEmeraldLaser:
    lui $a0, %hi(emerald_attacker)
    lw $a0, %lo(emerald_attacker)($a0)
    addiu $sp, $sp, -0x38
    sw $s0, 0x10($sp)
    lui $s0, %hi(emerald_attacker_place)
    addiu $s0, $s0, %lo(emerald_attacker_place)
    sw $ra, 0x30($sp)
    sw $s7, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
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
     addu $a2, $s0, $zero
    lui $a0, %hi(emerald_direction)
    addiu $a0, $a0, %lo(emerald_direction)
    lui $a2, %hi(emerald_attacker)
    lw $a2, %lo(emerald_attacker)($a2)
    nop
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    lui $v1, %hi(emerald_target_place)
    lh $v1, %lo(emerald_target_place)($v1)
    lh $a2, 0x0($s0)
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $v0
    lhu $a3, 0x0($at)
    subu $v1, $v1, $a2
    sw $v1, 0x0($a0)
    lui $v0, %hi(D_801DFA16)
    lh $v0, %lo(D_801DFA16)($v0)
    lui $a2, %hi(D_801DFA1E)
    lh $a2, %lo(D_801DFA1E)($a2)
    lui $v1, %hi(D_801DFA18)
    lh $v1, %lo(D_801DFA18)($v1)
    lui $t0, %hi(D_801DFA20)
    lh $t0, %lo(D_801DFA20)($t0)
    addiu $a3, $a3, 0x100
    lui $at, %hi(D_801DFA22)
    sh $a3, %lo(D_801DFA22)($at)
    subu $v0, $v0, $a2
    subu $v1, $v1, $t0
    lui $at, %hi(D_801DFA28)
    sw $v0, %lo(D_801DFA28)($at)
    lui $at, %hi(D_801DFA2C)
    sw $v1, %lo(D_801DFA2C)($at)
    jal func_8003A08C
     addu $a1, $a0, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B144C
     nop
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s4, $v0, $s1
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B0F94
     ori $v0, $zero, 0x6
    lui $a0, %hi(DrawEmeraldLaserLight)
    addiu $a0, $a0, %lo(DrawEmeraldLaserLight)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s1
    ori $v0, $zero, 0x6000
    sh $v0, 0xC($s0)
    ori $v0, $zero, 0x1333
    sh $v0, 0xE($s0)
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x6
.L801B0F94:
    bne $v1, $v0, .L801B0FBC
     nop
    lui $a0, %hi(DrawEmeraldLaserBeam)
    addiu $a0, $a0, %lo(DrawEmeraldLaserBeam)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s1
    ori $v0, $zero, 0x666
    sh $v0, 0xC($s0)
.L801B0FBC:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x10
    bne $v1, $v0, .L801B1168
     nop
    ori $s7, $zero, 0x2440
    addu $s3, $zero, $zero
    lui $s2, 0x51EB
    ori $s2, $s2, 0x851F
.L801B0FDC:
    lui $a0, %hi(DrawEmeraldLaserExplosion)
    addiu $a0, $a0, %lo(DrawEmeraldLaserExplosion)
    jal StartEffectTask
     addiu $s3, $s3, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lui $a1, %hi(emerald_target_place)
    addiu $a1, $a1, %lo(emerald_target_place)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042DA8
     nop
    mult $v0, $s2
    lhu $a1, 0x4($s0)
    sra $v1, $v0, 31
    addiu $a1, $a1, 0x190
    mfhi $t1
    sra $a0, $t1, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    subu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x4($s0)
    mult $v0, $s2
    lhu $a1, 0x6($s0)
    sra $v1, $v0, 31
    addiu $a1, $a1, 0x190
    mfhi $t1
    sra $a0, $t1, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    subu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x6($s0)
    mult $v0, $s2
    lhu $a1, 0x8($s0)
    sra $v1, $v0, 31
    addiu $a1, $a1, 0x190
    mfhi $t1
    sra $a0, $t1, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    subu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x8($s0)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t1
    sra $a0, $t1, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    addiu $s1, $v0, 0xC00
    mult $s7, $s1
    mflo $t1
    sra $v0, $t1, 12
    jal func_80042DA8
     sh $v0, 0xC($s0)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $t1
    subu $a0, $t1, $a0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    sh $v0, 0x14($s0)
    slti $v0, $s3, 0x3
    bne $v0, $zero, .L801B0FDC
     nop
.L801B1168:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, -0x12
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L801B13A0
     nop
    ori $s7, $zero, 0x666
    addu $s3, $zero, $zero
    lui $s5, %hi(D_801DFA1A)
    addiu $s5, $s5, %lo(D_801DFA1A)
    lui $s6, 0xB60B
    ori $s6, $s6, 0x60B7
.L801B1198:
    lui $a0, %hi(DrawEmeraldLaserBubble)
    addiu $a0, $a0, %lo(DrawEmeraldLaserBubble)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s2, $v0, $v1
    addu $v1, $v0, $zero
    bgez $v1, .L801B11CC
     nop
    addiu $v0, $v1, 0xFFF
.L801B11CC:
    sra $s1, $v0, 12
    sll $v0, $s1, 12
    jal func_80042DA8
     subu $s1, $v1, $v0
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    addu $a0, $s1, $zero
    lhu $a2, 0x0($s5)
    sra $v1, $v0, 31
    sll $a2, $a2, 16
    sra $a2, $a2, 17
    mfhi $t1
    sra $a1, $t1, 5
    subu $a1, $a1, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    jal rcos
     addu $s0, $a2, $v0
    mult $v0, $s0
    lhu $v0, -0x6($s5)
    mflo $t1
    sra $v1, $t1, 12
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x4($s2)
    mult $v0, $s6
    addu $a0, $s1, $zero
    lhu $a2, -0x4($s5)
    sra $a1, $v0, 31
    addiu $a2, $a2, 0x1E
    mfhi $t1
    addu $v1, $t1, $v0
    sra $v1, $v1, 7
    subu $v1, $v1, $a1
    sll $a1, $v1, 1
    addu $a1, $a1, $v1
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    jal rsin
     sh $a2, 0x6($s2)
    mult $v0, $s0
    lhu $v0, -0x2($s5)
    mflo $t1
    sra $v1, $t1, 12
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x8($s2)
    mult $v0, $s6
    addu $a0, $s1, $zero
    sra $a1, $v0, 31
    mfhi $t1
    addu $v1, $t1, $v0
    sra $v1, $v1, 7
    subu $v1, $v1, $a1
    sll $a1, $v1, 1
    addu $a1, $a1, $v1
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    jal rcos
     addiu $s0, $v0, 0x32
    mult $v0, $s0
    mflo $t1
    sra $v0, $t1, 12
    jal func_80042DA8
     sh $v0, 0xC($s2)
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    addu $a0, $s1, $zero
    sra $v1, $v0, 31
    mfhi $t1
    addu $a1, $t1, $v0
    sra $a1, $a1, 5
    subu $a1, $a1, $v1
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x14
    subu $v0, $zero, $v0
    jal rsin
     sh $v0, 0xE($s2)
    mult $v0, $s0
    mflo $t1
    sra $v0, $t1, 12
    jal func_80042DA8
     sh $v0, 0x10($s2)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t1
    sra $a0, $t1, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    addiu $s1, $v0, 0x800
    mult $s7, $s1
    addiu $s3, $s3, 0x1
    mflo $t1
    sra $v0, $t1, 12
    sh $v0, 0x14($s2)
    slti $v0, $s3, 0xA
    bne $v0, $zero, .L801B1198
     nop
.L801B13A0:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x7
    bne $v1, $v0, .L801B13D8
     ori $v0, $zero, 0x10
    lui $a0, %hi(emerald_attacker_place)
    addiu $a0, $a0, %lo(emerald_attacker_place)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x241
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x10
.L801B13D8:
    bne $v1, $v0, .L801B1404
     nop
    lui $a0, %hi(emerald_target_place)
    addiu $a0, $a0, %lo(emerald_target_place)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x21
    addu $a1, $v0, $zero
    ori $a2, $zero, 0x1D2
    jal PlayEffectSound
     ori $a3, $zero, 0x1D2
.L801B1404:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x1A
    bne $v1, $v0, .L801B1424
     nop
    lui $a0, %hi(emerald_target)
    lw $a0, %lo(emerald_target)($a0)
    jal ShowTargetHit
     nop
.L801B1424:
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x28
    bne $v0, $zero, .L801B143C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B143C:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B144C:
    lw $ra, 0x30($sp)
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

# @routine m_beam 801B147C PrepareEmeraldLaser
# WHAT IT DOES: Prepares the laser.
# HOW: A task that lives for one frame. It starts the timetable and takes the middle of the target, with the size of its body behind it.
# Entry: nothing. Exit: the target's place in the effect's globals.
.section .text.PrepareEmeraldLaser, "ax", @progbits
.globl PrepareEmeraldLaser
PrepareEmeraldLaser:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(RunEmeraldLaser)
    addiu $a0, $a0, %lo(RunEmeraldLaser)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x18($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    lui $a0, %hi(emerald_target)
    lw $a0, %lo(emerald_target)($a0)
    sll $v0, $v0, 5
    lui $at, %hi(D_8016298C)
    addiu $at, $at, %lo(D_8016298C)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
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
    lui $a2, %hi(emerald_target_place)
    addiu $a2, $a2, %lo(emerald_target_place)
    jal GetActorBonePosition
     nop
    lui $a0, %hi(emerald_target)
    lw $a0, %lo(emerald_target)($a0)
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
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x100
    lui $at, %hi(D_801DFA1A)
    sh $v0, %lo(D_801DFA1A)($at)
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_beam 801B1564 StartEmeraldLaserTasks
# WHAT IT DOES: Starts the laser in either colour.
# HOW: Starts the task for the drawing memory, loads the textures and starts the task that prepares the laser. The beam goes to the first of the
#      targets.
# Entry: the targets as bits, the attacker. Exit: the targets, the first target and the attacker in the effect's globals.
.section .text.StartEmeraldLaserTasks, "ax", @progbits
.globl StartEmeraldLaserTasks
StartEmeraldLaserTasks:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(EmeraldLaserPacketBufferTask)
    addiu $a0, $a0, %lo(EmeraldLaserPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(emerald_laser_textures)
    addiu $a0, $a0, %lo(emerald_laser_textures)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(emerald_packet_task)
    sw $v0, %lo(emerald_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(PrepareEmeraldLaser)
    addiu $a0, $a0, %lo(PrepareEmeraldLaser)
    jal StartEffectTask
     nop
    addu $v1, $zero, $zero
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    lui $at, %hi(emerald_targets)
    sw $s0, %lo(emerald_targets)($at)
.L801B15DC:
    srav $v0, $s0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B1600
     nop
    addiu $a0, $a0, 0x1
    bne $a0, $a1, .L801B1600
     nop
    lui $at, %hi(emerald_target)
    sw $v1, %lo(emerald_target)($at)
.L801B1600:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B15DC
     nop
    lui $at, %hi(emerald_attacker)
    sw $s1, %lo(emerald_attacker)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
