# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800B047C InitMidgarZolom
# WHAT IT DOES: Makes the twelve pieces of the snake for both picture buffers and sets it up.
# HOW: Every piece is a texture of 16 by 16 at 224 down. The four at each end have pictures and colours of their
#      own, those in the middle share one. The kept places on the ground are forgotten.
# Entry: nothing. Exit: the snake is not there.
.section .text.InitMidgarZolom, "ax", @progbits
.globl InitMidgarZolom
InitMidgarZolom:
    addiu $sp, $sp, -0x30
    sw $s4, 0x20($sp)
    addu $s4, $zero, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
.L800B04A4:
    addu $s1, $zero, $zero
    addu $s5, $s3, $zero
    addu $s2, $zero, $zero
.L800B04B0:
    lui $v0, %hi(zolom_polys)
    addiu $v0, $v0, %lo(zolom_polys)
    addu $v0, $s2, $v0
    addu $s0, $s5, $v0
    ori $v0, $zero, 0x80
    sb $v0, 0x6($s0)
    sb $v0, 0x5($s0)
    sb $v0, 0x4($s0)
    ori $v0, $zero, 0x9
    sb $v0, 0x3($s0)
    ori $v0, $zero, 0x2C
    sb $v0, 0x7($s0)
    slti $v0, $s1, 0x4
    beq $v0, $zero, .L800B04FC
     ori $v0, $zero, 0x1E8
    subu $v0, $v0, $s1
    sll $v0, $v0, 6
    j .L800B051C
     ori $v0, $v0, 0x4
.L800B04FC:
    slti $v0, $s1, 0x8
    bne $v0, $zero, .L800B0518
     ori $v0, $zero, 0x1EC
    subu $v0, $v0, $s1
    sll $v0, $v0, 6
    j .L800B051C
     ori $v0, $v0, 0x4
.L800B0518:
    ori $v0, $zero, 0x7904
.L800B051C:
    jal GetGraphType
     sh $v0, 0xE($s0)
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800B053C
     ori $v0, $zero, 0xF
    jal GetGraphType
     nop
    ori $v0, $zero, 0xF
.L800B053C:
    sh $v0, 0x16($s0)
    slti $v0, $s1, 0x4
    beq $v0, $zero, .L800B0558
     ori $v0, $zero, 0x7
    subu $v0, $v0, $s1
    j .L800B0574
     sll $v0, $v0, 4
.L800B0558:
    slti $v0, $s1, 0x8
    bne $v0, $zero, .L800B0570
     ori $v0, $zero, 0xB
    subu $v0, $v0, $s1
    j .L800B0574
     sll $v0, $v0, 4
.L800B0570:
    ori $v0, $zero, 0x30
.L800B0574:
    sb $v0, 0x1C($s0)
    addiu $s2, $s2, 0x28
    lbu $a0, 0x1C($s0)
    ori $v0, $zero, 0xE0
    sb $v0, 0x15($s0)
    sb $v0, 0xD($s0)
    lbu $v0, 0xD($s0)
    addiu $s1, $s1, 0x1
    sb $a0, 0xC($s0)
    lbu $v1, 0xC($s0)
    addiu $v0, $v0, 0xF
    sb $v0, 0x25($s0)
    sb $v0, 0x1D($s0)
    slti $v0, $s1, 0xC
    sb $a0, 0x1C($s0)
    addiu $v1, $v1, 0xF
    sb $v1, 0x24($s0)
    bne $v0, $zero, .L800B04B0
     sb $v1, 0x14($s0)
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x2
    bne $v0, $zero, .L800B04A4
     addiu $s3, $s3, 0x1E0
    ori $v0, $zero, 0x28
    lui $at, %hi(zolom_turn_step)
    sh $zero, %lo(zolom_turn_step)($at)
    lui $at, %hi(zolom_turn_time)
    sh $zero, %lo(zolom_turn_time)($at)
    lui $at, %hi(swamp_entry_side)
    sw $zero, %lo(swamp_entry_side)($at)
    lui $at, %hi(zolom_is_there)
    sw $zero, %lo(zolom_is_there)($at)
    lui $at, %hi(zolom_has_ground)
    sw $zero, %lo(zolom_has_ground)($at)
.L800B05FC:
    lui $at, %hi(zolom_kept_ground)
    addiu $at, $at, %lo(zolom_kept_ground)
    addu $at, $at, $v0
    sw $zero, 0x0($at)
    addiu $v0, $v0, -0x8
    bgez $v0, .L800B05FC
     nop
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine world 800B0640 PlaceNewMidgarZolom
# WHAT IT DOES: Puts the whole snake at one end of the swamp, the one away from the player.
# HOW: Fills the 48 entries of its trail with one place, and lets it look to the side.
# Entry: nothing. Exit: the trail is ready.
.section .text.PlaceNewMidgarZolom, "ax", @progbits
.globl PlaceNewMidgarZolom
PlaceNewMidgarZolom:
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    jal GetPlayerEntityPosition
     addiu $a0, $sp, 0x10
    lui $v0, 0x2
    lw $v1, 0x18($sp)
    ori $v0, $v0, 0x3A97
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800B06B8
     nop
    lui $a0, %hi(zolom_trail)
    addiu $a0, $a0, %lo(zolom_trail)
    addiu $v1, $a0, 0x180
    sltu $v0, $a0, $v1
    beq $v0, $zero, .L800B0704
     ori $v0, $zero, 0x400
    ori $a3, $zero, 0x2008
    ori $a2, $zero, 0x6338
    addu $a1, $v1, $zero
    addiu $v1, $a0, 0x4
.L800B0690:
    sh $a3, 0x0($a0)
    sh $a2, -0x2($v1)
    sh $zero, 0x2($v1)
    sh $zero, 0x0($v1)
    addiu $a0, $a0, 0x8
    sltu $v0, $a0, $a1
    bne $v0, $zero, .L800B0690
     addiu $v1, $v1, 0x8
    j .L800B0704
     ori $v0, $zero, 0x400
.L800B06B8:
    lui $a0, %hi(zolom_trail)
    addiu $a0, $a0, %lo(zolom_trail)
    addiu $v1, $a0, 0x180
    sltu $v0, $a0, $v1
    beq $v0, $zero, .L800B0704
     ori $v0, $zero, 0x400
    ori $a3, $zero, 0x1D4C
    ori $a2, $zero, 0x11F8
    addu $a1, $v1, $zero
    addiu $v1, $a0, 0x4
.L800B06E0:
    sh $a3, 0x0($a0)
    sh $a2, -0x2($v1)
    sh $zero, 0x2($v1)
    sh $zero, 0x0($v1)
    addiu $a0, $a0, 0x8
    sltu $v0, $a0, $a1
    bne $v0, $zero, .L800B06E0
     addiu $v1, $v1, 0x8
    ori $v0, $zero, 0x400
.L800B0704:
    lui $at, %hi(zolom_turn)
    sh $v0, %lo(zolom_turn)($at)
    lui $v0, %hi(zolom_trail)
    addiu $v0, $v0, %lo(zolom_trail)
    lui $at, %hi(zolom_head)
    sw $v0, %lo(zolom_head)($at)
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine world 800B072C StartMidgarZolom
# WHAT IT DOES: Puts the snake into the swamp, unless it is there.
# HOW: Calls PlaceNewMidgarZolom and sets the mark.
# Entry: nothing. Exit: zolom_is_there.
.section .text.StartMidgarZolom, "ax", @progbits
.globl StartMidgarZolom
StartMidgarZolom:
    lui $v0, %hi(zolom_is_there)
    lw $v0, %lo(zolom_is_there)($v0)
    addiu $sp, $sp, -0x18
    bne $v0, $zero, .L800B0754
     sw $ra, 0x10($sp)
    jal PlaceNewMidgarZolom
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(zolom_is_there)
    sw $v0, %lo(zolom_is_there)($at)
.L800B0754:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B0764 IsMidgarZolomActive
# WHAT IT DOES: Says whether the snake is there and the player is in or by the swamp.
# HOW: Compares the player's place with a square of 0x10000.
# Entry: nothing. Exit: 1 or 0.
.section .text.IsMidgarZolomActive, "ax", @progbits
.globl IsMidgarZolomActive
IsMidgarZolomActive:
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    jal GetPlayerEntityPosition
     addiu $a0, $sp, 0x10
    lui $v0, %hi(zolom_is_there)
    lw $v0, %lo(zolom_is_there)($v0)
    nop
    beq $v0, $zero, .L800B07BC
     addu $a0, $zero, $zero
    lw $v0, 0x10($sp)
    lui $v1, 0xFFFD
    ori $a1, $zero, 0xFFFF
    addu $v0, $v0, $v1
    sltu $v0, $a1, $v0
    bne $v0, $zero, .L800B07C0
     addu $v0, $a0, $zero
    lui $v1, 0xFFFE
    lw $v0, 0x18($sp)
    ori $v1, $v1, 0x4000
    addu $v0, $v0, $v1
    sltu $v0, $a1, $v0
    xori $a0, $v0, 0x1
.L800B07BC:
    addu $v0, $a0, $zero
.L800B07C0:
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine world 800B07D0 GetSwampEntrySide
# WHAT IT DOES: Gives the side from which the player came into the swamp.
# HOW: Reads what UpdateMidgarZolom has kept.
# Entry: nothing. Exit: 1 for the side of the greater x, else 0.
.section .text.GetSwampEntrySide, "ax", @progbits
.globl GetSwampEntrySide
GetSwampEntrySide:
    lui $v0, %hi(swamp_entry_side)
    lw $v0, %lo(swamp_entry_side)($v0)
    jr $ra
     nop

# @routine world 800B07E0 MoveMidgarZolom
# WHAT IT DOES: Moves the snake's head on by one step.
# HOW: The step is 100 long. While the player is in the swamp, on foot or on a chocobo, the snake also tries a turn to
#      either side, the wider the nearer the player is, and takes the way that ends nearest. Else it turns by a
#      random amount that is chosen again from time to time. The new place is the next entry of the trail.
# Entry: nothing. Exit: zolom_head and zolom_turn.
.section .text.MoveMidgarZolom, "ax", @progbits
.globl MoveMidgarZolom
MoveMidgarZolom:
    addiu $sp, $sp, -0x38
    addiu $a0, $sp, 0x10
    lui $a1, %hi(zolom_turn)
    lh $a1, %lo(zolom_turn)($a1)
    ori $v0, $zero, 0x64
    sw $ra, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x10($sp)
    jal RotateWorldOffset
     sh $v0, 0x14($sp)
    lui $a0, %hi(zolom_head)
    lw $a0, %lo(zolom_head)($a0)
    lui $v1, %hi(zolom_head)
    addiu $v1, $v1, %lo(zolom_head)
    addiu $s0, $a0, 0x8
    sltu $v0, $s0, $v1
    bne $v0, $zero, .L800B0838
     nop
    addiu $s0, $v1, -0x180
.L800B0838:
    lhu $v0, 0x0($a0)
    lhu $v1, 0x10($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($s0)
    lhu $v0, 0x2($a0)
    ori $a0, $zero, 0x7
    lhu $a1, 0x14($sp)
    lui $v1, %hi(zolom_turn)
    lhu $v1, %lo(zolom_turn)($v1)
    addu $v0, $v0, $a1
    sh $v1, 0x4($s0)
    jal IsPlayerModelInMask
     sh $v0, 0x2($s0)
    bne $v0, $zero, .L800B0888
     nop
    jal IsPlayerOnChocobo
     nop
    beq $v0, $zero, .L800B0B08
     nop
.L800B0888:
    jal GetPlayerTerrain
     nop
    ori $v1, $zero, 0x7
    bne $v0, $v1, .L800B0B08
     nop
    jal GetPlayerEntityPosition
     addiu $a0, $sp, 0x18
    lui $v1, 0xFFFC
    lw $v0, 0x18($sp)
    ori $v1, $v1, 0xC000
    addu $a1, $v0, $v1
    lw $v1, 0x20($sp)
    lui $v0, 0xFFFE
    sw $a1, 0x18($sp)
    addu $v1, $v1, $v0
    sw $v1, 0x20($sp)
    lhu $v0, 0x0($s0)
    nop
    subu $a0, $v0, $a1
    bgtz $a0, .L800B08E0
     nop
    subu $a0, $a1, $v0
.L800B08E0:
    lhu $a1, 0x2($s0)
    nop
    subu $v0, $a1, $v1
    bgtz $v0, .L800B08FC
     addu $v0, $a0, $v0
    subu $v0, $v1, $a1
    addu $v0, $a0, $v0
.L800B08FC:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    slti $v0, $v1, 0x12D
    bne $v0, $zero, .L800B0950
     addu $s1, $zero, $zero
    lui $v0, 0x4
    ori $v0, $v0, 0x93E0
    div $zero, $v0, $v1
    bne $v1, $zero, .L800B092C
     nop
    break 7
.L800B092C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800B0944
     lui $at, 0x8000
    bne $v0, $at, .L800B0944
     nop
    break 6
.L800B0944:
    mflo $v0
    nop
    addu $s1, $v0, $zero
.L800B0950:
    addiu $a0, $sp, 0x10
    lui $a1, %hi(zolom_turn)
    lhu $a1, %lo(zolom_turn)($a1)
    ori $v0, $zero, 0x64
    sh $zero, 0x12($sp)
    sh $zero, 0x10($sp)
    sh $v0, 0x14($sp)
    addu $a1, $s1, $a1
    sll $a1, $a1, 16
    jal RotateWorldOffset
     sra $a1, $a1, 16
    lui $a2, %hi(zolom_head)
    lw $a2, %lo(zolom_head)($a2)
    lh $v0, 0x10($sp)
    lhu $v1, 0x0($a2)
    lw $a1, 0x18($sp)
    addu $v1, $v1, $v0
    subu $a0, $v1, $a1
    bgtz $a0, .L800B09A4
     nop
    subu $a0, $a1, $v1
.L800B09A4:
    lhu $v1, 0x2($a2)
    lh $v0, 0x14($sp)
    lw $a1, 0x20($sp)
    addu $v0, $v1, $v0
    subu $v1, $v0, $a1
    bgtz $v1, .L800B09C8
     addu $v1, $a0, $v1
    subu $v0, $a1, $v0
    addu $v1, $a0, $v0
.L800B09C8:
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    slt $v1, $v1, $v0
    beq $v1, $zero, .L800B0A24
     addiu $a0, $sp, 0x10
    lui $a0, %hi(zolom_head)
    lw $a0, %lo(zolom_head)($a0)
    lhu $v1, 0x10($sp)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($s0)
    lhu $v1, 0x2($a0)
    lui $v0, %hi(zolom_turn)
    lhu $v0, %lo(zolom_turn)($v0)
    lhu $a0, 0x14($sp)
    addu $v0, $s1, $v0
    addu $v1, $v1, $a0
    sh $v0, 0x4($s0)
    sh $v1, 0x2($s0)
    addiu $a0, $sp, 0x10
.L800B0A24:
    lui $a1, %hi(zolom_turn)
    lhu $a1, %lo(zolom_turn)($a1)
    ori $v0, $zero, 0x64
    sh $zero, 0x12($sp)
    sh $zero, 0x10($sp)
    sh $v0, 0x14($sp)
    subu $a1, $a1, $s1
    sll $a1, $a1, 16
    jal RotateWorldOffset
     sra $a1, $a1, 16
    lui $a2, %hi(zolom_head)
    lw $a2, %lo(zolom_head)($a2)
    lh $v0, 0x10($sp)
    lhu $v1, 0x0($a2)
    lw $a1, 0x18($sp)
    addu $v1, $v1, $v0
    subu $a0, $v1, $a1
    bgtz $a0, .L800B0A74
     nop
    subu $a0, $a1, $v1
.L800B0A74:
    lhu $v1, 0x2($a2)
    lh $v0, 0x14($sp)
    lw $a1, 0x20($sp)
    addu $v0, $v1, $v0
    subu $v1, $v0, $a1
    bgtz $v1, .L800B0A98
     addu $v1, $a0, $v1
    subu $v0, $a1, $v0
    addu $v1, $a0, $v0
.L800B0A98:
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    slt $v1, $v1, $v0
    beq $v1, $zero, .L800B0AF0
     nop
    lui $a0, %hi(zolom_head)
    lw $a0, %lo(zolom_head)($a0)
    lhu $v1, 0x10($sp)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($s0)
    lhu $v1, 0x2($a0)
    lui $v0, %hi(zolom_turn)
    lhu $v0, %lo(zolom_turn)($v0)
    lhu $a0, 0x14($sp)
    subu $v0, $v0, $s1
    addu $v1, $v1, $a0
    sh $v0, 0x4($s0)
    sh $v1, 0x2($s0)
.L800B0AF0:
    lhu $v0, 0x4($s0)
    nop
    lui $at, %hi(zolom_turn)
    sh $v0, %lo(zolom_turn)($at)
    j .L800B0B5C
     nop
.L800B0B08:
    lui $v0, %hi(zolom_turn_time)
    lhu $v0, %lo(zolom_turn_time)($v0)
    nop
    addiu $v1, $v0, -0x1
    sll $v0, $v0, 16
    lui $at, %hi(zolom_turn_time)
    sh $v1, %lo(zolom_turn_time)($at)
    bgtz $v0, .L800B0B5C
     nop
    jal GetWorldRandom
     nop
    addiu $v0, $v0, 0x40
    sra $v0, $v0, 2
    lui $at, %hi(zolom_turn_time)
    sh $v0, %lo(zolom_turn_time)($at)
    jal GetWorldRandom
     nop
    addiu $v0, $v0, -0x80
    sra $v0, $v0, 2
    lui $at, %hi(zolom_turn_step)
    sh $v0, %lo(zolom_turn_step)($at)
.L800B0B5C:
    lui $v1, %hi(zolom_turn)
    lhu $v1, %lo(zolom_turn)($v1)
    lui $v0, %hi(zolom_turn_step)
    lhu $v0, %lo(zolom_turn_step)($v0)
    lui $at, %hi(zolom_head)
    sw $s0, %lo(zolom_head)($at)
    addu $v1, $v1, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    lui $at, %hi(zolom_turn)
    sh $v1, %lo(zolom_turn)($at)
    bgez $v0, .L800B0B98
     slti $v0, $v0, 0x1000
    j .L800B0BA0
     addiu $v0, $v1, 0x1000
.L800B0B98:
    bne $v0, $zero, .L800B0BA8
     addiu $v0, $v1, -0x1000
.L800B0BA0:
    lui $at, %hi(zolom_turn)
    sh $v0, %lo(zolom_turn)($at)
.L800B0BA8:
    lw $ra, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine world 800B0BC4 DrawMidgarZolom
# WHAT IT DOES: Draws the snake.
# HOW: Its twelve pieces lie at every fourth entry of the trail, the head last. A piece is drawn when its mesh is in
#      view and it is not farther than 30000 from the middle of the view.
# Entry: nothing. Exit: nothing.
.section .text.DrawMidgarZolom, "ax", @progbits
.globl DrawMidgarZolom
DrawMidgarZolom:
    addiu $sp, $sp, -0x48
    sw $ra, 0x40($sp)
    sw $s5, 0x3C($sp)
    sw $s4, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    jal GetWorldBufferIndex
     sw $s0, 0x28($sp)
    addiu $a0, $sp, 0x18
    jal GetWorldViewCentre
     addu $s0, $v0, $zero
    lui $v0, %hi(zolom_head)
    lw $v0, %lo(zolom_head)($v0)
    lui $v1, %hi(zolom_trail)
    addiu $v1, $v1, %lo(zolom_trail)
    addiu $s1, $v0, -0x8
    sltu $v0, $s1, $v1
    beq $v0, $zero, .L800B0C18
     sll $v0, $s0, 4
    addiu $s1, $v1, 0x178
.L800B0C18:
    subu $v0, $v0, $s0
    sll $v1, $v0, 5
    lui $v0, %hi(zolom_polys)
    addiu $v0, $v0, %lo(zolom_polys)
    addu $s3, $v1, $v0
    addiu $v0, $v0, 0x1E0
    addu $v0, $v1, $v0
    sltu $v0, $s3, $v0
    beq $v0, $zero, .L800B0D40
     ori $s4, $zero, 0xEA60
    addu $s5, $v1, $zero
    addiu $s2, $s3, 0x26
    addiu $s0, $s1, 0x4
.L800B0C4C:
    addiu $s1, $s1, 0x20
    lui $v0, %hi(zolom_head)
    addiu $v0, $v0, %lo(zolom_head)
    sltu $v0, $s1, $v0
    bne $v0, $zero, .L800B0C6C
     addiu $s0, $s0, 0x20
    addiu $s0, $s0, -0x180
    addiu $s1, $s1, -0x180
.L800B0C6C:
    lhu $a0, 0x0($s1)
    lhu $a1, -0x2($s0)
    srl $a0, $a0, 13
    addiu $a0, $a0, 0x1A
    srl $a1, $a1, 13
    jal IsWorldMeshLoaded
     ori $a1, $a1, 0x10
    beq $v0, $zero, .L800B0D24
     lui $a0, 0xFFFC
    ori $a0, $a0, 0xC000
    lw $v0, 0x18($sp)
    lhu $v1, 0x0($s1)
    addu $v0, $v0, $a0
    subu $v1, $v1, $v0
    addiu $v0, $v1, 0x7530
    sltu $v0, $s4, $v0
    bne $v0, $zero, .L800B0D24
     lui $a0, 0xFFFE
    sh $v1, -0x8($s2)
    lw $v0, 0x20($sp)
    lhu $v1, -0x2($s0)
    addu $v0, $v0, $a0
    subu $v1, $v1, $v0
    addiu $v0, $v1, 0x7530
    sltu $v0, $s4, $v0
    bne $v0, $zero, .L800B0D24
     nop
    lhu $a0, -0x8($s2)
    sh $v1, 0x0($s2)
    lhu $a1, 0x0($s2)
    jal GetHorizonDrop
     nop
    ori $a0, $zero, 0x12C
    ori $a1, $zero, 0x12C
    lhu $a2, 0x2($s0)
    lhu $a3, 0x0($s0)
    sll $v0, $v0, 2
    sw $s3, 0x10($sp)
    sw $zero, 0x14($sp)
    subu $a2, $a2, $v0
    sll $a2, $a2, 16
    addiu $a3, $a3, 0x800
    sll $a3, $a3, 16
    sra $a2, $a2, 16
    jal DrawWorldGroundQuad
     sra $a3, $a3, 16
.L800B0D24:
    addiu $s3, $s3, 0x28
    lui $v0, %hi(D_8010C5E0)
    addiu $v0, $v0, %lo(D_8010C5E0)
    addu $v0, $s5, $v0
    sltu $v0, $s3, $v0
    bne $v0, $zero, .L800B0C4C
     addiu $s2, $s2, 0x28
.L800B0D40:
    lw $ra, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine world 800B0D68 PlaceMidgarZolom
# WHAT IT DOES: Finds the ground below the snake's head, when it is in the mesh at hand.
# HOW: Brings the head's place to a mesh and a place in it, and has the height written to the trail. Without ground
#      there the height is 0.
# Entry: the mesh. Exit: zolom_has_ground says whether there is ground.
.section .text.PlaceMidgarZolom, "ax", @progbits
.globl PlaceMidgarZolom
PlaceMidgarZolom:
    addiu $sp, $sp, -0x50
    sw $s0, 0x40($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x48($sp)
    jal IsMidgarZolomActive
     sw $s1, 0x44($sp)
    beq $v0, $zero, .L800B0E3C
     lui $t0, 0x3
    ori $t0, $t0, 0x4000
    addiu $a0, $sp, 0x20
    addiu $s1, $sp, 0x30
    addu $a1, $s1, $zero
    lui $v1, %hi(zolom_head)
    lw $v1, %lo(zolom_head)($v1)
    addiu $a2, $sp, 0x38
    lhu $v0, 0x0($v1)
    addiu $a3, $sp, 0x3A
    addu $v0, $v0, $t0
    sw $v0, 0x20($sp)
    lhu $v0, 0x2($v1)
    lui $v1, 0x2
    addu $v0, $v0, $v1
    jal GetWorldMeshPlace
     sw $v0, 0x28($sp)
    lh $v1, 0x38($sp)
    lh $v0, 0x10($s0)
    nop
    bne $v1, $v0, .L800B0E3C
     nop
    lh $v1, 0x3A($sp)
    lh $v0, 0x12($s0)
    nop
    bne $v1, $v0, .L800B0E3C
     addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a2, %hi(zolom_kept_ground)
    addiu $a2, $a2, %lo(zolom_kept_ground)
    lui $a3, %hi(zolom_head)
    lw $a3, %lo(zolom_head)($a3)
    ori $v0, $zero, 0x64
    sw $zero, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $v0, 0x18($sp)
    jal FindWorldGround
     addiu $a3, $a3, 0x6
    lui $at, %hi(zolom_has_ground)
    sw $v0, %lo(zolom_has_ground)($at)
    bne $v0, $zero, .L800B0E3C
     nop
    lui $v0, %hi(zolom_head)
    lw $v0, %lo(zolom_head)($v0)
    nop
    sh $zero, 0x6($v0)
.L800B0E3C:
    lw $ra, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine world 800B0E54 UpdateMidgarZolom
# WHAT IT DOES: One frame of the snake: it swims, bites or turns back, and is drawn.
# HOW: When the last frame found no ground below its head, it is pulled a little to the middle of the swamp and turned
#      round. Within 200 of a player on foot or on a chocobo it starts script 7 of the map and is gone. Besides that
#      it keeps the ground and the model of the player: when the player comes from other ground to ground 7, the
#      side is kept.
# Entry: nothing. Exit: swamp_entry_side.
.section .text.UpdateMidgarZolom, "ax", @progbits
.globl UpdateMidgarZolom
UpdateMidgarZolom:
    addiu $sp, $sp, -0x28
    addiu $a0, $sp, 0x10
    sw $ra, 0x24($sp)
    jal GetPlayerEntityPosition
     sw $s0, 0x20($sp)
    jal IsMidgarZolomActive
     nop
    beq $v0, $zero, .L800B0F98
     nop
    lui $v0, %hi(zolom_has_ground)
    lw $v0, %lo(zolom_has_ground)($v0)
    nop
    bne $v0, $zero, .L800B0EE0
     lui $a0, 0xFFFC
    lui $a0, %hi(zolom_head)
    lw $a0, %lo(zolom_head)($a0)
    nop
    lhu $v1, 0x0($a0)
    nop
    sll $v0, $v1, 6
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x2710
    lhu $v1, 0x2($a0)
    sra $v0, $v0, 6
    sh $v0, 0x0($a0)
    sll $v0, $v1, 6
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x3A98
    lhu $v1, 0x4($a0)
    sra $v0, $v0, 6
    sh $v0, 0x2($a0)
    addiu $v1, $v1, 0x800
    lui $at, %hi(zolom_turn)
    sh $v1, %lo(zolom_turn)($at)
    lui $a0, 0xFFFC
.L800B0EE0:
    lui $a1, %hi(zolom_head)
    lw $a1, %lo(zolom_head)($a1)
    lw $v0, 0x10($sp)
    lhu $v1, 0x0($a1)
    ori $a0, $a0, 0xC000
    lui $at, %hi(zolom_has_ground)
    sw $zero, %lo(zolom_has_ground)($at)
    subu $v1, $v0, $v1
    addu $a0, $v1, $a0
    bgtz $a0, .L800B0F14
     lui $v0, 0x3
    ori $v0, $v0, 0x4000
    subu $a0, $v0, $v1
.L800B0F14:
    lhu $v0, 0x2($a1)
    lw $v1, 0x18($sp)
    lui $a1, 0xFFFE
    subu $v1, $v1, $v0
    addu $v0, $v1, $a1
    blez $v0, .L800B0F38
     addu $v0, $a0, $a1
    j .L800B0F44
     addu $v0, $v0, $v1
.L800B0F38:
    lui $v0, 0x2
    addu $v0, $a0, $v0
    subu $v0, $v0, $v1
.L800B0F44:
    slti $v0, $v0, 0xC9
    beq $v0, $zero, .L800B0F70
     nop
    jal IsPlayerModelInMask
     ori $a0, $zero, 0x7
    bne $v0, $zero, .L800B0F80
     nop
    jal IsPlayerOnChocobo
     nop
    bne $v0, $zero, .L800B0F80
     nop
.L800B0F70:
    jal MoveMidgarZolom
     nop
    j .L800B0F90
     nop
.L800B0F80:
    jal CallWorldSystemScript
     ori $a0, $zero, 0x7
    lui $at, %hi(zolom_is_there)
    sw $zero, %lo(zolom_is_there)($at)
.L800B0F90:
    jal DrawMidgarZolom
     nop
.L800B0F98:
    jal GetPlayerTerrain
     nop
    jal GetPlayerEntityModel
     andi $s0, $v0, 0x1F
    lui $v1, %hi(swamp_last_kind)
    lw $v1, %lo(swamp_last_kind)($v1)
    nop
    beq $v0, $v1, .L800B0FC4
     nop
    lui $s0, %hi(swamp_last_ground)
    lw $s0, %lo(swamp_last_ground)($s0)
.L800B0FC4:
    lui $at, %hi(swamp_last_kind)
    sw $v0, %lo(swamp_last_kind)($at)
    ori $v0, $zero, 0x7
    bne $s0, $v0, .L800B1000
     nop
    lui $v0, %hi(swamp_last_ground)
    lw $v0, %lo(swamp_last_ground)($v0)
    nop
    bne $v0, $zero, .L800B1000
     lui $v0, 0x3
    lw $v1, 0x10($sp)
    ori $v0, $v0, 0x6000
    slt $v0, $v0, $v1
    lui $at, %hi(swamp_entry_side)
    sw $v0, %lo(swamp_entry_side)($at)
.L800B1000:
    lui $at, %hi(swamp_last_ground)
    sw $s0, %lo(swamp_last_ground)($at)
    lw $ra, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
