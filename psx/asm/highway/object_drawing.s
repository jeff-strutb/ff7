# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine highway 800A2ADC DrawChaseObject
# WHAT IT DOES: draws an object if it is in the picture and not too far away.
# HOW: its place and turn are joined with its parent's, unless that is the root, then with the camera's. The
#      model's size decides whether it can be seen; what lies 1000 beyond the picture's reach is left out. A model with
#      textures is drawn polygon by polygon, one without in one go.
# Entry: frame = the frame that is being made, object = the object, order = its place in the drawing order; the last
#        parameter is not used. Exit: the polygons are in the frame's main order.
.section .text.DrawChaseObject, "ax", @progbits
.globl DrawChaseObject
DrawChaseObject:
    addiu $sp, $sp, -0x40
    sw $s2, 0x30($sp)
    addu $s2, $a1, $zero
    lui $a1, %hi(chase_work_matrix)
    lw $a1, %lo(chase_work_matrix)($a1)
    sw $ra, 0x3C($sp)
    sw $s4, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    lhu $v0, 0x4($s2)
    nop
    sh $v0, 0x0($a1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x2($a1)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x4($a1)
    lhu $v0, 0xA($s2)
    nop
    sh $v0, 0x6($a1)
    lhu $v0, 0xC($s2)
    nop
    sh $v0, 0x8($a1)
    lhu $v0, 0xE($s2)
    nop
    sh $v0, 0xA($a1)
    lhu $v0, 0x10($s2)
    nop
    sh $v0, 0xC($a1)
    lhu $v0, 0x12($s2)
    nop
    sh $v0, 0xE($a1)
    lhu $v0, 0x14($s2)
    nop
    sh $v0, 0x10($a1)
    lw $v0, 0x18($s2)
    nop
    sw $v0, 0x14($a1)
    lw $v0, 0x1C($s2)
    addu $s4, $a0, $zero
    sw $v0, 0x18($a1)
    lw $v0, 0x20($s2)
    nop
    sw $v0, 0x1C($a1)
    lw $a0, 0x24($s2)
    lui $v0, %hi(chase_root_object)
    addiu $v0, $v0, %lo(chase_root_object)
    beq $a0, $v0, .L800A2BB4
     addu $s3, $a2, $zero
    addiu $a0, $a0, 0x4
    jal CompMatrix
     addu $a2, $a1, $zero
.L800A2BB4:
    lui $a0, %hi(chase_work_matrix)
    lw $a0, %lo(chase_work_matrix)($a0)
    lui $v1, %hi(chase_camera_pos)
    lw $v1, %lo(chase_camera_pos)($v1)
    lw $v0, 0x14($a0)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x14($a0)
    lw $v0, 0x18($a0)
    lui $v1, %hi(D_800B41CC)
    lw $v1, %lo(D_800B41CC)($v1)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x18($a0)
    lw $v0, 0x1C($a0)
    lui $v1, %hi(D_800B41D0)
    lw $v1, %lo(D_800B41D0)($v1)
    lui $a3, %hi(chase_camera)
    lw $a3, %lo(chase_camera)($a3)
    subu $v0, $v0, $v1
    sw $v0, 0x1C($a0)
    addu $t4, $a3, $zero
    lw $t5, 0x0($t4)
    lw $t6, 0x4($t4)
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE0800         # ctc2 $t6, $1
    lw $t5, 0x8($t4)
    lw $t6, 0xC($t4)
    lw $t7, 0x10($t4)
    .word 0x48CD1000         # ctc2 $t5, $2
    .word 0x48CE1800         # ctc2 $t6, $3
    .word 0x48CF2000         # ctc2 $t7, $4
    lui $a3, %hi(chase_work_matrix)
    lw $a3, %lo(chase_work_matrix)($a3)
    nop
    addu $t4, $a3, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    lui $a3, %hi(chase_work_matrix)
    lw $a3, %lo(chase_work_matrix)($a3)
    nop
    addu $t4, $a3, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    lui $v0, %hi(chase_work_matrix)
    lw $v0, %lo(chase_work_matrix)($v0)
    nop
    addiu $v0, $v0, 0x2
    addu $t4, $v0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    lui $v0, %hi(chase_work_matrix)
    lw $v0, %lo(chase_work_matrix)($v0)
    nop
    addiu $v0, $v0, 0x2
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    lui $v0, %hi(chase_work_matrix)
    lw $v0, %lo(chase_work_matrix)($v0)
    nop
    addiu $v0, $v0, 0x4
    addu $t4, $v0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    lui $v0, %hi(chase_work_matrix)
    lw $v0, %lo(chase_work_matrix)($v0)
    nop
    addiu $v0, $v0, 0x4
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    lui $a3, %hi(chase_camera)
    lw $a3, %lo(chase_camera)($a3)
    nop
    addu $t4, $a3, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    lui $v0, %hi(chase_work_matrix)
    lw $v0, %lo(chase_work_matrix)($v0)
    nop
    addiu $v0, $v0, 0x14
    addu $t4, $v0, $zero
    lhu $t6, 0x4($t4)
    lhu $t5, 0x0($t4)
    sll $t6, $t6, 16
    or $t5, $t5, $t6
    mtc2 $t5, $0
    lwc2 $1, 0x8($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    lui $v0, %hi(chase_work_matrix)
    lw $v0, %lo(chase_work_matrix)($v0)
    nop
    addiu $v0, $v0, 0x14
    addu $t4, $v0, $zero
    swc2 $9, 0x0($t4)
    swc2 $10, 0x4($t4)
    swc2 $11, 0x8($t4)
    lui $a3, %hi(chase_work_matrix)
    lw $a3, %lo(chase_work_matrix)($a3)
    nop
    addu $t4, $a3, $zero
    lw $t5, 0x0($t4)
    lw $t6, 0x4($t4)
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE0800         # ctc2 $t6, $1
    lw $t5, 0x8($t4)
    lw $t6, 0xC($t4)
    lw $t7, 0x10($t4)
    .word 0x48CD1000         # ctc2 $t5, $2
    .word 0x48CE1800         # ctc2 $t6, $3
    .word 0x48CF2000         # ctc2 $t7, $4
    lui $a3, %hi(chase_work_matrix)
    lw $a3, %lo(chase_work_matrix)($a3)
    nop
    addu $t4, $a3, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    lw $v0, 0x0($s2)
    lui $a0, %hi(chase_work_matrix)
    lw $a0, %lo(chase_work_matrix)($a0)
    lh $a1, 0x1C($v0)
    jal IsNearChaseView
     addiu $a0, $a0, 0x14
    addu $a0, $v0, $zero
    lui $v1, %hi(chase_work_matrix)
    lw $v1, %lo(chase_work_matrix)($v1)
    lui $v0, %hi(chase_view_reach)
    lw $v0, %lo(chase_view_reach)($v0)
    lw $v1, 0x1C($v1)
    addiu $v0, $v0, 0x3E8
    slt $v1, $v1, $v0
    bne $v1, $zero, .L800A2E7C
     andi $a0, $a0, 0x1
    addu $a0, $zero, $zero
.L800A2E7C:
    beq $a0, $zero, .L800A2F28
     nop
    lw $a0, 0x0($s2)
    nop
    lh $v0, 0x6($a0)
    nop
    beq $v0, $zero, .L800A2EEC
     nop
    lw $s1, 0x10($a0)
    lw $a1, 0x5098($s4)
    blez $v0, .L800A2EE4
     addu $s0, $zero, $zero
    sll $v0, $s3, 16
    sra $v0, $v0, 14
    addiu $s3, $v0, 0x98
.L800A2EB8:
    addu $a0, $s1, $zero
    jal DrawChaseTexturedMesh
     addu $a2, $s4, $s3
    addu $a1, $v0, $zero
    lw $v0, 0x0($s2)
    nop
    lh $v0, 0x6($v0)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800A2EB8
     addiu $s1, $s1, 0x28
.L800A2EE4:
    j .L800A2F28
     sw $a1, 0x5098($s4)
.L800A2EEC:
    lw $v0, 0xC($a0)
    nop
    sw $v0, 0x10($sp)
    sll $v0, $s3, 16
    sra $v0, $v0, 14
    addiu $v0, $v0, 0x98
    lw $v1, 0x5090($s4)
    addu $v0, $s4, $v0
    sw $v0, 0x18($sp)
    sw $v1, 0x14($sp)
    lw $v0, 0x0($s2)
    addiu $a0, $sp, 0x10
    jal DrawChasePlainMeshes
     sw $v0, 0x1C($sp)
    sw $v0, 0x5090($s4)
.L800A2F28:
    lw $ra, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine highway 800A2F4C DrawChaseTown
# WHAT IT DOES: draws a far thing with textures, like the town, that keeps its distance from the camera.
# HOW: only the camera's turn counts; the model stands around the camera at a given height. All its polygons go
#      into the far order, behind everything else.
# Entry: frame = the frame that is being made, object = the thing, height = its height. Exit: the frame's far order.
.section .text.DrawChaseTown, "ax", @progbits
.globl DrawChaseTown
DrawChaseTown:
    addiu $sp, $sp, -0x30
    sw $s2, 0x20($sp)
    addu $s2, $a0, $zero
    sw $s3, 0x24($sp)
    addu $s3, $a1, $zero
    sll $a2, $a2, 16
    lui $v0, %hi(chase_work_matrix)
    lw $v0, %lo(chase_work_matrix)($v0)
    lui $v1, %hi(chase_camera_way)
    lbu $v1, %lo(chase_camera_way)($v1)
    sra $a2, $a2, 16
    sw $ra, 0x28($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sw $zero, 0x14($v0)
    sw $a2, 0x18($v0)
    bne $v1, $zero, .L800A2FD8
     sw $zero, 0x1C($v0)
    lui $v0, %hi(chase_camera)
    lw $v0, %lo(chase_camera)($v0)
    nop
    addiu $v0, $v0, 0x80
    addu $t4, $v0, $zero
    lw $t5, 0x0($t4)
    lw $t6, 0x4($t4)
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE0800         # ctc2 $t6, $1
    lw $t5, 0x8($t4)
    lw $t6, 0xC($t4)
    lw $t7, 0x10($t4)
    .word 0x48CD1000         # ctc2 $t5, $2
    .word 0x48CE1800         # ctc2 $t6, $3
    .word 0x48CF2000         # ctc2 $t7, $4
    j .L800A3010
     nop
.L800A2FD8:
    lui $a3, %hi(chase_camera)
    lw $a3, %lo(chase_camera)($a3)
    nop
    addu $t4, $a3, $zero
    lw $t5, 0x0($t4)
    lw $t6, 0x4($t4)
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE0800         # ctc2 $t6, $1
    lw $t5, 0x8($t4)
    lw $t6, 0xC($t4)
    lw $t7, 0x10($t4)
    .word 0x48CD1000         # ctc2 $t5, $2
    .word 0x48CE1800         # ctc2 $t6, $3
    .word 0x48CF2000         # ctc2 $t7, $4
.L800A3010:
    lui $a3, %hi(chase_work_matrix)
    lw $a3, %lo(chase_work_matrix)($a3)
    nop
    addu $t4, $a3, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    lw $v0, 0x0($s3)
    lw $a1, 0x5098($s2)
    lh $v1, 0x6($v0)
    lw $s1, 0x10($v0)
    blez $v1, .L800A307C
     addu $s0, $zero, $zero
.L800A3050:
    addu $a0, $s1, $zero
    jal DrawChaseFarTexturedMesh
     addiu $a2, $s2, 0x5038
    addu $a1, $v0, $zero
    lw $v0, 0x0($s3)
    nop
    lh $v0, 0x6($v0)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800A3050
     addiu $s1, $s1, 0x28
.L800A307C:
    sw $a1, 0x5098($s2)
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine highway 800A30A0 DrawChaseSky
# WHAT IT DOES: draws a far thing without textures, like the sky, that keeps its distance from the camera.
# HOW: as DrawChaseTown, with all polygons in one go.
# Entry: frame = the frame that is being made, object = the thing, height = its height. Exit: the frame's far order.
.section .text.DrawChaseSky, "ax", @progbits
.globl DrawChaseSky
DrawChaseSky:
    addiu $sp, $sp, -0x28
    sw $s0, 0x20($sp)
    addu $s0, $a0, $zero
    sll $a2, $a2, 16
    lui $v0, %hi(chase_work_matrix)
    lw $v0, %lo(chase_work_matrix)($v0)
    lui $v1, %hi(chase_camera_way)
    lbu $v1, %lo(chase_camera_way)($v1)
    sra $a2, $a2, 16
    sw $ra, 0x24($sp)
    sw $zero, 0x14($v0)
    sw $a2, 0x18($v0)
    bne $v1, $zero, .L800A311C
     sw $zero, 0x1C($v0)
    lui $v0, %hi(chase_camera)
    lw $v0, %lo(chase_camera)($v0)
    nop
    addiu $v0, $v0, 0x80
    addu $t4, $v0, $zero
    lw $t5, 0x0($t4)
    lw $t6, 0x4($t4)
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE0800         # ctc2 $t6, $1
    lw $t5, 0x8($t4)
    lw $t6, 0xC($t4)
    lw $t7, 0x10($t4)
    .word 0x48CD1000         # ctc2 $t5, $2
    .word 0x48CE1800         # ctc2 $t6, $3
    .word 0x48CF2000         # ctc2 $t7, $4
    j .L800A3154
     nop
.L800A311C:
    lui $a3, %hi(chase_camera)
    lw $a3, %lo(chase_camera)($a3)
    nop
    addu $t4, $a3, $zero
    lw $t5, 0x0($t4)
    lw $t6, 0x4($t4)
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE0800         # ctc2 $t6, $1
    lw $t5, 0x8($t4)
    lw $t6, 0xC($t4)
    lw $t7, 0x10($t4)
    .word 0x48CD1000         # ctc2 $t5, $2
    .word 0x48CE1800         # ctc2 $t6, $3
    .word 0x48CF2000         # ctc2 $t7, $4
.L800A3154:
    lui $a3, %hi(chase_work_matrix)
    lw $a3, %lo(chase_work_matrix)($a3)
    nop
    addu $t4, $a3, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    lw $v0, 0x0($a1)
    nop
    lw $v0, 0xC($v0)
    nop
    sw $v0, 0x10($sp)
    lw $v1, 0x5090($s0)
    addiu $v0, $s0, 0x5038
    sw $v0, 0x18($sp)
    sw $v1, 0x14($sp)
    lw $v0, 0x0($a1)
    addiu $a0, $sp, 0x10
    jal DrawChaseFarPlainMeshes
     sw $v0, 0x1C($sp)
    sw $v0, 0x5090($s0)
    lw $ra, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine highway 800A31C8 PlaceChaseObjectInView
# WHAT IT DOES: works out where an object is seen from the camera, without drawing it.
# HOW: joins its place and turn with its parent's and the camera's and leaves the result in the processor's registers.
# Entry: frame is not used, object = the object, out = room for the result. Exit: out, or 0 if the object is out of
#        the picture.
.section .text.PlaceChaseObjectInView, "ax", @progbits
.globl PlaceChaseObjectInView
PlaceChaseObjectInView:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    lhu $v0, 0x4($a1)
    addu $s0, $a2, $zero
    sh $v0, 0x0($s0)
    lhu $v0, 0x6($a1)
    nop
    sh $v0, 0x2($s0)
    lhu $v0, 0x8($a1)
    nop
    sh $v0, 0x4($s0)
    lhu $v0, 0xA($a1)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0xC($a1)
    nop
    sh $v0, 0x8($s0)
    lhu $v0, 0xE($a1)
    nop
    sh $v0, 0xA($s0)
    lhu $v0, 0x10($a1)
    nop
    sh $v0, 0xC($s0)
    lhu $v0, 0x12($a1)
    nop
    sh $v0, 0xE($s0)
    lhu $v0, 0x14($a1)
    nop
    sh $v0, 0x10($s0)
    lw $v0, 0x18($a1)
    nop
    sw $v0, 0x14($s0)
    lw $v0, 0x1C($a1)
    nop
    sw $v0, 0x18($s0)
    lw $v0, 0x20($a1)
    nop
    sw $v0, 0x1C($s0)
    lw $a0, 0x24($a1)
    lui $v0, %hi(chase_root_object)
    addiu $v0, $v0, %lo(chase_root_object)
    beq $a0, $v0, .L800A3280
     addiu $a0, $a0, 0x4
    jal CompMatrix
     addu $a1, $s0, $zero
.L800A3280:
    lw $v0, 0x14($s0)
    lui $v1, %hi(chase_camera_pos)
    lw $v1, %lo(chase_camera_pos)($v1)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x14($s0)
    lw $v0, 0x18($s0)
    lui $v1, %hi(D_800B41CC)
    lw $v1, %lo(D_800B41CC)($v1)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x18($s0)
    lw $v0, 0x1C($s0)
    lui $v1, %hi(D_800B41D0)
    lw $v1, %lo(D_800B41D0)($v1)
    lui $a3, %hi(chase_camera)
    lw $a3, %lo(chase_camera)($a3)
    subu $v0, $v0, $v1
    sw $v0, 0x1C($s0)
    addu $t4, $a3, $zero
    lw $t5, 0x0($t4)
    lw $t6, 0x4($t4)
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE0800         # ctc2 $t6, $1
    lw $t5, 0x8($t4)
    lw $t6, 0xC($t4)
    lw $t7, 0x10($t4)
    .word 0x48CD1000         # ctc2 $t5, $2
    .word 0x48CE1800         # ctc2 $t6, $3
    .word 0x48CF2000         # ctc2 $t7, $4
    addu $t4, $s0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $s0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $s0, 0x2
    addu $t4, $v0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $s0, 0x4
    addu $t4, $v0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    lui $a3, %hi(chase_camera)
    lw $a3, %lo(chase_camera)($a3)
    nop
    addu $t4, $a3, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addiu $a0, $s0, 0x14
    addu $t4, $a0, $zero
    lhu $t6, 0x4($t4)
    lhu $t5, 0x0($t4)
    sll $t6, $t6, 16
    or $t5, $t5, $t6
    mtc2 $t5, $0
    lwc2 $1, 0x8($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addu $t4, $a0, $zero
    swc2 $9, 0x0($t4)
    swc2 $10, 0x4($t4)
    swc2 $11, 0x8($t4)
    addu $t4, $s0, $zero
    lw $t5, 0x0($t4)
    lw $t6, 0x4($t4)
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE0800         # ctc2 $t6, $1
    lw $t5, 0x8($t4)
    lw $t6, 0xC($t4)
    lw $t7, 0x10($t4)
    .word 0x48CD1000         # ctc2 $t5, $2
    .word 0x48CE1800         # ctc2 $t6, $3
    .word 0x48CF2000         # ctc2 $t7, $4
    addu $t4, $s0, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    jal IsInChaseView
     nop
    addu $v1, $v0, $zero
    bne $v1, $zero, .L800A3490
     addu $v0, $s0, $zero
    addu $v0, $zero, $zero
.L800A3490:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
