# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800A6884 GetWorldMeshPlace
# WHAT IT DOES: Splits a place into the column and row of its mesh and the place inside the mesh.
# HOW: A mesh is 0x2000 on a side. A column or row outside the map comes in again on the other side.
# Entry: the place, and where the three answers go. Each of those may be NULL. Exit: the answers.
.section .text.GetWorldMeshPlace, "ax", @progbits
.globl GetWorldMeshPlace
GetWorldMeshPlace:
    beq $a2, $zero, .L800A68C0
     nop
    lw $v0, 0x0($a0)
    nop
    sra $v1, $v0, 13
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    bgez $v0, .L800A68B0
     sh $v1, 0x0($a2)
    j .L800A68BC
     addiu $v0, $v1, 0x24
.L800A68B0:
    slti $v0, $v0, 0x24
    bne $v0, $zero, .L800A68C0
     addiu $v0, $v1, -0x24
.L800A68BC:
    sh $v0, 0x0($a2)
.L800A68C0:
    beq $a3, $zero, .L800A68FC
     nop
    lw $v0, 0x8($a0)
    nop
    sra $v1, $v0, 13
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    bgez $v0, .L800A68EC
     sh $v1, 0x0($a3)
    j .L800A68F8
     addiu $v0, $v1, 0x1C
.L800A68EC:
    slti $v0, $v0, 0x1C
    bne $v0, $zero, .L800A68FC
     addiu $v0, $v1, -0x1C
.L800A68F8:
    sh $v0, 0x0($a3)
.L800A68FC:
    beq $a1, $zero, .L800A6924
     nop
    lhu $v0, 0x0($a0)
    sh $zero, 0x2($a1)
    andi $v0, $v0, 0x1FFF
    sh $v0, 0x0($a1)
    lhu $v0, 0x8($a0)
    nop
    andi $v0, $v0, 0x1FFF
    sh $v0, 0x4($a1)
.L800A6924:
    jr $ra
     nop

# @routine world 800A692C WrapWorldPosition
# WHAT IT DOES: Brings a place outside the map in again on the other side.
# HOW: Adds or takes the width and the depth of the map, once.
# Entry: the place or NULL. Exit: the place is on the map.
.section .text.WrapWorldPosition, "ax", @progbits
.globl WrapWorldPosition
WrapWorldPosition:
    beq $a0, $zero, .L800A698C
     lui $v0, 0x4
    lw $v1, 0x0($a0)
    ori $v0, $v0, 0x7FFF
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A6954
     lui $v0, 0xFFFB
    bgez $v1, .L800A6964
     lui $v0, 0x3
    lui $v0, 0x4
.L800A6954:
    ori $v0, $v0, 0x8000
    addu $v0, $v1, $v0
    sw $v0, 0x0($a0)
    lui $v0, 0x3
.L800A6964:
    lw $v1, 0x8($a0)
    ori $v0, $v0, 0x7FFF
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A6980
     lui $v0, 0xFFFC
    bgez $v1, .L800A698C
     lui $v0, 0x3
.L800A6980:
    ori $v0, $v0, 0x8000
    addu $v0, $v1, $v0
    sw $v0, 0x8($a0)
.L800A698C:
    jr $ra
     nop

# @routine world 800A6994 MoveWorldViewCentre
# WHAT IT DOES: Moves the middle of the view towards a place.
# HOW: Gliding takes it a quarter of the way in each call, the shorter way round the map, and ends when it is within
#      10. Without gliding it is there at once. The middle stays where it is while nobody leads the
#      camera.
# Entry: the place, and 1 to begin to glide, 0 to go on as it was, below 0 to stop gliding. Exit: nothing.
.section .text.MoveWorldViewCentre, "ax", @progbits
.globl MoveWorldViewCentre
MoveWorldViewCentre:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    sw $ra, 0x18($sp)
    jal GetWorldCameraMode
     addu $s0, $a1, $zero
    ori $v1, $zero, 0x2
    beq $v0, $v1, .L800A6B74
     nop
    bgez $s0, .L800A69D4
     nop
    lui $at, %hi(world_view_glides)
    sw $zero, %lo(world_view_glides)($at)
    j .L800A6A00
     nop
.L800A69D4:
    lui $v0, %hi(first_meshes_are_done)
    lw $v0, %lo(first_meshes_are_done)($v0)
    nop
    beq $v0, $zero, .L800A6A00
     nop
    lui $v0, %hi(world_view_glides)
    lw $v0, %lo(world_view_glides)($v0)
    nop
    or $v0, $s0, $v0
    lui $at, %hi(world_view_glides)
    sw $v0, %lo(world_view_glides)($at)
.L800A6A00:
    lui $v0, %hi(world_view_glides)
    lw $v0, %lo(world_view_glides)($v0)
    nop
    beq $v0, $zero, .L800A6B48
     lui $v0, 0x2
    lui $a1, %hi(world_view_centre)
    addiu $a1, $a1, %lo(world_view_centre)
    lw $v1, 0x0($s1)
    lw $a0, 0x0($a1)
    ori $v0, $v0, 0x4000
    subu $v1, $v1, $a0
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A6A4C
     lui $v0, 0x4
    lui $v0, 0xFFFD
    ori $v0, $v0, 0xC000
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800A6A58
     lui $v0, 0xFFFB
.L800A6A4C:
    ori $v0, $v0, 0x8000
    addu $v0, $a0, $v0
    sw $v0, 0x0($a1)
.L800A6A58:
    lui $v0, 0x1
    lui $a1, %hi(D_80109D1C)
    addiu $a1, $a1, %lo(D_80109D1C)
    lw $v1, 0x8($s1)
    lw $a0, 0x0($a1)
    ori $v0, $v0, 0xC000
    subu $v1, $v1, $a0
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A6A94
     lui $v0, 0x3
    lui $v0, 0xFFFE
    ori $v0, $v0, 0x4000
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800A6AA0
     lui $v0, 0xFFFC
.L800A6A94:
    ori $v0, $v0, 0x8000
    addu $v0, $a0, $v0
    sw $v0, 0x0($a1)
.L800A6AA0:
    lui $s0, %hi(world_view_centre)
    addiu $s0, $s0, %lo(world_view_centre)
    lw $v1, 0x0($s0)
    lw $a0, 0x0($s1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    addu $v0, $v0, $a0
    lui $a0, %hi(D_80109D1C)
    lw $a0, %lo(D_80109D1C)($a0)
    sra $v0, $v0, 2
    sw $v0, 0x0($s0)
    lw $v1, 0x8($s1)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    sra $v0, $v0, 2
    lui $at, %hi(D_80109D1C)
    sw $v0, %lo(D_80109D1C)($at)
    jal WrapWorldPosition
     addu $a0, $s0, $zero
    lw $v0, 0x0($s1)
    lw $s0, 0x0($s0)
    nop
    subu $a1, $v0, $s0
    bgtz $a1, .L800A6B0C
     nop
    subu $a1, $s0, $v0
.L800A6B0C:
    lw $v1, 0x8($s1)
    lui $a2, %hi(D_80109D1C)
    lw $a2, %lo(D_80109D1C)($a2)
    nop
    subu $v0, $v1, $a2
    bgtz $v0, .L800A6B30
     addu $v0, $a1, $v0
    subu $v0, $a2, $v1
    addu $v0, $a1, $v0
.L800A6B30:
    slti $v0, $v0, 0xB
    xori $v0, $v0, 0x1
    lui $at, %hi(world_view_glides)
    sw $v0, %lo(world_view_glides)($at)
    j .L800A6B74
     nop
.L800A6B48:
    lui $a1, %hi(world_view_centre)
    addiu $a1, $a1, %lo(world_view_centre)
    lw $v0, 0x0($s1)
    lw $v1, 0x4($s1)
    lw $a0, 0x8($s1)
    sw $v0, 0x0($a1)
    sw $v1, 0x4($a1)
    sw $a0, 0x8($a1)
    lw $v0, 0xC($s1)
    nop
    sw $v0, 0xC($a1)
.L800A6B74:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine world 800A6B8C GetWorldViewCentre
# WHAT IT DOES: Gives the middle of the view.
# HOW: Copies it.
# Entry: where it goes, or NULL. Exit: nothing.
.section .text.GetWorldViewCentre, "ax", @progbits
.globl GetWorldViewCentre
GetWorldViewCentre:
    addu $a2, $a0, $zero
    beq $a2, $zero, .L800A6BC4
     nop
    lui $a1, %hi(world_view_centre)
    addiu $a1, $a1, %lo(world_view_centre)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x0($a2)
    sw $v1, 0x4($a2)
    sw $a0, 0x8($a2)
    lw $v0, 0xC($a1)
    nop
    sw $v0, 0xC($a2)
.L800A6BC4:
    jr $ra
     nop

# @routine world 800A6BCC GetWorldViewCentreSpot
# WHAT IT DOES: Gives the middle of the view as a place inside its mesh. Nothing is known to call it.
# HOW: Through GetWorldMeshPlace.
# Entry: where it goes, or NULL. Exit: nothing.
.section .text.GetWorldViewCentreSpot, "ax", @progbits
.globl GetWorldViewCentreSpot
GetWorldViewCentreSpot:
    addiu $sp, $sp, -0x18
    addu $a1, $a0, $zero
    beq $a1, $zero, .L800A6BF0
     sw $ra, 0x10($sp)
    lui $a0, %hi(world_view_centre)
    addiu $a0, $a0, %lo(world_view_centre)
    addu $a2, $zero, $zero
    jal GetWorldMeshPlace
     addu $a3, $zero, $zero
.L800A6BF0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A6C00 SetWorldPointMatrixLed
# WHAT IT DOES: Loads the view's matrix, moved to a place, unless nobody leads the camera. Nothing is known to
#               call it.
# HOW: Through SetWorldPointMatrix.
# Entry: the point, seen from the middle of the view. Exit: nothing.
.section .text.SetWorldPointMatrixLed, "ax", @progbits
.globl SetWorldPointMatrixLed
SetWorldPointMatrixLed:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sw $ra, 0x14($sp)
    jal GetWorldCameraMode
     addu $s0, $a0, $zero
    ori $v1, $zero, 0x2
    beq $v0, $v1, .L800A6C28
     nop
    jal SetWorldPointMatrix
     addu $a0, $s0, $zero
.L800A6C28:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
