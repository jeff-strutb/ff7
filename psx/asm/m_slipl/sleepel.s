# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_slipl 801B0074 DrawSleepelSign
# WHAT IT DOES: Draws the sign of Sleepel and moves it.
# HOW: It goes round the target on a circle that gets narrower while the sign turns, rises and grows. In the first six frames it comes out of the
#      dark. In frame 38 the target is hit; from then on the sign rises twice as fast, grows faster and fades away. While the battle is paused it is
#      drawn but does not move.
# Entry: nothing; the running task is the sign. Exit: the packet pointer moves on.
.section .text.DrawSleepelSign, "ax", @progbits
.globl DrawSleepelSign
DrawSleepelSign:
    addiu $sp, $sp, -0x88
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    ori $v0, $zero, 0x800
    sh $v0, 0x10($sp)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s1, 0x7C($sp)
    addiu $s1, $sp, 0x28
    sw $ra, 0x84($sp)
    sw $s2, 0x80($sp)
    sw $s0, 0x78($sp)
    sll $v1, $v1, 5
    addu $s2, $v1, $v0
    lhu $v0, 0xC($s2)
    addu $a1, $s1, $zero
    sh $zero, 0x14($sp)
    addiu $v0, $v0, 0x400
    jal RotMatrixYXZ
     sh $v0, 0x12($sp)
    addiu $a0, $sp, 0x18
    addiu $s0, $sp, 0x48
    sh $zero, 0x18($sp)
    lhu $v0, 0xE($s2)
    addu $a1, $s0, $zero
    sh $zero, 0x1C($sp)
    jal RotMatrixYXZ
     sh $v0, 0x1A($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x20
    lhu $v0, 0x10($s2)
    addiu $a2, $sp, 0x3C
    sh $zero, 0x22($sp)
    sh $zero, 0x24($sp)
    jal ApplyMatrix
     sh $v0, 0x20($sp)
    lh $v0, 0x4($s2)
    lw $v1, 0x3C($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $v0, $v0, $v1
    sw $v0, 0x3C($sp)
    lh $v0, 0x6($s2)
    lw $v1, 0x40($sp)
    addu $a1, $s1, $zero
    addu $v0, $v0, $v1
    sw $v0, 0x40($sp)
    lh $v0, 0x8($s2)
    lw $v1, 0x44($sp)
    addu $a2, $s0, $zero
    addu $v0, $v0, $v1
    jal CompMatrix
     sw $v0, 0x44($sp)
    addu $a0, $s0, $zero
    lh $v0, 0x16($s2)
    addiu $a1, $sp, 0x68
    sw $v0, 0x70($sp)
    sw $v0, 0x6C($sp)
    jal ScaleMatrix
     sw $v0, 0x68($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s0, %hi(D_1F800000)
    lui $v0, %hi(sleepel_sign_model)
    addiu $v0, $v0, %lo(sleepel_sign_model)
    sw $v0, %lo(D_1F800000)($s0)
    ori $v0, $zero, 0x8
    ori $a1, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $a1, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $a0, 0x2($s2)
    nop
    slti $v0, $a0, 0x6
    beq $v0, $zero, .L801B01E8
     ori $v1, $zero, 0x6
    subu $v1, $v1, $a0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    j .L801B01FC
     addu $v0, $v0, $v1
.L801B01E8:
    slti $v0, $a0, 0x26
    bne $v0, $zero, .L801B0208
     addiu $v1, $a0, -0x26
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
.L801B01FC:
    subu $v0, $a1, $v0
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B0208:
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(sleepel_packet_pointer)
    lw $a3, %lo(sleepel_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s2)
    lui $at, %hi(sleepel_packet_pointer)
    sw $v0, %lo(sleepel_packet_pointer)($at)
    slti $v1, $v1, 0x37
    bne $v1, $zero, .L801B0244
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0244:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0340
     ori $v0, $zero, 0x26
    lh $v1, 0x2($s2)
    nop
    bne $v1, $v0, .L801B0274
     nop
    lh $a0, 0x1A($s2)
    jal ShowTargetHit
     nop
.L801B0274:
    lhu $v0, 0xC($s2)
    lh $v1, 0x2($s2)
    addiu $a0, $v0, -0x100
    slti $v0, $v1, 0x20
    bne $v0, $zero, .L801B02A8
     sh $a0, 0xC($s2)
    addiu $v1, $v1, -0x20
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    addu $v0, $a0, $v0
    sh $v0, 0xC($s2)
.L801B02A8:
    lhu $v0, 0xE($s2)
    lhu $v1, 0x10($s2)
    lhu $a0, 0x12($s2)
    addiu $v0, $v0, -0x100
    subu $v1, $v1, $a0
    sh $v1, 0x10($s2)
    sll $v1, $v1, 16
    bgtz $v1, .L801B02D0
     sh $v0, 0xE($s2)
    sh $zero, 0x10($s2)
.L801B02D0:
    lhu $a0, 0x6($s2)
    lhu $v1, 0x14($s2)
    lh $v0, 0x2($s2)
    subu $a0, $a0, $v1
    slti $v0, $v0, 0x26
    bne $v0, $zero, .L801B02FC
     sh $a0, 0x6($s2)
    lhu $v0, 0x14($s2)
    nop
    subu $v0, $a0, $v0
    sh $v0, 0x6($s2)
.L801B02FC:
    lhu $a0, 0x16($s2)
    lhu $v1, 0x18($s2)
    lh $v0, 0x2($s2)
    addu $a0, $a0, $v1
    slti $v0, $v0, 0x26
    bne $v0, $zero, .L801B0330
     sh $a0, 0x16($s2)
    lhu $v0, 0x18($s2)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    addu $v0, $a0, $v0
    sh $v0, 0x16($s2)
.L801B0330:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0340:
    lw $ra, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine m_slipl 801B035C DrawSleepelSparkle
# WHAT IT DOES: Draws one sparkle of Sleepel.
# HOW: Its seven pictures lie side by side in the texture. It faces the camera and is drawn a little nearer than its place, the more the larger it
#      is.
# Entry: nothing; the running task is the sparkle. Exit: the packet pointer moves on.
.section .text.DrawSleepelSparkle, "ax", @progbits
.globl DrawSleepelSparkle
DrawSleepelSparkle:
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
    lui $s1, %hi(D_801B8E38)
    addiu $s1, $s1, %lo(D_801B8E38)
    sll $v0, $v0, 5
    sb $v0, 0x0($s1)
    lhu $v0, 0x12($s2)
    lui $s0, %hi(sleepel_sparkle_matrix)
    addiu $s0, $s0, %lo(sleepel_sparkle_matrix)
    sh $v0, 0x0($s0)
    lhu $v0, 0x14($s2)
    addu $a2, $s0, $zero
    lui $at, %hi(D_801B8E4C)
    sh $v0, %lo(D_801B8E4C)($at)
    lhu $a1, 0x12($s2)
    addiu $a0, $s2, 0x4
    sll $a1, $a1, 16
    sra $a1, $a1, 20
    jal PlaceBillboard
     subu $a1, $zero, $a1
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(sleepel_packet_pointer)
    lw $a3, %lo(sleepel_packet_pointer)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(sleepel_packet_pointer)
    sw $v0, %lo(sleepel_packet_pointer)($at)
    bne $v1, $zero, .L801B0444
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x7
    bne $v0, $zero, .L801B0444
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0444:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_slipl 801B0460 RunSleepelSparkles
# WHAT IT DOES: Throws the sparkles of Sleepel around the target.
# HOW: Two in each frame from the ninth on, at any place inside a box as wide as the target's body. It ends after frame 31.
# Entry: nothing; the running task is the shower. Exit: new sparkle tasks.
.section .text.RunSleepelSparkles, "ax", @progbits
.globl RunSleepelSparkles
RunSleepelSparkles:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B05F8
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x9
    bne $v0, $zero, .L801B05D0
     nop
    addu $s2, $zero, $zero
.L801B04B0:
    lui $a0, %hi(DrawSleepelSparkle)
    addiu $a0, $a0, %lo(DrawSleepelSparkle)
    jal StartEffectTask
     addiu $s2, $s2, 0x1
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $s0, $v0
    lh $v1, 0x12($s1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B04EC
     nop
    break 7
.L801B04EC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0504
     lui $at, 0x8000
    bne $v0, $at, .L801B0504
     nop
    break 6
.L801B0504:
    mfhi $a0
    lhu $v0, 0x4($s1)
    lhu $v1, 0x10($s1)
    addu $v0, $v0, $a0
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x4($s0)
    lh $v1, 0x12($s1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0538
     nop
    break 7
.L801B0538:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0550
     lui $at, 0x8000
    bne $v0, $at, .L801B0550
     nop
    break 6
.L801B0550:
    mfhi $a0
    lhu $v0, 0x6($s1)
    lhu $v1, 0x10($s1)
    addu $v0, $v0, $a0
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x6($s0)
    lh $v1, 0x12($s1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0584
     nop
    break 7
.L801B0584:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B059C
     lui $at, 0x8000
    bne $v0, $at, .L801B059C
     nop
    break 6
.L801B059C:
    mfhi $a0
    lhu $v0, 0x8($s1)
    lhu $v1, 0x10($s1)
    addu $v0, $v0, $a0
    subu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    lhu $v0, 0x14($s1)
    nop
    sh $v0, 0x14($s0)
    sh $v0, 0x12($s0)
    slti $v0, $s2, 0x2
    bne $v0, $zero, .L801B04B0
     nop
.L801B05D0:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L801B05E8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B05E8:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B05F8:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_slipl 801B0614 StartSleepelOnTarget
# WHAT IT DOES: Starts Sleepel on one target: the sign and the shower of sparkles.
# HOW: The sign starts at half the height of the target's middle, on a circle twice as wide as its body but at most 1900. The circle is to be gone
#      when the hit comes. How fast the sign rises follows from its height, 22 at least. The size of the sparkles comes from the target's shadow.
# Entry: the target's number. Exit: two new tasks.
.section .text.StartSleepelOnTarget, "ax", @progbits
.globl StartSleepelOnTarget
StartSleepelOnTarget:
    addiu $sp, $sp, -0x30
    sw $s2, 0x20($sp)
    addu $s2, $a0, $zero
    lui $a0, %hi(DrawSleepelSign)
    addiu $a0, $a0, %lo(DrawSleepelSign)
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s1, 0x1C($sp)
    jal StartEffectTask
     sw $s0, 0x18($sp)
    addu $a0, $s2, $zero
    sll $v0, $v0, 5
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    addu $s0, $v0, $s3
    sll $v1, $s2, 1
    addu $v1, $v1, $s2
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s2
    sll $s1, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    lhu $v1, 0x6($s0)
    sh $zero, 0xE($s0)
    sh $zero, 0xC($s0)
    sll $v0, $v1, 16
    sra $v0, $v0, 17
    subu $v1, $v1, $v0
    sh $v1, 0x6($s0)
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    nop
    sll $v1, $v0, 1
    sll $v0, $v0, 17
    sra $v0, $v0, 16
    slti $v0, $v0, 0x76D
    bne $v0, $zero, .L801B06D4
     sh $v1, 0x10($s0)
    ori $v0, $zero, 0x76C
    sh $v0, 0x10($s0)
.L801B06D4:
    lui $a0, 0x6BCA
    lhu $v1, 0x10($s0)
    ori $a0, $a0, 0x1AF3
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    bgtz $v1, .L801B0710
     addu $a1, $v1, $zero
    ori $a1, $zero, 0x1
.L801B0710:
    lui $a0, 0x94F
    lh $v0, 0x6($s0)
    ori $a0, $a0, 0x2095
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    mult $v1, $a0
    sh $a1, 0x12($s0)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    subu $v1, $zero, $v0
    addu $a1, $v1, $zero
    slti $v0, $a1, 0x16
    beq $v0, $zero, .L801B0754
     ori $v1, $zero, 0xBC
    ori $a1, $zero, 0x16
.L801B0754:
    lui $a0, %hi(RunSleepelSparkles)
    addiu $a0, $a0, %lo(RunSleepelSparkles)
    ori $v0, $zero, 0x400
    sh $a1, 0x14($s0)
    sh $v0, 0x16($s0)
    sh $v1, 0x18($s0)
    jal StartEffectTask
     sh $s2, 0x1A($s0)
    sll $v0, $v0, 5
    addu $a2, $v0, $s3
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x10($a2)
    sll $v0, $v0, 1
    sh $v0, 0x12($a2)
    lui $at, %hi(D_801518EC)
    addiu $at, $at, %lo(D_801518EC)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801518EE)
    addiu $at, $at, %lo(D_801518EE)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sll $v1, $v0, 16
    sra $v1, $v1, 16
    sh $v0, 0x14($a2)
    slti $v0, $v1, 0x1000
    beq $v0, $zero, .L801B0800
     nop
    ori $v1, $zero, 0x1000
.L801B0800:
    sh $v1, 0x14($a2)
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_slipl 801B0824 StartSleepelTasks
# WHAT IT DOES: Starts Sleepel on all its targets.
# HOW: Starts the task of the packet buffers, loads the textures, has the battle start the spell on one target after the other and plays the sound
#      from the side where they stand.
# Entry: the targets as bits, the attacker. Exit: the tasks run.
.section .text.StartSleepelTasks, "ax", @progbits
.globl StartSleepelTasks
StartSleepelTasks:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(SleepelPacketBufferTask)
    addiu $a0, $a0, %lo(SleepelPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $a0, %hi(sleepel_textures)
    addiu $a0, $a0, %lo(sleepel_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(sleepel_packet_task)
    sw $v0, %lo(sleepel_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartSleepelOnTarget)
    addiu $a3, $a3, %lo(StartSleepelOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x1
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x49
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
