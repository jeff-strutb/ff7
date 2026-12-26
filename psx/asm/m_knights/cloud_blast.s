# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_knights 801B6F9C RunKnight3Cloud
# WHAT IT DOES: Runs a small cloud that flies from the staff.
# HOW: Plays its pictures once while it moves on by the same step in each frame.
# Entry: nothing; the running task holds the cloud. Exit: the packet pointer moves on.
.section .text.RunKnight3Cloud, "ax", @progbits
.globl RunKnight3Cloud
RunKnight3Cloud:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x1000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal SetKnightsSpriteMatrix
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801EC9E0)
    addiu $v1, $v1, %lo(D_801EC9E0)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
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
    bne $v1, $zero, .L801B707C
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801C8DEC)
    lbu $v1, %lo(D_801C8DEC)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B704C
     addiu $v0, $zero, -0x1
    j .L801B707C
     sh $v0, 0x0($s0)
.L801B704C:
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x6($s0)
    sh $v1, 0x8($s0)
.L801B707C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_knights 801B7090 RunKnight3Explosion
# WHAT IT DOES: Runs a burst: a model that grows and turns.
# HOW: Grows to twice its size within twenty frames and turns about its own axis. In the last ten frames it is half clear and fades
#      to black.
# Entry: nothing; the running task holds the place and the turn. Exit: the packet pointer moves on.
.section .text.RunKnight3Explosion, "ax", @progbits
.globl RunKnight3Explosion
RunKnight3Explosion:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B70E0
     ori $v0, $zero, 0x80
    lui $at, %hi(D_801EC9E8)
    sw $v0, %lo(D_801EC9E8)($at)
    lui $at, %hi(D_801EC9EE)
    sh $zero, %lo(D_801EC9EE)($at)
    j .L801B713C
     lui $v1, 0x6666
.L801B70E0:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B7130
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    lui $a0, %hi(D_801EC9E8)
    addiu $a0, $a0, %lo(D_801EC9E8)
    lw $v0, 0x0($a0)
    sra $v1, $v1, 31
    ori $v0, $v0, 0x8
    sw $v0, 0x0($a0)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    lui $at, %hi(D_801EC9EE)
    sh $v0, %lo(D_801EC9EE)($at)
    j .L801B713C
     lui $v1, 0x6666
.L801B7130:
    addiu $v0, $zero, -0x1
    j .L801B7298
     sh $v0, 0x0($s0)
.L801B713C:
    lh $v0, 0x2($s0)
    ori $v1, $v1, 0x6667
    sll $v0, $v0, 12
    mult $v0, $v1
    ori $a1, $zero, 0x3FF
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 3
    jal EaseKnightsShare
     subu $a0, $a0, $v0
    addiu $a0, $s0, 0xC
    sll $v0, $v0, 13
    lui $v1, %hi(burst_work)
    lw $v1, %lo(burst_work)($v1)
    sra $v0, $v0, 12
    addiu $a1, $v1, 0x18
    sw $v0, 0x10($v1)
    sw $v0, 0xC($v1)
    jal RotMatrixYXZ
     sw $v0, 0x8($v1)
    lui $a0, %hi(burst_work)
    lw $a0, %lo(burst_work)($a0)
    nop
    sh $zero, 0x0($a0)
    lh $v0, 0x2($s0)
    addiu $a1, $a0, 0x38
    sh $zero, 0x4($a0)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     sh $v0, 0x2($a0)
    lui $a1, %hi(burst_work)
    lw $a1, %lo(burst_work)($a1)
    nop
    addiu $a0, $a1, 0x18
    addiu $a1, $a1, 0x38
    jal MulMatrix0
     addu $a2, $a1, $zero
    lui $v0, %hi(burst_work)
    lw $v0, %lo(burst_work)($v0)
    lh $v1, 0x4($s0)
    lui $a0, %hi(knights_view)
    addiu $a0, $a0, %lo(knights_view)
    sw $v1, 0x4C($v0)
    lh $v1, 0x6($s0)
    addiu $a1, $v0, 0x38
    sw $v1, 0x50($v0)
    lh $v1, 0x8($s0)
    addu $a2, $a1, $zero
    jal CompMatrix
     sw $v1, 0x54($v0)
    lui $a1, %hi(burst_work)
    lw $a1, %lo(burst_work)($a1)
    nop
    addiu $a0, $a1, 0x38
    jal ScaleMatrix
     addiu $a1, $a1, 0x8
    lui $a0, %hi(burst_work)
    lw $a0, %lo(burst_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x38
    lui $a0, %hi(burst_work)
    lw $a0, %lo(burst_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x38
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(knight3_burst_request)
    addiu $a0, $a0, %lo(knight3_burst_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B7298
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B7298:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_knights 801B72AC RunKnight3CloudRing
# WHAT IT DOES: Runs a ring of sixteen sprites that widens round the middle of the summon.
# HOW: The ring gets 5000 wide on each side. Each sprite is put four times as far from the ring's middle along the camera's own z
#      as it is, and is left out when that is not in front of the camera.
# Entry: nothing; the running task holds the ring's turn. Exit: the packet pointer moves on.
.section .text.RunKnight3CloudRing, "ax", @progbits
.globl RunKnight3CloudRing
RunKnight3CloudRing:
    addiu $sp, $sp, -0x28
    lui $a0, 0x8888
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
    addu $s3, $v0, $v1
    lh $v0, 0x2($s3)
    ori $a0, $a0, 0x8889
    sll $v0, $v0, 12
    mult $v0, $a0
    ori $a1, $zero, 0x3FF
    addu $s1, $zero, $zero
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 3
    sra $v0, $v0, 31
    jal EaseKnightsShare
     subu $a0, $a0, $v0
    addiu $a0, $s3, 0xC
    lui $a1, %hi(cloud_ring_work)
    lw $a1, %lo(cloud_ring_work)($a1)
    lhu $v1, 0x2($s3)
    addiu $a1, $a1, 0x18
    lui $at, %hi(D_801ECA00)
    sh $v1, %lo(D_801ECA00)($at)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    jal RotMatrixYXZ
     sra $s2, $v1, 12
    sll $s0, $s1, 8
.L801B7354:
    jal rsin
     addu $a0, $s0, $zero
    mult $s2, $v0
    lui $v1, %hi(cloud_ring_work)
    lw $v1, %lo(cloud_ring_work)($v1)
    addu $a0, $s0, $zero
    sh $zero, 0x2($v1)
    mflo $v0
    sra $v0, $v0, 12
    jal rcos
     sh $v0, 0x0($v1)
    mult $s2, $v0
    lui $a1, %hi(cloud_ring_work)
    lw $a1, %lo(cloud_ring_work)($a1)
    nop
    addiu $a0, $a1, 0x18
    addu $a2, $a1, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal ApplyMatrixSV
     sh $v0, 0x4($a1)
    ori $a1, $zero, 0x2000
    lui $a0, %hi(cloud_ring_work)
    lw $a0, %lo(cloud_ring_work)($a0)
    jal SetKnightsSpriteMatrix
     addu $a2, $zero, $zero
    addu $a0, $v0, $zero
    lw $v1, 0x1C($a0)
    lui $a1, %hi(D_801EE9C8)
    lw $a1, %lo(D_801EE9C8)($a1)
    nop
    subu $v0, $v1, $a1
    sll $v0, $v0, 14
    sra $v0, $v0, 12
    addu $v0, $v0, $a1
    sw $v0, 0x1C($a0)
    lw $v0, 0x1C($a0)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0x7FFF
    beq $v0, $zero, .L801B7430
     addiu $s1, $s1, 0x1
    jal SetTransMatrix
     nop
    lui $a0, %hi(cloud_ring_request)
    addiu $a0, $a0, %lo(cloud_ring_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B7430:
    slti $v0, $s1, 0x10
    bne $v0, $zero, .L801B7354
     sll $s0, $s1, 8
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B7478
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B7478
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B7478:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_knights 801B7498 RunKnight3Attack
# WHAT IT DOES: Runs the third knight's magic.
# HOW: In its first five frames it sends five clouds each from the end of the staff towards the camera, on ways that differ a
#      little. From frame 15 on a burst starts every third frame, four in all, at places from a list, and a ring starts in frames
#      15, 20 and 25. The hit is told in frame 20.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.RunKnight3Attack, "ax", @progbits
.globl RunKnight3Attack
RunKnight3Attack:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B7850
     addu $s2, $v0, $v1
    lhu $v0, 0x2($s2)
    nop
    sltiu $v0, $v0, 0x5
    beq $v0, $zero, .L801B76CC
     nop
    lui $a0, %hi(knights_view)
    addiu $a0, $a0, %lo(knights_view)
    lui $a2, %hi(staff_cloud_work)
    lw $a2, %lo(staff_cloud_work)($a2)
    lui $a1, %hi(D_801ED85C)
    addiu $a1, $a1, %lo(D_801ED85C)
    jal MakeMatrixRelative
     addiu $a2, $a2, 0x18
    lui $a1, %hi(staff_cloud_work)
    lw $a1, %lo(staff_cloud_work)($a1)
    nop
    addiu $a0, $a1, 0x18
    sh $zero, 0x2($a1)
    sh $zero, 0x0($a1)
    lui $v0, %hi(D_801EDCB0)
    lhu $v0, %lo(D_801EDCB0)($v0)
    addu $a2, $a1, $zero
    jal ApplyMatrixSV
     sh $v0, 0x4($a1)
    lui $a2, %hi(staff_cloud_work)
    lw $a2, %lo(staff_cloud_work)($a2)
    nop
    lhu $v0, 0x0($a2)
    lhu $a0, 0x2C($a2)
    lhu $v1, 0x2($a2)
    lhu $a1, 0x30($a2)
    addu $v0, $v0, $a0
    sh $v0, 0x0($a2)
    lhu $v0, 0x4($a2)
    addu $v1, $v1, $a1
    sh $v1, 0x2($a2)
    lhu $v1, 0x34($a2)
    lh $a0, 0x0($a2)
    addu $v0, $v0, $v1
    sh $v0, 0x4($a2)
    subu $v0, $zero, $a0
    bgez $v0, .L801B7580
     nop
    addiu $v0, $v0, 0xF
.L801B7580:
    lh $v1, 0x2($a2)
    sra $v0, $v0, 4
    sh $v0, 0x8($a2)
    subu $v0, $zero, $v1
    bgez $v0, .L801B759C
     nop
    addiu $v0, $v0, 0xF
.L801B759C:
    lh $v1, 0x4($a2)
    sra $v0, $v0, 4
    sh $v0, 0xA($a2)
    subu $v0, $zero, $v1
    bgez $v0, .L801B75B8
     addu $s1, $zero, $zero
    addiu $v0, $v0, 0xF
.L801B75B8:
    sra $v0, $v0, 4
    sh $v0, 0xC($a2)
.L801B75C0:
    lui $a0, %hi(RunKnight3Cloud)
    addiu $a0, $a0, %lo(RunKnight3Cloud)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $a0, %hi(staff_cloud_work)
    lw $a0, %lo(staff_cloud_work)($a0)
    addu $s0, $v0, $v1
    lwl $v0, 0x3($a0)
    lwr $v0, 0x0($a0)
    lwl $v1, 0x7($a0)
    lwr $v1, 0x4($a0)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    lui $a0, %hi(staff_cloud_work)
    lw $a0, %lo(staff_cloud_work)($a0)
    bgez $v1, .L801B762C
     sra $v0, $v0, 6
    addiu $v0, $v1, 0x3F
    sra $v0, $v0, 6
.L801B762C:
    sll $v0, $v0, 6
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x20
    jal func_80042DA8
     sh $v0, 0x10($a0)
    addu $v1, $v0, $zero
    lui $a0, %hi(staff_cloud_work)
    lw $a0, %lo(staff_cloud_work)($a0)
    bgez $v1, .L801B765C
     sra $v0, $v0, 6
    addiu $v0, $v1, 0x3F
    sra $v0, $v0, 6
.L801B765C:
    sll $v0, $v0, 6
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x20
    jal func_80042DA8
     sh $v0, 0x12($a0)
    addu $v1, $v0, $zero
    lui $a2, %hi(staff_cloud_work)
    lw $a2, %lo(staff_cloud_work)($a2)
    bgez $v1, .L801B7688
     addiu $a0, $a2, 0x10
    addiu $v0, $v1, 0x3F
.L801B7688:
    addiu $a1, $a2, 0x18
    sra $v0, $v0, 6
    sll $v0, $v0, 6
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x20
    jal RotMatrixYXZ
     sh $v0, 0x14($a2)
    addiu $a2, $s0, 0xC
    lui $a1, %hi(staff_cloud_work)
    lw $a1, %lo(staff_cloud_work)($a1)
    addiu $s1, $s1, 0x1
    addiu $a0, $a1, 0x18
    jal ApplyMatrixSV
     addiu $a1, $a1, 0x8
    slti $v0, $s1, 0x5
    bne $v0, $zero, .L801B75C0
     nop
.L801B76CC:
    lhu $v1, 0x2($s2)
    nop
    addiu $v0, $v1, -0xF
    sltiu $v0, $v0, 0xC
    beq $v0, $zero, .L801B779C
     lui $v0, 0x5555
    ori $v0, $v0, 0x5556
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    addiu $v1, $v1, -0xF
    mult $v1, $v0
    sra $a0, $v1, 31
    mfhi $v0
    subu $a0, $v0, $a0
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    bne $v1, $v0, .L801B779C
     addu $s1, $a0, $zero
    lui $a0, %hi(RunKnight3Explosion)
    addiu $a0, $a0, %lo(RunKnight3Explosion)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $a1, %hi(effect_tasks)
    addiu $a1, $a1, %lo(effect_tasks)
    sll $v1, $s1, 3
    lui $at, %hi(burst_places)
    addiu $at, $at, %lo(burst_places)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    addu $s0, $v0, $a1
    sh $a0, 0x4($s0)
    lui $at, %hi(D_801ECA0A)
    addiu $at, $at, %lo(D_801ECA0A)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x6($s0)
    lui $at, %hi(D_801ECA0C)
    addiu $at, $at, %lo(D_801ECA0C)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    jal func_80042DA8
     sh $v0, 0x8($s0)
    andi $v0, $v0, 0xFFF
    jal func_80042DA8
     sh $v0, 0xC($s0)
    andi $v0, $v0, 0xFFF
    jal func_80042DA8
     sh $v0, 0xE($s0)
    andi $v0, $v0, 0xFFF
    sh $v0, 0x10($s0)
.L801B779C:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0xF
    beq $v1, $v0, .L801B77BC
     ori $v0, $zero, 0x14
    beq $v1, $v0, .L801B77BC
     ori $v0, $zero, 0x19
    bne $v1, $v0, .L801B781C
     ori $v0, $zero, 0x14
.L801B77BC:
    lui $a0, %hi(RunKnight3CloudRing)
    addiu $a0, $a0, %lo(RunKnight3CloudRing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    ori $v0, $zero, 0x200
    sh $v0, 0xC($s0)
    ori $v0, $zero, 0x400
    jal func_80042DA8
     sh $v0, 0xE($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B7804
     sra $v0, $v0, 9
    addiu $v0, $v1, 0x1FF
    sra $v0, $v0, 9
.L801B7804:
    sll $v0, $v0, 9
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x100
    sh $v0, 0x10($s0)
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x14
.L801B781C:
    bne $v1, $v0, .L801B782C
     nop
    jal ShowKnightDamage
     nop
.L801B782C:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x19
    bne $v1, $v0, .L801B7840
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B7840:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B7850:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801B786C RunKnight3
# WHAT IT DOES: Moves the third knight: it comes near, casts its magic, and goes off along a circle.
# HOW: It is placed in front of the camera, not in the summon's space. For 15 frames it grows and gets its colours, for 28 it
#      stands, and for 25 it leaves and fades. The magic starts in frame 26.
# Entry: nothing; the running task holds the knight. Exit: the knight's place, turn, size and bones.
.section .text.RunKnight3, "ax", @progbits
.globl RunKnight3
RunKnight3:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    lw $s1, 0x14($s2)
    beq $v0, $zero, .L801B78B8
     addu $a0, $s1, $zero
    jal DrawKnight
     addu $a0, $s1, $zero
    j .L801B78EC
     nop
.L801B78B8:
    lui $a2, %hi(knight3_trail_a)
    addiu $a2, $a2, %lo(knight3_trail_a)
    jal StartKnightTrail
     ori $a1, $zero, 0x44
    addu $a0, $s1, $zero
    lui $a2, %hi(knight3_trail_b)
    addiu $a2, $a2, %lo(knight3_trail_b)
    jal StartKnightTrail
     ori $a1, $zero, 0x44
    lhu $v0, 0x0($s1)
    nop
    ori $v0, $v0, 0x1
    sh $v0, 0x0($s1)
.L801B78EC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B7C0C
     nop
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x1A
    bne $v1, $v0, .L801B7920
     nop
    lui $a0, %hi(RunKnight3Attack)
    addiu $a0, $a0, %lo(RunKnight3Attack)
    jal StartEffectTask
     nop
.L801B7920:
    lh $a0, 0x2($s2)
    nop
    slti $v0, $a0, 0xF
    beq $v0, $zero, .L801B79DC
     nop
    bne $a0, $zero, .L801B7960
     lui $v1, 0x8888
    ori $v0, $zero, 0x1
    sh $v0, 0xBA8($s1)
    addiu $v0, $zero, -0x1F4
    sh $v0, 0x26($s1)
    ori $v0, $zero, 0x3A98
    sh $v0, 0x28($s1)
    addiu $v0, $zero, -0x300
    sh $zero, 0x24($s1)
    sh $v0, 0xA6A($s1)
.L801B7960:
    ori $v1, $v1, 0x8889
    sll $v0, $a0, 12
    mult $v0, $v1
    ori $a1, $zero, 0x1FF
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 3
    sra $v0, $v0, 31
    jal EaseKnightsShare
     subu $a0, $a0, $v0
    addu $s0, $v0, $zero
    sll $v0, $s0, 5
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 4
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x1F40
    lui $at, %hi(knight3_distance)
    sw $v0, %lo(knight3_distance)($at)
    sll $v0, $s0, 7
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x300
    lui $at, %hi(knight3_angle)
    sw $v0, %lo(knight3_angle)($at)
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $s0
    sh $s0, 0xBA6($s1)
    j .L801B7B20
     sh $v0, 0xBAA($s1)
.L801B79DC:
    addiu $a0, $a0, -0xF
    slti $v0, $a0, 0x1C
    beq $v0, $zero, .L801B7A20
     nop
    bne $a0, $zero, .L801B7A04
     ori $v0, $zero, 0x380
    ori $v0, $zero, 0x1000
    sh $v0, 0xBA6($s1)
    sh $zero, 0xBAA($s1)
    ori $v0, $zero, 0x380
.L801B7A04:
    lui $at, %hi(knight3_angle)
    sw $v0, %lo(knight3_angle)($at)
    ori $v0, $zero, 0x1770
    lui $at, %hi(knight3_distance)
    sw $v0, %lo(knight3_distance)($at)
    j .L801B7B20
     nop
.L801B7A20:
    addiu $a0, $a0, -0x1C
    slti $v0, $a0, 0x19
    beq $v0, $zero, .L801B7B14
     nop
    bne $a0, $zero, .L801B7A6C
     addiu $a1, $zero, -0x3C0
    lhu $v0, 0x2C($s1)
    ori $v1, $zero, 0x2
    sh $v1, 0xBA8($s1)
    lhu $v1, 0x2E($s1)
    subu $v0, $zero, $v0
    sh $v0, 0x24($s1)
    addiu $v0, $zero, -0x1F4
    subu $v0, $v0, $v1
    lhu $v1, 0x30($s1)
    sh $v0, 0x26($s1)
    ori $v0, $zero, 0x3A98
    subu $v0, $v0, $v1
    sh $v0, 0x28($s1)
.L801B7A6C:
    lui $v0, 0x51EB
    ori $v0, $v0, 0x851F
    sll $v1, $a0, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $s0, $v0, $v1
    jal EaseKnightsShare
     addu $a0, $s0, $zero
    addu $v1, $v0, $zero
    addu $a0, $s0, $zero
    addiu $a1, $zero, -0x4FF
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 7
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x380
    lui $at, %hi(knight3_angle)
    sw $v0, %lo(knight3_angle)($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x1770
    lui $at, %hi(knight3_distance)
    sw $v0, %lo(knight3_distance)($at)
    sll $v0, $v1, 10
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x400
    jal EaseKnightsShare
     sh $v0, 0xA6A($s1)
    addu $v1, $v0, $zero
    sll $v0, $v1, 12
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x1000
    sh $v0, 0xBA6($s1)
    j .L801B7B20
     sh $v1, 0xBAA($s1)
.L801B7B14:
    addiu $v0, $zero, -0x1
    j .L801B7C0C
     sh $v0, 0x0($s2)
.L801B7B20:
    lui $a0, %hi(knight3_work)
    lw $a0, %lo(knight3_work)($a0)
    addiu $v0, $zero, -0x380
    addiu $a1, $a0, 0x8
    sh $v0, 0x0($a0)
    ori $v0, $zero, 0x400
    sh $v0, 0x2($a0)
    addiu $v0, $zero, -0x400
    jal RotMatrixYXZ
     sh $v0, 0x4($a0)
    lui $a0, %hi(knight3_angle)
    lw $a0, %lo(knight3_angle)($a0)
    jal rcos
     nop
    lui $v1, %hi(knight3_distance)
    lw $v1, %lo(knight3_distance)($v1)
    nop
    mult $v0, $v1
    lui $a0, %hi(knight3_angle)
    lw $a0, %lo(knight3_angle)($a0)
    lui $v1, %hi(knight3_work)
    lw $v1, %lo(knight3_work)($v1)
    mflo $v0
    sra $v0, $v0, 12
    jal rsin
     sh $v0, 0x0($v1)
    lui $v1, %hi(knight3_distance)
    lw $v1, %lo(knight3_distance)($v1)
    nop
    mult $v0, $v1
    lui $a1, %hi(knight3_work)
    lw $a1, %lo(knight3_work)($a1)
    nop
    addiu $a0, $a1, 0x8
    addu $a2, $a1, $zero
    sh $zero, 0x4($a1)
    mflo $v0
    sra $v0, $v0, 12
    jal ApplyMatrixSV
     sh $v0, 0x2($a1)
    lui $v1, %hi(knight3_work)
    lw $v1, %lo(knight3_work)($v1)
    nop
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x2C($s1)
    lhu $v0, 0x2($v1)
    nop
    addiu $v0, $v0, -0x1F4
    sh $v0, 0x2E($s1)
    lhu $v0, 0x4($v1)
    addu $a0, $s1, $zero
    addiu $v0, $v0, 0x3A98
    jal AdvanceKnight
     sh $v0, 0x30($a0)
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B7C0C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
