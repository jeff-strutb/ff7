# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_missile 801B0148 DrawMisairuMissile
# WHAT IT DOES: Draws the missile on its flight and moves it on.
# HOW: A model, a flame 100 behind its middle, and from frame 6 on a trail of twelve sprites, longer in every second frame. Ten points of light show
#      at random places round the flame. In the first six frames it goes a quarter of its step and sinks by the speed in stepD, which
#      gets smaller; then it goes the whole step and rises by 10 a frame. It ends after 20 frames.
# Entry: nothing; the running task holds place, step, the turn in valueC and that speed. Exit: the packet pointer moves on.
.section .text.DrawMisairuMissile, "ax", @progbits
.globl DrawMisairuMissile
DrawMisairuMissile:
    addiu $sp, $sp, -0x90
    sw $s1, 0x7C($sp)
    addiu $s1, $sp, 0x50
    addu $a0, $s1, $zero
    addiu $a1, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    addiu $v0, $zero, -0x400
    sh $v0, 0x50($sp)
    sh $v0, 0x52($sp)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x88($sp)
    sw $s3, 0x84($sp)
    sw $s2, 0x80($sp)
    sw $s0, 0x78($sp)
    sh $zero, 0x54($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s2, $v1, $v0
    lh $a0, 0x14($s2)
    jal RotMatrixY
     addiu $a1, $sp, 0x10
    lui $a1, %hi(misairu_missile_scale)
    addiu $a1, $a1, %lo(misairu_missile_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s2)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s2)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s2)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(misairu_missile_request)
    addiu $a0, $a0, %lo(misairu_missile_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(misairu_packet_pointer)
    lw $a3, %lo(misairu_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s1, $zero
    lhu $v1, 0x14($s2)
    addiu $a1, $sp, 0x10
    lui $at, %hi(misairu_packet_pointer)
    sw $v0, %lo(misairu_packet_pointer)($at)
    addiu $v0, $zero, -0x64
    sh $zero, 0x54($sp)
    sh $zero, 0x50($sp)
    sh $zero, 0x5A($sp)
    sh $zero, 0x58($sp)
    sh $v0, 0x5C($sp)
    jal RotMatrixYXZ
     sh $v1, 0x52($sp)
    lh $v0, 0x4($s2)
    nop
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s2)
    nop
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s2)
    addiu $a0, $sp, 0x10
    jal SetRotMatrix
     sw $v0, 0x2C($sp)
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addiu $s0, $sp, 0x58
    addu $a0, $s0, $zero
    addu $a1, $s0, $zero
    jal RotTransSV
     addiu $a2, $sp, 0x70
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x2000
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lh $v0, 0x2($s2)
    lui $v1, %hi(misairu_flame_frames)
    lw $v1, %lo(misairu_flame_frames)($v1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B02D0
     nop
    break 7
.L801B02D0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B02E8
     lui $at, 0x8000
    bne $v0, $at, .L801B02E8
     nop
    break 6
.L801B02E8:
    mfhi $v1
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(misairu_packet_pointer)
    lw $a3, %lo(misairu_packet_pointer)($a3)
    lui $v0, %hi(D_801C99D4)
    addiu $v0, $v0, %lo(D_801C99D4)
    addiu $a0, $v0, -0x8
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v1, 0x0($v0)
    lh $v1, 0x2($s2)
    lui $at, %hi(misairu_packet_pointer)
    sw $v0, %lo(misairu_packet_pointer)($at)
    slti $v1, $v1, 0x6
    bne $v1, $zero, .L801B047C
     nop
    lhu $v0, 0x58($sp)
    lhu $v1, 0x5A($sp)
    lhu $a0, 0x5C($sp)
    sh $v0, 0x60($sp)
    sh $v1, 0x62($sp)
    sh $a0, 0x64($sp)
    lh $a0, 0x14($s2)
    jal rsin
     addu $s1, $zero, $zero
    lhu $v1, 0x2($s2)
    subu $v0, $zero, $v0
    sll $v1, $v1, 16
    sra $a0, $v1, 16
    srl $v1, $v1, 31
    addu $v1, $a0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $a0, $a0, $v1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    addiu $v1, $v1, 0x50
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x68($sp)
    lh $a0, 0x14($s2)
    jal rcos
     nop
    lhu $v1, 0x2($s2)
    subu $v0, $zero, $v0
    sll $v1, $v1, 16
    sra $a0, $v1, 16
    srl $v1, $v1, 31
    addu $v1, $a0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $a0, $a0, $v1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    addiu $v1, $v1, 0x50
    mult $v0, $v1
    lui $s0, %hi(D_801C99E0)
    addiu $s0, $s0, %lo(D_801C99E0)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x6C($sp)
.L801B0400:
    addiu $a0, $sp, 0x60
    ori $a1, $zero, 0x2000
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    sll $v0, $s1, 16
    lui $a3, %hi(misairu_packet_pointer)
    lw $a3, %lo(misairu_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sra $v0, $v0, 17
    sh $v0, 0x0($s0)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    addiu $v1, $s1, 0x1
    addu $s1, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0xC
    lui $at, %hi(misairu_packet_pointer)
    sw $v0, %lo(misairu_packet_pointer)($at)
    lhu $v0, 0x60($sp)
    lhu $a1, 0x68($sp)
    lhu $a0, 0x64($sp)
    lhu $a2, 0x6C($sp)
    addu $v0, $v0, $a1
    addu $a0, $a0, $a2
    sh $v0, 0x60($sp)
    bne $v1, $zero, .L801B0400
     sh $a0, 0x64($sp)
.L801B047C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B06E4
     nop
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $s1, $zero, $zero
    lui $s3, 0x51EB
    ori $s3, $s3, 0x851F
.L801B04B4:
    jal func_80042BE0
     nop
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
    lhu $a0, 0x58($sp)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0xC8
    jal func_80042BE0
     sh $a0, 0x60($sp)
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
    lhu $a0, 0x5A($sp)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0xC8
    jal func_80042BE0
     sh $a0, 0x62($sp)
    mult $v0, $s3
    lui $s0, %hi(misairu_packet_pointer)
    lw $s0, %lo(misairu_packet_pointer)($s0)
    sra $v1, $v0, 31
    addu $a0, $s0, $zero
    mfhi $a1
    sra $a1, $a1, 7
    subu $a1, $a1, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    sll $v1, $v1, 4
    lhu $a1, 0x5C($sp)
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0xC8
    jal SetTile1
     sh $a1, 0x64($sp)
    addiu $a0, $sp, 0x60
    addiu $a1, $s0, 0x8
    addiu $a2, $sp, 0x74
    addiu $a3, $sp, 0x70
    ori $v0, $zero, 0x6A
    jal RotTransPers
     sb $v0, 0x7($s0)
    addu $a0, $v0, $zero
    blez $a0, .L801B05F8
     addiu $v0, $s1, 0x1
    addu $a1, $s0, $zero
    ori $v0, $zero, 0x80
    sb $v0, 0x4($s0)
    ori $v0, $zero, 0x40
    sb $v0, 0x5($s0)
    ori $v0, $zero, 0x20
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    sb $v0, 0x6($s0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s0, 0xC
    lui $at, %hi(misairu_packet_pointer)
    sw $v0, %lo(misairu_packet_pointer)($at)
    addiu $v0, $s1, 0x1
.L801B05F8:
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B04B4
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x6
    beq $v0, $zero, .L801B068C
     nop
    lhu $a0, 0xC($s2)
    lhu $v0, 0x4($s2)
    lhu $v1, 0xE($s2)
    sll $a0, $a0, 16
    sra $a0, $a0, 18
    addu $v0, $v0, $a0
    sll $v1, $v1, 16
    sra $v1, $v1, 18
    sh $v0, 0x4($s2)
    lhu $v0, 0x1A($s2)
    lhu $a0, 0x10($s2)
    addu $v1, $v1, $v0
    sll $a0, $a0, 16
    lhu $v0, 0x6($s2)
    sra $a0, $a0, 18
    addu $v0, $v0, $v1
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s2)
    lh $v1, 0x2($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x8($s2)
    lhu $v0, 0x1A($s2)
    slti $v1, $v1, 0x6
    addiu $v0, $v0, -0x5
    bne $v1, $zero, .L801B06C0
     sh $v0, 0x1A($s2)
.L801B068C:
    lhu $v0, 0x4($s2)
    lhu $a0, 0xC($s2)
    lhu $v1, 0x6($s2)
    lhu $a1, 0x10($s2)
    addu $v0, $v0, $a0
    lhu $a0, 0xE($s2)
    addiu $v1, $v1, -0xA
    sh $v0, 0x4($s2)
    lhu $v0, 0x8($s2)
    addu $v1, $v1, $a0
    addu $v0, $v0, $a1
    sh $v1, 0x6($s2)
    sh $v0, 0x8($s2)
.L801B06C0:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x14
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B06E4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B06E4:
    lw $ra, 0x88($sp)
    lw $s3, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_missile 801B0704 RunMisairu
# WHAT IT DOES: Runs the attack at one target.
# HOW: Frame 0 starts the missile, frame 20 tells the battle of the hit, and frames 21 to 23 start two explosions each at random places round the
#      target. The task ends after 40 frames. It stands still while the battle is paused.
# Entry: nothing; the running task holds the attacker's place, the target's place (step) and the target's number. Exit: nothing.
.section .text.RunMisairu, "ax", @progbits
.globl RunMisairu
RunMisairu:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x60
    sw $s0, 0x48($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B09D0
     addu $s1, $v0, $s0
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B0838
     nop
    lui $a0, %hi(DrawMisairuMissile)
    addiu $a0, $a0, %lo(DrawMisairuMissile)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $s0, $v0, $s0
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s1)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s1)
    nop
    sh $v0, 0x8($s0)
    lh $v1, 0xC($s1)
    lh $a0, 0x4($s1)
    lh $v0, 0x10($s1)
    lh $a1, 0x8($s1)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    lui $a0, 0x8888
    sh $v0, 0x14($s0)
    lh $v1, 0xC($s1)
    lh $v0, 0x4($s1)
    ori $a0, $a0, 0x8889
    subu $v1, $v1, $v0
    mult $v1, $a0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    lh $v1, 0xE($s1)
    lh $v0, 0x6($s1)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0xE($s0)
    lh $v1, 0x10($s1)
    lh $v0, 0x8($s1)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    ori $v0, $zero, 0x32
    sh $v0, 0x1A($s0)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0x10($s0)
.L801B0838:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x14
    bne $v1, $v0, .L801B0854
     nop
    lh $a0, 0x1C($s1)
    jal ShowTargetHit
     nop
.L801B0854:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x15
    sltiu $v0, $v0, 0x3
    beq $v0, $zero, .L801B09AC
     nop
    addu $s3, $zero, $zero
    lui $s2, 0x1062
    ori $s2, $s2, 0x4DD3
.L801B0878:
    lui $a0, %hi(DrawMisairuBlast)
    addiu $a0, $a0, %lo(DrawMisairuBlast)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lh $a0, 0x1C($s1)
    addu $s0, $v0, $v1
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
    jal func_80042BE0
     nop
    mult $v0, $s2
    lhu $a1, 0x4($s0)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s0)
    mult $v0, $s2
    lhu $a1, 0x6($s0)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s0)
    mult $v0, $s2
    addiu $a1, $s3, 0x1
    addu $s3, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    lhu $a2, 0x8($s0)
    slti $a1, $a1, 0x2
    addiu $a2, $a2, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    bne $a1, $zero, .L801B0878
     sh $a2, 0x8($s0)
.L801B09AC:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B09D0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B09D0:
    lw $ra, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_missile 801B09F0 StartMisairuOnTarget
# WHAT IT DOES: Starts the missile at one target.
# HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.StartMisairuOnTarget, "ax", @progbits
.globl StartMisairuOnTarget
StartMisairuOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunMisairu)
    addiu $a0, $a0, %lo(RunMisairu)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    addu $a0, $s0, $zero
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(D_80151D14)
    addiu $at, $at, %lo(D_80151D14)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s1, $zero
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0xC
    sh $s1, 0x1C($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_missile 801B0AB0 StartMisairuTargets
# WHAT IT DOES: Starts the attack.
# HOW: Starts the task that gives out the packet buffers, loads the textures, has the battle start the attack at every target, and plays the
#      sound of the shot.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartMisairuTargets, "ax", @progbits
.globl StartMisairuTargets
StartMisairuTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(MisairuPacketBufferTask)
    addiu $a0, $a0, %lo(MisairuPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(misairu_textures)
    addiu $a0, $a0, %lo(misairu_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartMisairuOnTarget)
    addiu $a3, $a3, %lo(StartMisairuOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x82
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
