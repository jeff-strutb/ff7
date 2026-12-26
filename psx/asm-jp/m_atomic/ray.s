# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_atomic 801B0168 DrawAtomicHit
# WHAT IT DOES: Draws one burst at the target.
# HOW: One of five sprites, one picture for each frame; the fifth is drawn twice as large. It ends after the last picture.
# Entry: nothing; the running task holds place and sprite. Exit: the packet pointer moves on.
.section .text.DrawAtomicHit, "ax", @progbits
.globl DrawAtomicHit
DrawAtomicHit:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x2000
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x16($s0)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L801B01A8
     addiu $a0, $s0, 0x4
    ori $a1, $zero, 0x4000
.L801B01A8:
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801D6880)
    addiu $v1, $v1, %lo(D_801D6880)
    addiu $a0, $v1, -0x8
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    lh $v0, 0x16($s0)
    lui $a3, %hi(atomic_packet)
    lw $a3, %lo(atomic_packet)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(atomic_hit_animations)
    addiu $at, $at, %lo(atomic_hit_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $at, %hi(atomic_packet)
    sw $v0, %lo(atomic_packet)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(atomic_hit_animations)
    addiu $s1, $s1, %lo(atomic_hit_animations)
    bne $v0, $zero, .L801B0250
     nop
    lhu $v0, 0x2($s0)
    lh $v1, 0x16($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sh $v0, 0x2($s0)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0250
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0250:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_atomic 801B0268 DrawAtomicBeam
# WHAT IT DOES: Draws the beam from the ball to the target.
# HOW: A sprite whose long side lies along the way to the target and is stretched to that way's length. A table gives the picture for each of its 48
#      frames.
# Entry: nothing; the running task holds place, turn and length. Exit: the battle's packet pointer moves on.
.section .text.DrawAtomicBeam, "ax", @progbits
.globl DrawAtomicBeam
DrawAtomicBeam:
    addiu $sp, $sp, -0xA0
    sw $s0, 0x90($sp)
    addiu $s0, $sp, 0x30
    addu $a1, $s0, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x98($sp)
    sw $s1, 0x94($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    jal RotMatrix
     addiu $a0, $s1, 0xC
    lui $a0, %hi(atomic_beam_direction)
    addiu $a0, $a0, %lo(atomic_beam_direction)
    addu $a1, $s0, $zero
    jal MulMatrix0
     addu $a2, $s0, $zero
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    lh $v1, 0x18($s1)
    ori $v0, $zero, 0x2000
    sw $v0, 0x18($sp)
    sw $v0, 0x10($sp)
    jal ScaleMatrix
     sw $v1, 0x14($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addu $a1, $s0, $zero
    sw $v0, 0x44($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x70
    sw $v0, 0x48($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x4C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v1, %hi(D_801D68A0)
    addiu $v1, $v1, %lo(D_801D68A0)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lh $v0, 0x2($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $v0, $v0, 1
    lui $at, %hi(atomic_beam_frames)
    addiu $at, $at, %lo(atomic_beam_frames)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0394
     ori $v1, $zero, 0x30
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0394
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0394:
    lw $ra, 0x98($sp)
    lw $s1, 0x94($sp)
    lw $s0, 0x90($sp)
    addiu $sp, $sp, 0xA0
    jr $ra
     nop

# @routine m_atomic 801B03AC DrawAtomicSpark
# WHAT IT DOES: Draws one spark that circles round the target.
# HOW: The task's turn tilts the circle. The spark gets darker in the last eight of its 30 frames.
# Entry: nothing; the running task holds the middle, the turn, the angle and the size. Exit: the packet pointer moves on.
.section .text.DrawAtomicSpark, "ax", @progbits
.globl DrawAtomicSpark
DrawAtomicSpark:
    addiu $sp, $sp, -0x68
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x16
    bne $v0, $zero, .L801B03F8
     ori $s2, $zero, 0x8
    ori $v0, $zero, 0x1E
    subu $s2, $v0, $v1
.L801B03F8:
    lh $a0, 0x14($s1)
    jal rcos
     nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 7
    sh $v1, 0x10($sp)
    lh $a0, 0x14($s1)
    jal rsin
     nop
    addiu $a0, $s1, 0xC
    addiu $s0, $sp, 0x28
    addu $a1, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 7
    sh $v1, 0x14($sp)
    jal RotMatrixYXZ
     sh $zero, 0x12($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x3C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x40($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    jal SetRotMatrix
     sw $v0, 0x44($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x10
    addu $a1, $a0, $zero
    jal RotTransSV
     addiu $a2, $sp, 0x48
    addiu $a0, $sp, 0x10
    lh $a1, 0x18($s1)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    sll $v0, $s2, 4
    lui $v1, %hi(D_801D6908)
    addiu $v1, $v1, %lo(D_801D6908)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801D690A)
    sb $v0, %lo(D_801D690A)($at)
    lui $at, %hi(D_801D6909)
    sb $v0, %lo(D_801D6909)($at)
    sb $v0, 0x0($v1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(atomic_packet)
    lw $a3, %lo(atomic_packet)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(atomic_packet)
    sw $v0, %lo(atomic_packet)($at)
    bne $v1, $zero, .L801B052C
     nop
    lhu $v0, 0x14($s1)
    lhu $v1, 0x2($s1)
    addiu $v0, $v0, 0x100
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s1)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sh $v0, 0x14($s1)
    ori $v0, $zero, 0x1E
    bne $v1, $v0, .L801B052C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B052C:
    lw $ra, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_atomic 801B0548 DrawAtomicLight
# WHAT IT DOES: Draws the light at one end of the beam.
# HOW: One of two sprites, the one at the target twice as large. Its size changes from frame to frame, so it flickers.
# Entry: nothing; the running task holds the place and which end it is. Exit: the packet pointer moves on.
.section .text.DrawAtomicLight, "ax", @progbits
.globl DrawAtomicLight
DrawAtomicLight:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lhu $v0, 0x2($s0)
    addiu $a0, $s0, 0x4
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    sll $v1, $v1, 16
    sra $a1, $v1, 6
    lh $v0, 0x16($s0)
    nop
    bne $v0, $zero, .L801B05B0
     addu $v1, $a1, $zero
    j .L801B05B4
     addiu $v1, $a1, 0x1000
.L801B05B0:
    addiu $v1, $v1, 0x2000
.L801B05B4:
    sll $a1, $v1, 16
    sra $a1, $a1, 16
    jal PlaceScaledBillboard
     addiu $a2, $zero, -0x320
    lui $a0, %hi(atomic_light_request)
    addiu $a0, $a0, %lo(atomic_light_request)
    ori $a2, $zero, 0xC
    lh $v0, 0x16($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(atomic_packet)
    lw $a3, %lo(atomic_packet)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(atomic_light_animations)
    addiu $at, $at, %lo(atomic_light_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, 0x0($a0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(atomic_packet)
    sw $v0, %lo(atomic_packet)($at)
    bne $v1, $zero, .L801B0640
     ori $v1, $zero, 0x30
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0640
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0640:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
