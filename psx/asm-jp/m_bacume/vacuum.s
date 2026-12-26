# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_bacume 801B008C DrawVacuumStreak
# WHAT IT DOES: Draws one streak of light and makes it older.
# HOW: An upright strip between the streak's two places. It grows higher and darker with its age; the older end is one step ahead in both. It gives
#      its place back after 8 frames. While the battle is paused it is drawn but does not get older.
# Entry: the streak. Exit: the packet pointer moves on.
.section .text.DrawVacuumStreak, "ax", @progbits
.globl DrawVacuumStreak
DrawVacuumStreak:
    addiu $sp, $sp, -0x68
    sw $s3, 0x5C($sp)
    addu $s3, $a0, $zero
    sw $s2, 0x58($sp)
    lui $s2, %hi(battle_camera_matrix)
    addiu $s2, $s2, %lo(battle_camera_matrix)
    sw $ra, 0x60($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    lh $v1, 0x2($s3)
    addu $a0, $s2, $zero
    addiu $v0, $v1, 0x1
    sll $s0, $v0, 4
    subu $s0, $s0, $v0
    sll $s0, $s0, 1
    addiu $s0, $s0, 0x1E
    sll $s1, $v1, 4
    subu $s1, $s1, $v1
    sll $s1, $s1, 1
    jal SetRotMatrix
     addiu $s1, $s1, 0x1E
    jal SetTransMatrix
     addu $a0, $s2, $zero
    lhu $v0, 0x4($s3)
    nop
    sh $v0, 0x28($sp)
    lhu $v0, 0x6($s3)
    nop
    subu $v0, $v0, $s0
    sh $v0, 0x2A($sp)
    lhu $v0, 0x8($s3)
    nop
    sh $v0, 0x2C($sp)
    lhu $v0, 0xC($s3)
    nop
    sh $v0, 0x30($sp)
    lhu $v0, 0xE($s3)
    nop
    subu $v0, $v0, $s1
    sh $v0, 0x32($sp)
    lhu $v0, 0x10($s3)
    nop
    sh $v0, 0x34($sp)
    lhu $v0, 0x4($s3)
    lui $s2, 0x3A00
    sh $v0, 0x38($sp)
    lhu $v0, 0x6($s3)
    addiu $a0, $sp, 0x28
    addu $s0, $s0, $v0
    sh $s0, 0x3A($sp)
    lhu $v0, 0x8($s3)
    addiu $a1, $sp, 0x30
    sh $v0, 0x3C($sp)
    lhu $v0, 0xC($s3)
    addiu $a2, $sp, 0x38
    sh $v0, 0x40($sp)
    lhu $v0, 0xE($s3)
    lui $s0, %hi(vacuum_packet_pointer)
    lw $s0, %lo(vacuum_packet_pointer)($s0)
    addu $s1, $s1, $v0
    sh $s1, 0x42($sp)
    lhu $v0, 0x10($s3)
    addiu $a3, $sp, 0x40
    sh $v0, 0x44($sp)
    addiu $v0, $s0, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $s0, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s0, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s0, 0x20
    sw $v0, 0x1C($sp)
    addiu $v0, $sp, 0x48
    sw $v0, 0x20($sp)
    addiu $v0, $sp, 0x4C
    jal RotAverage4
     sw $v0, 0x24($sp)
    addu $a3, $v0, $zero
    blez $a3, .L801B023C
     addu $a1, $s0, $zero
    lui $a0, 0xFFEF
    ori $a0, $a0, 0xEFF0
    lui $v0, 0x800
    lh $a2, 0x2($s3)
    ori $v1, $zero, 0x8
    sw $v0, 0x0($s0)
    subu $v1, $v1, $a2
    sll $v0, $v1, 8
    addu $v0, $v0, $v1
    sll $v0, $v0, 8
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $s2, $v0, $s2
    addu $a0, $s2, $a0
    sw $a0, 0x14($s0)
    sw $a0, 0x4($s0)
    sra $a0, $a3, 2
    sll $a0, $a0, 2
    sw $s2, 0x1C($s0)
    sw $s2, 0xC($s0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s0, 0x24
    lui $at, %hi(vacuum_packet_pointer)
    sw $v0, %lo(vacuum_packet_pointer)($at)
.L801B023C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0274
     ori $v1, $zero, 0x8
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0274
     nop
    sh $zero, 0x0($s3)
.L801B0274:
    lw $ra, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_bacume 801B0294 DrawVacuumStreaks
# WHAT IT DOES: Draws all streaks of light there are.
# HOW: Goes through the table, passes over the free places and counts the rest.
# Entry: nothing. Exit: how many streaks were drawn.
.section .text.DrawVacuumStreaks, "ax", @progbits
.globl DrawVacuumStreaks
DrawVacuumStreaks:
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s1, 0x14($sp)
    lui $s1, %hi(vacuum_streaks)
    addiu $s1, $s1, %lo(vacuum_streaks)
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $ra, 0x20($sp)
.L801B02C0:
    lui $at, %hi(vacuum_streaks)
    addiu $at, $at, %lo(vacuum_streaks)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B02E8
     addiu $s0, $s0, 0x14
    jal DrawVacuumStreak
     addu $a0, $s1, $zero
    addiu $s3, $s3, 0x1
.L801B02E8:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0xC8
    bne $v0, $zero, .L801B02C0
     addiu $s1, $s1, 0x14
    addu $v0, $s3, $zero
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_bacume 801B0368 DrawVacuumBall
# WHAT IT DOES: Draws one ball of air and moves it to the tip of the cone.
# HOW: The ball's way from the tip is turned with the cone. The way across gets a quarter shorter in every frame, the way along by 300. The sprite
#      has two pictures that change in every frame. It ends after 10 frames.
# Entry: nothing; the running task holds the flight. Exit: the packet pointer moves on.
.section .text.DrawVacuumBall, "ax", @progbits
.globl DrawVacuumBall
DrawVacuumBall:
    addiu $sp, $sp, -0x60
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0xC($s1)
    addiu $s0, $sp, 0x18
    sh $v0, 0x10($sp)
    lhu $v0, 0xE($s1)
    addu $a1, $s0, $zero
    sh $v0, 0x12($sp)
    lhu $v0, 0x10($s1)
    addiu $a0, $s1, 0x14
    jal RotMatrixYXZ
     sh $v0, 0x14($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    jal SetRotMatrix
     sw $v0, 0x34($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x10
    addu $a1, $a0, $zero
    jal RotTransSV
     addiu $a2, $sp, 0x38
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x2000
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $t0, %hi(D_801B6ECC)
    addiu $t0, $t0, %lo(D_801B6ECC)
    addiu $a0, $t0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x2($s1)
    lui $a3, %hi(vacuum_packet_pointer)
    lw $a3, %lo(vacuum_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    jal DrawEffectSpriteFrame
     sh $v1, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(vacuum_packet_pointer)
    sw $v0, %lo(vacuum_packet_pointer)($at)
    bne $v1, $zero, .L801B04E0
     nop
    lh $v0, 0xC($s1)
    nop
    subu $v1, $zero, $v0
    bgez $v1, .L801B0484
     addu $a0, $v0, $zero
    addiu $v1, $v1, 0x3
.L801B0484:
    sra $v0, $v1, 2
    lh $v1, 0xE($s1)
    addu $v0, $a0, $v0
    sh $v0, 0xC($s1)
    subu $v0, $zero, $v1
    bgez $v0, .L801B04A4
     nop
    addiu $v0, $v0, 0x3
.L801B04A4:
    sra $v0, $v0, 2
    addu $v0, $v1, $v0
    lhu $v1, 0x10($s1)
    sh $v0, 0xE($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, -0x12C
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x10($s1)
    ori $v1, $zero, 0xA
    bne $v0, $v1, .L801B04E0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B04E0:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_bacume 801B04F8 RunVacuumStreak
# WHAT IT DOES: Flies along the cone like a ball and leaves a streak of light behind it in every frame.
# HOW: The place before the step and the one after it are turned with the cone; they are the two ends of the new streak. Nothing is left when all
#      200 streaks are in use. It ends after 10 frames. Nothing happens while the battle is paused.
# Entry: nothing; the running task holds the flight. Exit: a new streak.
.section .text.RunVacuumStreak, "ax", @progbits
.globl RunVacuumStreak
RunVacuumStreak:
    addiu $sp, $sp, -0x70
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0694
     addu $s1, $v0, $v1
    lhu $v0, 0xC($s1)
    nop
    sh $v0, 0x18($sp)
    lhu $v0, 0xE($s1)
    nop
    sh $v0, 0x1A($sp)
    lhu $v0, 0x10($s1)
    nop
    sh $v0, 0x1C($sp)
    lh $v0, 0xC($s1)
    nop
    subu $v1, $zero, $v0
    bgez $v1, .L801B0568
     addu $a0, $v0, $zero
    addiu $v1, $v1, 0x3
.L801B0568:
    sra $v0, $v1, 2
    addu $v0, $a0, $v0
    sh $v0, 0xC($s1)
    sh $v0, 0x20($sp)
    lh $v0, 0xE($s1)
    nop
    subu $v1, $zero, $v0
    bgez $v1, .L801B0590
     addu $a0, $v0, $zero
    addiu $v1, $v1, 0x3
.L801B0590:
    sra $v0, $v1, 2
    addu $v0, $a0, $v0
    addiu $a0, $s1, 0x14
    addiu $s0, $sp, 0x28
    sh $v0, 0xE($s1)
    sh $v0, 0x22($sp)
    lhu $v0, 0x10($s1)
    addu $a1, $s0, $zero
    addiu $v0, $v0, -0x12C
    sh $v0, 0x10($s1)
    jal RotMatrixYXZ
     sh $v0, 0x24($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x3C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x40($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    jal SetRotMatrix
     sw $v0, 0x44($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x18
    addu $a1, $a0, $zero
    addiu $s0, $sp, 0x48
    jal RotTransSV
     addu $a2, $s0, $zero
    addiu $a0, $sp, 0x20
    addu $a1, $a0, $zero
    jal RotTransSV
     addu $a2, $s0, $zero
    jal NewVacuumStreak
     nop
    addu $v1, $v0, $zero
    beq $v1, $zero, .L801B0670
     nop
    lhu $v0, 0x18($sp)
    nop
    sh $v0, 0x4($v1)
    lhu $v0, 0x1A($sp)
    nop
    sh $v0, 0x6($v1)
    lhu $v0, 0x1C($sp)
    nop
    sh $v0, 0x8($v1)
    lhu $v0, 0x20($sp)
    nop
    sh $v0, 0xC($v1)
    lhu $v0, 0x22($sp)
    nop
    sh $v0, 0xE($v1)
    lhu $v0, 0x24($sp)
    sh $zero, 0x2($v1)
    sh $v0, 0x10($v1)
.L801B0670:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0xA
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0694
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0694:
    lw $ra, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_bacume 801B06AC DrawVacuumFunnel
# WHAT IT DOES: Draws the funnel of wind and shakes the camera.
# HOW: The model has five textures that follow each other. It comes out of black in the first 6 frames and goes back in the last 5. The point the
#      camera looks at goes up and down by 32 in turn. It ends after 36 frames.
# Entry: nothing; the running task holds the place and the turn. Exit: the packet pointer moves on.
.section .text.DrawVacuumFunnel, "ax", @progbits
.globl DrawVacuumFunnel
DrawVacuumFunnel:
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
    jal RotMatrixYXZ
     addiu $a0, $s1, 0x14
    lui $a1, %hi(vacuum_funnel_scale)
    addiu $a1, $a1, %lo(vacuum_funnel_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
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
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    lhu $t1, 0x2($s1)
    lui $t2, 0x2AAA
    sll $t1, $t1, 16
    sra $a3, $t1, 16
    mult $a3, $v0
    ori $t2, $t2, 0xAAAB
    lui $t3, %hi(D_801B6EF2)
    addiu $t3, $t3, %lo(D_801B6EF2)
    addiu $a0, $t3, -0xE
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    lui $v0, %hi(vacuum_funnel_brightness)
    lh $v0, %lo(vacuum_funnel_brightness)($v0)
    sra $t1, $t1, 31
    sll $t0, $v0, 3
    subu $t0, $t0, $v0
    sll $t0, $t0, 4
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $t1
    mult $t0, $t2
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    subu $a3, $a3, $v0
    sll $a3, $a3, 16
    sra $a3, $a3, 16
    sll $v0, $a3, 1
    addu $v0, $v0, $a3
    sll $v0, $v0, 6
    lui $a3, %hi(vacuum_packet_pointer)
    lw $a3, %lo(vacuum_packet_pointer)($a3)
    sra $t0, $t0, 31
    sh $v0, 0x0($t3)
    mfhi $v0
    subu $v0, $v0, $t0
    lui $at, %hi(D_801B6EEE)
    sh $v0, %lo(D_801B6EEE)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(vacuum_packet_pointer)
    sw $v0, %lo(vacuum_packet_pointer)($at)
    bne $v1, $zero, .L801B08AC
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x6
    beq $v0, $zero, .L801B081C
     nop
    lui $v0, %hi(vacuum_funnel_brightness)
    lhu $v0, %lo(vacuum_funnel_brightness)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(vacuum_funnel_brightness)
    sh $v0, %lo(vacuum_funnel_brightness)($at)
.L801B081C:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L801B0848
     nop
    lui $v0, %hi(vacuum_funnel_brightness)
    lhu $v0, %lo(vacuum_funnel_brightness)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(vacuum_funnel_brightness)
    sh $v0, %lo(vacuum_funnel_brightness)($at)
.L801B0848:
    lui $a1, %hi(D_801035E6)
    addiu $a1, $a1, %lo(D_801035E6)
    lhu $a0, 0x0($a1)
    lhu $v0, 0x2($s1)
    addiu $a0, $a0, -0x20
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    sll $v1, $v1, 16
    sra $v1, $v1, 10
    addu $a0, $a0, $v1
    sh $a0, 0x0($a1)
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x24
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B08AC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B08AC:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_bacume 801B08C4 RunVacuum
# WHAT IT DOES: Runs Vacuum on one target frame by frame.
# HOW: Draws the streaks. Frame 0 works out the turn of the cone from the attacker to the target and opens the funnel a little way in front. In
#      frames 1 to 23 one flight that leaves streaks and two balls set out, each at a random angle of the cone. Frame 20 shows the mark of the hit.
#      It ends from frame 30 on, when no streak is left, and gives the stage its light back.
# Entry: nothing; the running task holds the tip of the cone, the target's place as its way, and the target. Exit: nothing.
.section .text.RunVacuum, "ax", @progbits
.globl RunVacuum
RunVacuum:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $sp, $sp, -0x30
    sw $s3, 0x24($sp)
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    jal DrawVacuumStreaks
     addu $s2, $v0, $s3
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    nop
    bne $v1, $zero, .L801B0C78
     addu $s4, $v0, $zero
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B0A2C
     nop
    lh $v1, 0xC($s2)
    lh $a0, 0x4($s2)
    lh $v0, 0x10($s2)
    lh $a1, 0x8($s2)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    lui $s1, %hi(D_801B6EF6)
    addiu $s1, $s1, %lo(D_801B6EF6)
    addiu $a0, $s1, -0x2
    lui $s0, %hi(vacuum_matrix)
    addiu $s0, $s0, %lo(vacuum_matrix)
    addu $a1, $s0, $zero
    sh $v0, 0x0($s1)
    lui $at, %hi(D_801B6EF8)
    sh $zero, %lo(D_801B6EF8)($at)
    jal RotMatrixYXZ
     sh $zero, -0x2($s1)
    lui $at, %hi(D_801B6F28)
    sw $zero, %lo(D_801B6F28)($at)
    lui $at, %hi(D_801B6F24)
    sw $zero, %lo(D_801B6F24)($at)
    lui $at, %hi(D_801B6F20)
    sw $zero, %lo(D_801B6F20)($at)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s0, %hi(vacuum_funnel_place)
    addiu $s0, $s0, %lo(vacuum_funnel_place)
    addu $a0, $s0, $zero
    addu $a1, $s0, $zero
    ori $v0, $zero, 0x960
    sh $zero, 0x0($s0)
    lui $at, %hi(D_801B6EFE)
    sh $zero, %lo(D_801B6EFE)($at)
    lui $at, %hi(D_801B6F00)
    sh $v0, %lo(D_801B6F00)($at)
    jal RotTransSV
     addiu $a2, $sp, 0x10
    lui $a0, %hi(DrawVacuumFunnel)
    addiu $a0, $a0, %lo(DrawVacuumFunnel)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    lhu $a0, 0x0($s0)
    addu $s0, $v0, $s3
    addu $v1, $v1, $a0
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s2)
    lui $v1, %hi(D_801B6EFE)
    lhu $v1, %lo(D_801B6EFE)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s2)
    lui $v1, %hi(D_801B6F00)
    lhu $v1, %lo(D_801B6F00)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    lhu $v0, 0x0($s1)
    sh $zero, 0x18($s0)
    sh $zero, 0x14($s0)
    addiu $v0, $v0, 0x800
    sh $v0, 0x16($s0)
.L801B0A2C:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0x17
    beq $v0, $zero, .L801B0C14
     nop
    lui $a0, %hi(RunVacuumStreak)
    addiu $a0, $a0, %lo(RunVacuumStreak)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    jal func_80042BE0
     addu $s0, $v0, $s3
    addu $v1, $v0, $zero
    bgez $v1, .L801B0A70
     addu $s1, $zero, $zero
    addiu $v0, $v1, 0xFFF
.L801B0A70:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sll $a0, $v0, 16
    lui $at, %hi(vacuum_start_angle)
    sh $v0, %lo(vacuum_start_angle)($at)
    jal rcos
     sra $a0, $a0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    lui $a0, %hi(vacuum_start_angle)
    lh $a0, %lo(vacuum_start_angle)($a0)
    srl $v1, $v1, 9
    jal rsin
     sh $v1, 0xC($s0)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    srl $v1, $v1, 9
    ori $v0, $zero, 0x1388
    sh $v1, 0xE($s0)
    sh $v0, 0x10($s0)
    lhu $v0, 0x4($s2)
    nop
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s0)
    lui $v0, %hi(D_801B6EF6)
    lhu $v0, %lo(D_801B6EF6)($v0)
    sh $zero, 0x18($s0)
    sh $zero, 0x14($s0)
    sh $v0, 0x16($s0)
.L801B0B1C:
    lui $a0, %hi(DrawVacuumBall)
    addiu $a0, $a0, %lo(DrawVacuumBall)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s0, $v0, $v1
    addu $v1, $v0, $zero
    bgez $v1, .L801B0B54
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B0B54:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sll $a0, $v0, 16
    lui $at, %hi(vacuum_start_angle)
    sh $v0, %lo(vacuum_start_angle)($at)
    jal rcos
     sra $a0, $a0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    lui $a0, %hi(vacuum_start_angle)
    lh $a0, %lo(vacuum_start_angle)($a0)
    srl $v1, $v1, 9
    jal rsin
     sh $v1, 0xC($s0)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    srl $v1, $v1, 9
    ori $v0, $zero, 0x1388
    sh $v1, 0xE($s0)
    sh $v0, 0x10($s0)
    lhu $v0, 0x4($s2)
    nop
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s0)
    addiu $v0, $s1, 0x1
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $v1, %hi(D_801B6EF6)
    lhu $v1, %lo(D_801B6EF6)($v1)
    slti $v0, $v0, 0x2
    sh $zero, 0x18($s0)
    sh $zero, 0x14($s0)
    bne $v0, $zero, .L801B0B1C
     sh $v1, 0x16($s0)
.L801B0C14:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x14
    bne $v1, $v0, .L801B0C3C
     ori $a1, $zero, 0x31
    lh $a0, 0x1C($s2)
    jal StartHitMarkScaled
     ori $a2, $zero, 0x4000
    lh $a0, 0x1C($s2)
    jal ShowTargetHit
     nop
.L801B0C3C:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B0C78
     sll $v0, $s4, 16
    bne $v0, $zero, .L801B0C78
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0C78:
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_bacume 801B0C9C StartVacuumOnTarget
# WHAT IT DOES: Starts Vacuum at one target.
# HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.StartVacuumOnTarget, "ax", @progbits
.globl StartVacuumOnTarget
StartVacuumOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunVacuum)
    addiu $a0, $a0, %lo(RunVacuum)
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
    lui $at, %hi(D_80151D13)
    addiu $at, $at, %lo(D_80151D13)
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

# @routine m_bacume 801B0D5C StartVacuum
# WHAT IT DOES: Starts Vacuum.
# HOW: Starts the task for the drawing memory, loads the textures, starts the attack on each target four frames apart, empties the table of streaks,
#      plays the sound at the attacker and lets the stage go to black by three quarters.
# Entry: the targets as bits, the attacker. Exit: nothing.
.section .text.StartVacuum, "ax", @progbits
.globl StartVacuum
StartVacuum:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(VacuumPacketBufferTask)
    addiu $a0, $a0, %lo(VacuumPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(vacuum_textures)
    addiu $a0, $a0, %lo(vacuum_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartVacuumOnTarget)
    addiu $a3, $a3, %lo(StartVacuumOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    addu $a0, $zero, $zero
    sll $v1, $a0, 16
.L801B0DB8:
    sra $v1, $v1, 16
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(vacuum_streaks)
    addiu $at, $at, %lo(vacuum_streaks)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $v0, $a0, 0x1
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC8
    bne $v0, $zero, .L801B0DB8
     sll $v1, $a0, 16
    ori $a0, $zero, 0x61
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    ori $a0, $zero, 0xC00
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0x8
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
