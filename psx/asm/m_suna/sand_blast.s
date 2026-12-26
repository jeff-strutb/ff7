# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_suna 801B006C DrawSandBlastSpark
# WHAT IT DOES: Draws one spark where the sand hits a target.
# HOW: One of four animated sprites that faces the camera, one picture for each frame.
# Entry: nothing; the running task holds the place and, in stepC, which sprite. Exit: the packet pointer moves on.
.section .text.DrawSandBlastSpark, "ax", @progbits
.globl DrawSandBlastSpark
DrawSandBlastSpark:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x1000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801BA5F0)
    addiu $v1, $v1, %lo(D_801BA5F0)
    addiu $a0, $v1, -0x8
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    lh $v0, 0x16($s0)
    lui $a3, %hi(sand_blast_packet_pointer)
    lw $a3, %lo(sand_blast_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(sand_spark_animations)
    addiu $at, $at, %lo(sand_spark_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $at, %hi(sand_blast_packet_pointer)
    sw $v0, %lo(sand_blast_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(sand_spark_animations)
    addiu $s1, $s1, %lo(sand_spark_animations)
    bne $v0, $zero, .L801B0148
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
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0148
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0148:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_suna 801B01E0 DrawSandGrains
# WHAT IT DOES: Draws all grains of the stream.
# HOW: A grain gets farther from the middle as it gets older, and with the stream's own width. Its angle and distance give a place that is turned
#      the way the stream goes; to it comes the stream's start and its step for each frame of the grain's age. Each grain is one half
#      clear yellow dot that gets darker after frame 16.
# Entry: the stream's task. Exit: the packet pointer moves on.
.section .text.DrawSandGrains, "ax", @progbits
.globl DrawSandGrains
DrawSandGrains:
    addiu $sp, $sp, -0x70
    sw $s2, 0x58($sp)
    addu $s2, $a0, $zero
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x20
    sw $s4, 0x60($sp)
    addu $s4, $zero, $zero
    sw $s6, 0x68($sp)
    lui $s6, 0x6666
    ori $s6, $s6, 0x6667
    sw $s3, 0x5C($sp)
    addiu $s3, $sp, 0x18
    sw $ra, 0x6C($sp)
    sw $s5, 0x64($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sh $zero, 0x14($sp)
    sh $zero, 0x10($sp)
    lhu $v0, 0x14($s2)
    addiu $s5, $sp, 0x40
    jal RotMatrixYXZ
     sh $v0, 0x12($sp)
    sw $zero, 0x3C($sp)
    sw $zero, 0x38($sp)
    sw $zero, 0x34($sp)
    sll $v0, $s4, 16
.L801B0248:
    sra $s1, $v0, 13
    lui $at, %hi(sand_grains)
    addiu $at, $at, %lo(sand_grains)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B04E8
     addiu $v0, $s4, 0x1
    lui $at, %hi(D_801BA62C)
    addiu $at, $at, %lo(D_801BA62C)
    addu $at, $at, $s1
    lh $a0, 0x0($at)
    jal rcos
     nop
    lui $at, %hi(D_801BA62A)
    addiu $at, $at, %lo(D_801BA62A)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    nop
    mult $v0, $v1
    mflo $v1
    lui $at, %hi(D_801BA62E)
    addiu $at, $at, %lo(D_801BA62E)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    mult $v1, $v0
    mflo $a0
    mult $a0, $s6
    lh $v0, 0x1A($s2)
    nop
    addiu $v0, $v0, 0x100
    sra $a0, $a0, 31
    mfhi $v1
    sra $v1, $v1, 3
    subu $v1, $v1, $a0
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 20
    sh $v0, 0x18($sp)
    lui $at, %hi(D_801BA62C)
    addiu $at, $at, %lo(D_801BA62C)
    addu $at, $at, $s1
    lh $a0, 0x0($at)
    jal rsin
     nop
    lui $at, %hi(D_801BA62A)
    addiu $at, $at, %lo(D_801BA62A)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    nop
    mult $v0, $v1
    mflo $v1
    lui $at, %hi(D_801BA62E)
    addiu $at, $at, %lo(D_801BA62E)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    mult $v1, $v0
    mflo $a0
    mult $a0, $s6
    lh $v0, 0x1A($s2)
    nop
    addiu $v0, $v0, 0x100
    sra $a0, $a0, 31
    mfhi $v1
    sra $v1, $v1, 3
    subu $v1, $v1, $a0
    mult $v1, $v0
    addiu $s0, $sp, 0x20
    sh $zero, 0x1C($sp)
    addu $a0, $s0, $zero
    mflo $v0
    sra $v0, $v0, 20
    jal SetRotMatrix
     sh $v0, 0x1A($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s3, $zero
    addu $a1, $s3, $zero
    jal RotTransSV
     addu $a2, $s5, $zero
    lhu $v1, 0xC($s2)
    lui $at, %hi(D_801BA62E)
    addiu $at, $at, %lo(D_801BA62E)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    nop
    mult $v1, $v0
    lhu $a0, 0x18($sp)
    lhu $v1, 0x4($s2)
    mflo $v0
    addu $v1, $v1, $v0
    addu $a0, $a0, $v1
    sh $a0, 0x18($sp)
    lhu $v1, 0xE($s2)
    lui $at, %hi(D_801BA62E)
    addiu $at, $at, %lo(D_801BA62E)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    nop
    mult $v1, $v0
    lhu $a0, 0x1A($sp)
    lhu $v1, 0x6($s2)
    mflo $v0
    addu $v1, $v1, $v0
    addu $a0, $a0, $v1
    sh $a0, 0x1A($sp)
    lhu $v1, 0x10($s2)
    lui $at, %hi(D_801BA62E)
    addiu $at, $at, %lo(D_801BA62E)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    nop
    mult $v1, $v0
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    lhu $a1, 0x1C($sp)
    addu $a0, $s0, $zero
    lhu $v1, 0x8($s2)
    mflo $v0
    addu $v1, $v1, $v0
    addu $a1, $a1, $v1
    jal SetRotMatrix
     sh $a1, 0x1C($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s0, %hi(sand_blast_packet_pointer)
    lw $s0, %lo(sand_blast_packet_pointer)($s0)
    jal SetTile1
     addu $a0, $s0, $zero
    addu $a0, $s3, $zero
    addiu $a1, $s0, 0x8
    addiu $a2, $sp, 0x44
    ori $v0, $zero, 0x6A
    addu $a3, $s5, $zero
    jal RotTransPers
     sb $v0, 0x7($s0)
    lui $at, %hi(D_801BA62E)
    addiu $at, $at, %lo(D_801BA62E)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    nop
    addu $a1, $v1, $zero
    slti $v1, $v1, 0x11
    bne $v1, $zero, .L801B04A0
     addu $a0, $v0, $zero
    ori $v0, $zero, 0x19
    j .L801B04A4
     subu $v0, $v0, $a1
.L801B04A0:
    ori $v0, $zero, 0x8
.L801B04A4:
    addu $a1, $s0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 12
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    sb $v0, 0x4($s0)
    sb $v0, 0x5($s0)
    sb $zero, 0x6($s0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s0, 0xC
    lui $at, %hi(sand_blast_packet_pointer)
    sw $v0, %lo(sand_blast_packet_pointer)($at)
    addiu $v0, $s4, 0x1
.L801B04E8:
    addu $s4, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC8
    bne $v0, $zero, .L801B0248
     sll $v0, $s4, 16
    lw $ra, 0x6C($sp)
    lw $s6, 0x68($sp)
    lw $s5, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_suna 801B052C RunSandGrains
# WHAT IT DOES: Runs the grains of the stream: draws them, starts new ones and ends old ones.
# HOW: Eight new ones in each of the frames 1 to 39, at random angles and distances. All turn round the middle by the same angle. When the last one
#      has ended, so does the task.
# Entry: nothing; the running task is the stream. Exit: the table of grains is brought up to date.
.section .text.RunSandGrains, "ax", @progbits
.globl RunSandGrains
RunSandGrains:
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
    jal DrawSandGrains
     addu $a0, $s2, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B06E0
     nop
    lhu $v0, 0x1A($s2)
    lhu $v1, 0x2($s2)
    addiu $v0, $v0, 0x8
    addiu $v1, $v1, -0x1
    sltiu $v1, $v1, 0x27
    beq $v1, $zero, .L801B05F8
     sh $v0, 0x1A($s2)
    addu $s1, $zero, $zero
.L801B0594:
    jal TakeSandGrain
     nop
    addu $s0, $v0, $zero
    beq $s0, $zero, .L801B05E0
     addiu $v0, $s1, 0x1
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B05C4
     sra $v0, $v0, 9
    addiu $v0, $v1, 0x1FF
    sra $v0, $v0, 9
.L801B05C4:
    sll $v0, $v0, 9
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0x2($s0)
    andi $v0, $v0, 0xFFF
    sh $v0, 0x4($s0)
    addiu $v0, $s1, 0x1
.L801B05E0:
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L801B0594
     nop
.L801B05F8:
    addu $s1, $zero, $zero
    addu $a1, $zero, $zero
    lui $a3, %hi(sand_grains)
    addiu $a3, $a3, %lo(sand_grains)
    ori $a2, $zero, 0x19
    sll $v0, $s1, 16
.L801B0610:
    sra $a0, $v0, 13
    lui $at, %hi(sand_grains)
    addiu $at, $at, %lo(sand_grains)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B0698
     addiu $v0, $s1, 0x1
    lui $at, %hi(D_801BA62C)
    addiu $at, $at, %lo(D_801BA62C)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x80
    lui $at, %hi(D_801BA62C)
    addiu $at, $at, %lo(D_801BA62C)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_801BA62E)
    addiu $at, $at, %lo(D_801BA62E)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addu $v1, $a0, $a3
    addiu $v0, $v0, 0x1
    sh $v0, 0x6($v1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $a2, .L801B0694
     addiu $a1, $a1, 0x1
    lui $at, %hi(sand_grains)
    addiu $at, $at, %lo(sand_grains)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
.L801B0694:
    addiu $v0, $s1, 0x1
.L801B0698:
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC8
    bne $v0, $zero, .L801B0610
     sll $v0, $s1, 16
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x29
    bne $v0, $zero, .L801B06E0
     sll $v0, $a1, 16
    bne $v0, $zero, .L801B06E0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B06E0:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_suna 801B06FC DrawSandCloud
# WHAT IT DOES: Draws the cloud of sand from the attacker to the targets.
# HOW: A model that turns round its own length, is as long as the way between the two and gets wider. Its fade goes up in the first 8 frames and
#      down again after frame 45.
# Entry: nothing; the running task holds place, turn, length and width. Exit: the packet pointer moves on.
.section .text.DrawSandCloud, "ax", @progbits
.globl DrawSandCloud
DrawSandCloud:
    addiu $sp, $sp, -0x60
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    addiu $a0, $s1, 0xC
    subu $v0, $zero, $v0
    sll $v0, $v0, 7
    jal RotMatrixYXZ
     sh $v0, 0xC($s1)
    addiu $a0, $sp, 0x10
    lh $v0, 0x18($s1)
    lui $a2, %hi(D_801BA60C)
    addiu $a2, $a2, %lo(D_801BA60C)
    sw $v0, 0x0($a2)
    lh $v1, 0x1A($s1)
    addiu $a1, $a2, -0x4
    addiu $v1, $v1, 0x100
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(D_801BA610)
    sw $v0, %lo(D_801BA610)($at)
    jal ScaleMatrix
     sw $v0, -0x4($a2)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v1, %hi(D_801BA622)
    addiu $v1, $v1, %lo(D_801BA622)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(sand_cloud_fade)
    lhu $v0, %lo(sand_cloud_fade)($v0)
    lui $a3, %hi(sand_blast_packet_pointer)
    lw $a3, %lo(sand_blast_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 4
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(sand_blast_packet_pointer)
    sw $v0, %lo(sand_blast_packet_pointer)($at)
    bne $v1, $zero, .L801B0894
     nop
    lhu $v0, 0x1A($s1)
    lh $v1, 0x2($s1)
    addiu $v0, $v0, 0x8
    slti $v1, $v1, 0x8
    beq $v1, $zero, .L801B0844
     sh $v0, 0x1A($s1)
    lui $v0, %hi(sand_cloud_fade)
    lhu $v0, %lo(sand_cloud_fade)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(sand_cloud_fade)
    sh $v0, %lo(sand_cloud_fade)($at)
.L801B0844:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x2E
    bne $v0, $zero, .L801B0870
     ori $v1, $zero, 0x35
    lui $v0, %hi(sand_cloud_fade)
    lhu $v0, %lo(sand_cloud_fade)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(sand_cloud_fade)
    sh $v0, %lo(sand_cloud_fade)($at)
.L801B0870:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0894
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0894:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_suna 801B08AC RunSandBlast
# WHAT IT DOES: Runs Sand Blast.
# HOW: The first frame starts the stream of grains and the cloud, both turned to the targets' middle, the cloud as long as the way there. Frames 32
#      to 38 start two sparks each near every target, and all targets are hit in frame 35. The task ends after 50 frames.
# Entry: nothing; the running task holds the start in place and the targets' middle in step. Exit: nothing.
.section .text.RunSandBlast, "ax", @progbits
.globl RunSandBlast
RunSandBlast:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x38
    sw $s3, 0x24($sp)
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0CA8
     addu $s2, $v0, $s3
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B0A84
     nop
    lh $v1, 0xC($s2)
    lh $a0, 0x4($s2)
    lh $v0, 0x10($s2)
    lh $a1, 0x8($s2)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    lui $a0, %hi(RunSandGrains)
    addiu $a0, $a0, %lo(RunSandGrains)
    jal StartEffectTask
     addu $s0, $v0, $zero
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s3
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    lui $a0, 0x6666
    sh $v0, 0x8($s1)
    lh $v1, 0xC($s2)
    lh $v0, 0x4($s2)
    ori $a0, $a0, 0x6667
    subu $v1, $v1, $v0
    mult $v1, $a0
    sh $zero, 0xE($s1)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0xC($s1)
    lh $v1, 0x10($s2)
    lh $v0, 0x8($s2)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    sh $zero, 0x1A($s1)
    lui $a0, %hi(DrawSandCloud)
    addiu $a0, $a0, %lo(DrawSandCloud)
    addu $v0, $s0, $zero
    sra $v1, $v1, 31
    sh $v0, 0x14($s1)
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    jal StartEffectTask
     sh $v0, 0x10($s1)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s3
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    addiu $s0, $s0, -0x400
    sh $v0, 0x6($s1)
    lhu $v1, 0x8($s2)
    ori $v0, $zero, 0x400
    sh $v0, 0x10($s1)
    sh $s0, 0xE($s1)
    sh $v1, 0x8($s1)
    lhu $v1, 0xC($s2)
    lhu $v0, 0x4($s2)
    nop
    subu $v1, $v1, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x10($sp)
    lhu $v1, 0x10($s2)
    lhu $v0, 0x8($s2)
    nop
    subu $v1, $v1, $v0
    mflo $a1
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x14($sp)
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    lui $a0, 0x5D9F
    ori $a0, $a0, 0x7391
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 8
    mult $v1, $a0
    sra $v1, $v1, 31
    sh $zero, 0x1A($s1)
    mfhi $v0
    sra $v0, $v0, 10
    subu $v0, $v0, $v1
    sh $v0, 0x18($s1)
.L801B0A84:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x23
    bne $v1, $v0, .L801B0ADC
     nop
    addu $s3, $zero, $zero
.L801B0A98:
    lui $v1, %hi(sand_blast_targets)
    lh $v1, %lo(sand_blast_targets)($v1)
    sll $v0, $s3, 16
    sra $a0, $v0, 16
    srav $v1, $v1, $a0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B0AC4
     addiu $v0, $s3, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s3, 0x1
.L801B0AC4:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0A98
     nop
.L801B0ADC:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x20
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L801B0C84
     nop
    addu $s3, $zero, $zero
    lui $s4, 0x1062
    ori $s4, $s4, 0x4DD3
.L801B0B00:
    lui $v1, %hi(sand_blast_targets)
    lh $v1, %lo(sand_blast_targets)($v1)
    sll $v0, $s3, 16
    sra $a0, $v0, 16
    srav $v1, $v1, $a0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B0C6C
     addiu $v0, $s3, 0x1
    addu $s6, $zero, $zero
    addu $s0, $a0, $zero
    sll $v0, $s0, 1
    addu $s5, $v0, $s0
.L801B0B30:
    lui $a0, %hi(DrawSandBlastSpark)
    addiu $a0, $a0, %lo(DrawSandBlastSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    addu $a0, $s0, $zero
    sll $v0, $s5, 5
    subu $v0, $v0, $s5
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    jal func_80042DA8
     nop
    mult $v0, $s4
    lhu $a1, 0x4($s1)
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
    jal func_80042DA8
     sh $a1, 0x4($s1)
    mult $v0, $s4
    lhu $a1, 0x6($s1)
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
    jal func_80042DA8
     sh $a1, 0x6($s1)
    mult $v0, $s4
    lhu $a1, 0x8($s1)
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
    jal func_80042DA8
     sh $a1, 0x8($s1)
    addiu $v1, $s6, 0x1
    addu $s6, $v1, $zero
    andi $v0, $v0, 0x3
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x2
    bne $v1, $zero, .L801B0B30
     sh $v0, 0x16($s1)
    addiu $v0, $s3, 0x1
.L801B0C6C:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0B00
     nop
.L801B0C84:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x32
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0CA8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0CA8:
    lw $ra, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_suna 801B0CD4 DoNothingForSandBlast
# WHAT IT DOES: Nothing.
# HOW: It returns at once. Nothing known in the program calls it.
# Entry: nothing. Exit: nothing.
.section .text.DoNothingForSandBlast, "ax", @progbits
.globl DoNothingForSandBlast
DoNothingForSandBlast:
    jr $ra
     nop

# @routine m_suna 801B0CDC StartSandBlastEffect
# WHAT IT DOES: Starts the attack Sand Blast.
# HOW: Starts the task for the packet buffers, sends two sets of pictures to the texture memory and frees all grains. The task that runs the attack
#      gets the part of the attacker's body the sand comes from and the middle of all targets. Nothing known in the program calls this
#      routine.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartSandBlastEffect, "ax", @progbits
.globl StartSandBlastEffect
StartSandBlastEffect:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(SandBlastPacketBufferTask)
    addiu $a0, $a0, %lo(SandBlastPacketBufferTask)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    lui $a0, %hi(sand_blast_textures)
    addiu $a0, $a0, %lo(sand_blast_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(sand_blast_more_textures)
    addiu $a0, $a0, %lo(sand_blast_more_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $v1, $zero, $zero
    sll $v0, $v1, 16
.L801B0D3C:
    sra $v0, $v0, 13
    lui $at, %hi(sand_grains)
    addiu $at, $at, %lo(sand_grains)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $v0, $v1, 0x1
    addu $v1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC8
    bne $v0, $zero, .L801B0D3C
     sll $v0, $v1, 16
    lui $a0, %hi(RunSandBlast)
    addiu $a0, $a0, %lo(RunSandBlast)
    lui $at, %hi(sand_blast_targets)
    sh $s2, %lo(sand_blast_targets)($at)
    jal StartEffectTask
     nop
    addu $a0, $s1, $zero
    sll $a1, $s1, 1
    addu $a1, $a1, $s1
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $s1
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(D_80151917)
    addiu $at, $at, %lo(D_80151917)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s2, $zero
    jal GetTargetsCentre
     addiu $a1, $s0, 0xC
    ori $a0, $zero, 0x69
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
