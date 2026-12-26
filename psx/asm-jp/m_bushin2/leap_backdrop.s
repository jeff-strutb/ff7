# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_bushin2 801B0094 SetOmnislashBackdropMatrix
# WHAT IT DOES: Sets the matrix for the backdrop from a place, a turn and a size.
# HOW: The place is in front of the camera, so the matrix of the camera is not used. All three axes get the same size.
# Entry: the place, the turn, the size (0x1000 is 1). Exit: the address of the matrix; it is the present matrix as well.
.section .text.SetOmnislashBackdropMatrix, "ax", @progbits
.globl SetOmnislashBackdropMatrix
SetOmnislashBackdropMatrix:
    addiu $sp, $sp, -0x30
    sw $s2, 0x28($sp)
    addu $s2, $a0, $zero
    addu $a0, $a1, $zero
    sw $s1, 0x24($sp)
    lui $s1, %hi(omnislash_backdrop_matrix)
    addiu $s1, $s1, %lo(omnislash_backdrop_matrix)
    addu $a1, $s1, $zero
    sw $s0, 0x20($sp)
    sw $ra, 0x2C($sp)
    jal RotMatrixYXZ
     addu $s0, $a2, $zero
    addu $a0, $s1, $zero
    addiu $a1, $sp, 0x10
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    sw $s0, 0x18($sp)
    sw $s0, 0x14($sp)
    jal ScaleMatrix
     sw $s0, 0x10($sp)
    lh $v0, 0x0($s2)
    nop
    lui $at, %hi(D_801DB368)
    sw $v0, %lo(D_801DB368)($at)
    lh $v0, 0x2($s2)
    nop
    lui $at, %hi(D_801DB36C)
    sw $v0, %lo(D_801DB36C)($at)
    lh $v0, 0x4($s2)
    nop
    lui $at, %hi(D_801DB370)
    sw $v0, %lo(D_801DB370)($at)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addu $v0, $s1, $zero
    lw $ra, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_bushin2 801B08B4 DrawOmnislashRushStreak
# WHAT IT DOES: Draws one streak of the leap and moves it towards the camera.
# HOW: The middle of the picture is set to 160, 90 for it and then put back. The model points along its flight and is turned to the streak's place
#      on the circle. It is drawn behind everything. The streak ends after 12 frames.
# Entry: nothing; the number of the streak is in a global. Exit: the packet pointer.
.section .text.DrawOmnislashRushStreak, "ax", @progbits
.globl DrawOmnislashRushStreak
DrawOmnislashRushStreak:
    addiu $sp, $sp, -0x70
    addiu $a0, $sp, 0x58
    addiu $a1, $sp, 0x5C
    lui $v0, %hi(omnislash_rush_streak_index)
    lh $v0, %lo(omnislash_rush_streak_index)($v0)
    lui $v1, %hi(omnislash_rush_streaks)
    addiu $v1, $v1, %lo(omnislash_rush_streaks)
    sw $ra, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    jal ReadGeomOffset
     addu $s1, $v0, $v1
    ori $a0, $zero, 0xA0
    jal SetGeomOffset
     ori $a1, $zero, 0x5A
    addiu $a0, $s1, 0xC
    addiu $s0, $sp, 0x30
    jal BuildDirectionMatrix
     addu $a1, $s0, $zero
    addiu $a0, $sp, 0x50
    addiu $v0, $zero, -0x400
    sh $v0, 0x50($sp)
    lhu $v0, 0x14($s1)
    addiu $a1, $sp, 0x10
    sh $zero, 0x54($sp)
    addiu $v0, $v0, 0x400
    jal RotMatrix
     sh $v0, 0x52($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    addiu $a0, $sp, 0x10
    lui $v0, %hi(D_801DB10C)
    addiu $v0, $v0, %lo(D_801DB10C)
    lh $v1, 0x18($s1)
    addiu $a1, $v0, -0x4
    jal ScaleMatrix
     sw $v1, 0x0($v0)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addiu $a0, $sp, 0x10
    jal SetRotMatrix
     sw $v0, 0x2C($sp)
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(omnislash_rush_streak_request)
    addiu $a0, $a0, %lo(omnislash_rush_streak_request)
    ori $a2, $zero, 0x1
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(omnislash_packet_pointer)
    lw $a3, %lo(omnislash_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4070
    lw $a0, 0x58($sp)
    lw $a1, 0x5C($sp)
    lui $at, %hi(omnislash_packet_pointer)
    sw $v0, %lo(omnislash_packet_pointer)($at)
    jal SetGeomOffset
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0A18
     nop
    lhu $v1, 0x8($s1)
    lhu $a0, 0x10($s1)
    lhu $v0, 0x2($s1)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x8($s1)
    ori $v1, $zero, 0xC
    bne $v0, $v1, .L801B0A18
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0A18:
    lw $ra, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_bushin2 801B0A30 DrawOmnislashBackdrop
# WHAT IT DOES: Draws the turning backdrop of the leap before the last blow and starts the streaks that rush through it.
# HOW: One sprite is drawn twice behind everything, at sizes 4 and 3, turning opposite ways. It gets brighter for 16 frames. Each frame starts up
#      to 8 streaks of the list; the number grows with a sine wave. They stand on a circle of 500 to 999 units round the middle and get longer as
#      the frames go by. The task ends after 85 frames.
# Entry: nothing; the running task has the place. Exit: the packet pointer.
.section .text.DrawOmnislashBackdrop, "ax", @progbits
.globl DrawOmnislashBackdrop
DrawOmnislashBackdrop:
    addiu $sp, $sp, -0x60
    sw $ra, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    lui $a1, %hi(D_801B0000)
    addiu $a1, $a1, %lo(D_801B0000)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x33($sp)
    swr $v0, 0x30($sp)
    swl $v1, 0x37($sp)
    swr $v1, 0x34($sp)
    addiu $s3, $sp, 0x30
    addu $a1, $s3, $zero
    ori $a2, $zero, 0x4000
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    addiu $s1, $s4, 0x4
    lh $v0, 0x2($s4)
    addu $a0, $s1, $zero
    subu $v0, $zero, $v0
    sll $v0, $v0, 5
    jal SetOmnislashBackdropMatrix
     sh $v0, 0x34($sp)
    lui $s0, %hi(D_801DB120)
    addiu $s0, $s0, %lo(D_801DB120)
    addiu $s2, $s0, -0x4
    addu $a0, $s2, $zero
    ori $a2, $zero, 0x1
    lui $a3, %hi(omnislash_packet_pointer)
    lw $a3, %lo(omnislash_packet_pointer)($a3)
    lui $v0, %hi(omnislash_backdrop_light)
    lh $v0, %lo(omnislash_backdrop_light)($v0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sll $v0, $v0, 3
    addiu $a1, $a1, 0x4070
    lui $at, %hi(D_801DB122)
    sb $v0, %lo(D_801DB122)($at)
    lui $at, %hi(D_801DB121)
    sb $v0, %lo(D_801DB121)($at)
    jal DrawEffectSpriteFrame
     sb $v0, 0x0($s0)
    addu $a0, $s1, $zero
    addu $a1, $s3, $zero
    lh $v1, 0x2($s4)
    ori $a2, $zero, 0x3000
    lui $at, %hi(omnislash_packet_pointer)
    sw $v0, %lo(omnislash_packet_pointer)($at)
    sll $v1, $v1, 5
    jal SetOmnislashBackdropMatrix
     sh $v1, 0x34($sp)
    addu $a0, $s2, $zero
    ori $a2, $zero, 0x1
    lui $a3, %hi(omnislash_packet_pointer)
    lw $a3, %lo(omnislash_packet_pointer)($a3)
    lui $v0, %hi(omnislash_backdrop_light)
    lh $v0, %lo(omnislash_backdrop_light)($v0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sll $v0, $v0, 3
    addiu $a1, $a1, 0x4070
    lui $at, %hi(D_801DB122)
    sb $v0, %lo(D_801DB122)($at)
    lui $at, %hi(D_801DB121)
    sb $v0, %lo(D_801DB121)($at)
    jal DrawEffectSpriteFrame
     sb $v0, 0x0($s0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(omnislash_packet_pointer)
    sw $v0, %lo(omnislash_packet_pointer)($at)
    bne $v1, $zero, .L801B0D0C
     addu $s3, $zero, $zero
    lh $v0, 0x2($s4)
    nop
    sll $a0, $v0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 1
    jal rsin
     addiu $a0, $a0, 0x400
    sll $v0, $v0, 3
    sra $v0, $v0, 12
    ori $v1, $zero, 0x8
    subu $v1, $v1, $v0
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    blez $v1, .L801B0CBC
     nop
    addu $s5, $v1, $zero
.L801B0BC0:
    jal TakeOmnislashStreak
     nop
    sll $v0, $v0, 16
    sra $v0, $v0, 11
    lui $v1, %hi(omnislash_rush_streaks)
    addiu $v1, $v1, %lo(omnislash_rush_streaks)
    addu $s1, $v0, $v1
    ori $v0, $zero, 0x36B0
    sh $v0, 0x8($s1)
    addiu $v0, $zero, -0x4B0
    sh $zero, 0x4($s1)
    sh $zero, 0x6($s1)
    sh $v0, 0x10($s1)
    lh $v1, 0x2($s4)
    nop
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    addiu $v0, $v0, 0x800
    jal func_80042BE0
     sh $v0, 0x18($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0C24
     addiu $s3, $s3, 0x1
    addiu $v0, $v1, 0xFFF
.L801B0C24:
    sra $s2, $v0, 12
    sll $v0, $s2, 12
    subu $s2, $v1, $v0
    jal func_80042BE0
     sh $s2, 0x14($s1)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    addu $s0, $v0, $zero
    mult $s0, $v1
    addu $a0, $s2, $zero
    sra $v0, $s0, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $v0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $s0, $s0, $v0
    jal rcos
     addiu $s0, $s0, 0x1F4
    mult $v0, $s0
    addu $a0, $s2, $zero
    lhu $v1, 0x4($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rsin
     sh $v1, 0x4($s1)
    mult $v0, $s0
    lhu $v1, 0x6($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    slt $v0, $s3, $s5
    bne $v0, $zero, .L801B0BC0
     sh $v1, 0x6($s1)
.L801B0CBC:
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L801B0CE8
     ori $v1, $zero, 0x55
    lui $v0, %hi(omnislash_backdrop_light)
    lhu $v0, %lo(omnislash_backdrop_light)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(omnislash_backdrop_light)
    sh $v0, %lo(omnislash_backdrop_light)($at)
.L801B0CE8:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0D0C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B0D0C:
    lw $ra, 0x58($sp)
    lw $s5, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_bushin2 801B1FC8 FlashOmnislashScreen
# WHAT IT DOES: Makes the whole picture flash white when the last blow is over.
# HOW: The brightness follows half a sine wave over 20 frames. It would go beyond 255 in the middle and is held there.
# Entry: nothing; the running task counts the frames. Exit: the battle's packet pointer.
.section .text.FlashOmnislashScreen, "ax", @progbits
.globl FlashOmnislashScreen
FlashOmnislashScreen:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(omnislash_flash_light)
    lh $a0, %lo(omnislash_flash_light)($a0)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    addu $a1, $a0, $zero
    jal AddScreenColour
     addu $a2, $a0, $zero
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B2090
     nop
    lh $v0, 0x2($s0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $v0, $a0, 4
    addu $a0, $a0, $v0
    jal rsin
     sll $a0, $a0, 1
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 7
    sra $v1, $v1, 12
    sll $v0, $v1, 16
    sra $a0, $v0, 16
    slti $v0, $a0, 0x100
    lui $at, %hi(omnislash_flash_light)
    sh $v1, %lo(omnislash_flash_light)($at)
    bne $v0, $zero, .L801B2068
     ori $v1, $zero, 0x14
    ori $a0, $zero, 0xFF
.L801B2068:
    lhu $v0, 0x2($s0)
    lui $at, %hi(omnislash_flash_light)
    sh $a0, %lo(omnislash_flash_light)($at)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B2090
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B2090:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_bushin2 801B3388 RunOmnislashStreaks
# WHAT IT DOES: Draws all streaks of the leap, frame by frame, until Omnislash is over.
# HOW: Goes through the 200 places of the list. A streak that has ended gives its place free.
# Entry: nothing. Exit: the list.
.section .text.RunOmnislashStreaks, "ax", @progbits
.globl RunOmnislashStreaks
RunOmnislashStreaks:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    lui $s0, %hi(omnislash_rush_streaks)
    addiu $s0, $s0, %lo(omnislash_rush_streaks)
    sw $s3, 0x1C($sp)
    ori $s3, $zero, 0x1
    sw $s2, 0x18($sp)
    addiu $s2, $zero, -0x1
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x14($sp)
    lui $at, %hi(omnislash_rush_streak_index)
    sh $zero, %lo(omnislash_rush_streak_index)($at)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
.L801B33D0:
    lh $v0, 0x0($s0)
    nop
    bne $v0, $s3, .L801B3400
     nop
    jal DrawOmnislashRushStreak
     nop
    lh $v0, 0x0($s0)
    nop
    bne $v0, $s2, .L801B3400
     nop
    sh $zero, 0x2($s0)
    sh $zero, 0x0($s0)
.L801B3400:
    lui $v0, %hi(omnislash_rush_streak_index)
    lhu $v0, %lo(omnislash_rush_streak_index)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(omnislash_rush_streak_index)
    sh $v0, %lo(omnislash_rush_streak_index)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC8
    bne $v0, $zero, .L801B33D0
     addiu $s0, $s0, 0x20
    lui $v1, %hi(omnislash_over)
    lh $v1, %lo(omnislash_over)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B3444
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B3444:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_bushin2 801B3464 StartOmnislashStreaks
# WHAT IT DOES: Empties the list of the streaks and starts the task that draws them.
# HOW: Sets the state and the frame of all 200 to 0.
# Entry: nothing. Exit: the list.
.section .text.StartOmnislashStreaks, "ax", @progbits
.globl StartOmnislashStreaks
StartOmnislashStreaks:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $v1, %hi(omnislash_rush_streaks)
    addiu $v1, $v1, %lo(omnislash_rush_streaks)
    addu $a0, $zero, $zero
.L801B3478:
    sh $zero, 0x2($v1)
    sh $zero, 0x0($v1)
    addiu $v0, $a0, 0x1
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC8
    bne $v0, $zero, .L801B3478
     addiu $v1, $v1, 0x20
    lui $a0, %hi(RunOmnislashStreaks)
    addiu $a0, $a0, %lo(RunOmnislashStreaks)
    jal StartEffectTask
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_bushin2 801B34BC TakeOmnislashStreak
# WHAT IT DOES: Finds a free place for a streak of the leap and marks it as used.
# HOW: Takes the first one with state 0. When all 200 are used it plays a sound and gives back nothing that was set.
# Entry: nothing. Exit: the number of the place.
.section .text.TakeOmnislashStreak, "ax", @progbits
.globl TakeOmnislashStreak
TakeOmnislashStreak:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $v1, %hi(omnislash_rush_streaks)
    addiu $v1, $v1, %lo(omnislash_rush_streaks)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
.L801B34D4:
    lh $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L801B34F0
     sll $v0, $a0, 16
    sh $a1, 0x0($v1)
    j .L801B351C
     sra $v0, $v0, 16
.L801B34F0:
    addiu $v0, $a0, 0x1
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC8
    bne $v0, $zero, .L801B34D4
     addiu $v1, $v1, 0x20
    ori $a0, $zero, 0x6
    addiu $a1, $zero, -0x1
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B351C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
