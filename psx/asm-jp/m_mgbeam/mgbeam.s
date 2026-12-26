# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_mgbeam 801B01D8 DrawMgbeamSpark
# WHAT IT DOES: Draws one spark where the rays hit.
# HOW: One picture for each frame; it ends after the last one. While the battle is paused it is drawn but does not go on.
# Entry: nothing; the running task holds the place, and in stepC how much nearer it is drawn. Exit: the packet pointer moves on.
.section .text.DrawMgbeamSpark, "ax", @progbits
.globl DrawMgbeamSpark
DrawMgbeamSpark:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x1000
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a2, 0x16($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801B3CF0)
    addiu $v1, $v1, %lo(D_801B3CF0)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(mgbeam_packet_pointer)
    lw $a3, %lo(mgbeam_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(mgbeam_packet_pointer)
    sw $v0, %lo(mgbeam_packet_pointer)($at)
    bne $v1, $zero, .L801B0280
     nop
    lhu $v0, 0x2($s0)
    lui $v1, %hi(mgbeam_spark_frames)
    lw $v1, %lo(mgbeam_spark_frames)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0280
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0280:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_mgbeam 801B0294 DrawMgbeamRay
# WHAT IT DOES: Moves and draws one ray on its way to the target.
# HOW: The model is laid along the line of fire. Ends after 7 frames. While the battle is paused it is drawn but does not move.
# Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
.section .text.DrawMgbeamRay, "ax", @progbits
.globl DrawMgbeamRay
DrawMgbeamRay:
    addiu $sp, $sp, -0x58
    lui $a0, %hi(mgbeam_ray_turn)
    addiu $a0, $a0, %lo(mgbeam_ray_turn)
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    jal RotMatrix
     addu $s0, $v0, $v1
    lui $a0, %hi(mgbeam_aim)
    addiu $a0, $a0, %lo(mgbeam_aim)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lui $a1, %hi(mgbeam_ray_scale)
    addiu $a1, $a1, %lo(mgbeam_ray_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    lh $v0, 0x4($s0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s0)
    addiu $a1, $sp, 0x10
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s0)
    addu $a2, $a1, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(mgbeam_ray_request)
    addiu $a0, $a0, %lo(mgbeam_ray_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(mgbeam_packet_pointer)
    lw $a3, %lo(mgbeam_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(mgbeam_packet_pointer)
    sw $v0, %lo(mgbeam_packet_pointer)($at)
    bne $v1, $zero, .L801B03C8
     nop
    lhu $v0, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0x8($s0)
    lhu $a0, 0x10($s0)
    sh $v0, 0x4($s0)
    lhu $v0, 0x2($s0)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x8($s0)
    ori $v1, $zero, 0x7
    bne $v0, $v1, .L801B03C8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B03C8:
    lw $ra, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_mgbeam 801B03DC RunMgbeam
# WHAT IT DOES: Runs the attack on one target.
# HOW: Frame 0 moves the muzzle 500 along the line of fire and starts its flame. In each of the first 15 frames three rays start on a small circle
#      that turns, 8 frames away from the target. A spark shows in each of the frames 9 to 27; the body part and the size for it are read from the
#      one target of the action, not from this one. Frame 15 shows the hit. The task ends at 40. Nothing happens while the battle is paused.
# Entry: nothing; the running task has the place of the gun, and the target's middle as step. Exit: nothing.
.section .text.RunMgbeam, "ax", @progbits
.globl RunMgbeam
RunMgbeam:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x70
    sw $s1, 0x5C($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s3, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0844
     addu $s2, $v0, $s1
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B04CC
     slti $v0, $v0, 0xF
    ori $v0, $zero, 0x1F4
    sh $zero, 0x28($sp)
    sh $zero, 0x2A($sp)
    sh $v0, 0x2C($sp)
    lh $v0, 0x4($s2)
    lui $s0, %hi(D_801CBD38)
    addiu $s0, $s0, %lo(D_801CBD38)
    sw $v0, 0x0($s0)
    lh $v0, 0x6($s2)
    addiu $s0, $s0, -0x14
    lui $at, %hi(D_801CBD3C)
    sw $v0, %lo(D_801CBD3C)($at)
    lh $v0, 0x8($s2)
    nop
    lui $at, %hi(D_801CBD40)
    sw $v0, %lo(D_801CBD40)($at)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x28
    addiu $a1, $s2, 0x4
    jal RotTransSV
     addiu $a2, $sp, 0x50
    lui $a0, %hi(DrawMgbeamFlash)
    addiu $a0, $a0, %lo(DrawMgbeamFlash)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s1
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s1)
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0xF
.L801B04CC:
    beq $v0, $zero, .L801B067C
     nop
    lh $v0, 0x4($s2)
    lui $s0, %hi(D_801CBD38)
    addiu $s0, $s0, %lo(D_801CBD38)
    sw $v0, 0x0($s0)
    lh $v0, 0x6($s2)
    addiu $s0, $s0, -0x14
    lui $at, %hi(D_801CBD3C)
    sw $v0, %lo(D_801CBD3C)($at)
    lh $v0, 0x8($s2)
    nop
    lui $at, %hi(D_801CBD40)
    sw $v0, %lo(D_801CBD40)($at)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $v1, 0xC($s2)
    lh $v0, 0x4($s2)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0530
     nop
    addiu $v0, $v0, 0x7
.L801B0530:
    sra $v0, $v0, 3
    sh $v0, 0x20($sp)
    lh $v1, 0xE($s2)
    lh $v0, 0x6($s2)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0554
     nop
    addiu $v0, $v0, 0x7
.L801B0554:
    sra $v0, $v0, 3
    sh $v0, 0x22($sp)
    lh $v1, 0x10($s2)
    lh $v0, 0x8($s2)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0578
     addu $s3, $zero, $zero
    addiu $v0, $v0, 0x7
.L801B0578:
    sra $v0, $v0, 3
    sh $v0, 0x24($sp)
.L801B0580:
    lui $a0, %hi(DrawMgbeamRay)
    addiu $a0, $a0, %lo(DrawMgbeamRay)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    sll $v0, $s3, 16
    sra $v0, $v0, 16
    sll $s0, $v0, 2
    addu $s0, $s0, $v0
    sll $s0, $s0, 2
    addu $s0, $s0, $v0
    sll $v0, $s0, 6
    lh $a0, 0x2($s2)
    addu $s0, $s0, $v0
    sll $a0, $a0, 9
    jal rcos
     addu $a0, $a0, $s0
    sra $v0, $v0, 5
    sh $v0, 0x18($sp)
    lh $a0, 0x2($s2)
    nop
    sll $a0, $a0, 9
    jal rsin
     addu $a0, $a0, $s0
    sra $v0, $v0, 5
    jal func_80042BE0
     sh $v0, 0x1A($sp)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    addiu $a0, $sp, 0x18
    addiu $a1, $s1, 0x4
    addiu $a2, $sp, 0x50
    sra $v1, $v0, 31
    mfhi $a3
    sra $a3, $a3, 5
    subu $a3, $a3, $v1
    sll $v1, $a3, 1
    addu $v1, $v1, $a3
    sll $v1, $v1, 3
    addu $v1, $v1, $a3
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x32
    jal RotTransSV
     sh $v0, 0x1C($sp)
    lhu $v0, 0x20($sp)
    nop
    sh $v0, 0xC($s1)
    lhu $v0, 0x22($sp)
    nop
    sh $v0, 0xE($s1)
    addiu $v0, $s3, 0x1
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lhu $v1, 0x24($sp)
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L801B0580
     sh $v1, 0x10($s1)
.L801B067C:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x9
    sltiu $v0, $v0, 0x13
    beq $v0, $zero, .L801B0804
     nop
    lui $a0, %hi(DrawMgbeamSpark)
    addiu $a0, $a0, %lo(DrawMgbeamSpark)
    jal StartEffectTask
     lui $s0, 0x51EB
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    addiu $a2, $s1, 0x4
    lui $a1, %hi(singleTargetActor)
    lbu $a1, %lo(singleTargetActor)($a1)
    lh $a0, 0x1C($s2)
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     ori $s0, $s0, 0x851F
    jal func_80042BE0
     nop
    mult $v0, $s0
    lhu $a1, 0x4($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x190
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
    jal func_80042BE0
     sh $a1, 0x4($s1)
    mult $v0, $s0
    lhu $a1, 0x6($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x190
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
    jal func_80042BE0
     sh $a1, 0x6($s1)
    mult $v0, $s0
    lhu $a1, 0x8($s1)
    ori $v1, $zero, 0x3000
    sh $v1, 0x14($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x190
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    lui $a0, %hi(singleTargetActor)
    lbu $a0, %lo(singleTargetActor)($a0)
    addu $a1, $a1, $v0
    sh $a1, 0x8($s1)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    subu $v0, $zero, $v0
    sh $v0, 0x16($s1)
.L801B0804:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L801B0820
     nop
    lh $a0, 0x1C($s2)
    jal ShowTargetHit
     nop
.L801B0820:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0844
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0844:
    lw $ra, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_mgbeam 801B099C StartMgbeamTargets
# WHAT IT DOES: Starts the attack.
# HOW: Starts the task for the drawing memory, loads both sets of textures, starts one burst for each target with four frames between them and plays
#      the sound.
# Entry: the targets as bits, the attacker. Exit: nothing.
.section .text.StartMgbeamTargets, "ax", @progbits
.globl StartMgbeamTargets
StartMgbeamTargets:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(MgbeamPacketBufferTask)
    addiu $a0, $a0, %lo(MgbeamPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    lui $a0, %hi(mgbeam_textures_1)
    addiu $a0, $a0, %lo(mgbeam_textures_1)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(mgbeam_textures_2)
    addiu $a0, $a0, %lo(mgbeam_textures_2)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    lui $a3, %hi(StartMgbeamOnTarget)
    addiu $a3, $a3, %lo(StartMgbeamOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x65
    addu $a1, $s0, $zero
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
