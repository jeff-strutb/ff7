# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine highway 800A8ADC MoveHighwayEnemy
# WHAT IT DOES: moves an enemy.
# HOW: steers it and then keeps it behind its furthest place ahead.
# Entry: number = the rider, 2 to 4. Exit: its state.
.section .text.MoveHighwayEnemy, "ax", @progbits
.globl MoveHighwayEnemy
MoveHighwayEnemy:
    addiu $sp, $sp, -0x60
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 7
    lui $v1, %hi(D_800B4F8C)
    addiu $v1, $v1, %lo(D_800B4F8C)
    sw $s0, 0x58($sp)
    addu $s0, $v0, $v1
    sw $ra, 0x5C($sp)
    lw $v1, 0x0($s0)
    ori $v0, $zero, 0x5
    beq $v1, $v0, .L800A8B34
     nop
    jal SteerHighwayEnemy
     nop
    lw $v0, 0x20($s0)
    lw $v1, 0x2C($s0)
    nop
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800A8B34
     nop
    sw $v1, 0x20($s0)
.L800A8B34:
    lw $ra, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine highway 800A8B48 PoseHighwayActors
# WHAT IT DOES: puts all riders that are there in their places and chooses their animations.
# HOW: one after another.
# Entry: nothing. Exit: the riders' objects and animations.
.section .text.PoseHighwayActors, "ax", @progbits
.globl PoseHighwayActors
PoseHighwayActors:
    lui $v0, %hi(D_800B4F8C)
    lw $v0, %lo(D_800B4F8C)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    ori $s0, $zero, 0x5
    beq $v0, $s0, .L800A8B6C
     sw $ra, 0x14($sp)
    jal PoseHighwayActor
     addu $a0, $zero, $zero
.L800A8B6C:
    lui $v0, %hi(D_800B510C)
    lw $v0, %lo(D_800B510C)($v0)
    nop
    beq $v0, $s0, .L800A8B88
     nop
    jal PoseHighwayActor
     ori $a0, $zero, 0x1
.L800A8B88:
    lui $v0, %hi(D_800B528C)
    lw $v0, %lo(D_800B528C)($v0)
    nop
    beq $v0, $s0, .L800A8BA4
     nop
    jal PoseHighwayActor
     ori $a0, $zero, 0x2
.L800A8BA4:
    lui $v0, %hi(D_800B540C)
    lw $v0, %lo(D_800B540C)($v0)
    nop
    beq $v0, $s0, .L800A8BC0
     nop
    jal PoseHighwayActor
     ori $a0, $zero, 0x3
.L800A8BC0:
    lui $v0, %hi(D_800B558C)
    lw $v0, %lo(D_800B558C)($v0)
    nop
    beq $v0, $s0, .L800A8BDC
     nop
    jal PoseHighwayActor
     ori $a0, $zero, 0x4
.L800A8BDC:
    lui $v0, %hi(D_800B570C)
    lw $v0, %lo(D_800B570C)($v0)
    nop
    beq $v0, $s0, .L800A8BF8
     nop
    jal PoseHighwayActor
     ori $a0, $zero, 0x5
.L800A8BF8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine highway 800A8C0C PoseHighwayActor
# WHAT IT DOES: puts a rider in its place on the road, turns it and chooses its animations. The player's sword hits
#      here, and an enemy that has fallen is taken away here.
# HOW: the place and the turn of the road there come from the ring of road pieces. The player leans with the pad. In
#      the middle of a swing every enemy that is near enough and on the right side is hit for 50. The truck and the
#      enemies turn towards the road a little ahead, and the difference chooses the frame of the animation that shows
#      it. A blow, a fall or the end of the player's fall each choose an animation of their own. A falling enemy
#      leaves an effect in every frame.
# Entry: number = the rider. Exit: its first object, its animations, sounds, blows.
.section .text.PoseHighwayActor, "ax", @progbits
.globl PoseHighwayActor
PoseHighwayActor:
    addiu $sp, $sp, -0x90
    sw $s3, 0x74($sp)
    addu $s3, $a0, $zero
    sll $v0, $s3, 1
    addu $v0, $v0, $s3
    sll $v0, $v0, 7
    lui $v1, %hi(D_800B4F8C)
    addiu $v1, $v1, %lo(D_800B4F8C)
    sw $s1, 0x6C($sp)
    addu $s1, $v0, $v1
    sw $s4, 0x78($sp)
    ori $s4, $zero, 0x1
    sw $ra, 0x88($sp)
    sw $s7, 0x84($sp)
    sw $s6, 0x80($sp)
    sw $s5, 0x7C($sp)
    sw $s2, 0x70($sp)
    sw $s0, 0x68($sp)
    lui $at, %hi(D_800B4F64)
    addiu $at, $at, %lo(D_800B4F64)
    addu $at, $at, $v0
    lw $s2, 0x0($at)
    lw $v1, 0x4($s1)
    nop
    beq $v1, $s4, .L800A9164
     addiu $s7, $s2, 0x4
    slti $v0, $v1, 0x2
    beq $v0, $zero, .L800A8C90
     nop
    beq $v1, $zero, .L800A8CAC
     addiu $a2, $sp, 0x18
    j .L800A9628
     nop
.L800A8C90:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800A9364
     ori $v0, $zero, 0xA
    beq $v1, $v0, .L800A9314
     addiu $a2, $sp, 0x18
    j .L800A9628
     nop
.L800A8CAC:
    lw $a0, 0x20($s1)
    lui $v0, %hi(riders_place)
    lw $v0, %lo(riders_place)($v0)
    lw $a1, 0x18($s1)
    addiu $a3, $sp, 0x38
    sw $zero, 0xB0($s1)
    sra $a0, $a0, 8
    addu $a0, $a0, $v0
    jal FindRoadPlaceAndTurn
     sra $a1, $a1, 8
    lui $v0, %hi(chase_pad_held)
    lw $v0, %lo(chase_pad_held)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L800A8D10
     nop
    lw $v1, 0x110($s1)
    nop
    slti $v0, $v1, 0x200
    beq $v0, $zero, .L800A8D10
     nop
    lw $v0, 0x7C($s1)
    nop
    addu $v0, $v1, $v0
    sw $v0, 0x110($s1)
.L800A8D10:
    lui $v0, %hi(chase_pad_held)
    lw $v0, %lo(chase_pad_held)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L800A8D4C
     nop
    lw $v1, 0x110($s1)
    nop
    slti $v0, $v1, -0x1FF
    bne $v0, $zero, .L800A8D4C
     nop
    lw $v0, 0x7C($s1)
    nop
    subu $v0, $v1, $v0
    sw $v0, 0x110($s1)
.L800A8D4C:
    lui $v0, %hi(chase_pad_direction)
    lw $v0, %lo(chase_pad_direction)($v0)
    nop
    bne $v0, $zero, .L800A8DBC
     nop
    lw $a0, 0x110($s1)
    lw $v1, 0x80($s1)
    nop
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800A8D7C
     subu $v0, $a0, $v1
    sw $v0, 0x110($s1)
.L800A8D7C:
    lw $a0, 0x80($s1)
    lw $v1, 0x110($s1)
    subu $v0, $zero, $a0
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800A8DA0
     addu $v0, $v1, $a0
    sw $v0, 0x110($s1)
    lw $a0, 0x80($s1)
    lw $v1, 0x110($s1)
.L800A8DA0:
    subu $v0, $zero, $a0
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A8DBC
     slt $v0, $v1, $a0
    beq $v0, $zero, .L800A8DBC
     nop
    sw $zero, 0x110($s1)
.L800A8DBC:
    lw $v0, 0x104($s1)
    nop
    beq $v0, $zero, .L800A8FD8
     ori $v0, $zero, 0x1
    lw $v1, 0x104($s1)
    nop
    blez $v1, .L800A8DFC
     sw $v0, 0xB0($s1)
    addiu $v0, $v1, -0x1
    sw $v0, 0x104($s1)
    lw $v1, 0x104($s1)
    ori $v0, $zero, 0x2
    sw $v0, 0xB4($s1)
    ori $v0, $zero, 0x1D
    subu $v0, $v0, $v1
    sw $v0, 0xB8($s1)
.L800A8DFC:
    lw $v0, 0x104($s1)
    nop
    bgez $v0, .L800A8E24
     addiu $v0, $v0, 0x1
    sw $v0, 0x104($s1)
    lw $v0, 0x104($s1)
    ori $v1, $zero, 0x3
    sw $v1, 0xB4($s1)
    addiu $v0, $v0, 0x1D
    sw $v0, 0xB8($s1)
.L800A8E24:
    lw $v1, 0x104($s1)
    nop
    addiu $v0, $v1, 0x16
    addiu $v1, $v1, -0xB
    sltiu $v1, $v1, 0x9
    beq $v1, $zero, .L800A8E44
     sltiu $v0, $v0, 0xC
    ori $v0, $zero, 0x1
.L800A8E44:
    andi $v0, $v0, 0xFF
    beq $v0, $zero, .L800A8FD8
     addu $s4, $zero, $zero
    ori $a1, $zero, 0x2
    ori $s0, $zero, 0x2
    ori $s6, $zero, 0x1
    lui $s5, %hi(riders)
    addiu $s5, $s5, %lo(riders)
    addiu $s2, $s5, 0x300
    lui $a0, %hi(motorcycle_volume)
    lw $a0, %lo(motorcycle_volume)($a0)
    ori $s3, $zero, 0x300
    sb $zero, 0x4A($sp)
    sb $zero, 0x4B($sp)
    jal SetHighwaySoundVolume
     sb $zero, 0x4C($sp)
    ori $a0, $zero, 0x5
    ori $a1, $zero, 0x2
    jal PlayHighwaySound
     ori $a2, $zero, 0xE
    addu $a0, $zero, $zero
    jal SetHighwaySoundPitch
     ori $a1, $zero, 0x2
.L800A8EA0:
    lui $at, %hi(D_800B4F8C)
    addiu $at, $at, %lo(D_800B4F8C)
    addu $at, $at, $s3
    lw $v0, 0x0($at)
    nop
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800A8F50
     addu $a0, $s5, $zero
    jal DistanceToHighwayActor
     addu $a1, $s2, $zero
    slti $v0, $v0, 0xA0
    beq $v0, $zero, .L800A8F50
     addu $a0, $s5, $zero
    jal AngleToHighwayActor
     addu $a1, $s2, $zero
    addu $v1, $v0, $zero
    bgez $v1, .L800A8EEC
     addu $a0, $zero, $zero
    addiu $v1, $v1, 0x1000
.L800A8EEC:
    lw $v0, 0x104($s1)
    nop
    bgez $v0, .L800A8F20
     nop
    addiu $v0, $v1, -0x1
    sltiu $v0, $v0, 0x383
    addu $a0, $v0, $zero
    addiu $v0, $v1, -0xE71
    sltiu $v0, $v0, 0x18F
    beq $v0, $zero, .L800A8F1C
     nop
    ori $a0, $zero, 0x1
.L800A8F1C:
    lw $v0, 0x104($s1)
.L800A8F20:
    nop
    blez $v0, .L800A8F3C
     addiu $v0, $v1, -0x47D
    sltiu $v0, $v0, 0x513
    beq $v0, $zero, .L800A8F3C
     nop
    ori $a0, $zero, 0x1
.L800A8F3C:
    bne $a0, $s6, .L800A8F50
     addiu $v0, $sp, 0x48
    addu $v0, $v0, $s0
    sb $s6, 0x0($v0)
    ori $s4, $zero, 0x1
.L800A8F50:
    addiu $s2, $s2, 0x180
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x6
    bne $v0, $zero, .L800A8EA0
     addiu $s3, $s3, 0x180
    andi $v1, $s4, 0xFF
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A8FD8
     nop
    lui $a0, %hi(motorcycle_volume)
    lw $a0, %lo(motorcycle_volume)($a0)
    ori $a1, $zero, 0x2
    ori $s0, $zero, 0x2
    ori $s3, $zero, 0x1
    jal SetHighwaySoundVolume
     addiu $s2, $sp, 0x4A
    ori $a0, $zero, 0x12
    ori $a1, $zero, 0x2
    jal PlayHighwaySound
     addiu $a2, $zero, -0x1E
    addu $a0, $zero, $zero
    jal SetHighwaySoundPitch
     ori $a1, $zero, 0x2
.L800A8FAC:
    lbu $v0, 0x0($s2)
    nop
    bne $v0, $s3, .L800A8FC8
     addiu $s2, $s2, 0x1
    addu $a0, $s0, $zero
    jal HitHighwayActor
     ori $a1, $zero, 0x32
.L800A8FC8:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x5
    bne $v0, $zero, .L800A8FAC
     nop
.L800A8FD8:
    lw $v1, 0x108($s1)
    nop
    bne $v1, $zero, .L800A9090
     slti $v0, $v1, 0x2
    lhu $s0, 0x110($s1)
    jal func_80042DA8
     nop
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 2
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    bne $v0, $v1, .L800A9028
     ori $v0, $zero, 0x1
    sw $v0, 0xF4($s1)
.L800A9028:
    jal func_80042DA8
     nop
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 1
    bne $v0, $a0, .L800A90D4
     nop
    lw $v0, 0xF0($s1)
    nop
    bne $v0, $zero, .L800A9088
     ori $v0, $zero, 0x3
    ori $a0, $zero, 0x12D
    ori $a1, $zero, 0x2
    jal PlayHighwaySound
     addu $a2, $zero, $zero
    ori $v0, $zero, 0x3
.L800A9088:
    j .L800A90D4
     sw $v0, 0xF0($s1)
.L800A9090:
    bne $v0, $zero, .L800A90A0
     addu $s0, $zero, $zero
    addiu $v0, $v1, -0x1
    sw $v0, 0x108($s1)
.L800A90A0:
    ori $v1, $zero, 0x1
    ori $v0, $zero, 0x6
    sw $v1, 0xB0($s1)
    sw $v1, 0xBC($s1)
    sw $v1, 0xC0($s1)
    ori $v1, $zero, 0x49
    sw $v0, 0xB4($s1)
    lw $v0, 0x108($s1)
    lw $a0, 0x108($s1)
    subu $v0, $v1, $v0
    subu $v1, $v1, $a0
    sw $v0, 0xB8($s1)
    sw $v1, 0xC4($s1)
.L800A90D4:
    addiu $v1, $s0, 0x31
    andi $v1, $v1, 0xFFFF
    lhu $v0, 0x3C($sp)
    sltiu $v1, $v1, 0x63
    addu $v0, $s0, $v0
    beq $v1, $zero, .L800A90F4
     sh $v0, 0x3C($sp)
    addu $s0, $zero, $zero
.L800A90F4:
    sll $v1, $s0, 16
    lw $v0, 0x10C($s1)
    sra $v1, $v1, 20
    sra $v0, $v0, 10
    addu $v1, $v1, $v0
    addiu $a1, $v1, 0x12
    bgtz $a1, .L800A911C
     slti $v0, $a1, 0x25
    j .L800A9128
     ori $a1, $zero, 0x1
.L800A911C:
    bne $v0, $zero, .L800A912C
     sll $v0, $s0, 16
    ori $a1, $zero, 0x24
.L800A9128:
    sll $v0, $s0, 16
.L800A912C:
    beq $v0, $zero, .L800A95FC
     nop
    lw $v0, 0xBC($s1)
    nop
    bne $v0, $zero, .L800A95FC
     nop
    lw $v0, 0x104($s1)
    nop
    bne $v0, $zero, .L800A95FC
     ori $v0, $zero, 0x1
    sw $v0, 0xB0($s1)
    sw $v0, 0xB4($s1)
    j .L800A95FC
     sw $a1, 0xB8($s1)
.L800A9164:
    addiu $a2, $sp, 0x18
    addiu $a3, $sp, 0x38
    lw $a0, 0x20($s1)
    lui $v0, %hi(riders_place)
    lw $v0, %lo(riders_place)($v0)
    lw $a1, 0x18($s1)
    sra $a0, $a0, 8
    addu $a0, $a0, $v0
    jal FindRoadPlaceAndTurn
     sra $a1, $a1, 8
    addiu $a2, $sp, 0x28
    addiu $a3, $sp, 0x40
    lw $a0, 0x20($s1)
    lui $v0, %hi(riders_place)
    lw $v0, %lo(riders_place)($v0)
    lw $a1, 0x18($s1)
    sra $a0, $a0, 8
    addu $a0, $a0, $v0
    addiu $a0, $a0, 0xFA0
    jal FindRoadPlaceAndTurn
     sra $a1, $a1, 8
    lw $v0, 0x0($s1)
    nop
    bne $v0, $s4, .L800A91FC
     addiu $v1, $zero, -0x1
    lw $v0, 0x100($s1)
    nop
    addiu $v0, $v0, -0x1
    bne $v0, $v1, .L800A91E0
     sw $v0, 0x100($s1)
    sw $zero, 0x0($s1)
.L800A91E0:
    lw $v1, 0x100($s1)
    ori $v0, $zero, 0x3
    sw $v0, 0xC0($s1)
    ori $v0, $zero, 0x12
    sw $s4, 0xBC($s1)
    subu $v0, $v0, $v1
    sw $v0, 0xC4($s1)
.L800A91FC:
    lw $v1, 0xFC($s1)
    nop
    slti $v0, $v1, 0x2
    bne $v0, $zero, .L800A9250
     slti $v0, $v1, 0x3
    bne $v0, $zero, .L800A921C
     addiu $v0, $v1, -0x1
    sw $v0, 0xFC($s1)
.L800A921C:
    ori $v1, $zero, 0x1
    ori $v0, $zero, 0x2
    sw $v1, 0xBC($s1)
    sw $v1, 0xB0($s1)
    sw $v1, 0xB4($s1)
    ori $v1, $zero, 0x31
    sw $v0, 0xC0($s1)
    lw $v0, 0xFC($s1)
    lw $a0, 0xFC($s1)
    subu $v0, $v1, $v0
    subu $v1, $v1, $a0
    sw $v0, 0xC4($s1)
    sw $v1, 0xB8($s1)
.L800A9250:
    lhu $v1, 0x42($sp)
    lhu $v0, 0x3A($sp)
    nop
    subu $v1, $v1, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x801
    bne $v0, $zero, .L800A9278
     addu $s0, $v1, $zero
    addiu $s0, $v1, -0x1000
.L800A9278:
    sll $v0, $s0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, -0x800
    beq $v0, $zero, .L800A9294
     addiu $v0, $s0, 0xA
    addiu $s0, $s0, 0x1000
    addiu $v0, $s0, 0xA
.L800A9294:
    andi $v0, $v0, 0xFFFF
    sltiu $v0, $v0, 0x15
    bne $v0, $zero, .L800A92DC
     sll $v0, $s0, 16
    sra $v0, $v0, 20
    subu $v0, $zero, $v0
    addiu $a1, $v0, 0xA
    bgtz $a1, .L800A92C0
     slti $v0, $a1, 0x13
    ori $a1, $zero, 0x1
    slti $v0, $a1, 0x13
.L800A92C0:
    bne $v0, $zero, .L800A92CC
     ori $v0, $zero, 0x1
    ori $a1, $zero, 0x12
.L800A92CC:
    sw $v0, 0xBC($s1)
    sw $v0, 0xC0($s1)
    sw $a1, 0xC4($s1)
    sll $v0, $s0, 16
.L800A92DC:
    sra $v0, $v0, 16
    subu $v0, $zero, $v0
    sra $v0, $v0, 1
    lhu $v1, 0x3C($sp)
    lw $a0, 0x18($sp)
    addu $v1, $v1, $v0
    sh $v1, 0x3C($sp)
    sw $a0, 0x14($s7)
    lw $v0, 0x1C($sp)
    addu $a1, $s7, $zero
    sw $v0, 0x18($s7)
    lw $v0, 0x20($sp)
    j .L800A961C
     addiu $a0, $sp, 0x38
.L800A9314:
    addiu $s0, $sp, 0x38
    addu $a3, $s0, $zero
    lw $a0, 0x20($s1)
    lui $v0, %hi(riders_place)
    lw $v0, %lo(riders_place)($v0)
    lw $a1, 0x18($s1)
    sra $a0, $a0, 8
    addu $a0, $a0, $v0
    jal FindRoadPlaceAndTurn
     sra $a1, $a1, 8
    lw $v0, 0x18($sp)
    nop
    sw $v0, 0x18($s2)
    lw $v0, 0x1C($sp)
    addu $a0, $s0, $zero
    sw $v0, 0x1C($s2)
    lw $v0, 0x20($sp)
    addu $a1, $s7, $zero
    j .L800A9620
     sw $v0, 0x20($s2)
.L800A9364:
    addiu $a2, $sp, 0x28
    addiu $a3, $sp, 0x40
    lw $a0, 0x20($s1)
    lui $v0, %hi(riders_place)
    lw $v0, %lo(riders_place)($v0)
    lw $a1, 0x18($s1)
    sra $a0, $a0, 8
    addu $a0, $a0, $v0
    addiu $a0, $a0, 0xFA0
    jal FindRoadPlaceAndTurn
     sra $a1, $a1, 8
    addiu $a2, $sp, 0x18
    addiu $a3, $sp, 0x38
    lw $a0, 0x20($s1)
    lui $v0, %hi(riders_place)
    lw $v0, %lo(riders_place)($v0)
    lw $a1, 0x18($s1)
    sra $a0, $a0, 8
    addu $a0, $a0, $v0
    jal FindRoadPlaceAndTurn
     sra $a1, $a1, 8
    lh $v0, 0x42($sp)
    lh $v1, 0x3A($sp)
    nop
    subu $v0, $v0, $v1
    sra $v1, $v0, 1
    slti $v0, $v1, 0x801
    bne $v0, $zero, .L800A93DC
     addu $s0, $v1, $zero
    addiu $s0, $v1, -0x1000
.L800A93DC:
    sll $v0, $s0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, -0x800
    beq $v0, $zero, .L800A93F8
     sll $a0, $s0, 16
    addiu $s0, $s0, 0x1000
    sll $a0, $s0, 16
.L800A93F8:
    sra $v0, $a0, 20
    addiu $a1, $v0, 0x9
    sll $v1, $s0, 1
    lhu $v0, 0x3C($sp)
    sra $a0, $a0, 16
    addu $v0, $v0, $v1
    bgtz $a1, .L800A941C
     sh $v0, 0x3C($sp)
    ori $a1, $zero, 0x1
.L800A941C:
    slti $v0, $a1, 0x12
    bne $v0, $zero, .L800A942C
     nop
    ori $a1, $zero, 0x11
.L800A942C:
    beq $a0, $zero, .L800A9450
     nop
    lw $v0, 0xB0($s1)
    nop
    bne $v0, $zero, .L800A9450
     nop
    sw $s4, 0xB0($s1)
    sw $s4, 0xB4($s1)
    sw $a1, 0xB8($s1)
.L800A9450:
    lw $a0, 0x0($s1)
    ori $v0, $zero, 0x1
    bne $a0, $v0, .L800A94A8
     addiu $v1, $zero, -0x1
    lw $v0, 0x104($s1)
    nop
    addiu $v0, $v0, -0x1
    bne $v0, $v1, .L800A9478
     sw $v0, 0x104($s1)
    sw $zero, 0x0($s1)
.L800A9478:
    ori $v0, $zero, 0x2
    sw $v0, 0xB4($s1)
    lw $v0, 0x104($s1)
    ori $v1, $zero, 0x1C
    sw $a0, 0xB0($s1)
    sw $a0, 0xBC($s1)
    sw $a0, 0xC0($s1)
    lw $a0, 0x104($s1)
    subu $v0, $v1, $v0
    subu $v1, $v1, $a0
    sw $v0, 0xB8($s1)
    sw $v1, 0xC4($s1)
.L800A94A8:
    lw $v1, 0x0($s1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800A95FC
     addiu $v1, $zero, -0x1
    lw $v0, 0x108($s1)
    nop
    addiu $v0, $v0, -0x1
    bne $v0, $v1, .L800A9564
     sw $v0, 0x108($s1)
    sll $v0, $s3, 1
    addu $v0, $v0, $s3
    sll $a0, $v0, 7
    lui $a1, %hi(D_800B4F8C)
    addiu $a1, $a1, %lo(D_800B4F8C)
    addu $s3, $a0, $a1
    lw $v1, 0x8($s3)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    lui $v1, %hi(motions)
    lw $v1, %lo(motions)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $zero, 0x0($v0)
    lw $v1, 0xC($s3)
    addu $s2, $zero, $zero
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    lui $v1, %hi(motions)
    lw $v1, %lo(motions)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $zero, 0x0($v0)
    lw $v1, 0x14($s3)
    ori $v0, $zero, 0x5
    blez $v1, .L800A9564
     sw $v0, 0x0($s3)
    addiu $v0, $a1, -0x28
    addu $s0, $a0, $v0
.L800A9544:
    lw $a0, 0x0($s0)
    jal RemoveChaseObject
     addiu $s0, $s0, 0x4
    lw $v0, 0x14($s3)
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $v0
    bne $v0, $zero, .L800A9544
     nop
.L800A9564:
    ori $a3, $zero, 0x2
    lw $v0, 0x118($s1)
    ori $v1, $zero, 0x1
    sw $v1, 0xB0($s1)
    sw $v1, 0xBC($s1)
    ori $v1, $zero, 0x3B
    addiu $v0, $v0, 0x3
    sw $v0, 0xB4($s1)
    lw $v0, 0x108($s1)
    lw $a0, 0x108($s1)
    subu $v0, $v1, $v0
    sw $v0, 0xB8($s1)
    lw $v0, 0x118($s1)
    subu $v1, $v1, $a0
    sw $v1, 0xC4($s1)
    addiu $v0, $v0, 0x2
    sw $v0, 0xC0($s1)
    lw $v0, 0x110($s1)
    lw $v1, 0x20($s1)
    addiu $v0, $v0, 0x200
    subu $v1, $v1, $v0
    sw $v0, 0x110($s1)
    sw $v1, 0x20($s1)
    lh $a0, 0x18($sp)
    lh $a1, 0x1C($sp)
    lh $a2, 0x20($sp)
    ori $v0, $zero, 0xAA
    jal StartHighwayEffect
     sw $v0, 0x10($sp)
    lhu $v1, 0x38($sp)
    nop
    sh $v1, 0x18($v0)
    lhu $v1, 0x3A($sp)
    nop
    sh $v1, 0x1A($v0)
    lhu $v1, 0x3C($sp)
    nop
    sh $v1, 0x1C($v0)
.L800A95FC:
    lw $v0, 0x18($sp)
    nop
    sw $v0, 0x14($s7)
    lw $v0, 0x1C($sp)
    addiu $a0, $sp, 0x38
    sw $v0, 0x18($s7)
    lw $v0, 0x20($sp)
    addu $a1, $s7, $zero
.L800A961C:
    sw $v0, 0x1C($a1)
.L800A9620:
    jal RotMatrixYXZ
     nop
.L800A9628:
    lw $ra, 0x88($sp)
    lw $s7, 0x84($sp)
    lw $s6, 0x80($sp)
    lw $s5, 0x7C($sp)
    lw $s4, 0x78($sp)
    lw $s3, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine highway 800A9658 DrawHighwayActors
# WHAT IT DOES: draws all riders that are there.
# HOW: one after another.
# Entry: chase_frame = the frame. Exit: its drawing order.
.section .text.DrawHighwayActors, "ax", @progbits
.globl DrawHighwayActors
DrawHighwayActors:
    lui $v0, %hi(D_800B4F8C)
    lw $v0, %lo(D_800B4F8C)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    ori $s0, $zero, 0x5
    beq $v0, $s0, .L800A967C
     sw $ra, 0x14($sp)
    jal DrawHighwayActor
     addu $a0, $zero, $zero
.L800A967C:
    lui $v0, %hi(D_800B510C)
    lw $v0, %lo(D_800B510C)($v0)
    nop
    beq $v0, $s0, .L800A9698
     nop
    jal DrawHighwayActor
     ori $a0, $zero, 0x1
.L800A9698:
    lui $v0, %hi(D_800B528C)
    lw $v0, %lo(D_800B528C)($v0)
    nop
    beq $v0, $s0, .L800A96B4
     nop
    jal DrawHighwayActor
     ori $a0, $zero, 0x2
.L800A96B4:
    lui $v0, %hi(D_800B540C)
    lw $v0, %lo(D_800B540C)($v0)
    nop
    beq $v0, $s0, .L800A96D0
     nop
    jal DrawHighwayActor
     ori $a0, $zero, 0x3
.L800A96D0:
    lui $v0, %hi(D_800B558C)
    lw $v0, %lo(D_800B558C)($v0)
    nop
    beq $v0, $s0, .L800A96EC
     nop
    jal DrawHighwayActor
     ori $a0, $zero, 0x4
.L800A96EC:
    lui $v0, %hi(D_800B570C)
    lw $v0, %lo(D_800B570C)($v0)
    nop
    beq $v0, $s0, .L800A9708
     nop
    jal DrawHighwayActor
     ori $a0, $zero, 0x5
.L800A9708:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine highway 800A971C DrawHighwayActor
# WHAT IT DOES: draws a rider's wheels and other parts, and steps the two animated models, the man and his vehicle.
# HOW: a model whose animation was chosen in this frame takes that one and its frame; else it goes on with animation 0
#      from the start again after its last frame. The matrix that puts it into the picture goes into its entry, and it
#      is marked to be drawn if it is in the picture. The second one is tested by the place of the first.
# Entry: number = the rider. Exit: chase_rider_poses and the marks in motions.
.section .text.DrawHighwayActor, "ax", @progbits
.globl DrawHighwayActor
DrawHighwayActor:
    addiu $sp, $sp, -0x58
    sw $fp, 0x50($sp)
    addu $fp, $a0, $zero
    sll $v0, $fp, 1
    addu $v0, $v0, $fp
    sll $a1, $v0, 7
    lui $a2, %hi(D_800B4F8C)
    addiu $a2, $a2, %lo(D_800B4F8C)
    sw $s4, 0x40($sp)
    addu $s4, $a1, $a2
    sw $s3, 0x3C($sp)
    ori $s3, $zero, 0x1
    lui $a0, %hi(chase_rider_poses)
    addiu $a0, $a0, %lo(chase_rider_poses)
    sw $ra, 0x54($sp)
    sw $s7, 0x4C($sp)
    sw $s6, 0x48($sp)
    sw $s5, 0x44($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    lw $s7, 0xC($s4)
    lw $s5, 0x8($s4)
    sll $v0, $s7, 1
    addu $v0, $v0, $s7
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $s6, $v1, $a0
    sll $v0, $s5, 1
    addu $v0, $v0, $s5
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    lw $v0, 0x10($s4)
    nop
    slt $v0, $s3, $v0
    beq $v0, $zero, .L800A9804
     addu $s2, $v1, $a0
    addu $v0, $a2, $a1
    addiu $s1, $v0, -0x24
    addiu $s0, $s4, 0x4
.L800A97C4:
    lw $a1, 0x0($s1)
    addiu $s1, $s1, 0x4
    lw $v0, 0x48($s0)
    addiu $s0, $s0, 0x4
    addu $a3, $zero, $zero
    lui $a2, %hi(rider_order_shift)
    lw $a2, %lo(rider_order_shift)($a2)
    lui $a0, %hi(chase_frame)
    lw $a0, %lo(chase_frame)($a0)
    jal DrawChaseObject
     addu $a2, $v0, $a2
    lw $v0, 0x10($s4)
    addiu $s3, $s3, 0x1
    slt $v0, $s3, $v0
    bne $v0, $zero, .L800A97C4
     nop
.L800A9804:
    ori $v0, $zero, 0x13
    beq $s5, $v0, .L800A9930
     nop
    lw $v0, 0xBC($s4)
    nop
    bne $v0, $zero, .L800A9870
     nop
    lw $v0, 0xA4($s2)
    lw $v1, 0x20($s2)
    addiu $v0, $v0, 0x1
    sw $v0, 0xA4($s2)
    lw $v0, 0xA4($s2)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A9848
     nop
    break 7
.L800A9848:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A9860
     lui $at, 0x8000
    bne $v0, $at, .L800A9860
     nop
    break 6
.L800A9860:
    mfhi $v1
    sw $zero, 0xA0($s2)
    j .L800A988C
     sw $v1, 0xA4($s2)
.L800A9870:
    lw $v0, 0xC0($s4)
    nop
    sw $v0, 0xA0($s2)
    lw $v0, 0xC4($s4)
    nop
    sw $v0, 0xA4($s2)
    sw $zero, 0xBC($s4)
.L800A988C:
    sll $v0, $fp, 1
    addu $v0, $v0, $fp
    sll $v0, $v0, 7
    lui $at, %hi(D_800B4F64)
    addiu $at, $at, %lo(D_800B4F64)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    sll $v0, $s5, 1
    addu $v0, $v0, $s5
    sll $s1, $v0, 4
    subu $s1, $s1, $v0
    sll $s1, $s1, 2
    lui $s0, %hi(chase_rider_poses)
    addiu $s0, $s0, %lo(chase_rider_poses)
    lui $a0, %hi(chase_frame)
    lw $a0, %lo(chase_frame)($a0)
    jal PlaceChaseObjectInView
     addu $a2, $s1, $s0
    lui $v0, %hi(D_800BDA20)
    lw $v0, %lo(D_800BDA20)($v0)
    addiu $s0, $s0, 0x14
    lh $a1, 0x1C($v0)
    jal IsNearChaseView
     addu $a0, $s1, $s0
    beq $v0, $zero, .L800A9914
     sll $v0, $s5, 3
    addu $v0, $v0, $s5
    lui $v1, %hi(motions)
    lw $v1, %lo(motions)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x1
    j .L800A992C
     sb $v1, 0x0($v0)
.L800A9914:
    addu $v0, $v0, $s5
    lui $v1, %hi(motions)
    lw $v1, %lo(motions)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $zero, 0x0($v0)
.L800A992C:
    ori $v0, $zero, 0x13
.L800A9930:
    beq $s7, $v0, .L800A9A68
     nop
    lw $v0, 0xB0($s4)
    nop
    bne $v0, $zero, .L800A9998
     nop
    lw $v0, 0xA4($s6)
    lw $v1, 0x20($s6)
    addiu $v0, $v0, 0x1
    sw $v0, 0xA4($s6)
    lw $v0, 0xA4($s6)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A9970
     nop
    break 7
.L800A9970:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A9988
     lui $at, 0x8000
    bne $v0, $at, .L800A9988
     nop
    break 6
.L800A9988:
    mfhi $v1
    sw $zero, 0xA0($s6)
    j .L800A99B4
     sw $v1, 0xA4($s6)
.L800A9998:
    lw $v0, 0xB4($s4)
    nop
    sw $v0, 0xA0($s6)
    lw $v0, 0xB8($s4)
    nop
    sw $v0, 0xA4($s6)
    sw $zero, 0xB0($s4)
.L800A99B4:
    sll $v0, $fp, 1
    addu $v0, $v0, $fp
    sll $v0, $v0, 7
    lui $at, %hi(D_800B4F64)
    addiu $at, $at, %lo(D_800B4F64)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    sll $v0, $s7, 1
    addu $v0, $v0, $s7
    sll $a2, $v0, 4
    subu $a2, $a2, $v0
    sll $a2, $a2, 2
    lui $s0, %hi(chase_rider_poses)
    addiu $s0, $s0, %lo(chase_rider_poses)
    lui $a0, %hi(chase_frame)
    lw $a0, %lo(chase_frame)($a0)
    jal PlaceChaseObjectInView
     addu $a2, $a2, $s0
    lui $v0, %hi(D_800BDA20)
    lw $v0, %lo(D_800BDA20)($v0)
    addiu $s0, $s0, 0x14
    lh $a1, 0x1C($v0)
    sll $v0, $s5, 1
    addu $v0, $v0, $s5
    sll $a0, $v0, 4
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal IsNearChaseView
     addu $a0, $a0, $s0
    beq $v0, $zero, .L800A9A50
     sll $v0, $s7, 3
    addu $v0, $v0, $s7
    lui $v1, %hi(motions)
    lw $v1, %lo(motions)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x1
    j .L800A9A68
     sb $v1, 0x0($v0)
.L800A9A50:
    addu $v0, $v0, $s7
    lui $v1, %hi(motions)
    lw $v1, %lo(motions)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $zero, 0x0($v0)
.L800A9A68:
    lw $ra, 0x54($sp)
    lw $fp, 0x50($sp)
    lw $s7, 0x4C($sp)
    lw $s6, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine highway 800A9A9C DrawHighwayBursts
# WHAT IT DOES: draws the flames and dust of all riders that are there.
# HOW: one after another.
# Entry: chase_frame = the frame. Exit: its drawing order.
.section .text.DrawHighwayBursts, "ax", @progbits
.globl DrawHighwayBursts
DrawHighwayBursts:
    lui $v0, %hi(D_800B4F8C)
    lw $v0, %lo(D_800B4F8C)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    ori $s0, $zero, 0x5
    beq $v0, $s0, .L800A9AC0
     sw $ra, 0x14($sp)
    jal DrawHighwayActorBursts
     addu $a0, $zero, $zero
.L800A9AC0:
    lui $v0, %hi(D_800B510C)
    lw $v0, %lo(D_800B510C)($v0)
    nop
    beq $v0, $s0, .L800A9ADC
     nop
    jal DrawHighwayActorBursts
     ori $a0, $zero, 0x1
.L800A9ADC:
    lui $v0, %hi(D_800B528C)
    lw $v0, %lo(D_800B528C)($v0)
    nop
    beq $v0, $s0, .L800A9AF8
     nop
    jal DrawHighwayActorBursts
     ori $a0, $zero, 0x2
.L800A9AF8:
    lui $v0, %hi(D_800B540C)
    lw $v0, %lo(D_800B540C)($v0)
    nop
    beq $v0, $s0, .L800A9B14
     nop
    jal DrawHighwayActorBursts
     ori $a0, $zero, 0x3
.L800A9B14:
    lui $v0, %hi(D_800B558C)
    lw $v0, %lo(D_800B558C)($v0)
    nop
    beq $v0, $s0, .L800A9B30
     nop
    jal DrawHighwayActorBursts
     ori $a0, $zero, 0x4
.L800A9B30:
    lui $v0, %hi(D_800B570C)
    lw $v0, %lo(D_800B570C)($v0)
    nop
    beq $v0, $s0, .L800A9B4C
     nop
    jal DrawHighwayActorBursts
     ori $a0, $zero, 0x5
.L800A9B4C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine highway 800A9B60 DrawHighwayActorBursts
# WHAT IT DOES: draws a rider's bursts: models that stand only for a few frames.
# HOW: a burst has a counter of its frames, which also chooses the model. The player's second one is on for a single
#      frame and takes three models in turn.
# Entry: number = the rider. Exit: the counters, the drawing order.
.section .text.DrawHighwayActorBursts, "ax", @progbits
.globl DrawHighwayActorBursts
DrawHighwayActorBursts:
    addiu $sp, $sp, -0x20
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sw $s1, 0x14($sp)
    sll $s1, $v0, 7
    lui $v0, %hi(D_800B4F8C)
    addiu $v0, $v0, %lo(D_800B4F8C)
    sw $s0, 0x10($sp)
    addu $s0, $s1, $v0
    sw $ra, 0x18($sp)
    lw $v1, 0x4($s0)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800A9CE0
     slti $v0, $v1, 0x3
    beq $v0, $zero, .L800A9BB0
     nop
    beq $v1, $zero, .L800A9BC4
     nop
    j .L800A9DD0
     nop
.L800A9BB0:
    ori $v0, $zero, 0xA
    beq $v1, $v0, .L800A9D58
     nop
    j .L800A9DD0
     nop
.L800A9BC4:
    lw $v1, 0xF0($s0)
    nop
    beq $v1, $zero, .L800A9C3C
     addiu $v1, $v1, -0x1
    sw $v1, 0xF0($s0)
    lui $v0, %hi(burst_first_models)
    lw $v0, %lo(burst_first_models)($v0)
    lui $a0, %hi(chase_frame)
    lw $a0, %lo(chase_frame)($a0)
    lui $a2, %hi(rider_order_shift)
    lw $a2, %lo(rider_order_shift)($a2)
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800B4F70)
    addiu $at, $at, %lo(D_800B4F70)
    addu $at, $at, $s1
    lw $v1, 0x0($at)
    lui $at, %hi(chase_models)
    addiu $at, $at, %lo(chase_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addu $a3, $zero, $zero
    sw $v0, 0x0($v1)
    lw $v0, 0x54($s0)
    lui $at, %hi(D_800B4F70)
    addiu $at, $at, %lo(D_800B4F70)
    addu $at, $at, $s1
    lw $a1, 0x0($at)
    jal DrawChaseObject
     addu $a2, $v0, $a2
.L800A9C3C:
    lw $v0, 0xF4($s0)
    nop
    beq $v0, $zero, .L800A9DD0
     lui $v0, 0x5555
    lw $a1, 0xF8($s0)
    ori $v0, $v0, 0x5556
    addiu $a1, $a1, 0x1
    mult $a1, $v0
    lui $a0, %hi(chase_frame)
    lw $a0, %lo(chase_frame)($a0)
    lui $a2, %hi(rider_order_shift)
    lw $a2, %lo(rider_order_shift)($a2)
    sw $zero, 0xF4($s0)
    sra $v0, $a1, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a1, $a1, $v0
    sw $a1, 0xF8($s0)
    lui $v0, %hi(player_smoke_first_model)
    lw $v0, %lo(player_smoke_first_model)($v0)
    lui $at, %hi(D_800B4F6C)
    addiu $at, $at, %lo(D_800B4F6C)
    addu $at, $at, $s1
    lw $v1, 0x0($at)
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(chase_models)
    addiu $at, $at, %lo(chase_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    sw $v0, 0x0($v1)
    lw $v0, 0x50($s0)
    lui $at, %hi(D_800B4F6C)
    addiu $at, $at, %lo(D_800B4F6C)
    addu $at, $at, $s1
    lw $a1, 0x0($at)
    j .L800A9DC8
     addu $a3, $zero, $zero
.L800A9CE0:
    lw $v1, 0xF0($s0)
    nop
    beq $v1, $zero, .L800A9DD0
     addiu $v1, $v1, -0x1
    sw $v1, 0xF0($s0)
    lui $v0, %hi(enemy_burst_model)
    lw $v0, %lo(enemy_burst_model)($v0)
    lui $a0, %hi(chase_frame)
    lw $a0, %lo(chase_frame)($a0)
    lui $a2, %hi(rider_order_shift)
    lw $a2, %lo(rider_order_shift)($a2)
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800B4F6C)
    addiu $at, $at, %lo(D_800B4F6C)
    addu $at, $at, $s1
    lw $v1, 0x0($at)
    lui $at, %hi(chase_models)
    addiu $at, $at, %lo(chase_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    sw $v0, 0x0($v1)
    lw $v0, 0x50($s0)
    lui $at, %hi(D_800B4F6C)
    addiu $at, $at, %lo(D_800B4F6C)
    addu $at, $at, $s1
    lw $a1, 0x0($at)
    j .L800A9DC8
     addu $a3, $zero, $zero
.L800A9D58:
    lw $v1, 0x10C($s0)
    nop
    beq $v1, $zero, .L800A9DD0
     addiu $v1, $v1, -0x1
    sw $v1, 0x10C($s0)
    lui $v0, %hi(boss_fire_model)
    lw $v0, %lo(boss_fire_model)($v0)
    lui $a0, %hi(chase_frame)
    lw $a0, %lo(chase_frame)($a0)
    lui $a2, %hi(rider_order_shift)
    lw $a2, %lo(rider_order_shift)($a2)
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800B4F68)
    addiu $at, $at, %lo(D_800B4F68)
    addu $at, $at, $s1
    lw $v1, 0x0($at)
    lui $at, %hi(chase_models)
    addiu $at, $at, %lo(chase_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addu $a3, $zero, $zero
    sw $v0, 0x0($v1)
    lw $v0, 0x50($s0)
    lui $at, %hi(D_800B4F68)
    addiu $at, $at, %lo(D_800B4F68)
    addu $at, $at, $s1
    lw $a1, 0x0($at)
.L800A9DC8:
    jal DrawChaseObject
     addu $a2, $v0, $a2
.L800A9DD0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine highway 800A9DE8 AngleToHighwayActor
# WHAT IT DOES: the direction from one rider to another.
# HOW: by their places on the road, not in the world. The compiler also puts it into the routines below that use it.
# Entry: the two riders. Exit: the angle, 0x1000 a full turn.
.section .text.AngleToHighwayActor, "ax", @progbits
.globl AngleToHighwayActor
AngleToHighwayActor:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $a2, 0x58($a1)
    lw $v1, 0x60($a1)
    lw $v0, 0x60($a0)
    lw $a1, 0x58($a0)
    subu $a0, $v1, $v0
    jal ratan2
     subu $a1, $a2, $a1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine highway 800A9E1C DistanceToHighwayActor
# WHAT IT DOES: how far two riders are apart.
# HOW: by the places of their first objects in the world. The compiler also puts it into the routine that steers the
#      enemies.
# Entry: the two riders. Exit: the distance.
.section .text.DistanceToHighwayActor, "ax", @progbits
.globl DistanceToHighwayActor
DistanceToHighwayActor:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $a2, 0x18($a1)
    lw $a0, 0x18($a0)
    lw $v0, 0x18($a2)
    lw $v1, 0x18($a0)
    nop
    subu $v0, $v0, $v1
    mult $v0, $v0
    lw $v0, 0x1C($a2)
    lw $v1, 0x1C($a0)
    mflo $a1
    subu $v0, $v0, $v1
    mult $v0, $v0
    lw $v1, 0x20($a0)
    lw $v0, 0x20($a2)
    mflo $a0
    subu $v0, $v0, $v1
    mult $v0, $v0
    addu $a1, $a1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine highway 800A9E88 PlaceHighwayCircles
# WHAT IT DOES: gives the two points round which a rider takes up room, one behind and one in front.
# HOW: the two distances are turned with the rider's object and added to its place. The size is made of two variables
#      that are never set; nothing uses it.
# Entry: number = the rider. Exit: rear, front, size.
.section .text.PlaceHighwayCircles, "ax", @progbits
.globl PlaceHighwayCircles
PlaceHighwayCircles:
    addiu $sp, $sp, -0x30
    sw $s1, 0x24($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x28($sp)
    addu $s2, $a2, $zero
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sw $s0, 0x20($sp)
    sll $s0, $a0, 1
    addu $s0, $s0, $a0
    sll $s0, $s0, 7
    sw $ra, 0x2C($sp)
    lui $at, %hi(D_800B4FEC)
    addiu $at, $at, %lo(D_800B4FEC)
    addu $at, $at, $s0
    lw $v0, 0x0($at)
    lui $at, %hi(D_800B4FF0)
    addiu $at, $at, %lo(D_800B4FF0)
    addu $at, $at, $s0
    lw $v1, 0x0($at)
    addiu $a1, $sp, 0x10
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    sh $v0, 0x14($sp)
    subu $v0, $t0, $t1
    bgez $v0, .L800A9F00
     nop
    subu $v0, $zero, $v0
.L800A9F00:
    sra $v0, $v0, 2
    sh $v1, 0x1C($sp)
    sh $v0, 0x0($a3)
    lui $at, %hi(D_800B4F64)
    addiu $at, $at, %lo(D_800B4F64)
    addu $at, $at, $s0
    lw $a0, 0x0($at)
    addu $a2, $s1, $zero
    jal ApplyMatrixSV
     addiu $a0, $a0, 0x4
    addiu $a1, $sp, 0x18
    lui $at, %hi(D_800B4F64)
    addiu $at, $at, %lo(D_800B4F64)
    addu $at, $at, $s0
    lw $a0, 0x0($at)
    addu $a2, $s2, $zero
    jal ApplyMatrixSV
     addiu $a0, $a0, 0x4
    lui $at, %hi(D_800B4F64)
    addiu $at, $at, %lo(D_800B4F64)
    addu $at, $at, $s0
    lw $v1, 0x0($at)
    lhu $v0, 0x0($s1)
    lhu $v1, 0x18($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($s1)
    lui $at, %hi(D_800B4F64)
    addiu $at, $at, %lo(D_800B4F64)
    addu $at, $at, $s0
    lw $v1, 0x0($at)
    lhu $v0, 0x2($s1)
    lhu $v1, 0x1C($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x2($s1)
    lui $at, %hi(D_800B4F64)
    addiu $at, $at, %lo(D_800B4F64)
    addu $at, $at, $s0
    lw $v1, 0x0($at)
    lhu $v0, 0x4($s1)
    lhu $v1, 0x20($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lui $at, %hi(D_800B4F64)
    addiu $at, $at, %lo(D_800B4F64)
    addu $at, $at, $s0
    lw $v1, 0x0($at)
    lhu $v0, 0x0($s2)
    lhu $v1, 0x18($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($s2)
    lui $at, %hi(D_800B4F64)
    addiu $at, $at, %lo(D_800B4F64)
    addu $at, $at, $s0
    lw $v1, 0x0($at)
    lhu $v0, 0x2($s2)
    lhu $v1, 0x1C($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x2($s2)
    lui $at, %hi(D_800B4F64)
    addiu $at, $at, %lo(D_800B4F64)
    addu $at, $at, $s0
    lw $v1, 0x0($at)
    lhu $v0, 0x4($s2)
    lhu $v1, 0x20($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s2)
    lw $ra, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine highway 800AA03C CollideHighwayActors
# WHAT IT DOES: finds the riders that touch each other and lets them bump.
# HOW: each rider is two circles, one behind the other. For each pair of riders the four pairs of circles are tried in
#      turn, and the first two that meet give the direction, less the turn of the road there.
# Entry: nothing. Exit: the riders that bump.
.section .text.CollideHighwayActors, "ax", @progbits
.globl CollideHighwayActors
CollideHighwayActors:
    addiu $sp, $sp, -0x78
    sw $s5, 0x64($sp)
    addu $s5, $zero, $zero
    sw $s7, 0x6C($sp)
    ori $s7, $zero, 0x6
    sw $s6, 0x68($sp)
    ori $s6, $zero, 0xFFFF
    sw $ra, 0x70($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $s5, 16
.L800AA074:
    sra $a0, $v0, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 7
    lui $v1, %hi(D_800B4F8C)
    addiu $v1, $v1, %lo(D_800B4F8C)
    addu $s3, $v0, $v1
    lw $v1, 0x0($s3)
    ori $v0, $zero, 0x5
    beq $v1, $v0, .L800AA3F0
     addiu $v0, $s5, 0x1
    addiu $a1, $sp, 0x28
    addiu $a2, $sp, 0x30
    jal PlaceHighwayCircles
     addiu $a3, $sp, 0x48
    j .L800AA3D4
     addiu $v0, $s5, 0x1
.L800AA0B8:
    sra $a0, $v0, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 7
    lui $v1, %hi(D_800B4F8C)
    addiu $v1, $v1, %lo(D_800B4F8C)
    addu $s1, $v0, $v1
    lw $v1, 0x0($s1)
    ori $v0, $zero, 0x5
    beq $v1, $v0, .L800AA3D4
     addiu $v0, $s4, 0x1
    addiu $a1, $sp, 0x38
    addiu $a2, $sp, 0x40
    jal PlaceHighwayCircles
     addiu $a3, $sp, 0x4A
    addiu $a2, $sp, 0x10
    addiu $a3, $sp, 0x20
    lui $v0, %hi(riders_place)
    lw $v0, %lo(riders_place)($v0)
    lw $a0, 0x20($s1)
    lw $a1, 0x18($s1)
    jal FindRoadPlaceAndTurn
     addu $a0, $v0, $a0
    lh $v0, 0x38($sp)
    lh $v1, 0x28($sp)
    nop
    subu $v0, $v0, $v1
    mult $v0, $v0
    lh $v0, 0x3A($sp)
    lh $v1, 0x2A($sp)
    mflo $a1
    subu $v0, $v0, $v1
    mult $v0, $v0
    lh $v1, 0x2C($sp)
    lh $v0, 0x3C($sp)
    mflo $a2
    subu $v0, $v0, $v1
    mult $v0, $v0
    ori $s2, $zero, 0xFFFF
    lw $v1, 0x68($s1)
    lw $v0, 0x68($s3)
    lw $a0, 0xC8($s1)
    addu $v0, $v0, $v1
    lw $v1, 0xC8($s3)
    addu $a1, $a1, $a2
    addu $v0, $v0, $v1
    addu $s0, $v0, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    slt $v0, $v0, $s0
    beq $v0, $zero, .L800AA1B8
     nop
    lh $v1, 0x3C($sp)
    lh $a0, 0x2C($sp)
    lh $v0, 0x38($sp)
    lh $a1, 0x28($sp)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    lh $v1, 0x22($sp)
    nop
    addiu $v1, $v1, -0x800
    addu $s2, $v0, $v1
.L800AA1B8:
    bne $s2, $s6, .L800AA3B8
     nop
    lh $v0, 0x38($sp)
    lh $v1, 0x30($sp)
    nop
    subu $v0, $v0, $v1
    mult $v0, $v0
    lh $v0, 0x3A($sp)
    lh $v1, 0x32($sp)
    mflo $a1
    subu $v0, $v0, $v1
    mult $v0, $v0
    lh $v1, 0x34($sp)
    lh $v0, 0x3C($sp)
    mflo $a2
    subu $v0, $v0, $v1
    mult $v0, $v0
    lw $v1, 0x68($s1)
    lw $v0, 0x6C($s3)
    lw $a0, 0xC8($s1)
    addu $v0, $v0, $v1
    lw $v1, 0xC8($s3)
    addu $a1, $a1, $a2
    addu $v0, $v0, $v1
    addu $s0, $v0, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    slt $v0, $v0, $s0
    beq $v0, $zero, .L800AA260
     nop
    lh $v1, 0x3C($sp)
    lh $a0, 0x34($sp)
    lh $v0, 0x38($sp)
    lh $a1, 0x30($sp)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    lh $v1, 0x22($sp)
    nop
    addiu $v1, $v1, -0x800
    addu $s2, $v0, $v1
.L800AA260:
    bne $s2, $s6, .L800AA3B8
     nop
    lh $v0, 0x40($sp)
    lh $v1, 0x28($sp)
    nop
    subu $v0, $v0, $v1
    mult $v0, $v0
    lh $v0, 0x42($sp)
    lh $v1, 0x2A($sp)
    mflo $a1
    subu $v0, $v0, $v1
    mult $v0, $v0
    lh $v1, 0x2C($sp)
    lh $v0, 0x44($sp)
    mflo $a2
    subu $v0, $v0, $v1
    mult $v0, $v0
    lw $v1, 0x6C($s1)
    lw $v0, 0x68($s3)
    lw $a0, 0xC8($s1)
    addu $v0, $v0, $v1
    lw $v1, 0xC8($s3)
    addu $a1, $a1, $a2
    addu $v0, $v0, $v1
    addu $s0, $v0, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    slt $v0, $v0, $s0
    beq $v0, $zero, .L800AA308
     nop
    lh $v1, 0x44($sp)
    lh $a0, 0x2C($sp)
    lh $v0, 0x40($sp)
    lh $a1, 0x28($sp)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    lh $v1, 0x22($sp)
    nop
    addiu $v1, $v1, -0x800
    addu $s2, $v0, $v1
.L800AA308:
    bne $s2, $s6, .L800AA3B8
     nop
    lh $v0, 0x40($sp)
    lh $v1, 0x30($sp)
    nop
    subu $v0, $v0, $v1
    mult $v0, $v0
    lh $v0, 0x42($sp)
    lh $v1, 0x32($sp)
    mflo $a1
    subu $v0, $v0, $v1
    mult $v0, $v0
    lh $v1, 0x34($sp)
    lh $v0, 0x44($sp)
    mflo $a2
    subu $v0, $v0, $v1
    mult $v0, $v0
    lw $v1, 0x6C($s1)
    lw $v0, 0x6C($s3)
    lw $a0, 0xC8($s1)
    addu $v0, $v0, $v1
    lw $v1, 0xC8($s3)
    addu $a1, $a1, $a2
    addu $v0, $v0, $v1
    addu $s0, $v0, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    slt $v0, $v0, $s0
    beq $v0, $zero, .L800AA3B0
     nop
    lh $v1, 0x44($sp)
    lh $a0, 0x34($sp)
    lh $v0, 0x40($sp)
    lh $a1, 0x30($sp)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    lh $v1, 0x22($sp)
    nop
    addiu $v1, $v1, -0x800
    addu $s2, $v0, $v1
.L800AA3B0:
    beq $s2, $s6, .L800AA3D4
     addiu $v0, $s4, 0x1
.L800AA3B8:
    sll $a0, $s5, 16
    sra $a0, $a0, 16
    sll $a1, $s4, 16
    sra $a1, $a1, 16
    jal BumpHighwayActors
     addu $a2, $s2, $zero
    addiu $v0, $s4, 0x1
.L800AA3D4:
    addu $s4, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $s7
    bne $v0, $zero, .L800AA0B8
     sll $v0, $s4, 16
    addiu $v0, $s5, 0x1
.L800AA3F0:
    addu $s5, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $s7
    bne $v0, $zero, .L800AA074
     sll $v0, $s5, 16
    lw $ra, 0x70($sp)
    lw $s7, 0x6C($sp)
    lw $s6, 0x68($sp)
    lw $s5, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine highway 800AA438 BumpHighwayActors
# WHAT IT DOES: lets two riders bump: both are pushed apart, and what the blow does to them.
# HOW: a noise unless it is the player and the truck. The push is 5000 in the direction between them; the player gets
#      half of it, and one who bumps into the boss gets it twice while the boss stays. An enemy that falls hits the
#      other for 15. Whoever bumps into the truck, except the player, hurts the party on it. The player loses 64 by an
#      enemy and hits it for 1. The boss hits for 20.
# Entry: first and second = the riders, first the smaller number; angle = the direction. Exit: their states.
.section .text.BumpHighwayActors, "ax", @progbits
.globl BumpHighwayActors
BumpHighwayActors:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a2, $zero
    addu $v1, $zero, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a0, $zero
    sw $s4, 0x20($sp)
    addu $s4, $a1, $zero
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sw $ra, 0x24($sp)
    sw $s2, 0x18($sp)
    bne $a0, $zero, .L800AA480
     sw $s1, 0x14($sp)
    sll $v0, $a1, 16
    sra $v0, $v0, 16
    xori $v0, $v0, 0x1
    sltu $v1, $zero, $v0
.L800AA480:
    ori $v0, $zero, 0x1
    bne $a0, $v0, .L800AA4A0
     nop
    sll $v0, $a1, 16
    sra $v0, $v0, 16
    beq $v0, $a0, .L800AA4A0
     ori $v0, $zero, 0x1
    ori $v1, $zero, 0x1
.L800AA4A0:
    bne $v1, $v0, .L800AA4CC
     ori $a0, $zero, 0x91
    ori $a1, $zero, 0x2
    jal PlayHighwaySound
     ori $a2, $zero, 0x5
    ori $a0, $zero, 0x6F
    jal SetHighwaySoundVolume
     ori $a1, $zero, 0x2
    addu $a0, $zero, $zero
    jal SetHighwaySoundPitch
     ori $a1, $zero, 0x2
.L800AA4CC:
    bgez $s0, .L800AA4D8
     addu $v0, $s0, $zero
    addiu $v0, $s0, 0xFFF
.L800AA4D8:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $s0, $s0, $v0
    bgez $s0, .L800AA4F0
     nop
    addiu $s0, $s0, 0x1000
.L800AA4F0:
    jal rsin
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 4
    addu $v1, $v1, $v0
    jal rcos
     sll $s2, $v1, 3
    sra $s1, $s2, 11
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    sll $v0, $s3, 16
    sra $a0, $v0, 16
    beq $a0, $zero, .L800AA580
     sra $a1, $v1, 12
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 7
    lui $at, %hi(D_800B5030)
    addiu $at, $at, %lo(D_800B5030)
    addu $at, $at, $v0
    sw $a1, 0x0($at)
    lui $at, %hi(D_800B5038)
    addiu $at, $at, %lo(D_800B5038)
    addu $at, $at, $v0
    sw $s1, 0x0($at)
    j .L800AA59C
     sll $v0, $s4, 16
.L800AA580:
    sra $v0, $v1, 13
    lui $at, %hi(D_800B5030)
    sw $v0, %lo(D_800B5030)($at)
    sra $v0, $s2, 12
    lui $at, %hi(D_800B5038)
    sw $v0, %lo(D_800B5038)($at)
    sll $v0, $s4, 16
.L800AA59C:
    sra $a0, $v0, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 7
    subu $v1, $zero, $a1
    lui $at, %hi(D_800B5030)
    addiu $at, $at, %lo(D_800B5030)
    addu $at, $at, $v0
    sw $v1, 0x0($at)
    subu $v1, $zero, $s1
    lui $at, %hi(D_800B5038)
    addiu $at, $at, %lo(D_800B5038)
    addu $at, $at, $v0
    sw $v1, 0x0($at)
    sll $v0, $s3, 16
    sra $v1, $v0, 16
    slti $v0, $v1, 0x2
    bne $v0, $zero, .L800AA63C
     sll $v0, $s4, 16
    ori $v0, $zero, 0x5
    bne $a0, $v0, .L800AA63C
     sll $v0, $s4, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 7
    sll $v1, $a1, 1
    lui $at, %hi(D_800B5030)
    addiu $at, $at, %lo(D_800B5030)
    addu $at, $at, $v0
    sw $v1, 0x0($at)
    sll $v1, $s1, 1
    lui $at, %hi(D_800B5038)
    addiu $at, $at, %lo(D_800B5038)
    addu $at, $at, $v0
    sw $v1, 0x0($at)
    lui $at, %hi(D_800B57B0)
    sw $zero, %lo(D_800B57B0)($at)
    lui $at, %hi(D_800B57B8)
    sw $zero, %lo(D_800B57B8)($at)
    sll $v0, $s4, 16
.L800AA63C:
    sra $v1, $v0, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 7
    lui $at, %hi(D_800B4F8C)
    addiu $at, $at, %lo(D_800B4F8C)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    ori $v0, $zero, 0x2
    bne $a1, $v0, .L800AA6AC
     sll $v0, $s3, 16
    sra $a0, $v0, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 7
    lui $at, %hi(D_800B4F8C)
    addiu $at, $at, %lo(D_800B4F8C)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    beq $v0, $a1, .L800AA6DC
     slti $v0, $a0, 0x2
    bne $v0, $zero, .L800AA6AC
     slti $v0, $v1, 0x2
    bne $v0, $zero, .L800AA6B0
     sll $v1, $s3, 16
    jal HitHighwayActor
     ori $a1, $zero, 0xF
.L800AA6AC:
    sll $v1, $s3, 16
.L800AA6B0:
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 7
    lui $at, %hi(D_800B4F8C)
    addiu $at, $at, %lo(D_800B4F8C)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800AA734
     sll $v0, $s3, 16
.L800AA6DC:
    sll $v0, $s4, 16
    sra $a0, $v0, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 7
    lui $at, %hi(D_800B4F8C)
    addiu $at, $at, %lo(D_800B4F8C)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800AA730
     sll $v0, $s3, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L800AA734
     sll $v0, $s3, 16
    slti $v0, $a0, 0x2
    bne $v0, $zero, .L800AA734
     sll $v0, $s3, 16
    jal HitHighwayActor
     ori $a1, $zero, 0xF
.L800AA730:
    sll $v0, $s3, 16
.L800AA734:
    sra $v0, $v0, 16
    ori $v1, $zero, 0x1
    bne $v0, $v1, .L800AA760
     sll $v0, $s3, 16
    sll $v0, $s4, 16
    sra $a0, $v0, 16
    beq $a0, $zero, .L800AA760
     sll $v0, $s3, 16
    jal HitHighwayTruck
     addu $a1, $s0, $zero
    sll $v0, $s3, 16
.L800AA760:
    bne $v0, $zero, .L800AA7BC
     sll $v0, $s4, 16
    sra $s0, $v0, 16
    ori $s1, $zero, 0x1
    beq $s0, $s1, .L800AA780
     addu $a0, $zero, $zero
    jal HurtHighwayParty
     ori $a1, $zero, 0x40
.L800AA780:
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v0, $v0, 7
    lui $at, %hi(D_800B4F8C)
    addiu $at, $at, %lo(D_800B4F8C)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800AA7B8
     nop
    beq $s0, $s1, .L800AA7B8
     addu $a0, $s0, $zero
    jal HitHighwayActor
     ori $a1, $zero, 0x1
.L800AA7B8:
    sll $v0, $s4, 16
.L800AA7BC:
    sra $v0, $v0, 16
    ori $v1, $zero, 0x5
    bne $v0, $v1, .L800AA7D8
     sll $a0, $s3, 16
    sra $a0, $a0, 16
    jal HitHighwayActor
     ori $a1, $zero, 0x14
.L800AA7D8:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine highway 800AA7FC HitHighwayActor
# WHAT IT DOES: hits a rider.
# HOW: the player takes nothing here and the truck is only jolted. An enemy with strength left loses it, turns red and
#      is hurt for 28 frames. One that has none left falls in one of three ways and gives 500 points; when more than one
#      enemy was there and the camera is of kind 1, it then follows a path of the fall.
# Entry: number = the rider, damage = what it loses. Exit: its state, chase_score, enemies_come.
.section .text.HitHighwayActor, "ax", @progbits
.globl HitHighwayActor
HitHighwayActor:
    addiu $sp, $sp, -0x20
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 7
    lui $v0, %hi(D_800B4F8C)
    addiu $v0, $v0, %lo(D_800B4F8C)
    sw $s0, 0x10($sp)
    addu $s0, $v1, $v0
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    lw $s1, 0x4($s0)
    ori $s2, $zero, 0x1
    beq $s1, $s2, .L800AA854
     addiu $v0, $v0, -0x40
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L800AA9C8
     ori $v0, $zero, 0x2
    beq $s1, $v0, .L800AA88C
     nop
    j .L800AA9C8
     nop
.L800AA854:
    addu $v0, $v1, $v0
    lui $a2, %hi(D_800B5124)
    lw $a2, %lo(D_800B5124)($a2)
    lui $v1, %hi(D_800B512C)
    lw $v1, %lo(D_800B512C)($v1)
    lw $a0, 0x60($v0)
    lw $a1, 0x58($v0)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $a2, $a1
    ori $v0, $zero, 0x12
    sw $s2, 0x0($s0)
    j .L800AA9C8
     sw $v0, 0x100($s0)
.L800AA88C:
    lw $v0, 0x88($s0)
    nop
    bgtz $v0, .L800AA978
     subu $v0, $v0, $a1
    ori $a0, $zero, 0x138
    ori $a1, $zero, 0x1
    lui $v0, %hi(chase_score)
    lw $v0, %lo(chase_score)($v0)
    nop
    addiu $v0, $v0, 0x1F4
    lui $at, %hi(chase_score)
    sw $v0, %lo(chase_score)($at)
    jal PlayHighwaySound
     ori $a2, $zero, 0xA
    jal func_80042DA8
     sw $s1, 0x0($s0)
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    lw $a0, 0x10($s0)
    ori $v1, $zero, 0x3B
    sw $v1, 0x108($s0)
    sw $zero, 0x110($s0)
    addiu $a0, $a0, -0x1
    sw $a0, 0x10($s0)
    sra $a0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $a0
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    lui $v1, %hi(enemies_come)
    lbu $v1, %lo(enemies_come)($v1)
    subu $v0, $v0, $a0
    beq $v1, $s2, .L800AA958
     sw $v0, 0x118($s0)
    lui $v0, %hi(chase_camera_kind)
    lbu $v0, %lo(chase_camera_kind)($v0)
    nop
    bne $v0, $s2, .L800AA958
     nop
    jal func_80042DA8
     nop
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $a0, $v0, 0x3
    ori $a1, $zero, 0x4
    jal StartHighwayCameraPath
     ori $a2, $zero, 0x9C40
.L800AA958:
    lui $v0, %hi(enemies_come)
    lbu $v0, %lo(enemies_come)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(enemies_come)
    sb $v0, %lo(enemies_come)($at)
    j .L800AA9C8
     nop
.L800AA978:
    sw $v0, 0x88($s0)
    ori $v0, $zero, 0x1C
    sw $s2, 0x0($s0)
    sw $v0, 0x104($s0)
    lui $at, %hi(D_800B4F98)
    addiu $at, $at, %lo(D_800B4F98)
    addu $at, $at, $v1
    lw $v1, 0x0($at)
    ori $v0, $zero, 0x13
    beq $v1, $v0, .L800AA9C8
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    ori $v0, $zero, 0xFF
    lui $at, %hi(D_800BC75C)
    addiu $at, $at, %lo(D_800BC75C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L800AA9C8:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine highway 800AA9E4 HitHighwayTruck
# WHAT IT DOES: a rider has bumped into the truck: one of the party on it is hurt, and 50 points are lost.
# HOW: the quarter from which the blow comes chooses whose strength goes down by 400. The truck turns red.
# Entry: number = the rider, not used; angle = the direction. Exit: the gauges, chase_score.
.section .text.HitHighwayTruck, "ax", @progbits
.globl HitHighwayTruck
HitHighwayTruck:
    lui $v0, %hi(chase_score)
    lw $v0, %lo(chase_score)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    beq $v0, $zero, .L800AAA0C
     sw $ra, 0x14($sp)
    addiu $v0, $v0, -0x32
    lui $at, %hi(chase_score)
    sw $v0, %lo(chase_score)($at)
.L800AAA0C:
    addiu $s0, $s0, 0x800
    bgez $s0, .L800AAA1C
     addu $v0, $s0, $zero
    addiu $v0, $s0, 0xFFF
.L800AAA1C:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $s0, $s0, $v0
    sltiu $v0, $s0, 0x400
    beq $v0, $zero, .L800AAA3C
     ori $a0, $zero, 0x2
    jal HurtHighwayParty
     ori $a1, $zero, 0x190
.L800AAA3C:
    addiu $v0, $s0, -0x400
    sltiu $v0, $v0, 0x400
    beq $v0, $zero, .L800AAA54
     ori $a0, $zero, 0x3
    jal HurtHighwayParty
     ori $a1, $zero, 0x190
.L800AAA54:
    addiu $v0, $s0, -0x800
    sltiu $v0, $v0, 0x400
    beq $v0, $zero, .L800AAA6C
     ori $a0, $zero, 0x1
    jal HurtHighwayParty
     ori $a1, $zero, 0x190
.L800AAA6C:
    addiu $v0, $s0, -0xC00
    sltiu $v0, $v0, 0x400
    beq $v0, $zero, .L800AAA84
     ori $a0, $zero, 0x4
    jal HurtHighwayParty
     ori $a1, $zero, 0x190
.L800AAA84:
    lui $v1, %hi(D_800B5114)
    lw $v1, %lo(D_800B5114)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    ori $v0, $zero, 0xFF
    lui $at, %hi(D_800BC75C)
    addiu $at, $at, %lo(D_800BC75C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine highway 800AAACC SendChaseRiderOnPath
# WHAT IT DOES: sends a rider along a path of the path file.
# HOW: the path begins at 0 and ends with its last point.
# Entry: number = the rider, path = the path's number. Exit: its state.
.section .text.SendChaseRiderOnPath, "ax", @progbits
.globl SendChaseRiderOnPath
SendChaseRiderOnPath:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sll $s0, $a0, 1
    addu $s0, $s0, $a0
    sll $s0, $s0, 7
    lui $v0, %hi(D_800B4F8C)
    addiu $v0, $v0, %lo(D_800B4F8C)
    addu $s0, $s0, $v0
    sw $ra, 0x14($sp)
    jal FindHighwayPath
     andi $a0, $a1, 0xFF
    lui $a0, %hi(found_path)
    lw $a0, %lo(found_path)($a0)
    lui $v0, %hi(found_path_points)
    lw $v0, %lo(found_path_points)($v0)
    ori $v1, $zero, 0x1
    sw $v1, 0xCC($s0)
    sw $zero, 0xD8($s0)
    addiu $v0, $v0, -0x1
    sll $v0, $v0, 16
    addiu $v0, $v0, -0x1
    sw $a0, 0xD0($s0)
    sw $v0, 0xD4($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine highway 800AAB3C SteerHighwayEnemy
# WHAT IT DOES: steers an enemy.
# HOW: one that leaves goes back as fast as it can and is taken away far behind. The others go by their sort. 10 makes
#      for the truck and backs away from the player while he swings his sword near it. 11 makes for the truck, more
#      slowly. 12 does too, but at times it circles the player for up to 89 frames. One that is hurt does not steer, and
#      one that is too far behind goes ahead.
# Entry: number = the rider, 2 to 4. Exit: its state.
.section .text.SteerHighwayEnemy, "ax", @progbits
.globl SteerHighwayEnemy
SteerHighwayEnemy:
    addiu $sp, $sp, -0x30
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sw $s3, 0x24($sp)
    sll $s3, $v0, 7
    sw $s0, 0x18($sp)
    lui $s0, %hi(D_800B4F8C)
    addiu $s0, $s0, %lo(D_800B4F8C)
    sw $s1, 0x1C($sp)
    addu $s1, $s3, $s0
    sw $ra, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s2, 0x20($sp)
    lw $v0, 0x114($s1)
    nop
    beq $v0, $zero, .L800AACC8
     ori $s2, $zero, 0xFA0
    ori $a0, $zero, 0xC00
    ori $v0, $zero, 0xC00
    jal rcos
     sw $v0, 0xFC($s1)
    mult $v0, $s2
    lw $a0, 0xFC($s1)
    lw $v1, 0xA4($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    jal rsin
     sw $v0, 0xA4($s1)
    mult $v0, $s2
    lui $a1, 0x6666
    lw $a0, 0xA4($s1)
    mflo $v0
    ori $a1, $a1, 0x6667
    sll $a0, $a0, 3
    mult $a0, $a1
    lw $v1, 0xAC($s1)
    sra $v0, $v0, 11
    addu $v0, $v0, $v1
    sw $v0, 0xAC($s1)
    lw $v1, 0xAC($s1)
    mfhi $v0
    sll $v1, $v1, 3
    mult $v1, $a1
    sra $a0, $a0, 31
    sra $v0, $v0, 2
    subu $v0, $v0, $a0
    sra $v1, $v1, 31
    sw $v0, 0xA4($s1)
    lw $a0, 0xA4($s1)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    lw $v1, 0x18($s1)
    sw $v0, 0xAC($s1)
    lw $v0, 0x20($s1)
    lw $a1, 0xAC($s1)
    addu $v1, $v1, $a0
    addu $v0, $v0, $a1
    sw $v0, 0x20($s1)
    slti $v0, $v0, -0x1388
    beq $v0, $zero, .L800AB108
     sw $v1, 0x18($s1)
    lw $v1, 0x8($s1)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    lui $v1, %hi(motions)
    lw $v1, %lo(motions)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $zero, 0x0($v0)
    lw $v1, 0xC($s1)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    lui $v1, %hi(motions)
    lw $v1, %lo(motions)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $zero, 0x0($v0)
    ori $v0, $zero, 0x5
    sw $v0, 0x0($s1)
    lw $v0, 0x14($s1)
    nop
    blez $v0, .L800AB108
     addu $s2, $zero, $zero
    addiu $v0, $s0, -0x28
    addu $s0, $s3, $v0
.L800AACA0:
    lw $a0, 0x0($s0)
    jal RemoveChaseObject
     addiu $s0, $s0, 0x4
    lw $v0, 0x14($s1)
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $v0
    beq $v0, $zero, .L800AB108
     nop
    j .L800AACA0
     nop
.L800AACC8:
    lw $v1, 0x90($s1)
    ori $v0, $zero, 0xA
    beq $v1, $v0, .L800AACF8
     slti $v0, $v1, 0xA
    bne $v0, $zero, .L800AB0EC
     ori $v0, $zero, 0xB
    beq $v1, $v0, .L800AAE98
     ori $v0, $zero, 0xC
    beq $v1, $v0, .L800AAEF8
     addiu $s0, $s0, -0x40
    j .L800AB0EC
     nop
.L800AACF8:
    addiu $s0, $s0, -0x40
    addu $s0, $s3, $s0
    lw $v0, 0x0($s1)
    lui $v1, %hi(D_800B5124)
    lw $v1, %lo(D_800B5124)($v1)
    lw $a0, 0x60($s0)
    lw $a1, 0x58($s0)
    xori $v0, $v0, 0x1
    sltu $v0, $zero, $v0
    subu $v0, $zero, $v0
    andi $s2, $v0, 0x3E8
    lui $v0, %hi(D_800B512C)
    lw $v0, %lo(D_800B512C)($v0)
    subu $a1, $v1, $a1
    jal ratan2
     subu $a0, $v0, $a0
    addu $s3, $v0, $zero
    lui $v1, %hi(D_800B4FA4)
    lw $v1, %lo(D_800B4FA4)($v1)
    lui $v0, %hi(D_800B4FAC)
    lw $v0, %lo(D_800B4FAC)($v0)
    lw $a0, 0x60($s0)
    lw $a1, 0x58($s0)
    subu $a0, $v0, $a0
    jal ratan2
     subu $a1, $v1, $a1
    lui $a1, %hi(D_800B50E4)
    lw $a1, %lo(D_800B50E4)($a1)
    lw $a2, 0x18($s0)
    lw $v1, 0x18($a1)
    lw $a0, 0x18($a2)
    nop
    subu $v1, $v1, $a0
    mult $v1, $v1
    lw $v1, 0x1C($a1)
    lw $a0, 0x1C($a2)
    mflo $a3
    subu $v1, $v1, $a0
    mult $v1, $v1
    lw $a0, 0x20($a2)
    lw $v1, 0x20($a1)
    mflo $a1
    subu $v1, $v1, $a0
    mult $v1, $v1
    addu $s4, $v0, $zero
    addu $a3, $a3, $a1
    mflo $a0
    jal SquareRoot0
     addu $a0, $a3, $a0
    lui $a0, %hi(D_800B4F64)
    lw $a0, %lo(D_800B4F64)($a0)
    lw $a2, 0x18($s0)
    lw $v0, 0x18($a0)
    lw $v1, 0x18($a2)
    nop
    subu $v0, $v0, $v1
    mult $v0, $v0
    lw $v0, 0x1C($a0)
    lw $v1, 0x1C($a2)
    mflo $a1
    subu $v0, $v0, $v1
    mult $v0, $v0
    lw $v1, 0x20($a2)
    lw $v0, 0x20($a0)
    mflo $a0
    subu $v0, $v0, $v1
    mult $v0, $v0
    addu $a1, $a1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    addu $a0, $v0, $zero
    lui $v1, %hi(enemies_come)
    lbu $v1, %lo(enemies_come)($v1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800AAE60
     ori $s0, $zero, 0x1
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L800AAE48
     nop
    beq $v1, $s0, .L800AAE5C
     slti $v0, $a0, 0x1F4
    j .L800AAE70
     nop
.L800AAE48:
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800AAE64
     slti $v0, $a0, 0x1F4
    j .L800AAE70
     nop
.L800AAE5C:
    sw $s3, 0xFC($s1)
.L800AAE60:
    sw $s3, 0xFC($s1)
.L800AAE64:
    ori $s2, $zero, 0x3E8
    sw $s3, 0xFC($s1)
    slti $v0, $a0, 0x1F4
.L800AAE70:
    beq $v0, $zero, .L800AB01C
     nop
    lui $v0, %hi(D_800B5090)
    lw $v0, %lo(D_800B5090)($v0)
    nop
    beq $v0, $zero, .L800AB01C
     addiu $v0, $s4, 0x800
    ori $s2, $zero, 0x514
    j .L800AB01C
     sw $v0, 0xFC($s1)
.L800AAE98:
    lw $v0, 0x0($s1)
    lui $a2, %hi(D_800B5124)
    lw $a2, %lo(D_800B5124)($a2)
    lui $v1, %hi(D_800B512C)
    lw $v1, %lo(D_800B512C)($v1)
    xori $v0, $v0, 0x1
    sltu $v0, $zero, $v0
    subu $v0, $zero, $v0
    andi $s2, $v0, 0x320
    addiu $v0, $s0, -0x40
    addu $v0, $s3, $v0
    lw $a0, 0x60($v0)
    lw $a1, 0x58($v0)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $a2, $a1
    lw $a0, 0x38($s1)
    lw $v1, 0x20($s1)
    nop
    slt $v1, $v1, $a0
    beq $v1, $zero, .L800AB040
     sw $v0, 0xFC($s1)
    j .L800AB038
     ori $s2, $zero, 0x7D0
.L800AAEF8:
    addu $s0, $s3, $s0
    lw $v0, 0x0($s1)
    lui $v1, %hi(D_800B5124)
    lw $v1, %lo(D_800B5124)($v1)
    lw $a0, 0x60($s0)
    lw $a1, 0x58($s0)
    xori $v0, $v0, 0x1
    sltu $v0, $zero, $v0
    subu $v0, $zero, $v0
    andi $s2, $v0, 0x320
    lui $v0, %hi(D_800B512C)
    lw $v0, %lo(D_800B512C)($v0)
    subu $a1, $v1, $a1
    jal ratan2
     subu $a0, $v0, $a0
    addu $s3, $v0, $zero
    lui $v1, %hi(D_800B4FA4)
    lw $v1, %lo(D_800B4FA4)($v1)
    lui $v0, %hi(D_800B4FAC)
    lw $v0, %lo(D_800B4FAC)($v0)
    lw $a0, 0x60($s0)
    lw $a1, 0x58($s0)
    subu $a0, $v0, $a0
    jal ratan2
     subu $a1, $v1, $a1
    lw $v1, 0x11C($s1)
    nop
    bne $v1, $zero, .L800AB008
     addu $s4, $v0, $zero
    jal func_80042DA8
     nop
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    bne $v0, $v1, .L800AAFF0
     nop
    jal func_80042DA8
     nop
    lui $v1, 0xB60B
    ori $v1, $v1, 0x60B7
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    sw $v0, 0x11C($s1)
.L800AAFF0:
    lw $v0, 0x11C($s1)
    nop
    bne $v0, $zero, .L800AB010
     addiu $v1, $s4, 0x200
    j .L800AB01C
     sw $s3, 0xFC($s1)
.L800AB008:
    lw $v0, 0x11C($s1)
    addiu $v1, $s4, 0x200
.L800AB010:
    sw $v1, 0xFC($s1)
    addiu $v0, $v0, -0x1
    sw $v0, 0x11C($s1)
.L800AB01C:
    lw $v1, 0x38($s1)
    lw $v0, 0x20($s1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800AB040
     nop
    ori $s2, $zero, 0x7D0
.L800AB038:
    ori $v0, $zero, 0x400
    sw $v0, 0xFC($s1)
.L800AB040:
    lw $a0, 0xFC($s1)
    jal rcos
     nop
    mult $v0, $s2
    lw $a0, 0xFC($s1)
    lw $v1, 0xA4($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    jal rsin
     sw $v0, 0xA4($s1)
    mult $v0, $s2
    lui $a1, 0x6666
    lw $a0, 0xA4($s1)
    mflo $v0
    ori $a1, $a1, 0x6667
    sll $a0, $a0, 3
    mult $a0, $a1
    lw $v1, 0xAC($s1)
    sra $v0, $v0, 11
    addu $v0, $v0, $v1
    sw $v0, 0xAC($s1)
    lw $v1, 0xAC($s1)
    mfhi $v0
    sll $v1, $v1, 3
    mult $v1, $a1
    sra $a0, $a0, 31
    sra $v0, $v0, 2
    subu $v0, $v0, $a0
    sra $v1, $v1, 31
    sw $v0, 0xA4($s1)
    lw $a0, 0xA4($s1)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sw $v0, 0xAC($s1)
    lw $v0, 0x18($s1)
    lw $v1, 0x20($s1)
    lw $a1, 0xAC($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sw $v0, 0x18($s1)
    sw $v1, 0x20($s1)
.L800AB0EC:
    lw $v0, 0x20($s1)
    lw $v1, 0x2C($s1)
    nop
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800AB108
     nop
    sw $v1, 0x20($s1)
.L800AB108:
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
