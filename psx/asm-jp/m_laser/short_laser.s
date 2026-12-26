# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_laser 801B0020 DrawShortLaserBeam
# WHAT IT DOES: A task that draws the beam for eight frames.
# HOW: The two ends are brought to the screen, and a textured quad is laid between them, as wide as the middle depth asks for. Each frame has a
#      strip of 32 lines of the texture. The quad is not given to the order table's entry but to the packet the entry points to, and so comes
#      right behind it.
# Entry: nothing; the running task has the two ends in place and step. Exit: nothing.
.section .text.DrawShortLaserBeam, "ax", @progbits
.globl DrawShortLaserBeam
DrawShortLaserBeam:
    addiu $sp, $sp, -0x50
    sw $s0, 0x38($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x48($sp)
    sw $s3, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    sll $v1, $v1, 5
    jal SetRotMatrix
     addu $s3, $v1, $v0
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s3, 0x4
    addiu $a1, $sp, 0x10
    addiu $s2, $sp, 0x30
    addu $a2, $s2, $zero
    addiu $s1, $sp, 0x34
    jal RotTransPers
     addu $a3, $s1, $zero
    addu $s0, $v0, $zero
    addiu $a0, $s3, 0xC
    addiu $a1, $sp, 0x18
    addu $a2, $s2, $zero
    jal RotTransPers
     addu $a3, $s1, $zero
    addu $s0, $s0, $v0
    srl $v0, $s0, 31
    addu $s2, $s0, $v0
    sra $s1, $s2, 1
    blez $s1, .L801B02A0
     addiu $a0, $sp, 0x20
    lui $s0, %hi(short_laser_next_packet)
    lw $s0, %lo(short_laser_next_packet)($s0)
    lh $a2, 0x10($sp)
    lh $v1, 0x1A($sp)
    lh $a3, 0x12($sp)
    addu $a1, $a0, $zero
    sw $zero, 0x28($sp)
    addiu $v0, $s0, 0x28
    lui $at, %hi(short_laser_next_packet)
    sw $v0, %lo(short_laser_next_packet)($at)
    lh $v0, 0x18($sp)
    subu $v1, $v1, $a3
    sw $v1, 0x24($sp)
    subu $v0, $v0, $a2
    jal func_80039EC4
     sw $v0, 0x20($sp)
    jal ReadGeomScreen
     nop
    lw $v1, 0x20($sp)
    nop
    mult $v0, $v1
    mflo $a0
    div $zero, $a0, $s1
    bne $s1, $zero, .L801B011C
     nop
    break 7
.L801B011C:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B0134
     lui $at, 0x8000
    bne $a0, $at, .L801B0134
     nop
    break 6
.L801B0134:
    mflo $a0
    lw $v1, 0x24($sp)
    nop
    mult $v0, $v1
    mflo $v0
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B0158
     nop
    break 7
.L801B0158:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B0170
     lui $at, 0x8000
    bne $v0, $at, .L801B0170
     nop
    break 6
.L801B0170:
    mflo $v0
    lui $v1, 0x2E80
    ori $v1, $v1, 0x8080
    sra $a0, $a0, 6
    sw $a0, 0x20($sp)
    sra $v0, $v0, 6
    sw $v0, 0x24($sp)
    lui $v0, 0x900
    sw $v0, 0x0($s0)
    sw $v1, 0x4($s0)
    lhu $v0, 0x10($sp)
    lhu $v1, 0x24($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    lhu $v0, 0x12($sp)
    lhu $v1, 0x20($sp)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xA($s0)
    lhu $v0, 0x10($sp)
    lhu $v1, 0x24($sp)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x10($s0)
    lhu $v0, 0x12($sp)
    lhu $v1, 0x20($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x12($s0)
    lhu $v0, 0x18($sp)
    lhu $v1, 0x24($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x18($s0)
    lhu $v0, 0x1A($sp)
    lhu $v1, 0x20($sp)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x1A($s0)
    lhu $v0, 0x18($sp)
    lhu $v1, 0x24($sp)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x20($s0)
    lhu $v0, 0x1A($sp)
    lhu $a0, 0x20($sp)
    ori $v1, $zero, 0xFF
    sb $zero, 0x14($s0)
    sb $zero, 0xC($s0)
    sb $v1, 0x24($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x22($s0)
    sb $v1, 0x1C($s0)
    lh $v0, 0x2($s3)
    nop
    sll $v0, $v0, 5
    sb $v0, 0x1D($s0)
    sb $v0, 0xD($s0)
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x2E
    sh $v0, 0x16($s0)
    ori $v0, $zero, 0x7808
    sh $v0, 0xE($s0)
    sra $v0, $s2, 3
    sll $v1, $v1, 5
    ori $v1, $v1, 0x1F
    sb $v1, 0x25($s0)
    sb $v1, 0x15($s0)
    lui $v1, %hi(battle_frame)
    lw $v1, %lo(battle_frame)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $a0, 0x70($v0)
    jal AddPrim
     addu $a1, $s0, $zero
.L801B02A0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B02D8
     ori $v1, $zero, 0x8
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B02D8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B02D8:
    lw $ra, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_laser 801B02F8 DrawShortLaserLight
# WHAT IT DOES: A task that draws the light of the laser for eight frames.
# HOW: A sprite that faces the camera, with three pictures in turn.
# Entry: nothing; the running task has the place. Exit: nothing.
.section .text.DrawShortLaserLight, "ax", @progbits
.globl DrawShortLaserLight
DrawShortLaserLight:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x1000
    addiu $a2, $zero, -0xC8
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v0, 0x5555
    lhu $v1, 0x2($s0)
    ori $v0, $v0, 0x5556
    sll $v1, $v1, 16
    sra $t0, $v1, 16
    mult $t0, $v0
    lui $t1, %hi(D_801C88E4)
    addiu $t1, $t1, %lo(D_801C88E4)
    addiu $a0, $t1, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(short_laser_next_packet)
    lw $a3, %lo(short_laser_next_packet)($a3)
    addiu $a1, $a1, 0x70
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    subu $t0, $t0, $v1
    jal DrawEffectSpriteFrame
     sh $t0, 0x0($t1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(short_laser_next_packet)
    sw $v0, %lo(short_laser_next_packet)($at)
    bne $v1, $zero, .L801B03C4
     ori $v1, $zero, 0x8
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B03C4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B03C4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_laser 801B03D8 DrawShortLaserSpark
# WHAT IT DOES: A task that draws the spark where the laser hits.
# HOW: A sprite that faces the camera and runs through eight pictures once.
# Entry: nothing; the running task has the place. Exit: nothing.
.section .text.DrawShortLaserSpark, "ax", @progbits
.globl DrawShortLaserSpark
DrawShortLaserSpark:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x1000
    addiu $a2, $zero, -0xC8
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801C88F0)
    addiu $v1, $v1, %lo(D_801C88F0)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(short_laser_next_packet)
    lw $a3, %lo(short_laser_next_packet)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(short_laser_next_packet)
    sw $v0, %lo(short_laser_next_packet)($at)
    bne $v1, $zero, .L801B0478
     ori $v1, $zero, 0x8
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0478
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0478:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_laser 801B048C RunShortLaserEffect
# WHAT IT DOES: Runs the laser on one target.
# HOW: In frame 3 the beam and the light come with a sound, in frame 7 the spark comes and the target is hit. The light's place is copied from a
#      local that is never set, and the sound is given the address of the light's step where the side it comes from belongs.
# Entry: nothing; the running task has the target and the attacker. Exit: the tasks it starts.
.section .text.RunShortLaserEffect, "ax", @progbits
.globl RunShortLaserEffect
RunShortLaserEffect:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x58
    sw $s2, 0x50($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x54($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0624
     addu $s1, $v0, $s2
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L801B05A8
     ori $v0, $zero, 0x7
    lui $a0, %hi(DrawShortLaserBeam)
    addiu $a0, $a0, %lo(DrawShortLaserBeam)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lh $a0, 0x16($s1)
    addu $s0, $v0, $s2
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D14)
    addiu $at, $at, %lo(D_80151D14)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    lh $a0, 0x14($s1)
    nop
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
     addiu $a2, $s0, 0xC
    lui $a0, %hi(DrawShortLaserLight)
    addiu $a0, $a0, %lo(DrawShortLaserLight)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s2
    lhu $v0, 0x38($sp)
    ori $a0, $zero, 0x20
    sh $v0, 0x4($s0)
    lhu $v0, 0x3C($sp)
    addiu $a1, $s0, 0xC
    sh $v0, 0x6($s0)
    lhu $v0, 0x40($sp)
    ori $a2, $zero, 0x3A
    jal PlayEffectSound
     sh $v0, 0x8($s0)
    j .L801B0614
     nop
.L801B05A8:
    bne $v1, $v0, .L801B0614
     nop
    lui $a0, %hi(DrawShortLaserSpark)
    addiu $a0, $a0, %lo(DrawShortLaserSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lh $a0, 0x14($s1)
    addu $s0, $v0, $s2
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
    lh $a0, 0x14($s1)
    jal ShowTargetHit
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0614:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0624:
    lw $ra, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_laser 801B0640 StartShortLaserOnTarget
# WHAT IT DOES: Starts the laser on one target.
# HOW: The task keeps the two actors.
# Entry: the target, the attacker. Exit: a running task.
.section .text.StartShortLaserOnTarget, "ax", @progbits
.globl StartShortLaserOnTarget
StartShortLaserOnTarget:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(RunShortLaserEffect)
    addiu $a0, $a0, %lo(RunShortLaserEffect)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sh $s0, 0x14($v0)
    sh $s1, 0x16($v0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_laser 801B06F4 StartShortLaser
# WHAT IT DOES: Starts the effect: its textures, its packets, and one task for each target.
# HOW: The targets come one frame apart.
# Entry: the targets, one bit for each actor; the attacker. Exit: the running tasks.
.section .text.StartShortLaser, "ax", @progbits
.globl StartShortLaser
StartShortLaser:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(short_laser_textures)
    addiu $a0, $a0, %lo(short_laser_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(ShortLaserPacketBufferTask)
    addiu $a0, $a0, %lo(ShortLaserPacketBufferTask)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartShortLaserOnTarget)
    addiu $a3, $a3, %lo(StartShortLaserOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x1
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
