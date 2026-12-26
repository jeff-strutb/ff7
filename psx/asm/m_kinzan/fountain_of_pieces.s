# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kinzan 801B008C DrawKinzanPiece
# WHAT IT DOES: Draws one piece.
# HOW: A sprite with a place in the battle and a turn that does not follow the camera. Its step downwards grows by 20 a frame and turns round at
#      the ground. In the last eight of its 30 frames it is half clear and gets darker.
# Entry: nothing; the running task holds place, step and angle (valueC), and in stepC which picture it is. Exit: the packet pointer moves on.
.section .text.DrawKinzanPiece, "ax", @progbits
.globl DrawKinzanPiece
DrawKinzanPiece:
    addiu $sp, $sp, -0x78
    addu $a0, $zero, $zero
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x74($sp)
    sw $s2, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
.L801B00C0:
    sll $v0, $a0, 16
    addiu $v1, $a0, 0x1
    addu $a0, $v1, $zero
    sra $v0, $v0, 15
    addu $v0, $v0, $a1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x3
    sh $zero, 0x2C($v0)
    sh $zero, 0x26($v0)
    bne $v1, $zero, .L801B00C0
     sh $zero, 0x20($v0)
    lh $v0, 0x2($s1)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x16
    bne $v0, $zero, .L801B0110
     ori $s2, $zero, 0x8
    ori $v0, $zero, 0x1E
    subu $s2, $v0, $v1
.L801B0110:
    lhu $v0, 0x14($s1)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    sh $v0, 0x50($sp)
    lhu $v0, 0x14($s1)
    addu $a0, $s0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    jal SetRotMatrix
     sh $v0, 0x52($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    addiu $a1, $sp, 0x44
    jal RotTrans
     addiu $a2, $sp, 0x58
    addiu $a0, $sp, 0x50
    addiu $a1, $sp, 0x10
    ori $v0, $zero, 0x1000
    sh $v0, 0x40($sp)
    sh $v0, 0x38($sp)
    jal RotMatrixYXZ
     sh $v0, 0x30($sp)
    addiu $s0, $sp, 0x30
    addu $a0, $s0, $zero
    jal MulMatrix
     addiu $a1, $sp, 0x10
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lhu $v1, 0x16($s1)
    sll $v0, $s2, 4
    lui $at, %hi(D_801B10A2)
    sb $v0, %lo(D_801B10A2)($at)
    lui $at, %hi(D_801B10A1)
    sb $v0, %lo(D_801B10A1)($at)
    lui $at, %hi(D_801B10A0)
    sb $v0, %lo(D_801B10A0)($at)
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    lui $at, %hi(D_801B10A4)
    sh $v1, %lo(D_801B10A4)($at)
    ori $v1, $zero, 0x8
    bne $v0, $v1, .L801B01CC
     ori $v0, $zero, 0x2E
    ori $v0, $zero, 0x2C
.L801B01CC:
    lui $at, %hi(D_801B10A3)
    sb $v0, %lo(D_801B10A3)($at)
    lui $a0, %hi(kinzan_piece_request)
    addiu $a0, $a0, %lo(kinzan_piece_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(kinzan_packet_pointer)
    lw $a3, %lo(kinzan_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(kinzan_packet_pointer)
    sw $v0, %lo(kinzan_packet_pointer)($at)
    bne $v1, $zero, .L801B0294
     nop
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s1)
    lhu $v0, 0x8($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lhu $v1, 0x10($s1)
    lh $a0, 0x6($s1)
    addu $v0, $v0, $v1
    blez $a0, .L801B0258
     sh $v0, 0x8($s1)
    lh $v0, 0xE($s1)
    sh $zero, 0x6($s1)
    subu $v0, $zero, $v0
    sh $v0, 0xE($s1)
.L801B0258:
    lhu $v0, 0xE($s1)
    lhu $v1, 0x14($s1)
    addiu $v0, $v0, 0x14
    sh $v0, 0xE($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x100
    sh $v1, 0x14($s1)
    ori $v1, $zero, 0x1E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0294
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0294:
    lw $ra, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_kinzan 801B02B0 RunKinzan
# WHAT IT DOES: Runs the attack against one target.
# HOW: Yellow light that flickers comes over the picture in the first 16 frames and goes again from frame 55 on. Each of the first 38 frames throws
#      three pieces up from the attacker in random directions. The hit comes in frame 60, and frame 70 is the end.
# Entry: nothing; the running task holds the target's number in valueD. Exit: the packet pointer moves on.
.section .text.RunKinzan, "ax", @progbits
.globl RunKinzan
RunKinzan:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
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
    addu $s3, $v0, $v1
    lhu $v0, 0x2($s3)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $v0, %hi(kinzan_light)
    lh $v0, %lo(kinzan_light)($v0)
    addiu $v1, $v1, 0x3
    mult $v0, $v1
    mflo $a2
    sra $a2, $a2, 2
    sll $a2, $a2, 16
    sra $a0, $a2, 16
    addu $a1, $a0, $zero
    jal AddScreenColour
     sra $a2, $a2, 17
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0588
     nop
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L801B0388
     nop
    lui $v0, %hi(kinzan_light)
    lhu $v0, %lo(kinzan_light)($v0)
    nop
    addiu $v0, $v0, 0x4
    lui $at, %hi(kinzan_light)
    sh $v0, %lo(kinzan_light)($at)
.L801B0388:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x37
    bne $v0, $zero, .L801B03B4
     nop
    lui $v0, %hi(kinzan_light)
    lhu $v0, %lo(kinzan_light)($v0)
    nop
    addiu $v0, $v0, -0x4
    lui $at, %hi(kinzan_light)
    sh $v0, %lo(kinzan_light)($at)
.L801B03B4:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x26
    beq $v0, $zero, .L801B0548
     nop
    addu $s5, $zero, $zero
    lui $s6, %hi(kinzan_attacker_place)
    addiu $s6, $s6, %lo(kinzan_attacker_place)
    lui $s4, 0x51EB
    ori $s4, $s4, 0x851F
.L801B03DC:
    lui $a0, %hi(DrawKinzanPiece)
    addiu $a0, $a0, %lo(DrawKinzanPiece)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x0($s6)
    addu $s2, $v0, $v1
    sh $a0, 0x4($s2)
    lhu $v0, 0x2($s6)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x4($s6)
    jal func_80042DA8
     sh $v0, 0x8($s2)
    bgez $v0, .L801B0428
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0428:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    jal func_80042DA8
     subu $s0, $v0, $s0
    addu $s1, $v0, $zero
    mult $s1, $s4
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    sra $v0, $s1, 31
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    jal rsin
     subu $s1, $s1, $v0
    sll $s1, $s1, 16
    sra $s1, $s1, 16
    mult $v0, $s1
    addu $a0, $s0, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal rcos
     sh $v0, 0xC($s2)
    mult $v0, $s1
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x10($s2)
    mult $v0, $s4
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v1, $zero, -0xC8
    subu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0xE($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B04FC
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B04FC:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0x16($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0520
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B0520:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x14($s2)
    addiu $v0, $s5, 0x1
    addu $s5, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L801B03DC
     nop
.L801B0548:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x3C
    bne $v1, $v0, .L801B0564
     nop
    lh $a0, 0x18($s3)
    jal ShowTargetHit
     nop
.L801B0564:
    lhu $v0, 0x2($s3)
    ori $v1, $zero, 0x46
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0588
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0588:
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

# @routine m_kinzan 801B0678 StartKinzanTargets
# WHAT IT DOES: Starts the attack.
# HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, starts one attack for each target with four frames between
#      them, and plays the sound.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartKinzanTargets, "ax", @progbits
.globl StartKinzanTargets
StartKinzanTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(KinzanPacketBufferTask)
    addiu $a0, $a0, %lo(KinzanPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(kinzan_textures)
    addiu $a0, $a0, %lo(kinzan_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartKinzanOnTarget)
    addiu $a3, $a3, %lo(StartKinzanOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x11E
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
