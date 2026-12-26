# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_goblinp 801B0074 DrawGoblinPunchSpark
# WHAT IT DOES: Draws one spark at the target.
# HOW: A sprite that faces the camera, for two frames; it is half as large in the second. The second and the fifth spark make the screen white for
#      the first of them.
# Entry: nothing; the running task holds the place, the size in step.vx and the spark's number in valueD. Exit: the packet pointer moves on.
.section .text.DrawGoblinPunchSpark, "ax", @progbits
.globl DrawGoblinPunchSpark
DrawGoblinPunchSpark:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    beq $v0, $zero, .L801B00BC
     nop
    lhu $v0, 0xC($s0)
    nop
    sll $v0, $v0, 16
    j .L801B00C0
     sra $v0, $v0, 17
.L801B00BC:
    lhu $v0, 0xC($s0)
.L801B00C0:
    addiu $a0, $s0, 0x4
    sll $a1, $v0, 16
    sra $a1, $a1, 16
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $a0, %hi(goblin_punch_spark_sprite)
    addiu $a0, $a0, %lo(goblin_punch_spark_sprite)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(goblin_punch_packets)
    lw $a3, %lo(goblin_punch_packets)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s0)
    lui $at, %hi(goblin_punch_packets)
    sw $v0, %lo(goblin_punch_packets)($at)
    blez $v1, .L801B0110
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0110:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0174
     ori $v0, $zero, 0x2
    lh $v1, 0x18($s0)
    nop
    beq $v1, $v0, .L801B013C
     ori $v0, $zero, 0x5
    bne $v1, $v0, .L801B0164
     nop
.L801B013C:
    lh $v0, 0x2($s0)
    nop
    beq $v0, $zero, .L801B015C
     nop
    jal FadeScreenFromWhite
     ori $a0, $zero, 0x1
    j .L801B0164
     nop
.L801B015C:
    jal FadeScreenToWhite
     ori $a0, $zero, 0x1
.L801B0164:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0174:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_goblinp 801B0188 DrawGoblinPunchShards
# WHAT IT DOES: Draws the 18 lines of one frame's burst and moves them on.
# HOW: Each line goes from its place to its other end; both ends have their own colour, and both fade to black over 8 frames.
# Entry: nothing; the running task holds the first line's number in valueD. Exit: the packet pointer moves on.
.section .text.DrawGoblinPunchShards, "ax", @progbits
.globl DrawGoblinPunchShards
DrawGoblinPunchShards:
    addiu $sp, $sp, -0x70
    sw $s0, 0x48($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    sw $s7, 0x64($sp)
    lui $s7, %hi(D_1F800008)
    lui $t0, 0x1F80
    ori $t0, $t0, 0x4
    sw $t0, 0x30($sp)
    lui $t0, 0x1F80
    ori $t0, $t0, 0xC
    sw $t0, 0x38($sp)
    lui $t0, 0xFF
    ori $t0, $t0, 0xFFFF
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x6C($sp)
    sw $fp, 0x68($sp)
    sw $s6, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $zero, 0x28($sp)
    sw $t0, 0x40($sp)
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    jal SetRotMatrix
     sw $v0, 0x20($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    lw $t0, 0x20($sp)
    addu $a2, $zero, $zero
    lh $s0, 0x2($t0)
    lui $s1, %hi(goblin_punch_packets)
    lw $s1, %lo(goblin_punch_packets)($s1)
    jal SetFarColor
     sll $s0, $s0, 9
    lui $v1, 0x1C
    ori $v1, $v1, 0x1450
    lui $v0, 0x60
    ori $v0, $v0, 0x50F0
    lui $a0, 0x1F80
    ori $a0, $a0, 0x10
    addu $a1, $s0, $zero
    lui $a2, 0x1F80
    lui $at, %hi(D_1F800010)
    sw $v1, %lo(D_1F800010)($at)
    lui $at, %hi(D_1F800014)
    sw $v0, %lo(D_1F800014)($at)
    jal DpqColor
     ori $a2, $a2, 0x18
    lui $a0, 0x1F80
    ori $a0, $a0, 0x14
    addu $a1, $s0, $zero
    lui $a2, 0x1F80
    jal DpqColor
     ori $a2, $a2, 0x1C
    ori $v0, $zero, 0x52
    addiu $s6, $s1, 0xC
    lw $t0, 0x20($sp)
    lui $v1, %hi(D_801D23DC)
    addiu $v1, $v1, %lo(D_801D23DC)
    lui $at, %hi(D_1F80001B)
    sb $v0, %lo(D_1F80001B)($at)
    lh $s5, 0x18($t0)
    addiu $a0, $v1, -0x2
    sll $v0, $s5, 1
    addu $v0, $v0, $s5
    sll $v0, $v0, 3
    addu $s4, $v0, $v1
    addu $s3, $v0, $a0
    addiu $v1, $v1, -0x4
    addu $s2, $v0, $v1
    addu $s0, $v0, $zero
.L801B02CC:
    lui $fp, %hi(goblin_punch_shards)
    addiu $fp, $fp, %lo(goblin_punch_shards)
    addu $a0, $s0, $fp
    lhu $v0, 0x0($s2)
    lui $at, %hi(D_801D23E0)
    addiu $at, $at, %lo(D_801D23E0)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    addiu $a1, $s1, 0x8
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F800020)($s7)
    lhu $v0, 0x0($s3)
    lui $at, %hi(D_801D23E2)
    addiu $at, $at, %lo(D_801D23E2)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    lw $a2, 0x30($sp)
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F800022)($s7)
    lhu $v0, 0x0($s4)
    lui $at, %hi(D_801D23E4)
    addiu $at, $at, %lo(D_801D23E4)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    lw $a3, 0x38($sp)
    addu $v0, $v0, $v1
    jal RotTransPers
     sh $v0, %lo(D_1F800024)($s7)
    addiu $a0, $s7, %lo(D_1F800020)
    lw $a2, 0x30($sp)
    lw $a3, 0x38($sp)
    addiu $a1, $s1, 0x10
    jal RotTransPers
     sw $v0, %lo(D_1F800008)($s7)
    ori $v0, $zero, 0x4
    sb $v0, -0x9($s6)
    lw $v0, %lo(D_1F800018)($s7)
    nop
    sw $v0, -0x8($s6)
    lw $v0, %lo(D_1F80001C)($s7)
    lui $t0, 0xFF00
    sw $v0, 0x0($s6)
    lw $v0, %lo(D_1F800008)($s7)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lw $v1, 0x0($s1)
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    and $v1, $v1, $t0
    lw $v0, 0x70($v0)
    lw $t0, 0x40($sp)
    nop
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    sw $v1, 0x0($s1)
    lw $v0, %lo(D_1F800008)($s7)
    nop
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    lw $v1, 0x70($v0)
    lui $t0, 0xFF00
    and $v1, $v1, $t0
    lw $t0, 0x40($sp)
    lui $a1, %hi(battle_paused)
    lbu $a1, %lo(battle_paused)($a1)
    and $a0, $s1, $t0
    or $v1, $v1, $a0
    bne $a1, $zero, .L801B0448
     sw $v1, 0x70($v0)
    lhu $v0, 0x0($s2)
    lui $at, %hi(D_801D23E8)
    addiu $at, $at, %lo(D_801D23E8)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($s2)
    lhu $v0, 0x0($s3)
    lui $at, %hi(D_801D23EA)
    addiu $at, $at, %lo(D_801D23EA)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($s3)
    lhu $v0, 0x0($s4)
    lui $at, %hi(D_801D23EC)
    addiu $at, $at, %lo(D_801D23EC)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($s4)
.L801B0448:
    addiu $s4, $s4, 0x18
    addiu $s3, $s3, 0x18
    addiu $s2, $s2, 0x18
    addiu $s5, $s5, 0x1
    slti $v0, $s5, 0xDE
    bne $v0, $zero, .L801B0478
     addiu $s0, $s0, 0x18
    addiu $s4, $fp, 0x4
    addiu $s3, $fp, 0x2
    addu $s2, $fp, $zero
    addu $s0, $zero, $zero
    addu $s5, $zero, $zero
.L801B0478:
    addiu $s6, $s6, 0x14
    lw $t0, 0x28($sp)
    addiu $s1, $s1, 0x14
    addiu $t0, $t0, 0x1
    slti $v0, $t0, 0x12
    bne $v0, $zero, .L801B02CC
     sw $t0, 0x28($sp)
    lw $t0, 0x20($sp)
    nop
    lh $v0, 0x2($t0)
    lui $at, %hi(goblin_punch_packets)
    sw $s1, %lo(goblin_punch_packets)($at)
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L801B04B8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($t0)
.L801B04B8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B04E4
     nop
    lw $t0, 0x20($sp)
    nop
    lhu $v0, 0x2($t0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($t0)
.L801B04E4:
    lw $ra, 0x6C($sp)
    lw $fp, 0x68($sp)
    lw $s7, 0x64($sp)
    lw $s6, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_goblinp 801B0518 DrawGoblinPunchFlash
# WHAT IT DOES: Draws the flash of the last blow.
# HOW: An animated sprite that faces the camera and stands a quarter of its size nearer to it. It ends in frame 11.
# Entry: nothing; the running task holds the place and, in step.vx, the size. Exit: the packet pointer moves on.
.section .text.DrawGoblinPunchFlash, "ax", @progbits
.globl DrawGoblinPunchFlash
DrawGoblinPunchFlash:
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
    lhu $v0, 0x2($s1)
    lui $s0, %hi(D_801BA3C4)
    addiu $s0, $s0, %lo(D_801BA3C4)
    sh $v0, 0x0($s0)
    lhu $a2, 0xC($s1)
    addiu $a0, $s1, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 18
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(goblin_punch_packets)
    lw $a3, %lo(goblin_punch_packets)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(goblin_punch_packets)
    sw $v0, %lo(goblin_punch_packets)($at)
    slti $v1, $v1, 0xB
    bne $v1, $zero, .L801B05A8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B05A8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B05CC
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B05CC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_goblinp 801B05E4 RunGoblinPunch
# WHAT IT DOES: Runs Goblin Punch.
# HOW: Frames 1 to 7 start one spark each at a random place on the target. Frames 8 to 10 put 18 lines each into the list and start the task that
#      draws them: their ways are random but lean to one side, and length and speed follow from the way. Frame 9 starts the flash and hits the
#      target; the screen goes white in frame 9 and comes back from frame 10 on. The task ends in frame 24. It stands still while the battle is
#      paused.
# Entry: nothing; the running task holds the target's place and measures. Exit: nothing.
.section .text.RunGoblinPunch, "ax", @progbits
.globl RunGoblinPunch
RunGoblinPunch:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x60
    sw $ra, 0x5C($sp)
    sw $fp, 0x58($sp)
    sw $s7, 0x54($sp)
    sw $s6, 0x50($sp)
    sw $s5, 0x4C($sp)
    sw $s4, 0x48($sp)
    sw $s3, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    bne $v0, $zero, .L801B0CE0
     sw $s0, 0x38($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $s1
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L801B07B4
     nop
    lui $a0, %hi(DrawGoblinPunchSpark)
    addiu $a0, $a0, %lo(DrawGoblinPunchSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    jal func_80042DA8
     addu $s1, $v0, $s1
    lh $v1, 0xE($s0)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0680
     nop
    break 7
.L801B0680:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0698
     lui $at, 0x8000
    bne $v0, $at, .L801B0698
     nop
    break 6
.L801B0698:
    mfhi $a0
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    addu $v0, $v0, $a0
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x4($s1)
    lh $v1, 0x12($s0)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B06CC
     nop
    break 7
.L801B06CC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B06E4
     lui $at, 0x8000
    bne $v0, $at, .L801B06E4
     nop
    break 6
.L801B06E4:
    mfhi $a0
    lhu $v0, 0x6($s0)
    lhu $v1, 0x10($s0)
    subu $v0, $v0, $a0
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x6($s1)
    lh $v1, 0xE($s0)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0718
     nop
    break 7
.L801B0718:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0730
     lui $at, 0x8000
    bne $v0, $at, .L801B0730
     nop
    break 6
.L801B0730:
    mfhi $a0
    lui $a1, 0x51EB
    lhu $v0, 0x8($s0)
    lhu $v1, 0xC($s0)
    addu $v0, $v0, $a0
    subu $v0, $v0, $v1
    sh $v0, 0x8($s1)
    lh $v1, 0xC($s0)
    ori $a1, $a1, 0x851F
    sll $v1, $v1, 12
    mult $v1, $a1
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 7
    subu $v0, $v0, $v1
    jal func_80042DA8
     sw $v0, 0x30($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0788
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B0788:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    lw $a3, 0x30($sp)
    addiu $s3, $v0, 0x800
    mult $a3, $s3
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0xC($s1)
    lhu $v0, 0x2($s0)
    nop
    sh $v0, 0x18($s1)
.L801B07B4:
    lhu $v1, 0x2($s0)
    nop
    addiu $v0, $v1, -0x8
    sltiu $v0, $v0, 0x3
    beq $v0, $zero, .L801B0C20
     sll $v0, $v1, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x9
    bne $v0, $v1, .L801B07E4
     nop
    jal FadeScreenToWhite
     ori $a0, $zero, 0x1
.L801B07E4:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L801B07FC
     nop
    jal FadeScreenFromWhite
     ori $a0, $zero, 0x4
.L801B07FC:
    lui $a0, %hi(DrawGoblinPunchShards)
    addiu $a0, $a0, %lo(DrawGoblinPunchShards)
    lui $s3, %hi(goblin_punch_next_shard)
    lw $s3, %lo(goblin_punch_next_shard)($s3)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $at, %hi(D_80162990)
    addiu $at, $at, %lo(D_80162990)
    addu $at, $at, $v0
    sh $s3, 0x0($at)
    jal func_80042DA8
     nop
    lh $v1, 0xE($s0)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0848
     nop
    break 7
.L801B0848:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0860
     lui $at, 0x8000
    bne $v0, $at, .L801B0860
     nop
    break 6
.L801B0860:
    mfhi $v1
    lh $v0, 0xC($s0)
    nop
    subu $v1, $v1, $v0
    jal func_80042DA8
     sw $v1, 0x20($sp)
    lh $v1, 0xE($s0)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0890
     nop
    break 7
.L801B0890:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B08A8
     lui $at, 0x8000
    bne $v0, $at, .L801B08A8
     nop
    break 6
.L801B08A8:
    mfhi $v1
    lh $v0, 0xC($s0)
    nop
    subu $v1, $v1, $v0
    jal func_80042DA8
     sw $v1, 0x24($sp)
    lh $v1, 0xE($s0)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B08D8
     nop
    break 7
.L801B08D8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B08F0
     lui $at, 0x8000
    bne $v0, $at, .L801B08F0
     nop
    break 6
.L801B08F0:
    mfhi $a1
    sw $zero, 0x30($sp)
    sll $v1, $s3, 1
    addu $v1, $v1, $s3
    sll $v1, $v1, 3
    lui $v0, %hi(D_801D23DC)
    addiu $v0, $v0, %lo(D_801D23DC)
    addu $s1, $v1, $v0
    addiu $a0, $v0, 0x4
    addu $fp, $v1, $a0
    addiu $a0, $v0, -0x2
    addu $s7, $v1, $a0
    addiu $a0, $v0, 0x10
    addu $s6, $v1, $a0
    addiu $a0, $v0, -0x4
    addu $s5, $v1, $a0
    addiu $v0, $v0, 0x6
    addu $s4, $v1, $v0
    lh $v0, 0xC($s0)
    addu $s2, $v1, $zero
    subu $a1, $a1, $v0
    sw $a1, 0x28($sp)
.L801B0948:
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    lui $at, %hi(D_801D23DB)
    addiu $at, $at, %lo(D_801D23DB)
    addu $at, $at, $s2
    swl $v0, 0x0($at)
    lui $at, %hi(goblin_punch_shards)
    addiu $at, $at, %lo(goblin_punch_shards)
    addu $at, $at, $s2
    swr $v0, 0x0($at)
    lui $at, %hi(D_801D23DF)
    addiu $at, $at, %lo(D_801D23DF)
    addu $at, $at, $s2
    swl $v1, 0x0($at)
    lui $at, %hi(D_801D23DC)
    addiu $at, $at, %lo(D_801D23DC)
    addu $at, $at, $s2
    swr $v1, 0x0($at)
    jal func_80042DA8
     nop
    lh $v1, 0xE($s0)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B09B8
     nop
    break 7
.L801B09B8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B09D0
     lui $at, 0x8000
    bne $v0, $at, .L801B09D0
     nop
    break 6
.L801B09D0:
    mfhi $v1
    lh $v0, 0xC($s0)
    lw $a0, 0x20($sp)
    subu $v1, $v1, $v0
    addu $v1, $v1, $a0
    jal func_80042DA8
     sw $v1, 0x10($sp)
    lh $v1, 0xE($s0)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0A04
     nop
    break 7
.L801B0A04:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0A1C
     lui $at, 0x8000
    bne $v0, $at, .L801B0A1C
     nop
    break 6
.L801B0A1C:
    mfhi $v1
    lh $v0, 0xC($s0)
    lw $a0, 0x24($sp)
    subu $v1, $v1, $v0
    addu $v1, $v1, $a0
    jal func_80042DA8
     sw $v1, 0x14($sp)
    lh $v1, 0xE($s0)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0A50
     nop
    break 7
.L801B0A50:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0A68
     lui $at, 0x8000
    bne $v0, $at, .L801B0A68
     nop
    break 6
.L801B0A68:
    mfhi $v1
    addiu $a0, $sp, 0x10
    lh $v0, 0xC($s0)
    lw $a1, 0x28($sp)
    subu $v1, $v1, $v0
    addu $v1, $v1, $a1
    addu $a1, $a0, $zero
    jal func_8003A08C
     sw $v1, 0x18($sp)
    lw $a0, 0x10($sp)
    lw $v0, 0x14($sp)
    lw $v1, 0x18($sp)
    addu $v0, $a0, $v0
    addu $a2, $v0, $v1
    lh $v1, 0x14($s0)
    andi $v0, $a2, 0x1F
    addu $a1, $v1, $v0
    mult $a1, $a0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x0($fp)
    lw $v0, 0x14($sp)
    nop
    mult $a1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x0($s4)
    lw $v0, 0x18($sp)
    nop
    mult $a1, $v0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801D23E4)
    addiu $at, $at, %lo(D_801D23E4)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    bgez $a2, .L801B0B10
     addu $a1, $zero, $zero
    lhu $v0, 0x16($s0)
    nop
    sll $v0, $v0, 16
    sra $a1, $v0, 17
.L801B0B10:
    andi $v0, $a2, 0xF
    lh $v1, 0x16($s0)
    lw $a0, 0x10($sp)
    addu $v1, $v1, $v0
    andi $v0, $a0, 0xF
    addu $v1, $v1, $v0
    addu $a1, $a1, $v1
    mult $a1, $a0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801D23E8)
    addiu $at, $at, %lo(D_801D23E8)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lw $v0, 0x14($sp)
    nop
    mult $a1, $v0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801D23EA)
    addiu $at, $at, %lo(D_801D23EA)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lw $v0, 0x18($sp)
    nop
    mult $a1, $v0
    addiu $s3, $s3, 0x1
    addiu $s2, $s2, 0x18
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x0($s6)
    lhu $v0, 0x0($s5)
    lhu $v1, 0x0($s4)
    addiu $s4, $s4, 0x18
    addu $v0, $v0, $v1
    sh $v0, 0x0($s5)
    lhu $v1, 0x0($s6)
    addiu $s6, $s6, 0x18
    lhu $v0, 0x0($s7)
    addiu $s5, $s5, 0x18
    addu $v0, $v0, $v1
    sh $v0, 0x0($s7)
    lhu $v1, 0x0($fp)
    addiu $fp, $fp, 0x18
    lhu $v0, 0x0($s1)
    addiu $s7, $s7, 0x18
    addu $v0, $v0, $v1
    sh $v0, 0x0($s1)
    slti $v0, $s3, 0xDE
    bne $v0, $zero, .L801B0C00
     addiu $s1, $s1, 0x18
    lui $s1, %hi(D_801D23DC)
    addiu $s1, $s1, %lo(D_801D23DC)
    addiu $fp, $s1, 0x4
    addiu $s7, $s1, -0x2
    addiu $s6, $s1, 0x10
    addiu $s5, $s1, -0x4
    addiu $s4, $s1, 0x6
    addu $s2, $zero, $zero
    addu $s3, $zero, $zero
.L801B0C00:
    lw $a3, 0x30($sp)
    nop
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x12
    bne $v0, $zero, .L801B0948
     sw $a3, 0x30($sp)
    lui $at, %hi(goblin_punch_next_shard)
    sw $s3, %lo(goblin_punch_next_shard)($at)
.L801B0C20:
    lh $s2, 0x2($s0)
    ori $v0, $zero, 0x9
    bne $s2, $v0, .L801B0CB8
     nop
    lui $a0, %hi(DrawGoblinPunchFlash)
    addiu $a0, $a0, %lo(DrawGoblinPunchFlash)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    lui $v0, 0x5D9F
    lh $v1, 0xC($s0)
    ori $v0, $v0, 0x7391
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 7
    subu $v0, $v0, $v1
    sh $v0, 0xC($s1)
    lh $v0, 0x2($s0)
    nop
    bne $v0, $s2, .L801B0CC4
     slti $v0, $v0, 0x18
    lui $a0, %hi(goblin_punch_target)
    lw $a0, %lo(goblin_punch_target)($a0)
    jal ShowTargetHit
     nop
.L801B0CB8:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x18
.L801B0CC4:
    bne $v0, $zero, .L801B0CD0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0CD0:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0CE0:
    lw $ra, 0x5C($sp)
    lw $fp, 0x58($sp)
    lw $s7, 0x54($sp)
    lw $s6, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_goblinp 801B0D14 SetUpGoblinPunch
# WHAT IT DOES: Sets up Goblin Punch and ends its own task.
# HOW: Starts the task that runs the punch and works out all measures from the size of the target's body, which is limited to 1266.
# Entry: nothing; the target's number is in a global. Exit: nothing.
.section .text.SetUpGoblinPunch, "ax", @progbits
.globl SetUpGoblinPunch
SetUpGoblinPunch:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(RunGoblinPunch)
    addiu $a0, $a0, %lo(RunGoblinPunch)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $s0, 0x10($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $a0, %hi(goblin_punch_target)
    lw $a0, %lo(goblin_punch_target)($a0)
    addu $s0, $v0, $s0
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
    lui $a0, %hi(goblin_punch_target)
    lw $a0, %lo(goblin_punch_target)($a0)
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
    lh $v0, 0x0($at)
    nop
    addiu $v1, $v0, 0xE0
    slti $v0, $v1, 0x4F3
    bne $v0, $zero, .L801B0DEC
     lui $v0, 0x6666
    ori $v1, $zero, 0x4F2
.L801B0DEC:
    ori $v0, $v0, 0x6667
    addu $a0, $v1, $zero
    mult $a0, $v0
    lhu $v1, 0x6($s0)
    sll $v0, $a0, 1
    sh $a0, 0xC($s0)
    sh $v0, 0xE($s0)
    sll $v1, $v1, 16
    sra $v1, $v1, 17
    subu $v1, $zero, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sh $v1, 0x10($s0)
    sra $v1, $a0, 31
    sh $v0, 0x12($s0)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x8C
    bgez $a0, .L801B0E44
     sh $v0, 0x14($s0)
    addiu $a0, $a0, 0x7
.L801B0E44:
    sra $v0, $a0, 3
    addiu $v0, $v0, 0x37
    sh $v0, 0x16($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_goblinp 801B0E64 BeginGoblinPunch
# WHAT IT DOES: Starts the enemy skill Goblin Punch.
# HOW: Starts the task for the packet buffers, sends the textures to video RAM, takes the first of the targets, starts the task that sets the punch
#      up, and plays the sound.
# Entry: targets as bits. Exit: the target's number is in a global.
.section .text.BeginGoblinPunch, "ax", @progbits
.globl BeginGoblinPunch
BeginGoblinPunch:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(GoblinPunchPacketBufferTask)
    addiu $a0, $a0, %lo(GoblinPunchPacketBufferTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $a0, %hi(goblin_punch_textures)
    addiu $a0, $a0, %lo(goblin_punch_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(goblin_punch_packet_task)
    sw $v0, %lo(goblin_punch_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $v1, $zero, $zero
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    srav $v0, $s0, $v1
.L801B0EC4:
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0EE4
     nop
    addiu $a0, $a0, 0x1
    bne $a0, $a1, .L801B0EE4
     nop
    lui $at, %hi(goblin_punch_target)
    sw $v1, %lo(goblin_punch_target)($at)
.L801B0EE4:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B0EC4
     srav $v0, $s0, $v1
    lui $a0, %hi(SetUpGoblinPunch)
    addiu $a0, $a0, %lo(SetUpGoblinPunch)
    jal StartEffectTask
     nop
    lui $at, %hi(goblin_punch_next_shard)
    sw $zero, %lo(goblin_punch_next_shard)($at)
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x9E
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
