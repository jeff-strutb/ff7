# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_awa 801B0560 NewFoamBubble
# WHAT IT DOES: Finds a free place for a bubble and marks it as used.
# HOW: Goes through the table from the front.
# Entry: nothing. Exit: the bubble with its age set to 0, or NULL when all are used.
.section .text.NewFoamBubble, "ax", @progbits
.globl NewFoamBubble
NewFoamBubble:
    addu $a0, $zero, $zero
    ori $a2, $zero, 0x1
    lui $a1, %hi(foam_bubbles)
    addiu $a1, $a1, %lo(foam_bubbles)
    sll $v0, $a0, 16
.L801B0574:
    sra $v1, $v0, 13
    lui $at, %hi(foam_bubbles)
    addiu $at, $at, %lo(foam_bubbles)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L801B05BC
     addiu $v0, $a0, 0x1
    lui $at, %hi(foam_bubbles)
    addiu $at, $at, %lo(foam_bubbles)
    addu $at, $at, $v1
    sh $a2, 0x0($at)
    lui $at, %hi(D_801C986E)
    addiu $at, $at, %lo(D_801C986E)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    j .L801B05D8
     addu $v0, $v1, $a1
.L801B05BC:
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC8
    bne $v0, $zero, .L801B0574
     sll $v0, $a0, 16
    addu $v0, $zero, $zero
.L801B05D8:
    jr $ra
     nop

# @routine m_awa 801B05E0 DrawFoamBubbles
# WHAT IT DOES: Draws all bubbles of the stream.
# HOW: A bubble gets farther from the middle as it gets older, and with the stream's own width. Its angle and distance give a place
#      that is turned the way the stream goes; to it comes the stream's start and its step for each frame of the bubble's age.
#      After frame 16 it gets darker, and it gets larger all the time.
# Entry: the stream's task. Exit: the packet pointer moves on.
.section .text.DrawFoamBubbles, "ax", @progbits
.globl DrawFoamBubbles
DrawFoamBubbles:
    addiu $sp, $sp, -0x70
    sw $s2, 0x58($sp)
    addu $s2, $a0, $zero
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x20
    sw $s3, 0x5C($sp)
    addu $s3, $zero, $zero
    sw $s5, 0x64($sp)
    lui $s5, 0x6666
    ori $s5, $s5, 0x6667
    sw $ra, 0x68($sp)
    sw $s4, 0x60($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sh $zero, 0x14($sp)
    sh $zero, 0x10($sp)
    lhu $v0, 0x14($s2)
    lui $s4, %hi(D_801C983C)
    addiu $s4, $s4, %lo(D_801C983C)
    jal RotMatrixYXZ
     sh $v0, 0x12($sp)
    sw $zero, 0x3C($sp)
    sw $zero, 0x38($sp)
    sw $zero, 0x34($sp)
    sll $v0, $s3, 16
.L801B0644:
    sra $s1, $v0, 13
    lui $at, %hi(foam_bubbles)
    addiu $at, $at, %lo(foam_bubbles)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B08C4
     addiu $v0, $s3, 0x1
    lui $at, %hi(D_801C986C)
    addiu $at, $at, %lo(D_801C986C)
    addu $at, $at, $s1
    lh $a0, 0x0($at)
    jal rcos
     nop
    lui $at, %hi(D_801C986A)
    addiu $at, $at, %lo(D_801C986A)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    nop
    mult $v0, $v1
    mflo $v1
    lui $at, %hi(D_801C986E)
    addiu $at, $at, %lo(D_801C986E)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    mult $v1, $v0
    mflo $a0
    mult $a0, $s5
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
    lui $at, %hi(D_801C986C)
    addiu $at, $at, %lo(D_801C986C)
    addu $at, $at, $s1
    lh $a0, 0x0($at)
    jal rsin
     nop
    lui $at, %hi(D_801C986A)
    addiu $at, $at, %lo(D_801C986A)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    nop
    mult $v0, $v1
    mflo $v1
    lui $at, %hi(D_801C986E)
    addiu $at, $at, %lo(D_801C986E)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    mult $v1, $v0
    mflo $a0
    mult $a0, $s5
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
    addiu $a0, $sp, 0x18
    addu $a1, $a0, $zero
    jal RotTransSV
     addiu $a2, $sp, 0x40
    lhu $v1, 0xC($s2)
    lui $at, %hi(D_801C986E)
    addiu $at, $at, %lo(D_801C986E)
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
    lui $at, %hi(D_801C986E)
    addiu $at, $at, %lo(D_801C986E)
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
    lui $at, %hi(D_801C986E)
    addiu $at, $at, %lo(D_801C986E)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    nop
    mult $v1, $v0
    lhu $a0, 0x1C($sp)
    lhu $v1, 0x8($s2)
    mflo $v0
    addu $v1, $v1, $v0
    addu $a0, $a0, $v1
    sh $a0, 0x1C($sp)
    lui $at, %hi(D_801C986E)
    addiu $at, $at, %lo(D_801C986E)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x11
    bne $v0, $zero, .L801B0854
     ori $s0, $zero, 0x8
    ori $v0, $zero, 0x19
    subu $s0, $v0, $v1
.L801B0854:
    addiu $a0, $sp, 0x18
    sll $v0, $s3, 16
    sra $v0, $v0, 13
    lui $at, %hi(D_801C986E)
    addiu $at, $at, %lo(D_801C986E)
    addu $at, $at, $v0
    lh $a1, 0x0($at)
    addu $a2, $zero, $zero
    sll $a1, $a1, 6
    addiu $a1, $a1, 0x800
    sll $a1, $a1, 16
    jal PlaceScaledBillboard
     sra $a1, $a1, 16
    sll $v0, $s0, 4
    addiu $a0, $s4, -0x4
    ori $a2, $zero, 0xC
    sb $v0, 0x2($s4)
    sb $v0, 0x1($s4)
    sb $v0, 0x0($s4)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(foam_packet)
    lw $a3, %lo(foam_packet)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(foam_packet)
    sw $v0, %lo(foam_packet)($at)
    addiu $v0, $s3, 0x1
.L801B08C4:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC8
    bne $v0, $zero, .L801B0644
     sll $v0, $s3, 16
    lw $ra, 0x68($sp)
    lw $s5, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_awa 801B0904 RunFoamBubbles
# WHAT IT DOES: Runs the bubbles of the stream: draws them, starts new ones and ends old ones.
# HOW: Four new ones in each of the frames 1 to 24, at random angles and distances. All turn round the middle by the same angle. When
#      the last one has ended, so does the task.
# Entry: nothing; the running task is the stream. Exit: the table of bubbles is brought up to date.
.section .text.RunFoamBubbles, "ax", @progbits
.globl RunFoamBubbles
RunFoamBubbles:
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
    jal DrawFoamBubbles
     addu $a0, $s2, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0AE8
     nop
    lhu $v0, 0x1A($s2)
    lhu $v1, 0x2($s2)
    addiu $v0, $v0, 0x8
    addiu $v1, $v1, -0x1
    sltiu $v1, $v1, 0x18
    beq $v1, $zero, .L801B0A00
     sh $v0, 0x1A($s2)
    addu $s1, $zero, $zero
.L801B096C:
    jal NewFoamBubble
     nop
    addu $s0, $v0, $zero
    beq $s0, $zero, .L801B09E8
     addiu $v0, $s1, 0x1
    jal func_80042BE0
     nop
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x2($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B09D8
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B09D8:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x4($s0)
    addiu $v0, $s1, 0x1
.L801B09E8:
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L801B096C
     nop
.L801B0A00:
    addu $s1, $zero, $zero
    addu $a1, $zero, $zero
    lui $a3, %hi(foam_bubbles)
    addiu $a3, $a3, %lo(foam_bubbles)
    ori $a2, $zero, 0x19
    sll $v0, $s1, 16
.L801B0A18:
    sra $a0, $v0, 13
    lui $at, %hi(foam_bubbles)
    addiu $at, $at, %lo(foam_bubbles)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B0AA0
     addiu $v0, $s1, 0x1
    lui $at, %hi(D_801C986C)
    addiu $at, $at, %lo(D_801C986C)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x80
    lui $at, %hi(D_801C986C)
    addiu $at, $at, %lo(D_801C986C)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_801C986E)
    addiu $at, $at, %lo(D_801C986E)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addu $v1, $a0, $a3
    addiu $v0, $v0, 0x1
    sh $v0, 0x6($v1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $a2, .L801B0A9C
     addiu $a1, $a1, 0x1
    lui $at, %hi(foam_bubbles)
    addiu $at, $at, %lo(foam_bubbles)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
.L801B0A9C:
    addiu $v0, $s1, 0x1
.L801B0AA0:
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC8
    bne $v0, $zero, .L801B0A18
     sll $v0, $s1, 16
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1A
    bne $v0, $zero, .L801B0AE8
     sll $v0, $a1, 16
    bne $v0, $zero, .L801B0AE8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0AE8:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_awa 801B0B04 DrawFoamSwirl
# WHAT IT DOES: Draws the swirl from the one actor to the other.
# HOW: A model that turns round its own length, is as long as the way between the two and gets wider. It gets lighter in
#      the first eight frames and darker in the last eight.
# Entry: nothing; the running task holds place, turn, length and width. Exit: the packet pointer moves on.
.section .text.DrawFoamSwirl, "ax", @progbits
.globl DrawFoamSwirl
DrawFoamSwirl:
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
    lui $a2, %hi(D_801C984C)
    addiu $a2, $a2, %lo(D_801C984C)
    sw $v0, 0x0($a2)
    lh $v1, 0x1A($s1)
    addiu $a1, $a2, -0x4
    addiu $v1, $v1, 0x100
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(D_801C9850)
    sw $v0, %lo(D_801C9850)($at)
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
    lui $v1, %hi(D_801C9862)
    addiu $v1, $v1, %lo(D_801C9862)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(foam_swirl_light)
    lhu $v0, %lo(foam_swirl_light)($v0)
    lui $a3, %hi(foam_packet)
    lw $a3, %lo(foam_packet)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 4
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(foam_packet)
    sw $v0, %lo(foam_packet)($at)
    bne $v1, $zero, .L801B0C9C
     nop
    lhu $v0, 0x1A($s1)
    lh $v1, 0x2($s1)
    addiu $v0, $v0, 0x8
    slti $v1, $v1, 0x8
    beq $v1, $zero, .L801B0C4C
     sh $v0, 0x1A($s1)
    lui $v0, %hi(foam_swirl_light)
    lhu $v0, %lo(foam_swirl_light)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(foam_swirl_light)
    sh $v0, %lo(foam_swirl_light)($at)
.L801B0C4C:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x26
    bne $v0, $zero, .L801B0C78
     ori $v1, $zero, 0x2D
    lui $v0, %hi(foam_swirl_light)
    lhu $v0, %lo(foam_swirl_light)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(foam_swirl_light)
    sh $v0, %lo(foam_swirl_light)($at)
.L801B0C78:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0C9C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0C9C:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop
