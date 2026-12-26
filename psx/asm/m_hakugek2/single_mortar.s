# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hakugek2 801B0878 DrawSingleMortarRing
# WHAT IT DOES: Draws one ring of the burst.
# HOW: Gets wider by 512 a frame, turns, rises, the highest one the fastest, and fades. Ends at 20.
# Entry: nothing; in the running task valueD is the width, valueC the angle. Exit: the packet pointer moves on.
.section .text.DrawSingleMortarRing, "ax", @progbits
.globl DrawSingleMortarRing
DrawSingleMortarRing:
    addiu $sp, $sp, -0x78
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x68($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x70($sp)
    sw $s1, 0x6C($sp)
    sh $zero, 0x14($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0x14($s1)
    addu $a1, $s0, $zero
    jal RotMatrixYXZ
     sh $v0, 0x12($sp)
    addu $a0, $s0, $zero
    ori $v0, $zero, 0x1000
    sw $v0, 0x5C($sp)
    lh $v0, 0x18($s1)
    addiu $a1, $sp, 0x58
    sw $v0, 0x60($sp)
    jal ScaleMatrix
     sw $v0, 0x58($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addu $a1, $s0, $zero
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x38
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x34($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $t0, %hi(D_801D294A)
    addiu $t0, $t0, %lo(D_801D294A)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v1, 0x2($s1)
    lui $a3, %hi(single_mortar_packet_pointer)
    lw $a3, %lo(single_mortar_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    jal DrawEffectModel
     sh $v0, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(single_mortar_packet_pointer)
    sw $v0, %lo(single_mortar_packet_pointer)($at)
    bne $v1, $zero, .L801B09C8
     nop
    lhu $v0, 0x18($s1)
    lhu $v1, 0x14($s1)
    lhu $a0, 0xE($s1)
    addiu $v1, $v1, 0x80
    sh $v1, 0x14($s1)
    lhu $v1, 0x6($s1)
    addiu $v0, $v0, 0x200
    sh $v0, 0x18($s1)
    lhu $v0, 0x2($s1)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x6($s1)
    ori $v1, $zero, 0x14
    bne $v0, $v1, .L801B09C8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B09C8:
    lw $ra, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_hakugek2 801B09E0 DrawSingleMortarBlast
# WHAT IT DOES: Draws the blast of a shell on the ground.
# HOW: Four models that grow and turn: a cloud, a ring that grows faster, a cover over the cloud and the flash of the impact. Cloud and ring get
#      darker by 6 a frame, the other two go to the far colour. Ends at 20.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawSingleMortarBlast, "ax", @progbits
.globl DrawSingleMortarBlast
DrawSingleMortarBlast:
    addiu $sp, $sp, -0x90
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s1, 0x6C($sp)
    addiu $s1, $sp, 0x18
    sw $ra, 0x8C($sp)
    sw $fp, 0x88($sp)
    sw $s7, 0x84($sp)
    sw $s6, 0x80($sp)
    sw $s5, 0x7C($sp)
    sw $s4, 0x78($sp)
    sw $s3, 0x74($sp)
    sw $s2, 0x70($sp)
    sw $s0, 0x68($sp)
    sh $zero, 0x14($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $fp, $v1, $v0
    lh $v0, 0x2($fp)
    addu $a1, $s1, $zero
    sll $v0, $v0, 6
    jal RotMatrixYXZ
     sh $v0, 0x12($sp)
    addu $a0, $s1, $zero
    addiu $s6, $sp, 0x58
    lh $v1, 0x2($fp)
    addu $a1, $s6, $zero
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x600
    sw $v0, 0x60($sp)
    sw $v0, 0x5C($sp)
    jal ScaleMatrix
     sw $v0, 0x58($sp)
    lui $s5, %hi(battle_camera_matrix)
    addiu $s5, $s5, %lo(battle_camera_matrix)
    addu $a0, $s5, $zero
    addu $a1, $s1, $zero
    lh $v0, 0x4($fp)
    addiu $s0, $sp, 0x38
    sw $zero, 0x30($sp)
    sw $v0, 0x2C($sp)
    lh $v0, 0x8($fp)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x34($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s2, %hi(D_801D2954)
    addiu $s2, $s2, %lo(D_801D2954)
    addiu $s4, $s2, -0x4
    addu $a0, $s4, $zero
    ori $a2, $zero, 0xC
    ori $s7, $zero, 0x28
    lui $v0, %hi(single_mortar_cloud_model)
    addiu $v0, $v0, %lo(single_mortar_cloud_model)
    lui $a3, %hi(single_mortar_packet_pointer)
    lw $a3, %lo(single_mortar_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $s3, $zero, 0x80
    sw $s7, 0x0($s2)
    sw $v0, -0x4($s2)
    lh $v1, 0x2($fp)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $v0, $s3, $v0
    lui $at, %hi(D_801D295A)
    sh $v0, %lo(D_801D295A)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addiu $a0, $sp, 0x10
    lui $at, %hi(single_mortar_packet_pointer)
    sw $v0, %lo(single_mortar_packet_pointer)($at)
    jal RotMatrixYXZ
     addu $a1, $s1, $zero
    addu $a0, $s1, $zero
    lh $v1, 0x2($fp)
    addu $a1, $s6, $zero
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    addiu $v0, $v0, 0x800
    sw $v0, 0x60($sp)
    sw $v0, 0x5C($sp)
    jal ScaleMatrix
     sw $v0, 0x58($sp)
    addu $a0, $s5, $zero
    lh $v0, 0x4($fp)
    addu $a1, $s1, $zero
    sw $zero, 0x30($sp)
    sw $v0, 0x2C($sp)
    lh $v0, 0x8($fp)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x34($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x10
    jal RotMatrixYXZ
     addu $a1, $s1, $zero
    addu $a0, $s4, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(single_mortar_packet_pointer)
    lw $a3, %lo(single_mortar_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(single_mortar_ring_model)
    addiu $v0, $v0, %lo(single_mortar_ring_model)
    sw $s7, 0x0($s2)
    sw $v0, -0x4($s2)
    lh $v1, 0x2($fp)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $s3, $s3, $v0
    lui $at, %hi(D_801D295A)
    sh $s3, %lo(D_801D295A)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s1, $zero
    lh $v1, 0x2($fp)
    addu $a1, $s6, $zero
    lui $at, %hi(single_mortar_packet_pointer)
    sw $v0, %lo(single_mortar_packet_pointer)($at)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x600
    sw $v0, 0x60($sp)
    sw $v0, 0x5C($sp)
    jal ScaleMatrix
     sw $v0, 0x58($sp)
    addu $a0, $s5, $zero
    lh $v0, 0x4($fp)
    addu $a1, $s1, $zero
    sw $zero, 0x30($sp)
    sw $v0, 0x2C($sp)
    lh $v0, 0x8($fp)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x34($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s4, $zero
    ori $a2, $zero, 0xC
    ori $s0, $zero, 0xA8
    lui $a3, %hi(single_mortar_packet_pointer)
    lw $a3, %lo(single_mortar_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(single_mortar_cover_model)
    addiu $v0, $v0, %lo(single_mortar_cover_model)
    sw $s0, 0x0($s2)
    sw $v0, -0x4($s2)
    lh $v1, 0x2($fp)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addiu $v0, $v0, 0xC00
    lui $at, %hi(D_801D295A)
    sh $v0, %lo(D_801D295A)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s4, $zero
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(single_mortar_flash_model)
    addiu $v0, $v0, %lo(single_mortar_flash_model)
    sw $s0, 0x0($s2)
    sw $v0, -0x4($s2)
    lh $v1, 0x2($fp)
    ori $a2, $zero, 0xC
    lui $at, %hi(single_mortar_packet_pointer)
    sw $a3, %lo(single_mortar_packet_pointer)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    lui $at, %hi(D_801D295A)
    sh $v0, %lo(D_801D295A)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(single_mortar_packet_pointer)
    sw $v0, %lo(single_mortar_packet_pointer)($at)
    bne $v1, $zero, .L801B0D30
     ori $v1, $zero, 0x14
    lhu $v0, 0x2($fp)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($fp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0D30
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($fp)
.L801B0D30:
    lw $ra, 0x8C($sp)
    lw $fp, 0x88($sp)
    lw $s7, 0x84($sp)
    lw $s6, 0x80($sp)
    lw $s5, 0x7C($sp)
    lw $s4, 0x78($sp)
    lw $s3, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_hakugek2 801B0D64 RunSingleMortar
# WHAT IT DOES: Runs the single mortar on one target frame by frame.
# HOW: Frame 0 shows the fire at the muzzle, a body part of the attacker. The shell itself is not seen. Frame 20 brings the burst at the target
#      with 24 fragments, a blast and five rings over each other, the lowest the widest. Frame 35 tells the battle of the hit; the task ends
#      at 45.
# Entry: nothing; the running task has the attacker's middle as place, the target's as step, and both actors. Exit: nothing.
.section .text.RunSingleMortar, "ax", @progbits
.globl RunSingleMortar
RunSingleMortar:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x58
    sw $s1, 0x44($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B107C
     addu $s2, $v0, $s1
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B0E34
     nop
    lh $v1, 0xC($s2)
    lh $a0, 0x4($s2)
    lh $v0, 0x10($s2)
    lh $a1, 0x8($s2)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    lui $a0, %hi(DrawSingleMortarMuzzle)
    addiu $a0, $a0, %lo(DrawSingleMortarMuzzle)
    jal StartEffectTask
     addu $s0, $v0, $zero
    sll $v0, $v0, 5
    lh $a0, 0x1E($s2)
    addu $s1, $v0, $s1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151917)
    addiu $at, $at, %lo(D_80151917)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    addiu $s0, $s0, 0x400
    addiu $v0, $zero, -0x200
    sh $zero, 0xC($s1)
    sh $s0, 0xE($s1)
    sh $v0, 0x10($s1)
.L801B0E34:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x14
    bne $v1, $v0, .L801B1044
     ori $v0, $zero, 0x23
    addu $s0, $zero, $zero
    lui $s3, 0x51EB
    ori $s3, $s3, 0x851F
.L801B0E50:
    lui $a0, %hi(DrawSingleMortarFragment)
    addiu $a0, $a0, %lo(DrawSingleMortarFragment)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $s4, %hi(effect_tasks)
    addiu $s4, $s4, %lo(effect_tasks)
    jal func_80042DA8
     addu $s1, $v0, $s4
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    lhu $a0, 0xC($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0xC8
    jal func_80042DA8
     sh $a0, 0x4($s1)
    mult $v0, $s3
    addiu $a0, $zero, -0x12C
    ori $a1, $zero, 0x32
    addiu $a2, $s1, 0xC
    lhu $t0, 0x10($s2)
    sra $v1, $v0, 31
    sh $zero, 0x6($s1)
    mfhi $a3
    sra $a3, $a3, 7
    subu $a3, $a3, $v1
    sll $v1, $a3, 1
    addu $v1, $v1, $a3
    sll $v1, $v1, 3
    addu $v1, $v1, $a3
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $t0, $t0, $v0
    addiu $t0, $t0, -0xC8
    jal RandomPointOnSphere
     sh $t0, 0x8($s1)
    jal func_80042DA8
     nop
    lui $v1, 0x38E3
    ori $v1, $v1, 0x8E39
    mult $v0, $v1
    addiu $a1, $s0, 0x1
    addu $s0, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x18
    mfhi $a0
    sra $a0, $a0, 1
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    bne $a1, $zero, .L801B0E50
     sh $v0, 0x16($s1)
    lui $a0, %hi(DrawSingleMortarBlast)
    addiu $a0, $a0, %lo(DrawSingleMortarBlast)
    jal StartEffectTask
     addu $s0, $zero, $zero
    sll $v0, $v0, 5
    addu $s1, $v0, $s4
    lhu $v0, 0xC($s2)
    sh $zero, 0x6($s1)
    sh $v0, 0x4($s1)
    lhu $v0, 0x10($s2)
    lui $s3, %hi(single_mortar_ring_widths)
    addiu $s3, $s3, %lo(single_mortar_ring_widths)
    sh $v0, 0x8($s1)
.L801B0F84:
    lui $a0, %hi(DrawSingleMortarRing)
    addiu $a0, $a0, %lo(DrawSingleMortarRing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    lhu $a0, 0xC($s2)
    sll $v1, $s0, 16
    sh $a0, 0x4($s1)
    lhu $v0, 0xE($s2)
    sra $v1, $v1, 16
    sh $v0, 0x6($s1)
    addiu $v0, $v1, -0x4
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $v0, $a0, 4
    sll $v1, $v1, 1
    lhu $a1, 0x10($s2)
    addu $v1, $v1, $s3
    sh $v0, 0x6($s1)
    sh $a1, 0x8($s1)
    lhu $v0, 0x0($v1)
    sll $a0, $a0, 1
    sh $a0, 0xE($s1)
    jal func_80042DA8
     sh $v0, 0x18($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1008
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B1008:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x14($s1)
    addiu $v0, $s0, 0x1
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x5
    bne $v0, $zero, .L801B0F84
     ori $a0, $zero, 0xFA
    lh $a1, 0x1C($s2)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x23
.L801B1044:
    bne $v1, $v0, .L801B1058
     nop
    lh $a0, 0x1C($s2)
    jal ShowTargetHit
     nop
.L801B1058:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x2D
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B107C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B107C:
    lw $ra, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop
