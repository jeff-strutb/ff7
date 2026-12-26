# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800D3994 GetActorBonePosition
# WHAT IT DOES: Gives the place in the battle of a part of a unit.
# HOW: The parts are kept as the camera sees them, so the camera's place and turn are taken off again.
# Entry: the unit, the part, where the place goes. Exit: nothing.
.section .text.GetActorBonePosition, "ax", @progbits
.globl GetActorBonePosition
GetActorBonePosition:
    addiu $sp, $sp, -0x38
    sw $s0, 0x30($sp)
    addu $s0, $a2, $zero
    sll $a2, $a1, 1
    addu $a2, $a2, $a1
    sll $a2, $a2, 2
    addu $a2, $a2, $a1
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    addu $v1, $v1, $a2
    sll $v1, $v1, 2
    lui $a0, %hi(D_800FAA4C)
    addiu $a0, $a0, %lo(D_800FAA4C)
    sw $ra, 0x34($sp)
    lui $at, %hi(D_80151E68)
    addiu $at, $at, %lo(D_80151E68)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lhu $a1, 0x0($a0)
    nop
    subu $v0, $v0, $a1
    sh $v0, 0x0($s0)
    lui $at, %hi(D_80151E6C)
    addiu $at, $at, %lo(D_80151E6C)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $a1, %hi(D_800FAA50)
    lhu $a1, %lo(D_800FAA50)($a1)
    addiu $a0, $a0, -0x14
    subu $v0, $v0, $a1
    sh $v0, 0x2($s0)
    lui $at, %hi(D_80151E70)
    addiu $at, $at, %lo(D_80151E70)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $v1, %hi(D_800FAA54)
    lhu $v1, %lo(D_800FAA54)($v1)
    addiu $a1, $sp, 0x10
    subu $v0, $v0, $v1
    jal TransposeMatrix
     sh $v0, 0x4($s0)
    addiu $a0, $sp, 0x10
    addu $a1, $s0, $zero
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    lw $ra, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine battle 800D3A6C ViewMatrixToWorldPos
# WHAT IT DOES: Gives the place in the battle that a matrix as seen by the camera stands for.
# HOW: As GetActorBonePosition, for any matrix.
# Entry: the matrix, where the place goes. Exit: nothing.
.section .text.ViewMatrixToWorldPos, "ax", @progbits
.globl ViewMatrixToWorldPos
ViewMatrixToWorldPos:
    addiu $sp, $sp, -0x38
    addu $a2, $a0, $zero
    lui $a0, %hi(D_800FAA4C)
    addiu $a0, $a0, %lo(D_800FAA4C)
    sw $ra, 0x34($sp)
    sw $s0, 0x30($sp)
    lhu $v0, 0x14($a2)
    lhu $v1, 0x0($a0)
    addu $s0, $a1, $zero
    subu $v0, $v0, $v1
    sh $v0, 0x0($s0)
    lhu $v0, 0x18($a2)
    lui $v1, %hi(D_800FAA50)
    lhu $v1, %lo(D_800FAA50)($v1)
    addiu $a0, $a0, -0x14
    subu $v0, $v0, $v1
    sh $v0, 0x2($s0)
    lhu $v0, 0x1C($a2)
    lui $v1, %hi(D_800FAA54)
    lhu $v1, %lo(D_800FAA54)($v1)
    addiu $a1, $sp, 0x10
    subu $v0, $v0, $v1
    jal TransposeMatrix
     sh $v0, 0x4($s0)
    addiu $a0, $sp, 0x10
    addu $a1, $s0, $zero
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    lw $ra, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine battle 800D41FC MakeMatrixRelative
# WHAT IT DOES: Works out a matrix as seen from another one, mostly the camera.
# HOW: Takes the distance, turns it back, and turns the matrix back too.
# Entry: the matrix seen from, the matrix, where the result goes. Exit: nothing.
.section .text.MakeMatrixRelative, "ax", @progbits
.globl MakeMatrixRelative
MakeMatrixRelative:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    lw $v0, 0x14($s1)
    lw $v1, 0x14($a0)
    addu $s0, $a2, $zero
    subu $v0, $v0, $v1
    sw $v0, 0x14($s0)
    lw $v0, 0x18($s1)
    lw $v1, 0x18($a0)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x18($s0)
    lw $v0, 0x1C($s1)
    lw $v1, 0x1C($a0)
    addu $a1, $s0, $zero
    subu $v0, $v0, $v1
    jal TransposeMatrix
     sw $v0, 0x1C($s0)
    addu $a0, $s0, $zero
    addiu $a1, $s0, 0x14
    jal ApplyMatrixLV
     addu $a2, $a1, $zero
    addu $a0, $s0, $zero
    jal MulMatrix
     addu $a1, $s1, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800D4284 PlaceBillboard
# WHAT IT DOES: Sets the place of a matrix for a picture that faces the camera at a point.
# HOW: The point goes through the camera. It can be moved along the line to the camera, so that the picture stands
#      in front of what is there. The turn and scale of the matrix stay.
# Entry: the point, how far to move it (less than 0 is nearer), the matrix. Exit: the matrix.
.section .text.PlaceBillboard, "ax", @progbits
.globl PlaceBillboard
PlaceBillboard:
    addiu $sp, $sp, -0x40
    sw $s1, 0x2C($sp)
    addu $s1, $a0, $zero
    sw $s3, 0x34($sp)
    addu $s3, $a1, $zero
    sw $s2, 0x30($sp)
    addu $s2, $a2, $zero
    sw $s0, 0x28($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    sw $ra, 0x38($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s1, $zero
    addiu $s0, $s2, 0x14
    addu $a1, $s0, $zero
    jal RotTrans
     addiu $a2, $sp, 0x20
    beq $s3, $zero, .L800D4344
     addu $a0, $s0, $zero
    jal func_80039EC4
     addiu $a1, $sp, 0x10
    lw $v0, 0x10($sp)
    nop
    mult $s3, $v0
    lw $v1, 0x14($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    sw $v0, 0x14($s2)
    lw $v0, 0x14($sp)
    nop
    mult $s3, $v0
    lw $v1, 0x18($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    sw $v0, 0x18($s2)
    lw $v0, 0x18($sp)
    nop
    mult $s3, $v0
    lw $v1, 0x1C($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    sw $v0, 0x1C($s2)
.L800D4344:
    addu $v0, $s2, $zero
    lw $ra, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine battle 800D4368 PlaceScaledBillboard
# WHAT IT DOES: Makes everything ready to draw a scaled picture that faces the camera at a point.
# HOW: As PlaceBillboard, with a matrix of its own that holds only the scale, and hands it to the geometry processor.
# Entry: the point, the scale, how far to move it. Exit: the matrix, which the next call writes over.
.section .text.PlaceScaledBillboard, "ax", @progbits
.globl PlaceScaledBillboard
PlaceScaledBillboard:
    addiu $sp, $sp, -0x40
    sw $s1, 0x2C($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x28($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    sw $s3, 0x34($sp)
    lui $s3, %hi(billboard_matrix)
    addiu $s3, $s3, %lo(billboard_matrix)
    sw $s2, 0x30($sp)
    addu $s2, $a2, $zero
    sw $ra, 0x38($sp)
    lui $at, %hi(D_800F07C0)
    sh $a1, %lo(D_800F07C0)($at)
    lui $at, %hi(D_800F07B8)
    sh $a1, %lo(D_800F07B8)($at)
    jal SetRotMatrix
     sh $a1, 0x0($s3)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s1, $zero
    addiu $s0, $s3, 0x14
    addu $a1, $s0, $zero
    jal RotTrans
     addiu $a2, $sp, 0x20
    beq $s2, $zero, .L800D4450
     addu $a0, $s0, $zero
    jal func_80039EC4
     addiu $a1, $sp, 0x10
    lw $v0, 0x10($sp)
    nop
    mult $s2, $v0
    mflo $v1
    lw $v0, 0x14($sp)
    nop
    mult $s2, $v0
    mflo $a0
    lw $v0, 0x18($sp)
    nop
    mult $s2, $v0
    sra $v1, $v1, 12
    lw $v0, 0x14($s3)
    sra $a0, $a0, 12
    addu $v1, $v1, $v0
    sw $v1, 0x14($s3)
    lui $v0, %hi(D_800F07C8)
    lw $v0, %lo(D_800F07C8)($v0)
    lui $v1, %hi(D_800F07CC)
    lw $v1, %lo(D_800F07CC)($v1)
    addu $a0, $a0, $v0
    lui $at, %hi(D_800F07C8)
    sw $a0, %lo(D_800F07C8)($at)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    lui $at, %hi(D_800F07CC)
    sw $v0, %lo(D_800F07CC)($at)
.L800D4450:
    jal SetRotMatrix
     addu $a0, $s3, $zero
    jal SetTransMatrix
     addu $a0, $s3, $zero
    addu $v0, $s3, $zero
    lw $ra, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine battle 800D4484 ChangeTexturePage
# WHAT IT DOES: Sets the texture page and the kind of half clear drawing for what follows in the drawing list.
# HOW: Makes a packet for it in the free memory.
# Entry: the place in the drawing list, the page. Exit: nothing.
.section .text.ChangeTexturePage, "ax", @progbits
.globl ChangeTexturePage
ChangeTexturePage:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    andi $a3, $a1, 0xFFFF
    addu $a1, $zero, $zero
    sw $s0, 0x18($sp)
    lui $s0, %hi(battle_packet_pointer)
    lw $s0, %lo(battle_packet_pointer)($s0)
    ori $a2, $zero, 0x1
    sw $ra, 0x20($sp)
    sw $zero, 0x10($sp)
    jal SetDrawMode
     addu $a0, $s0, $zero
    addu $a0, $s1, $zero
    jal AddPrim
     addu $a1, $s0, $zero
    addiu $s0, $s0, 0xC
    lui $at, %hi(battle_packet_pointer)
    sw $s0, %lo(battle_packet_pointer)($at)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800D44E8 BuildDirectionMatrix
# WHAT IT DOES: Builds a turn whose third axis points along a way.
# HOW: The first axis is square to it and level; the second is worked out from the two. The value set at the start
#      for the second axis is written over.
# Entry: the way, where the matrix goes. Exit: nothing; only the turn is set.
.section .text.BuildDirectionMatrix, "ax", @progbits
.globl BuildDirectionMatrix
BuildDirectionMatrix:
    addiu $sp, $sp, -0x50
    addu $v1, $a0, $zero
    sw $s1, 0x44($sp)
    addu $s1, $a1, $zero
    sw $ra, 0x48($sp)
    sw $s0, 0x40($sp)
    lui $a2, %hi(D_800A0DB8)
    addiu $a2, $a2, %lo(D_800A0DB8)
    lw $v0, 0x0($a2)
    lw $a0, 0x4($a2)
    lw $a1, 0x8($a2)
    sw $v0, 0x20($sp)
    sw $a0, 0x24($sp)
    sw $a1, 0x28($sp)
    lw $v0, 0xC($a2)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x0($v1)
    addiu $s0, $sp, 0x30
    sw $v0, 0x30($sp)
    lh $v0, 0x2($v1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x4($v1)
    addu $a1, $s0, $zero
    jal func_80039EC4
     sw $v0, 0x38($sp)
    addiu $a0, $sp, 0x10
    lw $v1, 0x38($sp)
    lw $v0, 0x30($sp)
    addu $a1, $a0, $zero
    sw $zero, 0x14($sp)
    subu $v0, $zero, $v0
    sw $v1, 0x10($sp)
    jal func_80039EC4
     sw $v0, 0x18($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    addiu $s0, $sp, 0x20
    jal OuterProduct12
     addu $a2, $s0, $zero
    addu $a0, $s0, $zero
    jal func_80039EC4
     addu $a1, $a0, $zero
    lhu $v0, 0x10($sp)
    nop
    sh $v0, 0x0($s1)
    lhu $v0, 0x14($sp)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x18($sp)
    nop
    sh $v0, 0xC($s1)
    lhu $v0, 0x20($sp)
    nop
    sh $v0, 0x2($s1)
    lhu $v0, 0x24($sp)
    nop
    sh $v0, 0x8($s1)
    lhu $v0, 0x28($sp)
    nop
    sh $v0, 0xE($s1)
    lhu $v0, 0x30($sp)
    nop
    sh $v0, 0x4($s1)
    lhu $v0, 0x34($sp)
    nop
    sh $v0, 0xA($s1)
    lhu $v0, 0x38($sp)
    nop
    sh $v0, 0x10($s1)
    lw $ra, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine battle 800D461C OrthonormalizeFromSecondColumn
# WHAT IT DOES: Makes a turn right again from its second axis.
# HOW: Keeps the way of the second axis, takes a first axis square to it, and works out the third from the two; all
#      get the length 1.
# Entry: the matrix. Exit: nothing.
.section .text.OrthonormalizeFromSecondColumn, "ax", @progbits
.globl OrthonormalizeFromSecondColumn
OrthonormalizeFromSecondColumn:
    addiu $sp, $sp, -0x50
    sw $s1, 0x44($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x48($sp)
    sw $s0, 0x40($sp)
    lh $v0, 0x2($s1)
    addiu $s0, $sp, 0x20
    sw $v0, 0x20($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x24($sp)
    lh $v0, 0xE($s1)
    addu $a1, $s0, $zero
    jal func_80039EC4
     sw $v0, 0x28($sp)
    lhu $v0, 0x20($sp)
    nop
    sh $v0, 0x2($s1)
    lhu $v0, 0x24($sp)
    nop
    sh $v0, 0x8($s1)
    lhu $v0, 0x28($sp)
    addiu $a0, $sp, 0x10
    sh $v0, 0xE($s1)
    lw $v1, 0x24($sp)
    lw $v0, 0x20($sp)
    addu $a1, $a0, $zero
    sw $zero, 0x18($sp)
    subu $v0, $zero, $v0
    sw $v1, 0x10($sp)
    jal func_80039EC4
     sw $v0, 0x14($sp)
    addiu $a0, $sp, 0x10
    lhu $v0, 0x10($sp)
    addu $a1, $s0, $zero
    sh $v0, 0x0($s1)
    lhu $v0, 0x14($sp)
    addiu $s0, $sp, 0x30
    sh $v0, 0x6($s1)
    lhu $v0, 0x18($sp)
    addu $a2, $s0, $zero
    jal OuterProduct12
     sh $v0, 0xC($s1)
    addu $a0, $s0, $zero
    jal func_80039EC4
     addu $a1, $a0, $zero
    lhu $v0, 0x30($sp)
    nop
    sh $v0, 0x4($s1)
    lhu $v0, 0x34($sp)
    nop
    sh $v0, 0xA($s1)
    lhu $v0, 0x38($sp)
    nop
    sh $v0, 0x10($s1)
    lw $ra, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop
