# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800A5308 PlacePlayerOnWalkmesh
# WHAT IT DOES: Puts the player at the place he enters the field, and gives him his size and speed.
# HOW: An entry without a place means the middle of the triangle, the mean of its corners. Else the height comes from
#      the plane of the triangle. Sizes go by the field's scale.
# Entry: the state's entry members. Exit: player_model, the player's model; its place, triangle, radius and speed.
.section .text.PlacePlayerOnWalkmesh, "ax", @progbits
.globl PlacePlayerOnWalkmesh
PlacePlayerOnWalkmesh:
    lui $v0, %hi(D_8009A276)
    lbu $v0, %lo(D_8009A276)($v0)
    addiu $sp, $sp, -0x48
    sw $ra, 0x44($sp)
    bne $v0, $zero, .L800A5640
     sw $s0, 0x40($sp)
    lui $v0, %hi(D_8009A26E)
    lhu $v0, %lo(D_8009A26E)($v0)
    nop
    lui $at, %hi(player_model)
    sh $v0, %lo(player_model)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    lui $v0, %hi(D_8009A266)
    lhu $v0, %lo(D_8009A266)($v0)
    sll $a3, $v1, 2
    lui $at, %hi(D_80074D7E)
    addiu $at, $at, %lo(D_80074D7E)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
    lui $a1, %hi(D_8009A248)
    lh $a1, %lo(D_8009A248)($a1)
    ori $v0, $zero, 0x7FFF
    bne $a1, $v0, .L800A5494
     addiu $a0, $sp, 0x10
    lui $a2, 0x5555
    ori $a2, $a2, 0x5556
    lui $at, %hi(D_80074D7E)
    addiu $at, $at, %lo(D_80074D7E)
    addu $at, $at, $a3
    lhu $v1, 0x0($at)
    lui $a1, %hi(ground_corners)
    lw $a1, %lo(ground_corners)($a1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    lh $v1, 0x0($v0)
    lh $a0, 0x8($v0)
    lh $v0, 0x10($v0)
    addu $v1, $v1, $a0
    addu $v1, $v1, $v0
    mult $v1, $a2
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    lui $at, %hi(D_80074D7E)
    addiu $at, $at, %lo(D_80074D7E)
    addu $at, $at, $a3
    lhu $v1, 0x0($at)
    sll $v0, $v0, 12
    lui $at, %hi(D_80074D18)
    addiu $at, $at, %lo(D_80074D18)
    addu $at, $at, $a3
    sw $v0, 0x0($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    lh $v1, 0x2($v0)
    lh $a0, 0xA($v0)
    lh $v0, 0x12($v0)
    addu $v1, $v1, $a0
    addu $v1, $v1, $v0
    mult $v1, $a2
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    lui $at, %hi(D_80074D7E)
    addiu $at, $at, %lo(D_80074D7E)
    addu $at, $at, $a3
    lhu $v1, 0x0($at)
    sll $v0, $v0, 12
    lui $at, %hi(D_80074D1C)
    addiu $at, $at, %lo(D_80074D1C)
    addu $at, $at, $a3
    sw $v0, 0x0($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    lh $v1, 0x4($v0)
    lh $a0, 0xC($v0)
    lh $v0, 0x14($v0)
    addu $v1, $v1, $a0
    addu $v1, $v1, $v0
    mult $v1, $a2
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sll $v0, $v0, 12
    lui $at, %hi(D_80074D20)
    addiu $at, $at, %lo(D_80074D20)
    addu $at, $at, $a3
    sw $v0, 0x0($at)
    j .L800A55D8
     nop
.L800A5494:
    lui $at, %hi(D_80074D7E)
    addiu $at, $at, %lo(D_80074D7E)
    addu $at, $at, $a3
    lhu $v1, 0x0($at)
    sll $v0, $a1, 12
    lui $at, %hi(D_80074D18)
    addiu $at, $at, %lo(D_80074D18)
    addu $at, $at, $a3
    sw $v0, 0x0($at)
    lui $v0, %hi(D_8009A24A)
    lh $v0, %lo(D_8009A24A)($v0)
    sll $a2, $v1, 1
    addu $a2, $a2, $v1
    sll $a2, $a2, 3
    addiu $a1, $a2, 0x8
    lui $v1, %hi(ground_corners)
    lw $v1, %lo(ground_corners)($v1)
    sll $v0, $v0, 12
    lui $at, %hi(D_80074D1C)
    addiu $at, $at, %lo(D_80074D1C)
    addu $at, $at, $a3
    sw $v0, 0x0($at)
    addu $a1, $a1, $v1
    jal TriangleSide
     addu $a2, $a2, $v1
    lui $v1, %hi(player_model)
    lh $v1, %lo(player_model)($v1)
    addiu $s0, $sp, 0x20
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80074D7E)
    addiu $at, $at, %lo(D_80074D7E)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addu $a0, $s0, $zero
    sll $a2, $v0, 1
    addu $a2, $a2, $v0
    sll $a2, $a2, 3
    addiu $a1, $a2, 0x10
    lui $v0, %hi(ground_corners)
    lw $v0, %lo(ground_corners)($v0)
    addiu $a2, $a2, 0x8
    addu $a1, $a1, $v0
    jal TriangleSide
     addu $a2, $a2, $v0
    addiu $a0, $sp, 0x10
    lui $v0, %hi(D_8009A248)
    lh $v0, %lo(D_8009A248)($v0)
    lui $a2, %hi(D_8009A24A)
    lh $a2, %lo(D_8009A24A)($a2)
    lui $v1, %hi(player_model)
    lh $v1, %lo(player_model)($v1)
    addu $a1, $s0, $zero
    sw $v0, 0x30($sp)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    sw $a2, 0x34($sp)
    lui $at, %hi(D_80074D7E)
    addiu $at, $at, %lo(D_80074D7E)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addiu $a2, $sp, 0x30
    sll $a3, $v0, 1
    addu $a3, $a3, $v0
    lui $v0, %hi(ground_corners)
    lw $v0, %lo(ground_corners)($v0)
    sll $a3, $a3, 3
    jal TriangleHeight
     addu $a3, $a3, $v0
    lui $a0, %hi(player_model)
    lh $a0, %lo(player_model)($a0)
    sll $v0, $v0, 12
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80074D20)
    addiu $at, $at, %lo(D_80074D20)
    addu $at, $at, $v1
    sw $v0, 0x0($at)
.L800A55D8:
    lui $a1, %hi(D_8009A254)
    addiu $a1, $a1, %lo(D_8009A254)
    lui $v0, %hi(player_model)
    lh $v0, %lo(player_model)($v0)
    lh $v1, 0x0($a1)
    sll $a0, $v0, 5
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sra $v0, $v0, 8
    lui $at, %hi(D_80074D78)
    addiu $at, $at, %lo(D_80074D78)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lh $v0, 0x0($a1)
    ori $v1, $zero, 0x10
    lui $at, %hi(D_80074D6C)
    addiu $at, $at, %lo(D_80074D6C)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    sll $v0, $v0, 1
    lui $at, %hi(D_80074D7C)
    addiu $at, $at, %lo(D_80074D7C)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
.L800A5640:
    lui $a2, %hi(D_8009A26C)
    addiu $a2, $a2, %lo(D_8009A26C)
    lh $v0, 0x0($a2)
    nop
    blez $v0, .L800A569C
     addu $a1, $zero, $zero
    sll $a0, $a1, 16
.L800A565C:
    addiu $v1, $a1, 0x1
    addu $a1, $v1, $zero
    sra $a0, $a0, 16
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    sll $v1, $v1, 16
    lui $at, %hi(D_80074D41)
    addiu $at, $at, %lo(D_80074D41)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lh $v0, 0x0($a2)
    sra $v1, $v1, 16
    slt $v1, $v1, $v0
    bne $v1, $zero, .L800A565C
     sll $a0, $a1, 16
.L800A569C:
    lw $ra, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine field 800A56B0 TurnPlayerWalkByShoulderKeys
# WHAT IT DOES: Turns the player's directions an eighth of a circle to one side while a shoulder button is held.
# HOW: The direction is 256 to the turn; 32 or 224 is added to it later.
# Entry: the buttons, which are not used; the player's model. Exit: the model's turn.
.section .text.TurnPlayerWalkByShoulderKeys, "ax", @progbits
.globl TurnPlayerWalkByShoulderKeys
TurnPlayerWalkByShoulderKeys:
    lui $v0, %hi(D_8009A276)
    lbu $v0, %lo(D_8009A276)($v0)
    nop
    bne $v0, $zero, .L800A5764
     nop
    lui $v1, %hi(D_8009A2BC)
    lw $v1, %lo(D_8009A2BC)($v1)
    nop
    andi $v0, $v1, 0x8
    beq $v0, $zero, .L800A5708
     sll $v0, $a1, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    ori $v0, $zero, 0xE0
    lui $at, %hi(D_80074D41)
    addiu $at, $at, %lo(D_80074D41)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    j .L800A5764
     nop
.L800A5708:
    andi $v0, $v1, 0x4
    beq $v0, $zero, .L800A5740
     sll $v0, $a1, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    ori $v0, $zero, 0x20
    lui $at, %hi(D_80074D41)
    addiu $at, $at, %lo(D_80074D41)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    j .L800A5764
     nop
.L800A5740:
    sll $v1, $a1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80074D41)
    addiu $at, $at, %lo(D_80074D41)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
.L800A5764:
    jr $ra
     nop

# @routine field 800A576C AdvanceFieldModelAnim
# WHAT IT DOES: Moves a model's animation on.
# HOW: The player's starts again after its last frame, that of any other model stops there.
# Entry: the model's number. Exit: its frame.
.section .text.AdvanceFieldModelAnim, "ax", @progbits
.globl AdvanceFieldModelAnim
AdvanceFieldModelAnim:
    addu $a2, $a0, $zero
    lui $v0, %hi(model_entries)
    lw $v0, %lo(model_entries)($v0)
    sll $v1, $a2, 3
    addu $v1, $v1, $v0
    lbu $a0, 0x4($v1)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L800A58EC
     addiu $sp, $sp, -0x8
    sll $v0, $a0, 3
    lui $v1, %hi(model_set)
    lw $v1, %lo(model_set)($v1)
    addu $v0, $v0, $a0
    lw $v1, 0x4($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lhu $a0, 0x1A($v0)
    lw $v0, 0x1C($v0)
    lui $v1, %hi(D_8009A277)
    lbu $v1, %lo(D_8009A277)($v1)
    nop
    bne $v1, $zero, .L800A58EC
     addu $a3, $a0, $v0
    sll $v0, $a2, 5
    addu $v0, $v0, $a2
    sll $a1, $v0, 2
    lui $at, %hi(D_80074D6E)
    addiu $at, $at, %lo(D_80074D6E)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_80074D6C)
    addiu $at, $at, %lo(D_80074D6C)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    lui $a0, %hi(player_model)
    lh $a0, %lo(player_model)($a0)
    addu $v0, $v0, $v1
    lui $at, %hi(D_80074D6E)
    addiu $at, $at, %lo(D_80074D6E)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    bne $a2, $a0, .L800A58A0
     sll $v0, $a2, 5
    lui $v0, %hi(D_8009A276)
    lbu $v0, %lo(D_8009A276)($v0)
    nop
    bne $v0, $zero, .L800A58A0
     sll $v0, $a2, 5
    lui $at, %hi(D_80074D6A)
    addiu $at, $at, %lo(D_80074D6A)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 4
    addu $v0, $v0, $a3
    lhu $v0, 0x0($v0)
    ori $v1, $zero, 0xFFFF
    addu $v0, $v0, $v1
    lui $at, %hi(D_80074D70)
    addiu $at, $at, %lo(D_80074D70)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    sll $v0, $v0, 16
    lui $at, %hi(D_80074D6E)
    addiu $at, $at, %lo(D_80074D6E)
    addu $at, $at, $a1
    lh $v1, 0x0($at)
    sra $v0, $v0, 12
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A58EC
     nop
    lui $at, %hi(D_80074D6E)
    addiu $at, $at, %lo(D_80074D6E)
    addu $at, $at, $a1
    sh $zero, 0x0($at)
    j .L800A58EC
     nop
.L800A58A0:
    addu $v0, $v0, $a2
    sll $a0, $v0, 2
    lui $at, %hi(D_80074D70)
    addiu $at, $at, %lo(D_80074D70)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    lui $at, %hi(D_80074D6E)
    addiu $at, $at, %lo(D_80074D6E)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    addu $a1, $v0, $zero
    sll $v0, $v0, 4
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A58EC
     sll $v0, $a1, 4
    lui $at, %hi(D_80074D6E)
    addiu $at, $at, %lo(D_80074D6E)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
.L800A58EC:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine field 800A58F8 UpdateFieldModels
# WHAT IT DOES: Moves every model of the field on by one picture.
# HOW: Round after round over all models. Shows or hides them; goes on with turns and with shifts of the drawn model;
#      lets the player walk as the buttons say, eight ways, four times as fast with the run button, and half as
#      fast again while a movie is the background; then the models that scripts let walk, jump and climb. A jump is
#      a throw: its first speed is chosen so that it ends at the goal. On a ladder that goes up and down, mode 4, or
#      across, mode 5, the player moves by the buttons and the animation runs backward on the way back.
# Entry: the buttons. Exit: the models' places, directions and frames.
.section .text.UpdateFieldModels, "ax", @progbits
.globl UpdateFieldModels
UpdateFieldModels:
    addiu $sp, $sp, -0xB8
    sw $s4, 0xA8($sp)
    addu $s4, $a0, $zero
    lui $v1, %hi(D_8009A26C)
    addiu $v1, $v1, %lo(D_8009A26C)
    sw $ra, 0xB4($sp)
    sw $s6, 0xB0($sp)
    sw $s5, 0xAC($sp)
    sw $s3, 0xA4($sp)
    sw $s2, 0xA0($sp)
    sw $s1, 0x9C($sp)
    sw $s0, 0x98($sp)
    lh $v0, 0x0($v1)
    nop
    blez $v0, .L800A75C8
     addu $s2, $zero, $zero
    ori $a3, $zero, 0xFF
    ori $a1, $zero, 0x1
    addu $a2, $v1, $zero
    sll $v0, $s2, 16
.L800A5948:
    sra $a0, $v0, 16
    lui $v1, %hi(model_entries)
    lw $v1, %lo(model_entries)($v1)
    sll $v0, $a0, 3
    addu $v0, $v0, $v1
    lbu $v0, 0x4($v0)
    nop
    beq $v0, $a3, .L800A59B4
     sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    lui $a0, %hi(model_set)
    lw $a0, %lo(model_set)($a0)
    sll $v0, $v0, 2
    lw $a0, 0x4($a0)
    lui $at, %hi(D_80074D68)
    addiu $at, $at, %lo(D_80074D68)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    bne $v0, $a1, .L800A59B0
     addu $v1, $v1, $a0
    j .L800A59B4
     sb $a1, 0x0($v1)
.L800A59B0:
    sb $zero, 0x0($v1)
.L800A59B4:
    addiu $v0, $s2, 0x1
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    lh $v1, 0x0($a2)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A5948
     sll $v0, $s2, 16
    lui $v0, %hi(D_8009A26C)
    lh $v0, %lo(D_8009A26C)($v0)
    nop
    blez $v0, .L800A75C8
     addu $s2, $zero, $zero
    ori $s3, $zero, 0x3
    lui $s1, %hi(field_models)
    addiu $s1, $s1, %lo(field_models)
    sll $v0, $s2, 16
.L800A59F8:
    sra $v0, $v0, 16
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    sll $s0, $v1, 2
    lui $at, %hi(D_80074D47)
    addiu $at, $at, %lo(D_80074D47)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800A5A40
     slti $v0, $v1, 0x2
    bne $v0, $zero, .L800A5B6C
     addiu $v0, $s2, 0x1
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800A5AC8
     addiu $v0, $s2, 0x1
    j .L800A5B6C
     nop
.L800A5A40:
    lui $at, %hi(D_80074D48)
    addiu $at, $at, %lo(D_80074D48)
    addu $at, $at, $s0
    lh $a0, 0x0($at)
    lui $at, %hi(D_80074D4A)
    addiu $at, $at, %lo(D_80074D4A)
    addu $at, $at, $s0
    lh $a1, 0x0($at)
    lui $at, %hi(D_80074D45)
    addiu $at, $at, %lo(D_80074D45)
    addu $at, $at, $s0
    lbu $a2, 0x0($at)
    lui $at, %hi(D_80074D46)
    addiu $at, $at, %lo(D_80074D46)
    addu $at, $at, $s0
    lbu $a3, 0x0($at)
    jal InterpolateLinear
     nop
    lui $at, %hi(D_80074D46)
    addiu $at, $at, %lo(D_80074D46)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    lui $at, %hi(D_80074D45)
    addiu $at, $at, %lo(D_80074D45)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    lui $at, %hi(D_80074D44)
    addiu $at, $at, %lo(D_80074D44)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    beq $a0, $v1, .L800A5B48
     addiu $v1, $a0, 0x1
    j .L800A5B60
     nop
.L800A5AC8:
    lui $at, %hi(D_80074D48)
    addiu $at, $at, %lo(D_80074D48)
    addu $at, $at, $s0
    lh $a0, 0x0($at)
    lui $at, %hi(D_80074D4A)
    addiu $at, $at, %lo(D_80074D4A)
    addu $at, $at, $s0
    lh $a1, 0x0($at)
    lui $at, %hi(D_80074D45)
    addiu $at, $at, %lo(D_80074D45)
    addu $at, $at, $s0
    lbu $a2, 0x0($at)
    lui $at, %hi(D_80074D46)
    addiu $at, $at, %lo(D_80074D46)
    addu $at, $at, $s0
    lbu $a3, 0x0($at)
    jal InterpolateSmooth
     nop
    lui $at, %hi(D_80074D46)
    addiu $at, $at, %lo(D_80074D46)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    lui $at, %hi(D_80074D45)
    addiu $at, $at, %lo(D_80074D45)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    lui $at, %hi(D_80074D44)
    addiu $at, $at, %lo(D_80074D44)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    bne $a0, $v1, .L800A5B60
     addiu $v1, $a0, 0x1
.L800A5B48:
    lui $at, %hi(D_80074D47)
    addiu $at, $at, %lo(D_80074D47)
    addu $at, $at, $s0
    sb $s3, 0x0($at)
    j .L800A5B6C
     addiu $v0, $s2, 0x1
.L800A5B60:
    addu $v0, $s0, $s1
    sb $v1, 0x3A($v0)
    addiu $v0, $s2, 0x1
.L800A5B6C:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    lui $v1, %hi(D_8009A26C)
    lh $v1, %lo(D_8009A26C)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A59F8
     sll $v0, $s2, 16
    lui $v0, %hi(D_8009A26C)
    lh $v0, %lo(D_8009A26C)($v0)
    nop
    blez $v0, .L800A75C8
     addu $s2, $zero, $zero
    sll $v0, $s2, 16
.L800A5BA4:
    sra $v0, $v0, 16
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    sll $s0, $v1, 2
    lui $at, %hi(D_80074D62)
    addiu $at, $at, %lo(D_80074D62)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800A5BEC
     slti $v0, $v1, 0x2
    bne $v0, $zero, .L800A5EAC
     addiu $v0, $s2, 0x1
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800A5D24
     addiu $v0, $s2, 0x1
    j .L800A5EAC
     nop
.L800A5BEC:
    lui $at, %hi(D_80074D4E)
    addiu $at, $at, %lo(D_80074D4E)
    addu $at, $at, $s0
    lh $a0, 0x0($at)
    lui $at, %hi(D_80074D50)
    addiu $at, $at, %lo(D_80074D50)
    addu $at, $at, $s0
    lh $a1, 0x0($at)
    lui $at, %hi(D_80074D5E)
    addiu $at, $at, %lo(D_80074D5E)
    addu $at, $at, $s0
    lhu $a2, 0x0($at)
    lui $at, %hi(D_80074D60)
    addiu $at, $at, %lo(D_80074D60)
    addu $at, $at, $s0
    lhu $a3, 0x0($at)
    jal InterpolateLinear
     nop
    lui $at, %hi(D_80074D54)
    addiu $at, $at, %lo(D_80074D54)
    addu $at, $at, $s0
    lh $a0, 0x0($at)
    lui $at, %hi(D_80074D56)
    addiu $at, $at, %lo(D_80074D56)
    addu $at, $at, $s0
    lh $a1, 0x0($at)
    lui $at, %hi(D_80074D5E)
    addiu $at, $at, %lo(D_80074D5E)
    addu $at, $at, $s0
    lhu $a2, 0x0($at)
    lui $at, %hi(D_80074D60)
    addiu $at, $at, %lo(D_80074D60)
    addu $at, $at, $s0
    lhu $a3, 0x0($at)
    lui $at, %hi(D_80074D4C)
    addiu $at, $at, %lo(D_80074D4C)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal InterpolateLinear
     nop
    lui $at, %hi(D_80074D5A)
    addiu $at, $at, %lo(D_80074D5A)
    addu $at, $at, $s0
    lh $a0, 0x0($at)
    lui $at, %hi(D_80074D5C)
    addiu $at, $at, %lo(D_80074D5C)
    addu $at, $at, $s0
    lh $a1, 0x0($at)
    lui $at, %hi(D_80074D5E)
    addiu $at, $at, %lo(D_80074D5E)
    addu $at, $at, $s0
    lhu $a2, 0x0($at)
    lui $at, %hi(D_80074D60)
    addiu $at, $at, %lo(D_80074D60)
    addu $at, $at, $s0
    lhu $a3, 0x0($at)
    lui $at, %hi(D_80074D52)
    addiu $at, $at, %lo(D_80074D52)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal InterpolateLinear
     nop
    lui $at, %hi(D_80074D60)
    addiu $at, $at, %lo(D_80074D60)
    addu $at, $at, $s0
    lhu $a0, 0x0($at)
    lui $at, %hi(D_80074D5E)
    addiu $at, $at, %lo(D_80074D5E)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_80074D58)
    addiu $at, $at, %lo(D_80074D58)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    beq $a0, $v1, .L800A5E58
     ori $v0, $zero, 0x3
    j .L800A5E70
     addiu $v0, $a0, 0x1
.L800A5D24:
    lui $at, %hi(D_80074D4E)
    addiu $at, $at, %lo(D_80074D4E)
    addu $at, $at, $s0
    lh $a0, 0x0($at)
    lui $at, %hi(D_80074D50)
    addiu $at, $at, %lo(D_80074D50)
    addu $at, $at, $s0
    lh $a1, 0x0($at)
    lui $at, %hi(D_80074D5E)
    addiu $at, $at, %lo(D_80074D5E)
    addu $at, $at, $s0
    lhu $a2, 0x0($at)
    lui $at, %hi(D_80074D60)
    addiu $at, $at, %lo(D_80074D60)
    addu $at, $at, $s0
    lhu $a3, 0x0($at)
    jal InterpolateSmooth
     nop
    lui $at, %hi(D_80074D54)
    addiu $at, $at, %lo(D_80074D54)
    addu $at, $at, $s0
    lh $a0, 0x0($at)
    lui $at, %hi(D_80074D56)
    addiu $at, $at, %lo(D_80074D56)
    addu $at, $at, $s0
    lh $a1, 0x0($at)
    lui $at, %hi(D_80074D5E)
    addiu $at, $at, %lo(D_80074D5E)
    addu $at, $at, $s0
    lhu $a2, 0x0($at)
    lui $at, %hi(D_80074D60)
    addiu $at, $at, %lo(D_80074D60)
    addu $at, $at, $s0
    lhu $a3, 0x0($at)
    lui $at, %hi(D_80074D4C)
    addiu $at, $at, %lo(D_80074D4C)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal InterpolateSmooth
     nop
    lui $at, %hi(D_80074D5A)
    addiu $at, $at, %lo(D_80074D5A)
    addu $at, $at, $s0
    lh $a0, 0x0($at)
    lui $at, %hi(D_80074D5C)
    addiu $at, $at, %lo(D_80074D5C)
    addu $at, $at, $s0
    lh $a1, 0x0($at)
    lui $at, %hi(D_80074D5E)
    addiu $at, $at, %lo(D_80074D5E)
    addu $at, $at, $s0
    lhu $a2, 0x0($at)
    lui $at, %hi(D_80074D60)
    addiu $at, $at, %lo(D_80074D60)
    addu $at, $at, $s0
    lhu $a3, 0x0($at)
    lui $at, %hi(D_80074D52)
    addiu $at, $at, %lo(D_80074D52)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal InterpolateSmooth
     nop
    lui $at, %hi(D_80074D60)
    addiu $at, $at, %lo(D_80074D60)
    addu $at, $at, $s0
    lhu $a0, 0x0($at)
    lui $at, %hi(D_80074D5E)
    addiu $at, $at, %lo(D_80074D5E)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_80074D58)
    addiu $at, $at, %lo(D_80074D58)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    bne $a0, $v1, .L800A5E70
     addiu $v0, $a0, 0x1
    ori $v0, $zero, 0x3
.L800A5E58:
    lui $at, %hi(D_80074D62)
    addiu $at, $at, %lo(D_80074D62)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    j .L800A5E84
     sll $v0, $s2, 16
.L800A5E70:
    lui $at, %hi(D_80074D60)
    addiu $at, $at, %lo(D_80074D60)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    sll $v0, $s2, 16
.L800A5E84:
    lui $v1, %hi(player_model)
    lh $v1, %lo(player_model)($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L800A5EAC
     addiu $v0, $s2, 0x1
    lui $a0, %hi(watch_lines)
    addiu $a0, $a0, %lo(watch_lines)
    jal ClearFieldLineFacing
     nop
    addiu $v0, $s2, 0x1
.L800A5EAC:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    lui $v1, %hi(D_8009A26C)
    lh $v1, %lo(D_8009A26C)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A5BA4
     sll $v0, $s2, 16
    lui $v1, %hi(D_8009A26C)
    addiu $v1, $v1, %lo(D_8009A26C)
    lh $v0, 0x0($v1)
    nop
    blez $v0, .L800A75C8
     addu $s2, $zero, $zero
    addiu $s1, $v1, 0xA
    andi $s3, $s4, 0x8000
    sll $v0, $s2, 16
.L800A5EF0:
    sra $a1, $v0, 16
    sll $v0, $a1, 5
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_80074D69)
    addiu $at, $at, %lo(D_80074D69)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800A6230
     addiu $v0, $s2, 0x1
    lui $v0, %hi(player_model)
    lh $v0, %lo(player_model)($v0)
    nop
    bne $a1, $v0, .L800A6220
     sll $a0, $s2, 16
    lbu $v1, 0x0($s1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800A6224
     addu $a0, $a1, $zero
    jal TurnPlayerWalkByShoulderKeys
     addu $a0, $s4, $zero
    lui $v1, %hi(player_model)
    lh $v1, %lo(player_model)($v1)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lbu $v1, -0x6($s1)
    sll $v0, $v0, 2
    lui $at, %hi(D_80074D6A)
    addiu $at, $at, %lo(D_80074D6A)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    andi $v0, $s4, 0x40
    beq $v0, $zero, .L800A5FDC
     nop
    lbu $v0, 0x8($s1)
    nop
    bne $v0, $zero, .L800A5FB4
     nop
    lui $v0, %hi(player_model)
    lh $v0, %lo(player_model)($v0)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    lh $v0, -0x22($s1)
    sll $v1, $v1, 2
    j .L800A6030
     sll $v0, $v0, 3
.L800A5FB4:
    lui $v0, %hi(player_model)
    lh $v0, %lo(player_model)($v0)
    lh $a0, -0x22($s1)
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    j .L800A6030
     sll $v0, $v0, 2
.L800A5FDC:
    lbu $v0, 0x8($s1)
    nop
    bne $v0, $zero, .L800A6010
     nop
    lui $v0, %hi(player_model)
    lh $v0, %lo(player_model)($v0)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    lh $v0, -0x22($s1)
    sll $v1, $v1, 2
    j .L800A6030
     sll $v0, $v0, 1
.L800A6010:
    lui $v0, %hi(player_model)
    lh $v0, %lo(player_model)($v0)
    lh $a0, -0x22($s1)
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
.L800A6030:
    lui $at, %hi(D_80074D7C)
    addiu $at, $at, %lo(D_80074D7C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    andi $v0, $s4, 0xF000
    beq $v0, $zero, .L800A621C
     andi $v0, $s4, 0x1000
    beq $v0, $zero, .L800A60A0
     sll $v1, $s2, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v1, $v0, 2
    lui $at, %hi(D_80074D42)
    addiu $at, $at, %lo(D_80074D42)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    beq $s3, $zero, .L800A608C
     ori $v0, $zero, 0x20
    lui $at, %hi(D_80074D42)
    addiu $at, $at, %lo(D_80074D42)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
.L800A608C:
    andi $v0, $s4, 0x2000
    beq $v0, $zero, .L800A6158
     ori $v0, $zero, 0xE0
    j .L800A6148
     nop
.L800A60A0:
    andi $v0, $s4, 0x4000
    beq $v0, $zero, .L800A60FC
     sll $v0, $s2, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    ori $v0, $zero, 0x80
    lui $at, %hi(D_80074D42)
    addiu $at, $at, %lo(D_80074D42)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    beq $s3, $zero, .L800A60E8
     ori $v0, $zero, 0x60
    lui $at, %hi(D_80074D42)
    addiu $at, $at, %lo(D_80074D42)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
.L800A60E8:
    andi $v0, $s4, 0x2000
    beq $v0, $zero, .L800A6158
     ori $v0, $zero, 0xA0
    j .L800A6148
     nop
.L800A60FC:
    andi $v0, $s4, 0x2000
    beq $v0, $zero, .L800A612C
     sll $v0, $s2, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    ori $v0, $zero, 0xC0
    lui $at, %hi(D_80074D42)
    addiu $at, $at, %lo(D_80074D42)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
.L800A612C:
    beq $s3, $zero, .L800A6158
     sll $v0, $s2, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    ori $v0, $zero, 0x40
.L800A6148:
    lui $at, %hi(D_80074D42)
    addiu $at, $at, %lo(D_80074D42)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
.L800A6158:
    sll $a0, $s2, 16
    sra $a0, $a0, 16
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $s0, $v0, 2
    lui $v1, %hi(field_lines)
    lw $v1, %lo(field_lines)($v1)
    lui $at, %hi(D_80074D41)
    addiu $at, $at, %lo(D_80074D41)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    lbu $v1, 0x9($v1)
    lui $at, %hi(D_80074D42)
    addiu $at, $at, %lo(D_80074D42)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    addu $v1, $v1, $a1
    addu $v0, $v0, $v1
    lui $at, %hi(D_80074D42)
    addiu $at, $at, %lo(D_80074D42)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    jal StepFieldModel
     nop
    lui $at, %hi(D_80074D43)
    addiu $at, $at, %lo(D_80074D43)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    bne $v1, $zero, .L800A61F8
     addu $a0, $v0, $zero
    lui $at, %hi(D_80074D42)
    addiu $at, $at, %lo(D_80074D42)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(D_80074D44)
    addiu $at, $at, %lo(D_80074D44)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
.L800A61F8:
    lui $v0, %hi(D_8009A245)
    lbu $v0, %lo(D_8009A245)($v0)
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800A621C
     nop
    bne $a0, $v1, .L800A6220
     sll $a0, $s2, 16
    jal EncounterStep
     nop
.L800A621C:
    sll $a0, $s2, 16
.L800A6220:
    sra $a0, $a0, 16
.L800A6224:
    jal AdvanceFieldModelAnim
     nop
    addiu $v0, $s2, 0x1
.L800A6230:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    lui $v1, %hi(D_8009A26C)
    lh $v1, %lo(D_8009A26C)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A5EF0
     sll $v0, $s2, 16
    lui $v0, %hi(D_8009A26C)
    lh $v0, %lo(D_8009A26C)($v0)
    nop
    blez $v0, .L800A75C8
     addu $s2, $zero, $zero
    ori $s3, $zero, 0x1
    sll $v0, $s2, 16
.L800A626C:
    sra $s1, $v0, 16
    sll $v0, $s1, 5
    addu $v0, $v0, $s1
    sll $s0, $v0, 2
    lui $at, %hi(D_80074D69)
    addiu $at, $at, %lo(D_80074D69)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    bne $v0, $s3, .L800A638C
     addiu $v0, $s2, 0x1
    lui $v0, %hi(D_8009A277)
    lbu $v0, %lo(D_8009A277)($v0)
    nop
    beq $v0, $s3, .L800A638C
     addiu $v0, $s2, 0x1
    lui $a0, %hi(field_models)
    addiu $a0, $a0, %lo(field_models)
    lui $at, %hi(D_80074D74)
    addiu $at, $at, %lo(D_80074D74)
    addu $at, $at, $s0
    lh $a1, 0x0($at)
    lui $at, %hi(D_80074D41)
    addiu $at, $at, %lo(D_80074D41)
    addu $at, $at, $s0
    sb $zero, 0x0($at)
    jal AimFieldModelAtGoal
     addu $a0, $s0, $a0
    bne $v0, $zero, .L800A62FC
     ori $v0, $zero, 0x2
    lui $at, %hi(D_80074D76)
    addiu $at, $at, %lo(D_80074D76)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    j .L800A6358
     sll $s0, $s2, 16
.L800A62FC:
    lui $at, %hi(D_80074D76)
    addiu $at, $at, %lo(D_80074D76)
    addu $at, $at, $s0
    sh $s3, 0x0($at)
    jal StepFieldModel
     addu $a0, $s1, $zero
    lui $at, %hi(D_80074D43)
    addiu $at, $at, %lo(D_80074D43)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800A6354
     nop
    lui $at, %hi(D_80074D42)
    addiu $at, $at, %lo(D_80074D42)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(D_80074D44)
    addiu $at, $at, %lo(D_80074D44)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
.L800A6354:
    sll $s0, $s2, 16
.L800A6358:
    sra $s0, $s0, 16
    jal AdvanceFieldModelAnim
     addu $a0, $s0, $zero
    lui $v0, %hi(player_model)
    lh $v0, %lo(player_model)($v0)
    nop
    bne $s0, $v0, .L800A638C
     addiu $v0, $s2, 0x1
    lui $a0, %hi(watch_lines)
    addiu $a0, $a0, %lo(watch_lines)
    jal ClearFieldLineFacing
     nop
    addiu $v0, $s2, 0x1
.L800A638C:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    lui $v1, %hi(D_8009A26C)
    lh $v1, %lo(D_8009A26C)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A626C
     sll $v0, $s2, 16
    lui $v0, %hi(D_8009A26C)
    lh $v0, %lo(D_8009A26C)($v0)
    nop
    blez $v0, .L800A75C8
     addu $s2, $zero, $zero
    addiu $s1, $sp, 0x20
.L800A63C4:
    sll $v1, $s2, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $s0, $v0, 2
    lui $at, %hi(D_80074D69)
    addiu $at, $at, %lo(D_80074D69)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800A6820
     addiu $v0, $s2, 0x1
    lui $at, %hi(D_80074D76)
    addiu $at, $at, %lo(D_80074D76)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800A663C
     addiu $a0, $sp, 0x10
    lui $at, %hi(D_80074D80)
    addiu $at, $at, %lo(D_80074D80)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    lui $at, %hi(D_80074D18)
    addiu $at, $at, %lo(D_80074D18)
    addu $at, $at, $s0
    lw $v1, 0x0($at)
    lui $at, %hi(D_80074D1C)
    addiu $at, $at, %lo(D_80074D1C)
    addu $at, $at, $s0
    lw $a3, 0x0($at)
    lui $at, %hi(D_80074D20)
    addiu $at, $at, %lo(D_80074D20)
    addu $at, $at, $s0
    lw $t0, 0x0($at)
    lui $at, %hi(D_80074D41)
    addiu $at, $at, %lo(D_80074D41)
    addu $at, $at, $s0
    sb $zero, 0x0($at)
    sll $a2, $v0, 1
    addu $a2, $a2, $v0
    sll $a2, $a2, 3
    lui $v0, %hi(ground_corners)
    lw $v0, %lo(ground_corners)($v0)
    addiu $a1, $a2, 0x8
    lui $at, %hi(D_80074D24)
    addiu $at, $at, %lo(D_80074D24)
    addu $at, $at, $s0
    sw $v1, 0x0($at)
    lui $at, %hi(D_80074D28)
    addiu $at, $at, %lo(D_80074D28)
    addu $at, $at, $s0
    sw $a3, 0x0($at)
    lui $at, %hi(D_80074D2C)
    addiu $at, $at, %lo(D_80074D2C)
    addu $at, $at, $s0
    sw $t0, 0x0($at)
    addu $a1, $a1, $v0
    jal TriangleSide
     addu $a2, $a2, $v0
    lui $at, %hi(D_80074D80)
    addiu $at, $at, %lo(D_80074D80)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    addu $a0, $s1, $zero
    sll $a2, $v0, 1
    addu $a2, $a2, $v0
    sll $a2, $a2, 3
    addiu $a1, $a2, 0x10
    lui $v0, %hi(ground_corners)
    lw $v0, %lo(ground_corners)($v0)
    addiu $a2, $a2, 0x8
    addu $a1, $a1, $v0
    jal TriangleSide
     addu $a2, $a2, $v0
    lui $at, %hi(D_80074D84)
    addiu $at, $at, %lo(D_80074D84)
    addu $at, $at, $s0
    lw $v0, 0x0($at)
    nop
    bgez $v0, .L800A6510
     nop
    addiu $v0, $v0, 0xFFF
.L800A6510:
    sra $v0, $v0, 12
    sw $v0, 0x30($sp)
    lui $at, %hi(D_80074D88)
    addiu $at, $at, %lo(D_80074D88)
    addu $at, $at, $s0
    lw $v0, 0x0($at)
    nop
    bgez $v0, .L800A6538
     addiu $a0, $sp, 0x10
    addiu $v0, $v0, 0xFFF
.L800A6538:
    addu $a1, $s1, $zero
    sra $v0, $v0, 12
    sw $v0, 0x34($sp)
    lui $at, %hi(D_80074D80)
    addiu $at, $at, %lo(D_80074D80)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    addiu $a2, $sp, 0x30
    sll $a3, $v0, 1
    addu $a3, $a3, $v0
    lui $v0, %hi(ground_corners)
    lw $v0, %lo(ground_corners)($v0)
    sll $a3, $a3, 3
    jal TriangleHeight
     addu $a3, $a3, $v0
    sll $v0, $v0, 12
    lui $at, %hi(D_80074D2C)
    addiu $at, $at, %lo(D_80074D2C)
    addu $at, $at, $s0
    lw $a0, 0x0($at)
    lui $at, %hi(D_80074D3C)
    addiu $at, $at, %lo(D_80074D3C)
    addu $at, $at, $s0
    lh $a1, 0x0($at)
    subu $a0, $v0, $a0
    div $zero, $a0, $a1
    bne $a1, $zero, .L800A65AC
     nop
    break 7
.L800A65AC:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L800A65C4
     lui $at, 0x8000
    bne $a0, $at, .L800A65C4
     nop
    break 6
.L800A65C4:
    mflo $a0
    lui $at, %hi(D_80074D8C)
    addiu $at, $at, %lo(D_80074D8C)
    addu $at, $at, $s0
    sw $v0, 0x0($at)
    lui $at, %hi(D_80074D3E)
    addiu $at, $at, %lo(D_80074D3E)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_80074D76)
    addiu $at, $at, %lo(D_80074D76)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    sll $v0, $a1, 5
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 7
    subu $v0, $zero, $v0
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    subu $a0, $a0, $v0
    lui $at, %hi(D_80074D38)
    addiu $at, $at, %lo(D_80074D38)
    addu $at, $at, $s0
    sw $a0, 0x0($at)
    j .L800A67EC
     sll $s0, $s2, 16
.L800A663C:
    lui $at, %hi(D_80074D3E)
    addiu $at, $at, %lo(D_80074D3E)
    addu $at, $at, $s0
    lh $v1, 0x0($at)
    lui $at, %hi(D_80074D3C)
    addiu $at, $at, %lo(D_80074D3C)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    bne $v0, $v1, .L800A66A4
     addu $a3, $v1, $zero
    lui $at, %hi(D_80074D80)
    addiu $at, $at, %lo(D_80074D80)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    ori $v0, $zero, 0x2
    lui $at, %hi(D_80074D76)
    addiu $at, $at, %lo(D_80074D76)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lui $at, %hi(D_80074D7E)
    addiu $at, $at, %lo(D_80074D7E)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
    j .L800A67EC
     sll $s0, $s2, 16
.L800A66A4:
    lui $at, %hi(D_80074D24)
    addiu $at, $at, %lo(D_80074D24)
    addu $at, $at, $s0
    lw $a0, 0x0($at)
    lui $at, %hi(D_80074D84)
    addiu $at, $at, %lo(D_80074D84)
    addu $at, $at, $s0
    lw $a1, 0x0($at)
    lui $at, %hi(D_80074D3C)
    addiu $at, $at, %lo(D_80074D3C)
    addu $at, $at, $s0
    lh $a2, 0x0($at)
    addiu $v0, $a3, 0x1
    lui $at, %hi(D_80074D3E)
    addiu $at, $at, %lo(D_80074D3E)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lui $at, %hi(D_80074D3E)
    addiu $at, $at, %lo(D_80074D3E)
    addu $at, $at, $s0
    lh $a3, 0x0($at)
    jal InterpolateLinear
     nop
    lui $at, %hi(D_80074D28)
    addiu $at, $at, %lo(D_80074D28)
    addu $at, $at, $s0
    lw $a0, 0x0($at)
    lui $at, %hi(D_80074D88)
    addiu $at, $at, %lo(D_80074D88)
    addu $at, $at, $s0
    lw $a1, 0x0($at)
    lui $at, %hi(D_80074D3C)
    addiu $at, $at, %lo(D_80074D3C)
    addu $at, $at, $s0
    lh $a2, 0x0($at)
    lui $at, %hi(D_80074D3E)
    addiu $at, $at, %lo(D_80074D3E)
    addu $at, $at, $s0
    lh $a3, 0x0($at)
    lui $at, %hi(D_80074D18)
    addiu $at, $at, %lo(D_80074D18)
    addu $at, $at, $s0
    sw $v0, 0x0($at)
    jal InterpolateLinear
     nop
    lui $at, %hi(D_80074D3E)
    addiu $at, $at, %lo(D_80074D3E)
    addu $at, $at, $s0
    lh $a0, 0x0($at)
    lui $at, %hi(D_80074D38)
    addiu $at, $at, %lo(D_80074D38)
    addu $at, $at, $s0
    lw $v1, 0x0($at)
    nop
    mult $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    mflo $a1
    sll $v1, $v1, 7
    subu $v1, $zero, $v1
    mult $a0, $v1
    lui $at, %hi(D_80074D1C)
    addiu $at, $at, %lo(D_80074D1C)
    addu $at, $at, $s0
    sw $v0, 0x0($at)
    mflo $v0
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    lui $at, %hi(D_80074D2C)
    addiu $at, $at, %lo(D_80074D2C)
    addu $at, $at, $s0
    lw $v1, 0x0($at)
    addu $a1, $a1, $v0
    addu $a1, $a1, $v1
    lui $at, %hi(D_80074D20)
    addiu $at, $at, %lo(D_80074D20)
    addu $at, $at, $s0
    sw $a1, 0x0($at)
    sll $s0, $s2, 16
.L800A67EC:
    sra $s0, $s0, 16
    jal AdvanceFieldModelAnim
     addu $a0, $s0, $zero
    lui $v0, %hi(player_model)
    lh $v0, %lo(player_model)($v0)
    nop
    bne $s0, $v0, .L800A6820
     addiu $v0, $s2, 0x1
    lui $a0, %hi(watch_lines)
    addiu $a0, $a0, %lo(watch_lines)
    jal ClearFieldLineFacing
     nop
    addiu $v0, $s2, 0x1
.L800A6820:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    lui $v1, %hi(D_8009A26C)
    lh $v1, %lo(D_8009A26C)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A63C4
     nop
    lui $v0, %hi(D_8009A26C)
    lh $v0, %lo(D_8009A26C)($v0)
    nop
    blez $v0, .L800A75C8
     addu $s2, $zero, $zero
    ori $s6, $zero, 0x2
    lui $s5, %hi(field_models)
    addiu $s5, $s5, %lo(field_models)
    sll $v0, $s2, 16
.L800A6864:
    sra $s1, $v0, 16
    sll $v0, $s1, 5
    addu $v0, $v0, $s1
    sll $s0, $v0, 2
    lui $at, %hi(D_80074D69)
    addiu $at, $at, %lo(D_80074D69)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L800A6EE4
     addiu $v0, $s2, 0x1
    lui $v0, %hi(model_entries)
    lw $v0, %lo(model_entries)($v0)
    sll $v1, $s1, 3
    addu $v1, $v1, $v0
    lbu $a0, 0x4($v1)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L800A6EE4
     addiu $v0, $s2, 0x1
    sll $v0, $a0, 3
    lui $v1, %hi(model_set)
    lw $v1, %lo(model_set)($v1)
    addu $v0, $v0, $a0
    lw $v1, 0x4($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lhu $a0, 0x1A($v0)
    lw $v0, 0x1C($v0)
    lui $at, %hi(D_80074D76)
    addiu $at, $at, %lo(D_80074D76)
    addu $at, $at, $s0
    lh $v1, 0x0($at)
    nop
    bne $v1, $zero, .L800A6ACC
     addu $s3, $a0, $v0
    lui $at, %hi(D_80074D18)
    addiu $at, $at, %lo(D_80074D18)
    addu $at, $at, $s0
    lw $v0, 0x0($at)
    lui $at, %hi(D_80074D1C)
    addiu $at, $at, %lo(D_80074D1C)
    addu $at, $at, $s0
    lw $v1, 0x0($at)
    lui $at, %hi(D_80074D20)
    addiu $at, $at, %lo(D_80074D20)
    addu $at, $at, $s0
    lw $a0, 0x0($at)
    lui $at, %hi(D_80074D84)
    addiu $at, $at, %lo(D_80074D84)
    addu $at, $at, $s0
    lw $a1, 0x0($at)
    lui $at, %hi(D_80074D24)
    addiu $at, $at, %lo(D_80074D24)
    addu $at, $at, $s0
    sw $v0, 0x0($at)
    lui $at, %hi(D_80074D24)
    addiu $at, $at, %lo(D_80074D24)
    addu $at, $at, $s0
    lw $v0, 0x0($at)
    lui $at, %hi(D_80074D41)
    addiu $at, $at, %lo(D_80074D41)
    addu $at, $at, $s0
    sb $zero, 0x0($at)
    lui $at, %hi(D_80074D28)
    addiu $at, $at, %lo(D_80074D28)
    addu $at, $at, $s0
    sw $v1, 0x0($at)
    lui $at, %hi(D_80074D2C)
    addiu $at, $at, %lo(D_80074D2C)
    addu $at, $at, $s0
    sw $a0, 0x0($at)
    subu $a1, $a1, $v0
    bgez $a1, .L800A6990
     nop
    addiu $a1, $a1, 0xFFF
.L800A6990:
    sra $a1, $a1, 12
    sw $a1, 0x10($sp)
    lui $at, %hi(D_80074D88)
    addiu $at, $at, %lo(D_80074D88)
    addu $at, $at, $s0
    lw $v1, 0x0($at)
    lui $at, %hi(D_80074D28)
    addiu $at, $at, %lo(D_80074D28)
    addu $at, $at, $s0
    lw $v0, 0x0($at)
    nop
    subu $v1, $v1, $v0
    bgez $v1, .L800A69D0
     sra $a0, $v1, 12
    addiu $v1, $v1, 0xFFF
    sra $a0, $v1, 12
.L800A69D0:
    sw $a0, 0x14($sp)
    lui $at, %hi(D_80074D8C)
    addiu $at, $at, %lo(D_80074D8C)
    addu $at, $at, $s0
    lw $v1, 0x0($at)
    lui $at, %hi(D_80074D2C)
    addiu $at, $at, %lo(D_80074D2C)
    addu $at, $at, $s0
    lw $v0, 0x0($at)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L800A6A08
     mult $a1, $a1
    addiu $v0, $v0, 0xFFF
.L800A6A08:
    mflo $v1
    mult $a0, $a0
    mflo $a0
    sra $v0, $v0, 12
    mult $v0, $v0
    sw $v0, 0x18($sp)
    addu $v1, $v1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $v1, $a0
    bgez $v0, .L800A6A3C
     addu $v1, $v0, $zero
    addiu $v1, $v0, 0x3
.L800A6A3C:
    sra $v0, $v1, 2
    lui $at, %hi(D_80074D6A)
    addiu $at, $at, %lo(D_80074D6A)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    lui $at, %hi(D_80074D3C)
    addiu $at, $at, %lo(D_80074D3C)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_80074D3E)
    addiu $at, $at, %lo(D_80074D3E)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    lui $at, %hi(D_80074D76)
    addiu $at, $at, %lo(D_80074D76)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    sll $v1, $v1, 4
    addu $v1, $v1, $s3
    lhu $v0, 0x0($v1)
    lui $v1, %hi(player_model)
    lh $v1, %lo(player_model)($v1)
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_80074D70)
    addiu $at, $at, %lo(D_80074D70)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    bne $s1, $v1, .L800A6EE4
     addiu $v0, $s2, 0x1
    lui $a0, %hi(watch_lines)
    addiu $a0, $a0, %lo(watch_lines)
    jal ClearFieldLineFacing
     nop
    j .L800A6EE4
     addiu $v0, $s2, 0x1
.L800A6ACC:
    lui $v0, %hi(player_model)
    lh $v0, %lo(player_model)($v0)
    nop
    bne $s1, $v0, .L800A6CD4
     sll $v1, $s2, 16
    lui $v0, %hi(D_8009A276)
    lbu $v0, %lo(D_8009A276)($v0)
    nop
    bne $v0, $zero, .L800A6CD8
     sra $v1, $v1, 16
    lui $at, %hi(D_80074D74)
    addiu $at, $at, %lo(D_80074D74)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800A6C18
     andi $v0, $s4, 0x4000
    andi $v0, $s4, 0x1000
    beq $v0, $zero, .L800A6BCC
     andi $v0, $s4, 0x4000
    lui $at, %hi(D_80074D3E)
    addiu $at, $at, %lo(D_80074D3E)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800A6B50
     addu $v1, $v0, $zero
    lui $at, %hi(D_80074D76)
    addiu $at, $at, %lo(D_80074D76)
    addu $at, $at, $s0
    sh $s6, 0x0($at)
    j .L800A6BCC
     andi $v0, $s4, 0x4000
.L800A6B50:
    addiu $v1, $v1, -0x1
    addu $v0, $s0, $s5
    sh $v1, 0x32($v0)
    lui $at, %hi(D_80074D6E)
    addiu $at, $at, %lo(D_80074D6E)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    lui $at, %hi(D_80074D6C)
    addiu $at, $at, %lo(D_80074D6C)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    nop
    subu $v0, $v0, $v1
    lui $at, %hi(D_80074D6E)
    addiu $at, $at, %lo(D_80074D6E)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    sll $v0, $v0, 16
    bgez $v0, .L800A6BCC
     andi $v0, $s4, 0x4000
    lui $at, %hi(D_80074D70)
    addiu $at, $at, %lo(D_80074D70)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(D_80074D6E)
    addiu $at, $at, %lo(D_80074D6E)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    andi $v0, $s4, 0x4000
.L800A6BCC:
    beq $v0, $zero, .L800A6DC4
     sll $v1, $s2, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $a0, $v0, 2
    lui $at, %hi(D_80074D3E)
    addiu $at, $at, %lo(D_80074D3E)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    lui $at, %hi(D_80074D3C)
    addiu $at, $at, %lo(D_80074D3C)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    beq $v1, $v0, .L800A6D10
     addu $a1, $v1, $zero
    j .L800A6D4C
     addiu $v1, $a1, 0x1
.L800A6C18:
    beq $v0, $zero, .L800A6BCC
     andi $v0, $s4, 0x1000
    lui $at, %hi(D_80074D3E)
    addiu $at, $at, %lo(D_80074D3E)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800A6C54
     addu $v1, $v0, $zero
    lui $at, %hi(D_80074D76)
    addiu $at, $at, %lo(D_80074D76)
    addu $at, $at, $s0
    sh $s6, 0x0($at)
    j .L800A6BCC
     andi $v0, $s4, 0x1000
.L800A6C54:
    addiu $v1, $v1, -0x1
    addu $v0, $s0, $s5
    sh $v1, 0x32($v0)
    lui $at, %hi(D_80074D6E)
    addiu $at, $at, %lo(D_80074D6E)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    lui $at, %hi(D_80074D6C)
    addiu $at, $at, %lo(D_80074D6C)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    nop
    subu $v0, $v0, $v1
    lui $at, %hi(D_80074D6E)
    addiu $at, $at, %lo(D_80074D6E)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    sll $v0, $v0, 16
    bgez $v0, .L800A6CCC
     nop
    lui $at, %hi(D_80074D70)
    addiu $at, $at, %lo(D_80074D70)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(D_80074D6E)
    addiu $at, $at, %lo(D_80074D6E)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
.L800A6CCC:
    j .L800A6BCC
     andi $v0, $s4, 0x1000
.L800A6CD4:
    sra $v1, $v1, 16
.L800A6CD8:
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $a0, $v0, 2
    lui $at, %hi(D_80074D3E)
    addiu $at, $at, %lo(D_80074D3E)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    lui $at, %hi(D_80074D3C)
    addiu $at, $at, %lo(D_80074D3C)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    bne $v1, $v0, .L800A6D48
     addu $a1, $v1, $zero
.L800A6D10:
    lui $at, %hi(D_80074D80)
    addiu $at, $at, %lo(D_80074D80)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    lui $at, %hi(D_80074D76)
    addiu $at, $at, %lo(D_80074D76)
    addu $at, $at, $a0
    sh $s6, 0x0($at)
    lui $at, %hi(D_80074D7E)
    addiu $at, $at, %lo(D_80074D7E)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    j .L800A6DC8
     sll $v0, $s2, 16
.L800A6D48:
    addiu $v1, $a1, 0x1
.L800A6D4C:
    addu $v0, $a0, $s5
    sh $v1, 0x32($v0)
    lui $at, %hi(D_80074D6E)
    addiu $at, $at, %lo(D_80074D6E)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    lui $at, %hi(D_80074D6C)
    addiu $at, $at, %lo(D_80074D6C)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_80074D6E)
    addiu $at, $at, %lo(D_80074D6E)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    sll $v0, $v0, 16
    lui $at, %hi(D_80074D70)
    addiu $at, $at, %lo(D_80074D70)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    sra $v0, $v0, 16
    sll $v1, $v1, 4
    slt $v1, $v1, $v0
    beq $v1, $zero, .L800A6DC8
     sll $v0, $s2, 16
    lui $at, %hi(D_80074D6E)
    addiu $at, $at, %lo(D_80074D6E)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
.L800A6DC4:
    sll $v0, $s2, 16
.L800A6DC8:
    sra $v0, $v0, 16
    sll $s0, $v0, 5
    addu $s0, $s0, $v0
    sll $s0, $s0, 2
    lui $at, %hi(D_80074D24)
    addiu $at, $at, %lo(D_80074D24)
    addu $at, $at, $s0
    lw $a0, 0x0($at)
    lui $at, %hi(D_80074D84)
    addiu $at, $at, %lo(D_80074D84)
    addu $at, $at, $s0
    lw $a1, 0x0($at)
    lui $at, %hi(D_80074D3C)
    addiu $at, $at, %lo(D_80074D3C)
    addu $at, $at, $s0
    lh $a2, 0x0($at)
    lui $at, %hi(D_80074D3E)
    addiu $at, $at, %lo(D_80074D3E)
    addu $at, $at, $s0
    lh $a3, 0x0($at)
    jal InterpolateLinear
     nop
    lui $at, %hi(D_80074D28)
    addiu $at, $at, %lo(D_80074D28)
    addu $at, $at, $s0
    lw $a0, 0x0($at)
    lui $at, %hi(D_80074D88)
    addiu $at, $at, %lo(D_80074D88)
    addu $at, $at, $s0
    lw $a1, 0x0($at)
    lui $at, %hi(D_80074D3C)
    addiu $at, $at, %lo(D_80074D3C)
    addu $at, $at, $s0
    lh $a2, 0x0($at)
    lui $at, %hi(D_80074D3E)
    addiu $at, $at, %lo(D_80074D3E)
    addu $at, $at, $s0
    lh $a3, 0x0($at)
    lui $at, %hi(D_80074D18)
    addiu $at, $at, %lo(D_80074D18)
    addu $at, $at, $s0
    sw $v0, 0x0($at)
    jal InterpolateLinear
     nop
    lui $at, %hi(D_80074D2C)
    addiu $at, $at, %lo(D_80074D2C)
    addu $at, $at, $s0
    lw $a0, 0x0($at)
    lui $at, %hi(D_80074D8C)
    addiu $at, $at, %lo(D_80074D8C)
    addu $at, $at, $s0
    lw $a1, 0x0($at)
    lui $at, %hi(D_80074D3C)
    addiu $at, $at, %lo(D_80074D3C)
    addu $at, $at, $s0
    lh $a2, 0x0($at)
    lui $at, %hi(D_80074D3E)
    addiu $at, $at, %lo(D_80074D3E)
    addu $at, $at, $s0
    lh $a3, 0x0($at)
    lui $at, %hi(D_80074D1C)
    addiu $at, $at, %lo(D_80074D1C)
    addu $at, $at, $s0
    sw $v0, 0x0($at)
    jal InterpolateLinear
     nop
    lui $at, %hi(D_80074D20)
    addiu $at, $at, %lo(D_80074D20)
    addu $at, $at, $s0
    sw $v0, 0x0($at)
    addiu $v0, $s2, 0x1
.L800A6EE4:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    lui $v1, %hi(D_8009A26C)
    lh $v1, %lo(D_8009A26C)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A6864
     sll $v0, $s2, 16
    lui $v0, %hi(D_8009A26C)
    lh $v0, %lo(D_8009A26C)($v0)
    nop
    blez $v0, .L800A75C8
     addu $s2, $zero, $zero
    ori $s6, $zero, 0x2
    lui $s5, %hi(field_models)
    addiu $s5, $s5, %lo(field_models)
    sll $v0, $s2, 16
.L800A6F28:
    sra $s1, $v0, 16
    sll $v0, $s1, 5
    addu $v0, $v0, $s1
    sll $s0, $v0, 2
    lui $at, %hi(D_80074D69)
    addiu $at, $at, %lo(D_80074D69)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x5
    bne $v1, $v0, .L800A75A8
     addiu $v0, $s2, 0x1
    lui $v0, %hi(model_entries)
    lw $v0, %lo(model_entries)($v0)
    sll $v1, $s1, 3
    addu $v1, $v1, $v0
    lbu $a0, 0x4($v1)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L800A75A8
     addiu $v0, $s2, 0x1
    sll $v0, $a0, 3
    lui $v1, %hi(model_set)
    lw $v1, %lo(model_set)($v1)
    addu $v0, $v0, $a0
    lw $v1, 0x4($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lhu $a0, 0x1A($v0)
    lw $v0, 0x1C($v0)
    lui $at, %hi(D_80074D76)
    addiu $at, $at, %lo(D_80074D76)
    addu $at, $at, $s0
    lh $v1, 0x0($at)
    nop
    bne $v1, $zero, .L800A7190
     addu $s3, $a0, $v0
    lui $at, %hi(D_80074D18)
    addiu $at, $at, %lo(D_80074D18)
    addu $at, $at, $s0
    lw $v0, 0x0($at)
    lui $at, %hi(D_80074D1C)
    addiu $at, $at, %lo(D_80074D1C)
    addu $at, $at, $s0
    lw $v1, 0x0($at)
    lui $at, %hi(D_80074D20)
    addiu $at, $at, %lo(D_80074D20)
    addu $at, $at, $s0
    lw $a0, 0x0($at)
    lui $at, %hi(D_80074D84)
    addiu $at, $at, %lo(D_80074D84)
    addu $at, $at, $s0
    lw $a1, 0x0($at)
    lui $at, %hi(D_80074D24)
    addiu $at, $at, %lo(D_80074D24)
    addu $at, $at, $s0
    sw $v0, 0x0($at)
    lui $at, %hi(D_80074D24)
    addiu $at, $at, %lo(D_80074D24)
    addu $at, $at, $s0
    lw $v0, 0x0($at)
    lui $at, %hi(D_80074D41)
    addiu $at, $at, %lo(D_80074D41)
    addu $at, $at, $s0
    sb $zero, 0x0($at)
    lui $at, %hi(D_80074D28)
    addiu $at, $at, %lo(D_80074D28)
    addu $at, $at, $s0
    sw $v1, 0x0($at)
    lui $at, %hi(D_80074D2C)
    addiu $at, $at, %lo(D_80074D2C)
    addu $at, $at, $s0
    sw $a0, 0x0($at)
    subu $a1, $a1, $v0
    bgez $a1, .L800A7054
     nop
    addiu $a1, $a1, 0xFFF
.L800A7054:
    sra $a1, $a1, 12
    sw $a1, 0x10($sp)
    lui $at, %hi(D_80074D88)
    addiu $at, $at, %lo(D_80074D88)
    addu $at, $at, $s0
    lw $v1, 0x0($at)
    lui $at, %hi(D_80074D28)
    addiu $at, $at, %lo(D_80074D28)
    addu $at, $at, $s0
    lw $v0, 0x0($at)
    nop
    subu $v1, $v1, $v0
    bgez $v1, .L800A7094
     sra $a0, $v1, 12
    addiu $v1, $v1, 0xFFF
    sra $a0, $v1, 12
.L800A7094:
    sw $a0, 0x14($sp)
    lui $at, %hi(D_80074D8C)
    addiu $at, $at, %lo(D_80074D8C)
    addu $at, $at, $s0
    lw $v1, 0x0($at)
    lui $at, %hi(D_80074D2C)
    addiu $at, $at, %lo(D_80074D2C)
    addu $at, $at, $s0
    lw $v0, 0x0($at)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L800A70CC
     mult $a1, $a1
    addiu $v0, $v0, 0xFFF
.L800A70CC:
    mflo $v1
    mult $a0, $a0
    mflo $a0
    sra $v0, $v0, 12
    mult $v0, $v0
    sw $v0, 0x18($sp)
    addu $v1, $v1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $v1, $a0
    bgez $v0, .L800A7100
     nop
    addiu $v0, $v0, 0x3
.L800A7100:
    lui $at, %hi(D_80074D6A)
    addiu $at, $at, %lo(D_80074D6A)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    sra $v0, $v0, 2
    lui $at, %hi(D_80074D3C)
    addiu $at, $at, %lo(D_80074D3C)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_80074D3E)
    addiu $at, $at, %lo(D_80074D3E)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    lui $at, %hi(D_80074D76)
    addiu $at, $at, %lo(D_80074D76)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    sll $v1, $v1, 4
    addu $v1, $v1, $s3
    lhu $v0, 0x0($v1)
    lui $v1, %hi(player_model)
    lh $v1, %lo(player_model)($v1)
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_80074D70)
    addiu $at, $at, %lo(D_80074D70)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    bne $s1, $v1, .L800A75A8
     addiu $v0, $s2, 0x1
    lui $a0, %hi(watch_lines)
    addiu $a0, $a0, %lo(watch_lines)
    jal ClearFieldLineFacing
     nop
    j .L800A75A8
     addiu $v0, $s2, 0x1
.L800A7190:
    lui $v0, %hi(player_model)
    lh $v0, %lo(player_model)($v0)
    nop
    bne $s1, $v0, .L800A7398
     sll $v1, $s2, 16
    lui $v0, %hi(D_8009A276)
    lbu $v0, %lo(D_8009A276)($v0)
    nop
    bne $v0, $zero, .L800A739C
     sra $v1, $v1, 16
    lui $at, %hi(D_80074D74)
    addiu $at, $at, %lo(D_80074D74)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800A72DC
     andi $v0, $s4, 0x2000
    andi $v0, $s4, 0x8000
    beq $v0, $zero, .L800A7290
     andi $v0, $s4, 0x2000
    lui $at, %hi(D_80074D3E)
    addiu $at, $at, %lo(D_80074D3E)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800A7214
     addu $v1, $v0, $zero
    lui $at, %hi(D_80074D76)
    addiu $at, $at, %lo(D_80074D76)
    addu $at, $at, $s0
    sh $s6, 0x0($at)
    j .L800A7290
     andi $v0, $s4, 0x2000
.L800A7214:
    addiu $v1, $v1, -0x1
    addu $v0, $s0, $s5
    sh $v1, 0x32($v0)
    lui $at, %hi(D_80074D6E)
    addiu $at, $at, %lo(D_80074D6E)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    lui $at, %hi(D_80074D6C)
    addiu $at, $at, %lo(D_80074D6C)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    nop
    subu $v0, $v0, $v1
    lui $at, %hi(D_80074D6E)
    addiu $at, $at, %lo(D_80074D6E)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    sll $v0, $v0, 16
    bgez $v0, .L800A7290
     andi $v0, $s4, 0x2000
    lui $at, %hi(D_80074D70)
    addiu $at, $at, %lo(D_80074D70)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(D_80074D6E)
    addiu $at, $at, %lo(D_80074D6E)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    andi $v0, $s4, 0x2000
.L800A7290:
    beq $v0, $zero, .L800A7488
     sll $v1, $s2, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $a0, $v0, 2
    lui $at, %hi(D_80074D3E)
    addiu $at, $at, %lo(D_80074D3E)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    lui $at, %hi(D_80074D3C)
    addiu $at, $at, %lo(D_80074D3C)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    beq $v1, $v0, .L800A73D4
     addu $a1, $v1, $zero
    j .L800A7410
     addiu $v1, $a1, 0x1
.L800A72DC:
    beq $v0, $zero, .L800A7290
     andi $v0, $s4, 0x8000
    lui $at, %hi(D_80074D3E)
    addiu $at, $at, %lo(D_80074D3E)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800A7318
     addu $v1, $v0, $zero
    lui $at, %hi(D_80074D76)
    addiu $at, $at, %lo(D_80074D76)
    addu $at, $at, $s0
    sh $s6, 0x0($at)
    j .L800A7290
     andi $v0, $s4, 0x8000
.L800A7318:
    addiu $v1, $v1, -0x1
    addu $v0, $s0, $s5
    sh $v1, 0x32($v0)
    lui $at, %hi(D_80074D6E)
    addiu $at, $at, %lo(D_80074D6E)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    lui $at, %hi(D_80074D6C)
    addiu $at, $at, %lo(D_80074D6C)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    nop
    subu $v0, $v0, $v1
    lui $at, %hi(D_80074D6E)
    addiu $at, $at, %lo(D_80074D6E)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    sll $v0, $v0, 16
    bgez $v0, .L800A7390
     nop
    lui $at, %hi(D_80074D70)
    addiu $at, $at, %lo(D_80074D70)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(D_80074D6E)
    addiu $at, $at, %lo(D_80074D6E)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
.L800A7390:
    j .L800A7290
     andi $v0, $s4, 0x8000
.L800A7398:
    sra $v1, $v1, 16
.L800A739C:
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $a0, $v0, 2
    lui $at, %hi(D_80074D3E)
    addiu $at, $at, %lo(D_80074D3E)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    lui $at, %hi(D_80074D3C)
    addiu $at, $at, %lo(D_80074D3C)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    bne $v1, $v0, .L800A740C
     addu $a1, $v1, $zero
.L800A73D4:
    lui $at, %hi(D_80074D80)
    addiu $at, $at, %lo(D_80074D80)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    lui $at, %hi(D_80074D76)
    addiu $at, $at, %lo(D_80074D76)
    addu $at, $at, $a0
    sh $s6, 0x0($at)
    lui $at, %hi(D_80074D7E)
    addiu $at, $at, %lo(D_80074D7E)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    j .L800A748C
     sll $v0, $s2, 16
.L800A740C:
    addiu $v1, $a1, 0x1
.L800A7410:
    addu $v0, $a0, $s5
    sh $v1, 0x32($v0)
    lui $at, %hi(D_80074D6E)
    addiu $at, $at, %lo(D_80074D6E)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    lui $at, %hi(D_80074D6C)
    addiu $at, $at, %lo(D_80074D6C)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_80074D6E)
    addiu $at, $at, %lo(D_80074D6E)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    sll $v0, $v0, 16
    lui $at, %hi(D_80074D70)
    addiu $at, $at, %lo(D_80074D70)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    sra $v0, $v0, 16
    sll $v1, $v1, 4
    slt $v1, $v1, $v0
    beq $v1, $zero, .L800A748C
     sll $v0, $s2, 16
    lui $at, %hi(D_80074D6E)
    addiu $at, $at, %lo(D_80074D6E)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
.L800A7488:
    sll $v0, $s2, 16
.L800A748C:
    sra $v0, $v0, 16
    sll $s0, $v0, 5
    addu $s0, $s0, $v0
    sll $s0, $s0, 2
    lui $at, %hi(D_80074D24)
    addiu $at, $at, %lo(D_80074D24)
    addu $at, $at, $s0
    lw $a0, 0x0($at)
    lui $at, %hi(D_80074D84)
    addiu $at, $at, %lo(D_80074D84)
    addu $at, $at, $s0
    lw $a1, 0x0($at)
    lui $at, %hi(D_80074D3C)
    addiu $at, $at, %lo(D_80074D3C)
    addu $at, $at, $s0
    lh $a2, 0x0($at)
    lui $at, %hi(D_80074D3E)
    addiu $at, $at, %lo(D_80074D3E)
    addu $at, $at, $s0
    lh $a3, 0x0($at)
    jal InterpolateLinear
     nop
    lui $at, %hi(D_80074D28)
    addiu $at, $at, %lo(D_80074D28)
    addu $at, $at, $s0
    lw $a0, 0x0($at)
    lui $at, %hi(D_80074D88)
    addiu $at, $at, %lo(D_80074D88)
    addu $at, $at, $s0
    lw $a1, 0x0($at)
    lui $at, %hi(D_80074D3C)
    addiu $at, $at, %lo(D_80074D3C)
    addu $at, $at, $s0
    lh $a2, 0x0($at)
    lui $at, %hi(D_80074D3E)
    addiu $at, $at, %lo(D_80074D3E)
    addu $at, $at, $s0
    lh $a3, 0x0($at)
    lui $at, %hi(D_80074D18)
    addiu $at, $at, %lo(D_80074D18)
    addu $at, $at, $s0
    sw $v0, 0x0($at)
    jal InterpolateLinear
     nop
    lui $at, %hi(D_80074D2C)
    addiu $at, $at, %lo(D_80074D2C)
    addu $at, $at, $s0
    lw $a0, 0x0($at)
    lui $at, %hi(D_80074D8C)
    addiu $at, $at, %lo(D_80074D8C)
    addu $at, $at, $s0
    lw $a1, 0x0($at)
    lui $at, %hi(D_80074D3C)
    addiu $at, $at, %lo(D_80074D3C)
    addu $at, $at, $s0
    lh $a2, 0x0($at)
    lui $at, %hi(D_80074D3E)
    addiu $at, $at, %lo(D_80074D3E)
    addu $at, $at, $s0
    lh $a3, 0x0($at)
    lui $at, %hi(D_80074D1C)
    addiu $at, $at, %lo(D_80074D1C)
    addu $at, $at, $s0
    sw $v0, 0x0($at)
    jal InterpolateLinear
     nop
    lui $at, %hi(D_80074D20)
    addiu $at, $at, %lo(D_80074D20)
    addu $at, $at, $s0
    sw $v0, 0x0($at)
    addiu $v0, $s2, 0x1
.L800A75A8:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    lui $v1, %hi(D_8009A26C)
    lh $v1, %lo(D_8009A26C)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A6F28
     sll $v0, $s2, 16
.L800A75C8:
    lw $ra, 0xB4($sp)
    lw $s6, 0xB0($sp)
    lw $s5, 0xAC($sp)
    lw $s4, 0xA8($sp)
    lw $s3, 0xA4($sp)
    lw $s2, 0xA0($sp)
    lw $s1, 0x9C($sp)
    lw $s0, 0x98($sp)
    addiu $sp, $sp, 0xB8
    jr $ra
     nop

# @routine field 800A75F4 TakeFieldExit
# WHAT IT DOES: Asks for the field that an exit leads to.
# HOW: Copies where the player comes in there.
# Entry: the exit. Exit: the state's request is 1.
.section .text.TakeFieldExit, "ax", @progbits
.globl TakeFieldExit
TakeFieldExit:
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8009A245)
    sb $v0, %lo(D_8009A245)($at)
    lhu $v0, 0x12($a0)
    nop
    lui $at, %hi(D_8009A246)
    sh $v0, %lo(D_8009A246)($at)
    lhu $v0, 0xC($a0)
    nop
    lui $at, %hi(D_8009A248)
    sh $v0, %lo(D_8009A248)($at)
    lhu $v0, 0xE($a0)
    nop
    lui $at, %hi(D_8009A24A)
    sh $v0, %lo(D_8009A24A)($at)
    lhu $v0, 0x10($a0)
    nop
    lui $at, %hi(D_8009A266)
    sh $v0, %lo(D_8009A266)($at)
    lbu $v0, 0x14($a0)
    nop
    lui $at, %hi(D_8009A268)
    sh $v0, %lo(D_8009A268)($at)
    jr $ra
     nop

# @routine field 800A7658 CheckTalkToModel
# WHAT IT DOES: Finds the model the player speaks to when the button is pressed.
# HOW: The one he looks at most nearly counts, less than 64 steps of 256 to either side. It must be able to speak,
#      stand less than 256 higher or lower, and be nearer than its talk radius and the player's radius together.
# Entry: the state's buttons. Exit: that model's talked is 1. It is declared to give a value and sets none.
.section .text.CheckTalkToModel, "ax", @progbits
.globl CheckTalkToModel
CheckTalkToModel:
    lui $v0, %hi(D_8009A2BC)
    lw $v0, %lo(D_8009A2BC)($v0)
    addiu $sp, $sp, -0x88
    sw $ra, 0x84($sp)
    sw $s4, 0x80($sp)
    sw $s3, 0x7C($sp)
    sw $s2, 0x78($sp)
    sw $s1, 0x74($sp)
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800A7930
     sw $s0, 0x70($sp)
    lui $v0, %hi(D_8009A2C0)
    lw $v0, %lo(D_8009A2C0)($v0)
    nop
    andi $v0, $v0, 0x20
    bne $v0, $zero, .L800A7930
     addu $s0, $zero, $zero
    lui $v0, %hi(player_model)
    lh $v0, %lo(player_model)($v0)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_80074D18)
    addiu $at, $at, %lo(D_80074D18)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    sra $v0, $v0, 12
    sw $v0, 0x10($sp)
    lui $at, %hi(D_80074D1C)
    addiu $at, $at, %lo(D_80074D1C)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    sra $v0, $v0, 12
    sw $v0, 0x14($sp)
    lui $at, %hi(D_80074D20)
    addiu $at, $at, %lo(D_80074D20)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    lui $v1, %hi(D_8009A26C)
    lh $v1, %lo(D_8009A26C)($v1)
    sra $v0, $v0, 12
    blez $v1, .L800A7894
     sw $v0, 0x18($sp)
    ori $s4, $zero, 0x100
    addu $s1, $zero, $zero
    addiu $s3, $sp, 0x10
    addu $s2, $s3, $zero
.L800A7720:
    lui $v0, %hi(player_model)
    lh $v0, %lo(player_model)($v0)
    nop
    beq $s0, $v0, .L800A7878
     sh $s4, 0x20($s2)
    lui $at, %hi(D_80074D67)
    addiu $at, $at, %lo(D_80074D67)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800A7878
     nop
    lui $at, %hi(D_80074D18)
    addiu $at, $at, %lo(D_80074D18)
    addu $at, $at, $s1
    lw $v1, 0x0($at)
    nop
    sra $v1, $v1, 12
    sw $v1, 0x20($sp)
    lui $at, %hi(D_80074D1C)
    addiu $at, $at, %lo(D_80074D1C)
    addu $at, $at, $s1
    lw $v0, 0x0($at)
    nop
    sra $a2, $v0, 12
    sw $a2, 0x24($sp)
    lui $at, %hi(D_80074D20)
    addiu $at, $at, %lo(D_80074D20)
    addu $at, $at, $s1
    lw $v0, 0x0($at)
    lw $a0, 0x10($sp)
    sra $a1, $v0, 12
    bne $a0, $v1, .L800A77B8
     sw $a1, 0x28($sp)
    lw $v0, 0x14($sp)
    nop
    beq $v0, $a2, .L800A7878
     nop
.L800A77B8:
    lw $v0, 0x18($sp)
    nop
    subu $v0, $v0, $a1
    addiu $v0, $v0, 0xFF
    sltiu $v0, $v0, 0x1FF
    beq $v0, $zero, .L800A7878
     addu $a0, $s3, $zero
    addiu $a1, $sp, 0x20
    jal GetFieldDirection
     addiu $a2, $sp, 0x50
    lui $a0, %hi(player_model)
    lh $a0, %lo(player_model)($a0)
    nop
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80074D44)
    addiu $at, $at, %lo(D_80074D44)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    andi $v0, $v0, 0xFF
    subu $v1, $v1, $v0
    andi $v1, $v1, 0xFF
    slti $v0, $v1, 0x81
    bne $v0, $zero, .L800A7828
     sh $v1, 0x20($s2)
    subu $v0, $s4, $v1
    sh $v0, 0x20($s2)
.L800A7828:
    lui $v1, %hi(player_model)
    lh $v1, %lo(player_model)($v1)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80074D7A)
    addiu $at, $at, %lo(D_80074D7A)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    lui $at, %hi(D_80074D78)
    addiu $at, $at, %lo(D_80074D78)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lw $v0, 0x50($sp)
    addu $v1, $v1, $a0
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A7878
     nop
    sh $s4, 0x20($s2)
.L800A7878:
    addiu $s1, $s1, 0x84
    lui $v0, %hi(D_8009A26C)
    lh $v0, %lo(D_8009A26C)($v0)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800A7720
     addiu $s2, $s2, 0x2
.L800A7894:
    ori $a3, $zero, 0x40
    lui $v0, %hi(D_8009A26C)
    lh $v0, %lo(D_8009A26C)($v0)
    lui $a2, %hi(player_model)
    lhu $a2, %lo(player_model)($a2)
    blez $v0, .L800A78EC
     addu $s0, $zero, $zero
    addu $t0, $v0, $zero
    addiu $a1, $sp, 0x10
.L800A78B8:
    lh $v1, 0x20($a1)
    sll $v0, $a3, 16
    sra $v0, $v0, 16
    addu $a0, $v1, $zero
    slt $v1, $v1, $v0
    beq $v1, $zero, .L800A78DC
     addiu $a1, $a1, 0x2
    addu $a3, $a0, $zero
    addu $a2, $s0, $zero
.L800A78DC:
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $t0
    bne $v0, $zero, .L800A78B8
     nop
.L800A78EC:
    sll $v0, $a2, 16
    lui $v1, %hi(player_model)
    lh $v1, %lo(player_model)($v1)
    sra $a0, $v0, 16
    beq $a0, $v1, .L800A7930
     ori $v1, $zero, 0x40
    sll $v0, $a3, 16
    sra $v0, $v0, 16
    beq $v0, $v1, .L800A7930
     ori $v1, $zero, 0x1
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80074D66)
    addiu $at, $at, %lo(D_80074D66)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
.L800A7930:
    lw $ra, 0x84($sp)
    lw $s4, 0x80($sp)
    lw $s3, 0x7C($sp)
    lw $s2, 0x78($sp)
    lw $s1, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop
