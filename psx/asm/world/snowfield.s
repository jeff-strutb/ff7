# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800B3044 ResetSnowfield
# WHAT IT DOES: Starts the snowfield anew.
# HOW: Keeps the number of the next marker and clears the times of the gust, so that the next frame chooses new ones.
# Entry: the next marker, 0 to 2. Exit: nothing.
.section .text.ResetSnowfield, "ax", @progbits
.globl ResetSnowfield
ResetSnowfield:
    lui $at, %hi(snow_marker)
    sh $a0, %lo(snow_marker)($at)
    lui $at, %hi(snow_gust_angle)
    sh $zero, %lo(snow_gust_angle)($at)
    lui $at, %hi(snow_gust_first_time)
    sh $zero, %lo(snow_gust_first_time)($at)
    lui $at, %hi(snow_gust_length)
    sh $zero, %lo(snow_gust_length)($at)
    lui $at, %hi(snow_gust_time)
    sh $zero, %lo(snow_gust_time)($at)
    lui $at, %hi(snow_gust_turn)
    sh $zero, %lo(snow_gust_turn)($at)
    jr $ra
     nop

# @routine world 800B307C UpdateSnowfield
# WHAT IT DOES: One frame of the snowfield.
# HOW: A time runs down, while it is still long only as the player moves. When it comes to the length of the gust,
#      both sheets of snow are shown; from then on the view turns by 16 a frame to a side chosen by chance, and the
#      current model keeps the way it looked. At 0 new times are chosen. Between gusts the player can set the next of
#      three markers, the models of kinds 21 to 23, 300 ahead in the direction of the view.
# Entry: whether the player moves, whether a marker is wanted. Exit: how far the view is to turn.
.section .text.UpdateSnowfield, "ax", @progbits
.globl UpdateSnowfield
UpdateSnowfield:
    addiu $sp, $sp, -0x40
    sw $s1, 0x2C($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x30($sp)
    addu $s2, $a1, $zero
    sw $ra, 0x38($sp)
    sw $s3, 0x34($sp)
    jal GetWorldViewAngle
     sw $s0, 0x28($sp)
    addu $s0, $v0, $zero
    lui $v0, %hi(snow_gust_time)
    lh $v0, %lo(snow_gust_time)($v0)
    lui $v1, %hi(snow_gust_length)
    lh $v1, %lo(snow_gust_length)($v1)
    nop
    bne $v0, $v1, .L800B30EC
     addu $s3, $s0, $zero
    jal GetActiveEntityFacing
     nop
    addu $v0, $v0, $s0
    lui $at, %hi(snow_gust_angle)
    sh $v0, %lo(snow_gust_angle)($at)
    jal ShowSnowLayer
     ori $a0, $zero, 0x1
    jal ShowSnowLayer
     ori $a0, $zero, 0x2
    j .L800B3114
     nop
.L800B30EC:
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800B3114
     nop
    lui $a0, %hi(snow_gust_angle)
    lhu $a0, %lo(snow_gust_angle)($a0)
    nop
    subu $a0, $a0, $s0
    sll $a0, $a0, 16
    jal TurnActiveEntity
     sra $a0, $a0, 16
.L800B3114:
    bne $s1, $zero, .L800B313C
     addu $a0, $zero, $zero
    lui $v0, %hi(snow_gust_time)
    lh $v0, %lo(snow_gust_time)($v0)
    lui $v1, %hi(snow_gust_length)
    lh $v1, %lo(snow_gust_length)($v1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800B3140
     nop
.L800B313C:
    ori $a0, $zero, 0x1
.L800B3140:
    lui $v0, %hi(snow_gust_time)
    lhu $v0, %lo(snow_gust_time)($v0)
    nop
    subu $v0, $v0, $a0
    lui $at, %hi(snow_gust_time)
    sh $v0, %lo(snow_gust_time)($at)
    sll $v0, $v0, 16
    bgtz $v0, .L800B31B4
     nop
    jal GetWorldRandom
     nop
    addiu $v0, $v0, 0x80
    lui $at, %hi(snow_gust_first_time)
    sh $v0, %lo(snow_gust_first_time)($at)
    lui $at, %hi(snow_gust_time)
    sh $v0, %lo(snow_gust_time)($at)
    jal GetWorldRandom
     nop
    sra $v0, $v0, 3
    addiu $v0, $v0, 0x40
    lui $at, %hi(snow_gust_length)
    sh $v0, %lo(snow_gust_length)($at)
    jal GetWorldRandom
     nop
    andi $v0, $v0, 0x2
    addiu $v0, $v0, -0x1
    sll $v0, $v0, 4
    lui $at, %hi(snow_gust_turn)
    sh $v0, %lo(snow_gust_turn)($at)
.L800B31B4:
    lui $v0, %hi(snow_gust_time)
    lh $v0, %lo(snow_gust_time)($v0)
    lui $v1, %hi(snow_gust_length)
    lh $v1, %lo(snow_gust_length)($v1)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800B32C8
     nop
    beq $s2, $zero, .L800B32A8
     nop
    lui $a0, %hi(snow_marker)
    lh $a0, %lo(snow_marker)($a0)
    jal SelectEntityByModel
     addiu $a0, $a0, 0x15
    bne $v0, $zero, .L800B320C
     subu $s0, $zero, $s3
    jal AddWorldEntity
     nop
    lui $a0, %hi(snow_marker)
    lh $a0, %lo(snow_marker)($a0)
    jal SetActiveEntityModel
     addiu $a0, $a0, 0x15
.L800B320C:
    lui $v0, 0x5555
    lui $a1, %hi(snow_marker)
    lh $a1, %lo(snow_marker)($a1)
    ori $v0, $v0, 0x5556
    addiu $a1, $a1, 0x1
    mult $a1, $v0
    addiu $a0, $sp, 0x20
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    sh $zero, 0x22($sp)
    sh $zero, 0x20($sp)
    ori $v0, $zero, 0x12C
    sh $v0, 0x24($sp)
    sra $v0, $a1, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a1, $a1, $v0
    lui $at, %hi(snow_marker)
    sh $a1, %lo(snow_marker)($at)
    jal RotateWorldOffset
     addu $a1, $s0, $zero
    jal GetPlayerEntityPosition
     addiu $a0, $sp, 0x10
    addiu $a0, $sp, 0x10
    lh $v0, 0x20($sp)
    lw $a1, 0x10($sp)
    lh $v1, 0x24($sp)
    lw $a2, 0x18($sp)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sw $v0, 0x10($sp)
    jal PlaceActiveEntity
     sw $v1, 0x18($sp)
    jal FaceActiveEntity
     addu $a0, $s0, $zero
    jal SelectPlayerEntity
     nop
.L800B32A8:
    lui $v0, %hi(snow_gust_time)
    lh $v0, %lo(snow_gust_time)($v0)
    lui $v1, %hi(snow_gust_length)
    lh $v1, %lo(snow_gust_length)($v1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800B32D0
     addu $v0, $zero, $zero
.L800B32C8:
    lui $v0, %hi(snow_gust_turn)
    lh $v0, %lo(snow_gust_turn)($v0)
.L800B32D0:
    lw $ra, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine world 800B32F0 GetSnowMarker
# WHAT IT DOES: Gives the number of the marker that is set next.
# HOW: Reads it, for the save data.
# Entry: nothing. Exit: 0 to 2.
.section .text.GetSnowMarker, "ax", @progbits
.globl GetSnowMarker
GetSnowMarker:
    lui $v0, %hi(snow_marker)
    lh $v0, %lo(snow_marker)($v0)
    jr $ra
     nop
