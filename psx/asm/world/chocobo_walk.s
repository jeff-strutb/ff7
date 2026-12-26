# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800B2638 GetPathPointPlace
# WHAT IT DOES: Gives the middle of a triangle of the path as a place on the map.
# HOW: The mean of the three corners and the corner of the mesh. The height is 0.
# Entry: the step of the path, and where to put the place. Exit: nothing.
.section .text.GetPathPointPlace, "ax", @progbits
.globl GetPathPointPlace
GetPathPointPlace:
    addu $t1, $a1, $zero
    beq $t1, $zero, .L800B2714
     addu $t2, $a0, $zero
    lui $t0, 0x5555
    ori $t0, $t0, 0x5556
    lw $a2, 0x4($t2)
    lw $a3, 0x0($t2)
    lbu $v1, 0x0($a2)
    lw $a1, 0x8($a3)
    lbu $a0, 0x1($a2)
    lbu $v0, 0x2($a2)
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    sll $a0, $a0, 3
    addu $a0, $a0, $a1
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    lh $v1, 0x0($v1)
    lh $a0, 0x0($a0)
    lh $v0, 0x0($v0)
    addu $v1, $v1, $a0
    addu $v1, $v1, $v0
    mult $v1, $t0
    lh $a0, 0x10($a3)
    sra $v1, $v1, 31
    sw $zero, 0x4($t1)
    sll $a0, $a0, 13
    mfhi $v0
    subu $v0, $v0, $v1
    addu $v0, $v0, $a0
    sw $v0, 0x0($t1)
    lbu $v0, 0x0($a2)
    lbu $a0, 0x1($a2)
    lbu $v1, 0x2($a2)
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    sll $a0, $a0, 3
    addu $a0, $a0, $a1
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    lh $v0, 0x4($v0)
    lh $a0, 0x4($a0)
    lh $v1, 0x4($v1)
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    mult $v0, $t0
    lw $v1, 0x0($t2)
    nop
    lh $v1, 0x12($v1)
    sra $v0, $v0, 31
    sll $v1, $v1, 13
    mfhi $a0
    subu $a0, $a0, $v0
    addu $a0, $a0, $v1
    sw $a0, 0x8($t1)
.L800B2714:
    jr $ra
     nop

# @routine world 800B271C PlaceChocoboOnPath
# WHAT IT DOES: Puts a chocobo on the path that was found.
# HOW: The current model's kind says which of the three walkers it is: 41 the second, 42 the third, any other the
#      first. In way 1 it starts at the far end and comes to the start. In way 2 it goes from the third triangle to
#      the far end. In way 3 it goes there from the first, and a model of kind 4 is moved. Works only while a path
#      is ready.
# Entry: the way, 1 to 3. Exit: chocobo_walk_way.
.section .text.PlaceChocoboOnPath, "ax", @progbits
.globl PlaceChocoboOnPath
PlaceChocoboOnPath:
    addiu $sp, $sp, -0x30
    sw $s2, 0x28($sp)
    addu $s2, $a0, $zero
    lui $v1, %hi(chocobo_path_state)
    lw $v1, %lo(chocobo_path_state)($v1)
    ori $v0, $zero, 0x2
    sw $ra, 0x2C($sp)
    sw $s1, 0x24($sp)
    bne $v1, $v0, .L800B28B0
     sw $s0, 0x20($sp)
    jal GetActiveEntityModel
     nop
    addu $v1, $v0, $zero
    ori $v0, $zero, 0x29
    beq $v1, $v0, .L800B2768
     xori $v0, $v1, 0x2A
    sltiu $v0, $v0, 0x1
    j .L800B276C
     sll $a0, $v0, 1
.L800B2768:
    ori $a0, $zero, 0x1
.L800B276C:
    ori $v0, $zero, 0x2
    beq $s2, $v0, .L800B27E0
     slti $v0, $s2, 0x3
    beq $v0, $zero, .L800B2790
     ori $v0, $zero, 0x1
    beq $s2, $v0, .L800B27A4
     nop
    j .L800B28A8
     nop
.L800B2790:
    ori $v0, $zero, 0x3
    beq $s2, $v0, .L800B2844
     sll $s1, $a0, 2
    j .L800B28A8
     nop
.L800B27A4:
    lui $v1, %hi(chocobo_walk_steps)
    addiu $v1, $v1, %lo(chocobo_walk_steps)
    sll $a0, $a0, 2
    lui $v0, %hi(chocobo_path_end)
    lw $v0, %lo(chocobo_path_end)($v0)
    addu $v1, $a0, $v1
    sw $v0, 0x0($v1)
    ori $v0, $zero, 0x5
    lui $at, %hi(chocobo_walk_marks)
    addiu $at, $at, %lo(chocobo_walk_marks)
    addu $at, $at, $a0
    sw $v0, 0x0($at)
    lw $a0, 0x0($v1)
    j .L800B282C
     nop
.L800B27E0:
    lui $v0, %hi(D_8010C854)
    addiu $v0, $v0, %lo(D_8010C854)
    addu $v1, $v0, $zero
    lui $v0, %hi(chocobo_walk_steps)
    addiu $v0, $v0, %lo(chocobo_walk_steps)
    sll $a2, $a0, 2
    lui $a1, %hi(chocobo_path_end)
    lw $a1, %lo(chocobo_path_end)($a1)
    addu $a0, $a2, $v0
    sltu $v0, $v1, $a1
    bne $v0, $zero, .L800B2814
     ori $v0, $zero, 0x7
    addu $v1, $a1, $zero
.L800B2814:
    sw $v1, 0x0($a0)
    lui $at, %hi(chocobo_walk_marks)
    addiu $at, $at, %lo(chocobo_walk_marks)
    addu $at, $at, $a2
    sw $v0, 0x0($at)
    lw $a0, 0x0($a0)
.L800B282C:
    jal GetPathPointPlace
     addiu $a1, $sp, 0x10
    jal PlaceActiveEntity
     addiu $a0, $sp, 0x10
    j .L800B28A8
     nop
.L800B2844:
    lui $v0, %hi(chocobo_path)
    addiu $v0, $v0, %lo(chocobo_path)
    addu $v1, $v0, $zero
    lui $v0, %hi(chocobo_walk_steps)
    addiu $v0, $v0, %lo(chocobo_walk_steps)
    lui $a0, %hi(chocobo_path_end)
    lw $a0, %lo(chocobo_path_end)($a0)
    addu $s0, $s1, $v0
    sltu $v0, $v1, $a0
    bne $v0, $zero, .L800B2874
     nop
    addu $v1, $a0, $zero
.L800B2874:
    ori $a0, $zero, 0x4
    jal SelectEntityByModel
     sw $v1, 0x0($s0)
    lw $a0, 0x0($s0)
    jal GetPathPointPlace
     addiu $a1, $sp, 0x10
    jal PlaceActiveEntity
     addiu $a0, $sp, 0x10
    ori $v0, $zero, 0x7
    lui $at, %hi(chocobo_walk_marks)
    addiu $at, $at, %lo(chocobo_walk_marks)
    addu $at, $at, $s1
    sw $v0, 0x0($at)
.L800B28A8:
    lui $at, %hi(chocobo_walk_way)
    sw $s2, %lo(chocobo_walk_way)($at)
.L800B28B0:
    lw $ra, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine world 800B28CC EndChocoboWalk
# WHAT IT DOES: Ends the walk of a chocobo that has come to the end of its path.
# HOW: In way 3 it is removed. In way 1 its rider becomes the player's, or, when it carries nobody, script 5 of its
#      kind starts. In way 2 it is removed with the one it carries.
# Entry: the walker. Exit: nothing.
.section .text.EndChocoboWalk, "ax", @progbits
.globl EndChocoboWalk
EndChocoboWalk:
    addiu $sp, $sp, -0x18
    addu $a1, $a0, $zero
    lui $v1, %hi(chocobo_walk_way)
    lw $v1, %lo(chocobo_walk_way)($v1)
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800B290C
     sw $ra, 0x10($sp)
    ori $v0, $zero, 0x1
    beq $a1, $v0, .L800B2904
     ori $v0, $zero, 0x2
    bne $a1, $v0, .L800B2910
     ori $a0, $zero, 0x26
    j .L800B2910
     ori $a0, $zero, 0x2A
.L800B2904:
    j .L800B2910
     ori $a0, $zero, 0x29
.L800B290C:
    ori $a0, $zero, 0x4
.L800B2910:
    jal SelectEntityByModel
     nop
    lui $v1, %hi(chocobo_walk_way)
    lw $v1, %lo(chocobo_walk_way)($v1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800B29AC
     slti $v0, $v1, 0x3
    beq $v0, $zero, .L800B2944
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L800B2968
     nop
    j .L800B29BC
     nop
.L800B2944:
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800B29BC
     nop
    jal RemoveActiveWorldEntity
     nop
    lui $at, %hi(chocobo_walk_way)
    sw $zero, %lo(chocobo_walk_way)($at)
    j .L800B29BC
     nop
.L800B2968:
    jal HasActiveEntityRider
     nop
    beq $v0, $zero, .L800B2990
     nop
    jal MakeActiveEntityPlayer
     nop
    jal RequestWorldDismount
     nop
    j .L800B29BC
     nop
.L800B2990:
    jal GetActiveEntityModel
     nop
    addu $a0, $v0, $zero
    jal CallEntityScript
     ori $a1, $zero, 0x5
    j .L800B29BC
     nop
.L800B29AC:
    jal RemoveActiveEntityRider
     nop
    jal RemoveActiveWorldEntity
     nop
.L800B29BC:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B29CC MoveChocobosOnPath
# WHAT IT DOES: Moves the chocobos on their path by one frame.
# HOW: Each goes 120 straight to its aim. When the distance to the aim grows again, it takes the next triangle of the
#      path; the aim is halfway between the middles of this one and the one after. At either end of the path the walk
#      is over, and near the farm also within 2000 of its gate. After way 2 the player gets the control and the view
#      back.
# Entry: nothing. Exit: nothing.
.section .text.MoveChocobosOnPath, "ax", @progbits
.globl MoveChocobosOnPath
MoveChocobosOnPath:
    addiu $sp, $sp, -0x60
    sw $s3, 0x44($sp)
    addu $s3, $zero, $zero
    sw $s5, 0x4C($sp)
    addiu $s5, $sp, 0x18
    sw $s6, 0x50($sp)
    lui $s6, %hi(chocobo_walk_steps)
    addiu $s6, $s6, %lo(chocobo_walk_steps)
    sw $s7, 0x54($sp)
    lui $s7, %hi(chocobo_walk_marks)
    addiu $s7, $s7, %lo(chocobo_walk_marks)
    sw $s2, 0x40($sp)
    addu $s2, $s7, $zero
    sw $s1, 0x3C($sp)
    addu $s1, $zero, $zero
    sw $s4, 0x48($sp)
    addu $s4, $zero, $zero
    sw $ra, 0x58($sp)
    sw $s0, 0x38($sp)
.L800B2A18:
    lw $v0, 0x0($s2)
    nop
    beq $v0, $zero, .L800B2E48
     ori $v0, $zero, 0x3
    lui $v1, %hi(chocobo_walk_way)
    lw $v1, %lo(chocobo_walk_way)($v1)
    nop
    beq $v1, $v0, .L800B2A5C
     ori $v0, $zero, 0x1
    beq $s3, $v0, .L800B2A54
     ori $v0, $zero, 0x2
    bne $s3, $v0, .L800B2A60
     ori $a0, $zero, 0x26
    j .L800B2A60
     ori $a0, $zero, 0x2A
.L800B2A54:
    j .L800B2A60
     ori $a0, $zero, 0x29
.L800B2A5C:
    ori $a0, $zero, 0x4
.L800B2A60:
    jal SelectEntityByModel
     nop
    jal GetActiveEntityPosition
     addu $a0, $s5, $zero
    lw $v1, 0x0($s2)
    nop
    andi $v0, $v1, 0x4
    beq $v0, $zero, .L800B2AD4
     andi $v0, $v1, 0x8
    lw $v0, 0x18($sp)
    nop
    bne $v0, $zero, .L800B2AC0
     nop
    lw $v0, 0x20($sp)
    nop
    bne $v0, $zero, .L800B2AC0
     addu $v0, $s1, $s6
    lw $a0, 0x0($v0)
    jal GetPathPointPlace
     addu $a1, $s5, $zero
    jal PlaceActiveEntity
     addu $a0, $s5, $zero
    j .L800B2E4C
     addiu $s2, $s2, 0x4
.L800B2AC0:
    lw $v0, 0x0($s2)
    nop
    addiu $v0, $v0, 0x4
    j .L800B2E48
     sw $v0, 0x0($s2)
.L800B2AD4:
    beq $v0, $zero, .L800B2E48
     andi $v0, $v1, 0x1
    beq $v0, $zero, .L800B2C14
     addiu $v0, $zero, -0x2
    lui $a1, %hi(chocobo_walk_aims)
    addiu $a1, $a1, %lo(chocobo_walk_aims)
    addu $a1, $s4, $a1
    and $v0, $v1, $v0
    addu $s0, $s1, $s6
    sw $v0, 0x0($s2)
    andi $v0, $v1, 0x2
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lw $v0, 0x0($s0)
    addiu $a0, $a0, -0xC
    addu $a0, $a0, $v0
    jal GetPathPointPlace
     sw $a0, 0x0($s0)
    lw $s0, 0x0($s0)
    lui $v0, %hi(chocobo_path)
    addiu $v0, $v0, %lo(chocobo_path)
    sltu $v0, $v0, $s0
    beq $v0, $zero, .L800B2BD8
     addiu $a0, $sp, 0x18
    lui $v0, %hi(chocobo_path_end)
    lw $v0, %lo(chocobo_path_end)($v0)
    nop
    sltu $v0, $s0, $v0
    beq $v0, $zero, .L800B2BD8
     nop
    lw $v0, 0x0($s2)
    addiu $a1, $sp, 0x28
    andi $v0, $v0, 0x2
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $s0
    jal GetPathPointPlace
     addiu $a0, $a0, -0xC
    lw $v0, 0x28($sp)
    lui $at, %hi(chocobo_walk_aims)
    addiu $at, $at, %lo(chocobo_walk_aims)
    addu $at, $at, $s4
    lw $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    lui $at, %hi(chocobo_walk_aims)
    addiu $at, $at, %lo(chocobo_walk_aims)
    addu $at, $at, $s4
    sw $v0, 0x0($at)
    lw $v0, 0x30($sp)
    lui $at, %hi(D_8010CA98)
    addiu $at, $at, %lo(D_8010CA98)
    addu $at, $at, $s4
    lw $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    lui $at, %hi(D_8010CA98)
    addiu $at, $at, %lo(D_8010CA98)
    addu $at, $at, $s4
    sw $v0, 0x0($at)
    addiu $a0, $sp, 0x18
.L800B2BD8:
    lui $a1, %hi(chocobo_walk_aims)
    addiu $a1, $a1, %lo(chocobo_walk_aims)
    jal GetAngleToWorldPoint
     addu $a1, $s4, $a1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(chocobo_walk_angles)
    addiu $at, $at, %lo(chocobo_walk_angles)
    addu $at, $at, $s1
    sw $v0, 0x0($at)
    ori $v0, $zero, 0x7FFF
    lui $at, %hi(chocobo_walk_distances)
    addiu $at, $at, %lo(chocobo_walk_distances)
    addu $at, $at, $s1
    sw $v0, 0x0($at)
.L800B2C14:
    ori $v0, $zero, 0x78
    lui $s0, %hi(chocobo_walk_angles)
    addiu $s0, $s0, %lo(chocobo_walk_angles)
    addu $s0, $s1, $s0
    sh $zero, 0x12($sp)
    sh $zero, 0x10($sp)
    sh $v0, 0x14($sp)
    lh $a0, 0x0($s0)
    jal SetActiveEntityDirection
     nop
    lh $a1, 0x0($s0)
    jal RotateWorldOffset
     addiu $a0, $sp, 0x10
    lh $a0, 0x10($sp)
    lh $a1, 0x14($sp)
    jal MoveActiveEntity
     nop
    lw $v1, 0x18($sp)
    lui $at, %hi(chocobo_walk_aims)
    addiu $at, $at, %lo(chocobo_walk_aims)
    addu $at, $at, $s4
    lw $v0, 0x0($at)
    nop
    subu $a0, $v1, $v0
    bgtz $a0, .L800B2C80
     nop
    subu $a0, $v0, $v1
.L800B2C80:
    lw $a1, 0x20($sp)
    lui $at, %hi(D_8010CA98)
    addiu $at, $at, %lo(D_8010CA98)
    addu $at, $at, $s4
    lw $v0, 0x0($at)
    nop
    subu $v1, $a1, $v0
    bgtz $v1, .L800B2CAC
     addu $a2, $a0, $v1
    subu $v0, $v0, $a1
    addu $a2, $a0, $v0
.L800B2CAC:
    lui $at, %hi(chocobo_walk_distances)
    addiu $at, $at, %lo(chocobo_walk_distances)
    addu $at, $at, $s1
    lw $v0, 0x0($at)
    nop
    slt $v0, $v0, $a2
    beq $v0, $zero, .L800B2D5C
     addu $a3, $s1, $s7
    lw $a1, 0x0($a3)
    nop
    andi $v0, $a1, 0x2
    beq $v0, $zero, .L800B2D04
     addu $v0, $s1, $s6
    lw $v0, 0x0($v0)
    lui $v1, %hi(chocobo_path_end)
    lw $v1, %lo(chocobo_path_end)($v1)
    nop
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800B2D58
     addu $a0, $zero, $zero
    j .L800B2D58
     ori $a0, $a1, 0x1
.L800B2D04:
    sll $v0, $s3, 1
    addu $v0, $v0, $s3
    sll $v0, $v0, 2
    lui $v1, %hi(chocobo_path)
    addiu $v1, $v1, %lo(chocobo_path)
    addu $a0, $v0, $v1
    addu $v0, $s1, $s6
    lw $v1, 0x0($v0)
    blez $s3, .L800B2D40
     addiu $v0, $a0, 0xC
    sltu $v0, $v0, $v1
    bne $v0, $zero, .L800B2D4C
     addu $a0, $zero, $zero
    j .L800B2D58
     nop
.L800B2D40:
    sltu $v0, $a0, $v1
    beq $v0, $zero, .L800B2D58
     addu $a0, $zero, $zero
.L800B2D4C:
    lw $v0, 0x0($s2)
    nop
    ori $a0, $v0, 0x1
.L800B2D58:
    sw $a0, 0x0($a3)
.L800B2D5C:
    lui $v0, %hi(chocobo_path_by_farm)
    lw $v0, %lo(chocobo_path_by_farm)($v0)
    lui $at, %hi(chocobo_walk_distances)
    addiu $at, $at, %lo(chocobo_walk_distances)
    addu $at, $at, $s1
    sw $a2, 0x0($at)
    beq $v0, $zero, .L800B2DE8
     lui $v0, 0xFFFC
    lw $a0, 0x18($sp)
    ori $v0, $v0, 0x597F
    addu $v1, $a0, $v0
    bgtz $v1, .L800B2D9C
     lui $a1, 0xFFFD
    lui $v0, 0x3
    ori $v0, $v0, 0xA681
    subu $v1, $v0, $a0
.L800B2D9C:
    lw $a0, 0x20($sp)
    ori $a1, $a1, 0xE6A1
    addu $v0, $a0, $a1
    blez $v0, .L800B2DC8
     addu $v0, $v1, $a1
    addu $v0, $v0, $a0
    slti $v0, $v0, 0x7D0
    beq $v0, $zero, .L800B2DE8
     nop
    j .L800B2DE8
     sw $zero, 0x0($s2)
.L800B2DC8:
    lui $v0, 0x2
    ori $v0, $v0, 0x195F
    addu $v0, $v1, $v0
    subu $v0, $v0, $a0
    slti $v0, $v0, 0x7D0
    beq $v0, $zero, .L800B2DE8
     nop
    sw $zero, 0x0($s2)
.L800B2DE8:
    lw $v0, 0x0($s2)
    nop
    bne $v0, $zero, .L800B2E48
     nop
    jal EndChocoboWalk
     addu $a0, $s3, $zero
    lui $v1, %hi(chocobo_walk_way)
    lw $v1, %lo(chocobo_walk_way)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800B2E48
     nop
    beq $s3, $v1, .L800B2E34
     ori $v0, $zero, 0x1
    bne $s3, $v0, .L800B2E48
     nop
    jal SelectEntityByModel
     ori $a0, $zero, 0x2A
    bne $v0, $zero, .L800B2E48
     nop
.L800B2E34:
    jal SetWorldCameraMode
     addu $a0, $zero, $zero
    ori $a0, $zero, 0x1
    jal SetWorldPlayerControl
     ori $a1, $zero, 0x5
.L800B2E48:
    addiu $s2, $s2, 0x4
.L800B2E4C:
    addiu $s1, $s1, 0x4
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x3
    bne $v0, $zero, .L800B2A18
     addiu $s4, $s4, 0x10
    lw $ra, 0x58($sp)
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

# @routine world 800B2E90 UpdateChocoboPath
# WHAT IT DOES: One frame of the chocobos that walk by themselves.
# HOW: Does a step of the search for the path. When AwaitChocoboPath has asked for it, the end of the search gives the
#      player the control back without a path, or starts script 8 of the map with one. A chocobo that was let go is put
#      on the path as soon as the search has ended. Then all walk on.
# Entry: nothing. Exit: nothing.
.section .text.UpdateChocoboPath, "ax", @progbits
.globl UpdateChocoboPath
UpdateChocoboPath:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal RunChocoboPathSearch
     nop
    lui $v0, %hi(chocobo_walk_follow)
    lw $v0, %lo(chocobo_walk_follow)($v0)
    nop
    beq $v0, $zero, .L800B2F1C
     ori $v0, $zero, 0x3
    lui $v1, %hi(chocobo_path_state)
    lw $v1, %lo(chocobo_path_state)($v1)
    nop
    bne $v1, $v0, .L800B2EEC
     ori $v0, $zero, 0x2
    ori $a0, $zero, 0x1
    lui $at, %hi(chocobo_walk_follow)
    sw $zero, %lo(chocobo_walk_follow)($at)
    lui $at, %hi(chocobo_path_state)
    sw $zero, %lo(chocobo_path_state)($at)
    jal SetWorldPlayerControl
     ori $a1, $zero, 0x5
    j .L800B2F1C
     nop
.L800B2EEC:
    bne $v1, $v0, .L800B2F1C
     nop
    jal SetWorldCameraMode
     ori $a0, $zero, 0x1
    jal SetForcedViewDistance
     ori $a0, $zero, 0x1770
    jal SetForcedViewPitch
     ori $a0, $zero, 0x5DC
    jal CallWorldSystemScript
     ori $a0, $zero, 0x8
    lui $at, %hi(chocobo_walk_follow)
    sw $zero, %lo(chocobo_walk_follow)($at)
.L800B2F1C:
    lui $v1, %hi(chocobo_walk_way)
    lw $v1, %lo(chocobo_walk_way)($v1)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800B2F7C
     nop
    lui $v0, %hi(chocobo_path_state)
    lw $v0, %lo(chocobo_path_state)($v0)
    nop
    addiu $v0, $v0, -0x2
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800B2F7C
     nop
    lui $v0, %hi(chocobo_walk_marks)
    lw $v0, %lo(chocobo_walk_marks)($v0)
    nop
    bne $v0, $zero, .L800B2F7C
     nop
    lui $v0, %hi(D_8010CAD0)
    lw $v0, %lo(D_8010CAD0)($v0)
    nop
    bne $v0, $zero, .L800B2F7C
     nop
    jal PlaceChocoboOnPath
     ori $a0, $zero, 0x3
.L800B2F7C:
    jal MoveChocobosOnPath
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B2F94 SetChocoboPathStep
# WHAT IT DOES: Sets the way the chocobos walk the path.
# HOW: Keeps it for EndChocoboWalk, MoveChocobosOnPath and UpdateChocoboPath; see PlaceChocoboOnPath.
# Entry: the way, 0 to 3. Exit: chocobo_walk_way.
.section .text.SetChocoboPathStep, "ax", @progbits
.globl SetChocoboPathStep
SetChocoboPathStep:
    lui $at, %hi(chocobo_walk_way)
    sw $a0, %lo(chocobo_walk_way)($at)
    jr $ra
     nop

# @routine world 800B2FA4 GetChocoboPathResult
# WHAT IT DOES: Tells how the search for the path ended.
# HOW: Looks at the state of the search.
# Entry: nothing. Exit: 1 with a path, -1 without one, 0 when it has not ended.
.section .text.GetChocoboPathResult, "ax", @progbits
.globl GetChocoboPathResult
GetChocoboPathResult:
    lui $v1, %hi(chocobo_path_state)
    lw $v1, %lo(chocobo_path_state)($v1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800B2FC4
     xori $v0, $v1, 0x3
    sltiu $v0, $v0, 0x1
    j .L800B2FC8
     subu $v0, $zero, $v0
.L800B2FC4:
    ori $v0, $zero, 0x1
.L800B2FC8:
    jr $ra
     nop

# @routine world 800B2FD0 IsChocoboWalking
# WHAT IT DOES: Tells whether a chocobo is on its way along the path.
# HOW: Looks at the three walkers.
# Entry: nothing. Exit: 1 or 0.
.section .text.IsChocoboWalking, "ax", @progbits
.globl IsChocoboWalking
IsChocoboWalking:
    lui $v0, %hi(chocobo_walk_marks)
    lw $v0, %lo(chocobo_walk_marks)($v0)
    nop
    bne $v0, $zero, .L800B300C
     addu $v1, $zero, $zero
    lui $v0, %hi(D_8010CAD0)
    lw $v0, %lo(D_8010CAD0)($v0)
    nop
    bne $v0, $zero, .L800B300C
     nop
    lui $v0, %hi(D_8010CAD4)
    lw $v0, %lo(D_8010CAD4)($v0)
    nop
    beq $v0, $zero, .L800B3010
     nop
.L800B300C:
    ori $v1, $zero, 0x1
.L800B3010:
    jr $ra
     addu $v0, $v1, $zero

# @routine world 800B3018 AwaitChocoboPath
# WHAT IT DOES: Has the end of the search for the path start what follows it.
# HOW: Sets the mark UpdateChocoboPath looks at. An old result is forgotten; a search that runs goes on. Nothing is known
#      to reach it.
# Entry: nothing. Exit: chocobo_walk_follow.
.section .text.AwaitChocoboPath, "ax", @progbits
.globl AwaitChocoboPath
AwaitChocoboPath:
    lui $v1, %hi(chocobo_path_state)
    lw $v1, %lo(chocobo_path_state)($v1)
    ori $v0, $zero, 0x1
    lui $at, %hi(chocobo_walk_follow)
    sw $v0, %lo(chocobo_walk_follow)($at)
    beq $v1, $v0, .L800B303C
     nop
    lui $at, %hi(chocobo_path_state)
    sw $zero, %lo(chocobo_path_state)($at)
.L800B303C:
    jr $ra
     nop
