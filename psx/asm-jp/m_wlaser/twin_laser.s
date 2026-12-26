# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wlaser 801B0180 DrawTwinLaserBeam
# WHAT IT DOES: Draws one beam from the attacker to the target.
# HOW: The sprite is laid along the way and stretched to its length; its width is four times the normal one. It ends after its last picture. While
#      the battle is paused it is drawn but does not go on.
# Entry: nothing; the running task is the beam, from place to step. Exit: the packet pointer moves on.
.section .text.DrawTwinLaserBeam, "ax", @progbits
.globl DrawTwinLaserBeam
DrawTwinLaserBeam:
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
    addu $s2, $v0, $v1
    lhu $v1, 0xC($s2)
    lhu $v0, 0x4($s2)
    nop
    subu $v1, $v1, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x70($sp)
    lhu $v1, 0xE($s2)
    lhu $v0, 0x6($s2)
    nop
    subu $v1, $v1, $v0
    mflo $a1
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x72($sp)
    lhu $v1, 0x10($s2)
    lhu $v0, 0x8($s2)
    nop
    subu $v1, $v1, $v0
    mflo $a0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x74($sp)
    addu $a1, $a1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    addiu $a0, $sp, 0x70
    addiu $a1, $sp, 0x10
    jal BuildDirectionMatrix
     addu $s0, $v0, $zero
    lui $a0, %hi(twin_laser_beam_turn)
    addiu $a0, $a0, %lo(twin_laser_beam_turn)
    addiu $s1, $sp, 0x30
    jal RotMatrix
     addu $a1, $s1, $zero
    addiu $a0, $sp, 0x10
    addu $a1, $s1, $zero
    jal MulMatrix0
     addu $a2, $s1, $zero
    lui $v0, 0x1062
    ori $v0, $v0, 0x4DD3
    sll $s0, $s0, 16
    sra $s0, $s0, 4
    mult $s0, $v0
    addu $a0, $s1, $zero
    addiu $a1, $sp, 0x78
    ori $v0, $zero, 0x4000
    sra $s0, $s0, 31
    sw $v0, 0x80($sp)
    sw $v0, 0x7C($sp)
    mfhi $v0
    sra $v0, $v0, 7
    subu $v0, $v0, $s0
    jal ScaleMatrix
     sw $v0, 0x78($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s2)
    addu $a1, $s1, $zero
    sw $v0, 0x44($sp)
    lh $v0, 0x6($s2)
    addiu $s0, $sp, 0x50
    sw $v0, 0x48($sp)
    lh $v0, 0x8($s2)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x4C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v1, %hi(D_801C8E5C)
    addiu $v1, $v1, %lo(D_801C8E5C)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s2)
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
    bne $v1, $zero, .L801B0348
     nop
    lhu $v0, 0x2($s2)
    lui $v1, %hi(twin_laser_beam_frames)
    lw $v1, %lo(twin_laser_beam_frames)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0348
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0348:
    lw $ra, 0x94($sp)
    lw $s2, 0x90($sp)
    lw $s1, 0x8C($sp)
    lw $s0, 0x88($sp)
    addiu $sp, $sp, 0x98
    jr $ra
     nop

# @routine m_wlaser 801B0364 RunTwinLaser
# WHAT IT DOES: Runs the two beams at one target and the hit.
# HOW: On the first frame one beam leaves the seventh and one the eighth attach part of the attacker. From frame 4 to 7 one short picture a frame
#      shows within 400 units of the target, and from frame 8 to 15 two of other kinds a frame within 600. On frame 10 the target shows its hit with
#      its sound. It halts while the battle is paused.
# Entry: nothing; the running task holds the target's place in step, the target and the attacker. Exit: nothing.
.section .text.RunTwinLaser, "ax", @progbits
.globl RunTwinLaser
RunTwinLaser:
    addiu $sp, $sp, -0x58
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0784
     addu $s4, $v0, $v1
    lh $v0, 0x2($s4)
    nop
    bne $v0, $zero, .L801B0454
     nop
    ori $s0, $zero, 0x6
.L801B03B8:
    lui $a0, %hi(DrawTwinLaserBeam)
    addiu $a0, $a0, %lo(DrawTwinLaserBeam)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s3, $v0, $v1
    sll $a1, $s0, 16
    lh $a0, 0x1E($s4)
    sra $a1, $a1, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(actor_part_numbers)
    addiu $v1, $v1, %lo(actor_part_numbers)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a1
    lbu $a1, 0x0($v0)
    jal GetActorBonePosition
     addiu $a2, $s3, 0x4
    lhu $v0, 0xC($s4)
    nop
    sh $v0, 0xC($s3)
    lhu $v0, 0xE($s4)
    nop
    sh $v0, 0xE($s3)
    addiu $v0, $s0, 0x1
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lhu $v1, 0x10($s4)
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L801B03B8
     sh $v1, 0x10($s3)
.L801B0454:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, -0x4
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L801B0554
     nop
    lui $a0, %hi(DrawTwinLaserPicture)
    addiu $a0, $a0, %lo(DrawTwinLaserPicture)
    jal StartDrawTask
     lui $s0, 0x51EB
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    jal func_80042BE0
     addu $s3, $v0, $v1
    ori $s0, $s0, 0x851F
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    lhu $a0, 0xC($s4)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x190
    jal func_80042BE0
     sh $a0, 0x4($s3)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    lhu $a0, 0xE($s4)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x190
    jal func_80042BE0
     sh $a0, 0x6($s3)
    mult $v0, $s0
    lhu $a1, 0x10($s4)
    sra $v1, $v0, 31
    sh $zero, 0x16($s3)
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0x190
    sh $a1, 0x8($s3)
.L801B0554:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, -0x8
    sltiu $v0, $v0, 0x8
    beq $v0, $zero, .L801B0734
     nop
    lui $s1, %hi(DrawTwinLaserPicture)
    addiu $s1, $s1, %lo(DrawTwinLaserPicture)
    jal StartDrawTask
     addu $a0, $s1, $zero
    sll $v0, $v0, 5
    lui $s2, %hi(drawTasks)
    addiu $s2, $s2, %lo(drawTasks)
    jal func_80042BE0
     addu $s3, $v0, $s2
    lui $s0, 0x1B4E
    ori $s0, $s0, 0x81B5
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xC($s4)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042BE0
     sh $v1, 0x4($s3)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xE($s4)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042BE0
     sh $v1, 0x6($s3)
    mult $v0, $s0
    addu $a0, $s1, $zero
    ori $v1, $zero, 0x1
    lhu $a2, 0x10($s4)
    sra $a1, $v0, 31
    sh $v1, 0x16($s3)
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a1
    sll $a1, $v1, 2
    addu $a1, $a1, $v1
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    addiu $a2, $a2, -0x258
    jal StartDrawTask
     sh $a2, 0x8($s3)
    sll $v0, $v0, 5
    jal func_80042BE0
     addu $s3, $v0, $s2
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xC($s4)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042BE0
     sh $v1, 0x4($s3)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xE($s4)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042BE0
     sh $v1, 0x6($s3)
    mult $v0, $s0
    ori $v1, $zero, 0x2
    lhu $a1, 0x10($s4)
    sra $a0, $v0, 31
    sh $v1, 0x16($s3)
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0x258
    sh $a1, 0x8($s3)
.L801B0734:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L801B0760
     nop
    lh $a0, 0x1C($s4)
    jal ShowTargetHit
     nop
    ori $a0, $zero, 0xFA
    lh $a1, 0x1C($s4)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
.L801B0760:
    lhu $v0, 0x2($s4)
    ori $v1, $zero, 0x23
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0784
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B0784:
    lw $ra, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_wlaser 801B083C StartTwinLaserOnTargets
# WHAT IT DOES: Starts the task for the packet buffer, loads the textures and fires at each target with the sound.
# HOW: The targets follow each other after four frames. The sound comes from the attacker.
# Entry: the mask of the targets, the actor that attacks. Exit: nothing.
.section .text.StartTwinLaserOnTargets, "ax", @progbits
.globl StartTwinLaserOnTargets
StartTwinLaserOnTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(TwinLaserPacketBufferTask)
    addiu $a0, $a0, %lo(TwinLaserPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(twin_laser_textures)
    addiu $a0, $a0, %lo(twin_laser_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(TwinLaserTargetFire)
    addiu $a3, $a3, %lo(TwinLaserTargetFire)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x3A
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
