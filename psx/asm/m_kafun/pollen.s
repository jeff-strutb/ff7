# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kafun 801B0148 DrawKahunHaze
# WHAT IT DOES: Draws the haze in front of the camera.
# HOW: One large sprite whose place counts from the camera and moves a little each frame. It gets lighter in the first eight of its 45 frames and
#      darker in the last ones.
# Entry: nothing; the running task holds place, size (valueD), step (valueC) and light (stepC). Exit: the packet pointer moves on.
.section .text.DrawKahunHaze, "ax", @progbits
.globl DrawKahunHaze
DrawKahunHaze:
    addiu $sp, $sp, -0x50
    sw $ra, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    lui $a1, %hi(D_801B0000)
    addiu $a1, $a1, %lo(D_801B0000)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x20($sp)
    sw $v1, 0x24($sp)
    sw $a0, 0x28($sp)
    lw $v0, 0xC($a1)
    lw $v1, 0x10($a1)
    lw $a0, 0x14($a1)
    sw $v0, 0x2C($sp)
    sw $v1, 0x30($sp)
    sw $a0, 0x34($sp)
    lw $v0, 0x18($a1)
    lw $v1, 0x1C($a1)
    sw $v0, 0x38($sp)
    sw $v1, 0x3C($sp)
    addiu $s0, $sp, 0x20
    addu $a0, $s0, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x18($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x18($sp)
    sw $v0, 0x14($sp)
    jal ScaleMatrix
     sw $v0, 0x10($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x34($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x38($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    jal SetRotMatrix
     sw $v0, 0x3C($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a2, %hi(D_801D16BC)
    addiu $a2, $a2, %lo(D_801D16BC)
    addiu $a0, $a2, -0x4
    lh $v1, 0x16($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $a1, $a1, 0x70
    lui $at, %hi(D_801D16BE)
    sb $v0, %lo(D_801D16BE)($at)
    lui $at, %hi(D_801D16BD)
    sb $v0, %lo(D_801D16BD)($at)
    sb $v0, 0x0($a2)
    lui $a3, %hi(kahun_packet_pointer)
    lw $a3, %lo(kahun_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     ori $a2, $zero, 0xC
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(kahun_packet_pointer)
    sw $v0, %lo(kahun_packet_pointer)($at)
    bne $v1, $zero, .L801B02F0
     nop
    lhu $v0, 0x4($s1)
    lhu $v1, 0x14($s1)
    lhu $a0, 0x14($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s1)
    lh $v1, 0x2($s1)
    addu $v0, $v0, $a0
    slti $v1, $v1, 0x8
    beq $v1, $zero, .L801B02A8
     sh $v0, 0x6($s1)
    lhu $v0, 0x16($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x16($s1)
.L801B02A8:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x26
    bne $v0, $zero, .L801B02CC
     ori $v1, $zero, 0x2D
    lhu $v0, 0x16($s1)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x16($s1)
.L801B02CC:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B02F0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B02F0:
    lw $ra, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_kafun 801B0388 DrawKahunGrains
# WHAT IT DOES: Draws all grains of the stream, each as one yellow dot.
# HOW: A grain gets farther from the middle as it gets older, and with the stream's own width. Its angle and distance give a place that is turned
#      the way the stream goes; to it comes the stream's start and its step for each frame of the grain's age. After frame 16 it gets darker.
# Entry: the stream's task. Exit: the packet pointer moves on.
.section .text.DrawKahunGrains, "ax", @progbits
.globl DrawKahunGrains
DrawKahunGrains:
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
.L801B03F0:
    sra $s1, $v0, 13
    lui $at, %hi(kahun_grains)
    addiu $at, $at, %lo(kahun_grains)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B06A0
     addiu $v0, $s4, 0x1
    lui $at, %hi(D_801D16EC)
    addiu $at, $at, %lo(D_801D16EC)
    addu $at, $at, $s1
    lh $a0, 0x0($at)
    jal rcos
     nop
    lui $at, %hi(D_801D16EA)
    addiu $at, $at, %lo(D_801D16EA)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    nop
    mult $v0, $v1
    mflo $v1
    lui $at, %hi(D_801D16EE)
    addiu $at, $at, %lo(D_801D16EE)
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
    lui $at, %hi(D_801D16EC)
    addiu $at, $at, %lo(D_801D16EC)
    addu $at, $at, $s1
    lh $a0, 0x0($at)
    jal rsin
     nop
    lui $at, %hi(D_801D16EA)
    addiu $at, $at, %lo(D_801D16EA)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    nop
    mult $v0, $v1
    mflo $v1
    lui $at, %hi(D_801D16EE)
    addiu $at, $at, %lo(D_801D16EE)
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
    lui $at, %hi(D_801D16EE)
    addiu $at, $at, %lo(D_801D16EE)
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
    lui $at, %hi(D_801D16EE)
    addiu $at, $at, %lo(D_801D16EE)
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
    lui $at, %hi(D_801D16EE)
    addiu $at, $at, %lo(D_801D16EE)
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
    lui $s0, %hi(kahun_packet_pointer)
    lw $s0, %lo(kahun_packet_pointer)($s0)
    jal SetTile1
     addu $a0, $s0, $zero
    addu $a0, $s3, $zero
    addiu $a1, $s0, 0x8
    addiu $a2, $sp, 0x44
    ori $v0, $zero, 0x6A
    addu $a3, $s5, $zero
    jal RotTransPers
     sb $v0, 0x7($s0)
    lui $at, %hi(D_801D16EE)
    addiu $at, $at, %lo(D_801D16EE)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    nop
    addu $a1, $v1, $zero
    slti $v1, $v1, 0x11
    bne $v1, $zero, .L801B0648
     addu $a0, $v0, $zero
    ori $v0, $zero, 0x19
    j .L801B064C
     subu $v0, $v0, $a1
.L801B0648:
    ori $v0, $zero, 0x8
.L801B064C:
    addu $a1, $s0, $zero
    sll $v1, $v0, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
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
    lui $at, %hi(kahun_packet_pointer)
    sw $v0, %lo(kahun_packet_pointer)($at)
    addiu $v0, $s4, 0x1
.L801B06A0:
    addu $s4, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC8
    bne $v0, $zero, .L801B03F0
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

# @routine m_kafun 801B06E4 RunKahunGrains
# WHAT IT DOES: Runs the grains of the stream: draws them, starts new ones and ends old ones.
# HOW: Eight new ones in each of the frames 1 to 24, at random angles and distances. All turn round the middle by the same angle. When the last one
#      has ended, so does the task.
# Entry: nothing; the running task is the stream. Exit: the table of grains is brought up to date.
.section .text.RunKahunGrains, "ax", @progbits
.globl RunKahunGrains
RunKahunGrains:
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
    jal DrawKahunGrains
     addu $a0, $s2, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0898
     nop
    lhu $v0, 0x1A($s2)
    lhu $v1, 0x2($s2)
    addiu $v0, $v0, 0x8
    addiu $v1, $v1, -0x1
    sltiu $v1, $v1, 0x18
    beq $v1, $zero, .L801B07B0
     sh $v0, 0x1A($s2)
    addu $s1, $zero, $zero
.L801B074C:
    jal TakeKahunGrain
     nop
    addu $s0, $v0, $zero
    beq $s0, $zero, .L801B0798
     addiu $v0, $s1, 0x1
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B077C
     sra $v0, $v0, 9
    addiu $v0, $v1, 0x1FF
    sra $v0, $v0, 9
.L801B077C:
    sll $v0, $v0, 9
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0x2($s0)
    andi $v0, $v0, 0xFFF
    sh $v0, 0x4($s0)
    addiu $v0, $s1, 0x1
.L801B0798:
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L801B074C
     nop
.L801B07B0:
    addu $s1, $zero, $zero
    addu $a1, $zero, $zero
    lui $a3, %hi(kahun_grains)
    addiu $a3, $a3, %lo(kahun_grains)
    ori $a2, $zero, 0x19
    sll $v0, $s1, 16
.L801B07C8:
    sra $a0, $v0, 13
    lui $at, %hi(kahun_grains)
    addiu $at, $at, %lo(kahun_grains)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B0850
     addiu $v0, $s1, 0x1
    lui $at, %hi(D_801D16EC)
    addiu $at, $at, %lo(D_801D16EC)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x80
    lui $at, %hi(D_801D16EC)
    addiu $at, $at, %lo(D_801D16EC)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_801D16EE)
    addiu $at, $at, %lo(D_801D16EE)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addu $v1, $a0, $a3
    addiu $v0, $v0, 0x1
    sh $v0, 0x6($v1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $a2, .L801B084C
     addiu $a1, $a1, 0x1
    lui $at, %hi(kahun_grains)
    addiu $at, $at, %lo(kahun_grains)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
.L801B084C:
    addiu $v0, $s1, 0x1
.L801B0850:
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC8
    bne $v0, $zero, .L801B07C8
     sll $v0, $s1, 16
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1A
    bne $v0, $zero, .L801B0898
     sll $v0, $a1, 16
    bne $v0, $zero, .L801B0898
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0898:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_kafun 801B0A64 RunKahun
# WHAT IT DOES: Runs the pollen against one target.
# HOW: The first frame starts the stream and its swirl, turned to the target and as long as the way there, and the haze. The frames 33 to 43 start
#      two sprites each at random places round the target. The hit comes in frame 40, and frame 50 is the end.
# Entry: nothing; the running task holds the start in place and the target's middle in step. Exit: nothing.
.section .text.RunKahun, "ax", @progbits
.globl RunKahun
RunKahun:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x30
    sw $s3, 0x24($sp)
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0DF4
     addu $s2, $v0, $s3
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B0C80
     nop
    lh $v1, 0xC($s2)
    lh $a0, 0x4($s2)
    lh $v0, 0x10($s2)
    lh $a1, 0x8($s2)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    lui $a0, %hi(RunKahunGrains)
    addiu $a0, $a0, %lo(RunKahunGrains)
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
    lui $a0, %hi(DrawKahunCone)
    addiu $a0, $a0, %lo(DrawKahunCone)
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
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B0C80
     nop
    lui $a0, %hi(DrawKahunHaze)
    addiu $a0, $a0, %lo(DrawKahunHaze)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s3
    addiu $v0, $zero, -0x64
    sh $v0, 0x6($s1)
    ori $v0, $zero, 0x7D0
    sh $v0, 0x8($s1)
    ori $v0, $zero, 0xF00
    sh $v0, 0x18($s1)
    ori $v0, $zero, 0x6
    sh $zero, 0x4($s1)
    sh $v0, 0x14($s1)
    sh $zero, 0x16($s1)
.L801B0C80:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x28
    bne $v1, $v0, .L801B0C9C
     nop
    lh $a0, 0x1C($s2)
    jal ShowTargetHit
     nop
.L801B0C9C:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x21
    sltiu $v0, $v0, 0xB
    beq $v0, $zero, .L801B0DD0
     nop
    addu $s3, $zero, $zero
    lui $s0, 0x5D9F
    ori $s0, $s0, 0x7391
.L801B0CC0:
    lui $a0, %hi(DrawKahunPuff)
    addiu $a0, $a0, %lo(DrawKahunPuff)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s1, $v0, $v1
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    lhu $a0, 0xC($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x2BC
    jal func_80042DA8
     sh $a0, 0x4($s1)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    lhu $a0, 0xE($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x2BC
    jal func_80042DA8
     sh $a0, 0x6($s1)
    mult $v0, $s0
    addiu $a1, $s3, 0x1
    addu $s3, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x2
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    lhu $a0, 0x10($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x2BC
    bne $a1, $zero, .L801B0CC0
     sh $a0, 0x8($s1)
.L801B0DD0:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x32
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0DF4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0DF4:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_kafun 801B0E14 StartKahunOnTarget
# WHAT IT DOES: Starts the pollen against one target.
# HOW: It comes from one of the attacker's parts, chosen by the entry that started the attack. All grains are freed.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.StartKahunOnTarget, "ax", @progbits
.globl StartKahunOnTarget
StartKahunOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunKahun)
    addiu $a0, $a0, %lo(RunKahun)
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
    lui $a1, %hi(actor_part_numbers)
    addiu $a1, $a1, %lo(actor_part_numbers)
    addu $v1, $v1, $a1
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    lui $a2, %hi(kahun_attacker_part)
    lh $a2, %lo(kahun_attacker_part)($a2)
    addu $s0, $s0, $v0
    addu $v1, $v1, $a2
    lbu $a1, 0x0($v1)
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
    addu $v1, $zero, $zero
    sh $s1, 0x1C($s0)
    sll $v0, $v1, 16
.L801B0ED0:
    sra $v0, $v0, 13
    lui $at, %hi(kahun_grains)
    addiu $at, $at, %lo(kahun_grains)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $v0, $v1, 0x1
    addu $v1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC8
    bne $v0, $zero, .L801B0ED0
     sll $v0, $v1, 16
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_kafun 801B0F18 StartKahunTargets
# WHAT IT DOES: Starts the pollen from the part of the attacker that is set at first.
# HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, starts one attack for each target with four frames between
#      them, and plays the sound. Nothing is known to call it directly.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartKahunTargets, "ax", @progbits
.globl StartKahunTargets
StartKahunTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(KahunPacketBufferTask)
    addiu $a0, $a0, %lo(KahunPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(kahun_textures)
    addiu $a0, $a0, %lo(kahun_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartKahunOnTarget)
    addiu $a3, $a3, %lo(StartKahunOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x69
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_kafun 801B0F94 StartKahunTargetsPart9
# WHAT IT DOES: Starts the pollen from the tenth part in the attacker's list.
# HOW: As StartKahunTargets, but sets the part's number at the end. Nothing is known to call it directly.
# Entry: the targets as bits, the attacker's number. Exit: the part the pollen comes from is set.
.section .text.StartKahunTargetsPart9, "ax", @progbits
.globl StartKahunTargetsPart9
StartKahunTargetsPart9:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(KahunPacketBufferTask)
    addiu $a0, $a0, %lo(KahunPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(kahun_textures)
    addiu $a0, $a0, %lo(kahun_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartKahunOnTarget)
    addiu $a3, $a3, %lo(StartKahunOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x69
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    ori $v0, $zero, 0x9
    lui $at, %hi(kahun_attacker_part)
    sh $v0, %lo(kahun_attacker_part)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
