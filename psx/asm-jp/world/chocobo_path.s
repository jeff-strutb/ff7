# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800B101C ResetChocoboPath
# WHAT IT DOES: Sets the paths of chocobos up: there is none.
# HOW: Clears the ends of the list, the state of the search and the three walkers.
# Entry: nothing. Exit: nothing.
.section .text.ResetChocoboPath, "ax", @progbits
.globl ResetChocoboPath
ResetChocoboPath:
    lui $at, %hi(chocobo_path_end)
    sw $zero, %lo(chocobo_path_end)($at)
    lui $at, %hi(chocobo_path_last)
    sw $zero, %lo(chocobo_path_last)($at)
    lui $at, %hi(chocobo_path_crossing)
    sw $zero, %lo(chocobo_path_crossing)($at)
    lui $at, %hi(chocobo_path_meshes_end)
    sw $zero, %lo(chocobo_path_meshes_end)($at)
    lui $at, %hi(world_path_triangle)
    sw $zero, %lo(world_path_triangle)($at)
    lui $at, %hi(chocobo_walk_way)
    sw $zero, %lo(chocobo_walk_way)($at)
    lui $at, %hi(chocobo_path_state)
    sw $zero, %lo(chocobo_path_state)($at)
    lui $at, %hi(D_8010CA98)
    sw $zero, %lo(D_8010CA98)($at)
    lui $at, %hi(D_8010CA94)
    sw $zero, %lo(D_8010CA94)($at)
    lui $at, %hi(chocobo_walk_steps)
    sw $zero, %lo(chocobo_walk_steps)($at)
    lui $at, %hi(chocobo_walk_follow)
    sw $zero, %lo(chocobo_walk_follow)($at)
    jr $ra
     nop

# @routine world 800B107C ClearPathMarks
# WHAT IT DOES: Gets a mesh ready for the search when it is new to it.
# HOW: Looks for it in the list of meshes. A new one is added, error 71 after twenty, and the marks of older paths
#      are taken off its triangles.
# Entry: the mesh. Exit: nothing.
.section .text.ClearPathMarks, "ax", @progbits
.globl ClearPathMarks
ClearPathMarks:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $s0, $zero, .L800B1180
     sw $ra, 0x14($sp)
    lui $a0, %hi(chocobo_path_meshes_end)
    lw $a0, %lo(chocobo_path_meshes_end)($a0)
    lui $v1, %hi(chocobo_path_meshes)
    addiu $v1, $v1, %lo(chocobo_path_meshes)
    sltu $v0, $v1, $a0
    beq $v0, $zero, .L800B10E4
     nop
.L800B10AC:
    lw $v0, 0x0($v1)
    nop
    beq $v0, $s0, .L800B10CC
     nop
    addiu $v1, $v1, 0x4
    sltu $v0, $v1, $a0
    bne $v0, $zero, .L800B10AC
     nop
.L800B10CC:
    lui $v0, %hi(chocobo_path_meshes_end)
    lw $v0, %lo(chocobo_path_meshes_end)($v0)
    nop
    sltu $v0, $v1, $v0
    bne $v0, $zero, .L800B1180
     nop
.L800B10E4:
    lui $v0, %hi(chocobo_path_meshes_end)
    lw $v0, %lo(chocobo_path_meshes_end)($v0)
    lui $v1, %hi(chocobo_path_meshes_end)
    addiu $v1, $v1, %lo(chocobo_path_meshes_end)
    sltu $v0, $v0, $v1
    bne $v0, $zero, .L800B1108
     nop
    jal ReportWorldError
     ori $a0, $zero, 0x47
.L800B1108:
    lui $v1, %hi(chocobo_path_meshes_end)
    lw $v1, %lo(chocobo_path_meshes_end)($v1)
    nop
    addiu $v0, $v1, 0x4
    lui $at, %hi(chocobo_path_meshes_end)
    sw $v0, %lo(chocobo_path_meshes_end)($at)
    sw $s0, 0x0($v1)
    lh $v1, 0x14($s0)
    lw $a1, 0x4($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sltu $v0, $a1, $v0
    beq $v0, $zero, .L800B1180
     addiu $a0, $a1, 0xB
.L800B1148:
    lbu $v0, 0x0($a0)
    addiu $a1, $a1, 0xC
    andi $v0, $v0, 0xBF
    sb $v0, 0x0($a0)
    lh $v1, 0x14($s0)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lw $v1, 0x4($s0)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sltu $v0, $a1, $v0
    bne $v0, $zero, .L800B1148
     addiu $a0, $a0, 0xC
.L800B1180:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B1194 CrossPathEdge
# WHAT IT DOES: Takes the path over an edge of its last triangle.
# HOW: Looks for another triangle of the mesh with the same two corners. A chocobo must be able to walk there, and
#      the path must not have been there. When there is none and the edge lies on the rim of the mesh, the search
#      has to go on in the next mesh: its place and the point where the edge is crossed are kept for ExtendChocoboPath.
# Entry: the numbers of the two corners. Exit: 0 one triangle further, 1 no way, 2 on to the next mesh, 3 the path
#        is full, with 40 triangles.
.section .text.CrossPathEdge, "ax", @progbits
.globl CrossPathEdge
CrossPathEdge:
    addu $t3, $a0, $zero
    lui $t0, %hi(chocobo_path_last)
    lw $t0, %lo(chocobo_path_last)($t0)
    addu $t4, $a1, $zero
    lw $v0, 0x0($t0)
    nop
    lh $v1, 0x14($v0)
    lw $a2, 0x4($v0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    sltu $v0, $a2, $v0
    beq $v0, $zero, .L800B12DC
     addu $t2, $zero, $zero
    andi $t1, $t3, 0xFF
    andi $a3, $t4, 0xFF
    addiu $a1, $a2, 0x2
.L800B11DC:
    lw $v0, 0x4($t0)
    nop
    beq $a2, $v0, .L800B1298
     nop
    lbu $v1, 0x0($a2)
    nop
    bne $t1, $v1, .L800B120C
     nop
    lbu $v0, -0x1($a1)
    nop
    beq $a3, $v0, .L800B1224
     nop
.L800B120C:
    lbu $v0, -0x1($a1)
    nop
    bne $t1, $v0, .L800B123C
     nop
    bne $a3, $v1, .L800B122C
     nop
.L800B1224:
    j .L800B1298
     ori $t2, $zero, 0x1
.L800B122C:
    lbu $v0, 0x0($a1)
    nop
    beq $a3, $v0, .L800B125C
     nop
.L800B123C:
    lbu $v0, 0x0($a1)
    nop
    bne $t1, $v0, .L800B1274
     nop
    lbu $v0, -0x1($a1)
    nop
    bne $a3, $v0, .L800B1264
     nop
.L800B125C:
    j .L800B1298
     ori $t2, $zero, 0x2
.L800B1264:
    lbu $v0, 0x0($a2)
    nop
    beq $a3, $v0, .L800B1294
     nop
.L800B1274:
    lbu $v0, 0x0($a2)
    nop
    bne $t1, $v0, .L800B1298
     nop
    lbu $v0, 0x0($a1)
    nop
    bne $a3, $v0, .L800B1298
     nop
.L800B1294:
    ori $t2, $zero, 0x4
.L800B1298:
    lui $t0, %hi(chocobo_path_last)
    lw $t0, %lo(chocobo_path_last)($t0)
    nop
    lw $a0, 0x0($t0)
    nop
    lh $v1, 0x14($a0)
    addiu $a2, $a2, 0xC
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lw $v1, 0x4($a0)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sltu $v0, $a2, $v0
    beq $v0, $zero, .L800B12DC
     addiu $a1, $a1, 0xC
    beq $t2, $zero, .L800B11DC
     nop
.L800B12DC:
    beq $t2, $zero, .L800B1364
     addiu $a2, $a2, -0xC
    lbu $a1, 0xB($a2)
    nop
    andi $v0, $a1, 0x40
    bne $v0, $zero, .L800B160C
     ori $v0, $zero, 0xE0
    lbu $a0, 0x3($a2)
    nop
    andi $v1, $a0, 0xE0
    beq $v1, $v0, .L800B160C
     lui $v0, 0x321B
    ori $v0, $v0, 0x6F83
    andi $v1, $a0, 0x1F
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800B160C
     ori $v0, $a1, 0x40
    sb $v0, 0xB($a2)
    lui $a0, %hi(chocobo_path_last)
    lw $a0, %lo(chocobo_path_last)($a0)
    lui $v1, %hi(chocobo_path_last)
    addiu $v1, $v1, %lo(chocobo_path_last)
    addiu $v0, $a0, 0xC
    lui $at, %hi(chocobo_path_last)
    sw $v0, %lo(chocobo_path_last)($at)
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800B1614
     addu $a1, $zero, $zero
    lw $v0, 0x0($a0)
    sw $a2, 0x10($a0)
    sb $t2, 0x14($a0)
    j .L800B1618
     sw $v0, 0xC($a0)
.L800B1364:
    lui $a2, %hi(chocobo_path_last)
    lw $a2, %lo(chocobo_path_last)($a2)
    lui $v0, %hi(D_8010C9E0)
    addiu $v0, $v0, %lo(D_8010C9E0)
    sltu $v0, $a2, $v0
    beq $v0, $zero, .L800B1614
     andi $v1, $t3, 0xFF
    sll $v1, $v1, 3
    lw $a1, 0x0($a2)
    andi $v0, $t4, 0xFF
    lw $a0, 0x8($a1)
    sll $v0, $v0, 3
    addu $v1, $v1, $a0
    addu $v0, $v0, $a0
    lhu $t0, 0x0($v1)
    lhu $a3, 0x4($v1)
    lhu $t1, 0x0($v0)
    lhu $v1, 0x4($v0)
    lw $v0, 0x0($a2)
    lhu $a0, 0x10($a1)
    lhu $v0, 0x12($v0)
    lui $at, %hi(chocobo_path_next_column)
    sh $a0, %lo(chocobo_path_next_column)($at)
    lui $at, %hi(D_8010CA56)
    sh $zero, %lo(D_8010CA56)($at)
    lui $at, %hi(chocobo_path_next_row)
    sh $v0, %lo(chocobo_path_next_row)($at)
    sll $v0, $t0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L800B1454
     ori $a1, $zero, 0x2
    sll $v0, $t1, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L800B1454
     addiu $v0, $a0, -0x1
    lui $at, %hi(chocobo_path_next_column)
    sh $v0, %lo(chocobo_path_next_column)($at)
    sll $v0, $v0, 16
    bgez $v0, .L800B1418
     sll $v1, $v1, 16
    ori $v0, $zero, 0x23
    lui $at, %hi(chocobo_path_next_column)
    sh $v0, %lo(chocobo_path_next_column)($at)
.L800B1418:
    ori $v0, $zero, 0x1FF6
    lui $at, %hi(chocobo_path_entry)
    sh $v0, %lo(chocobo_path_entry)($at)
    sll $v0, $a3, 16
    sra $v0, $v0, 16
    sra $v1, $v1, 16
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    lui $at, %hi(D_8010CA58)
    sh $v0, %lo(D_8010CA58)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(chocobo_path_crossing)
    sw $v0, %lo(chocobo_path_crossing)($at)
    j .L800B1618
     nop
.L800B1454:
    sll $v0, $a3, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L800B14E4
     sll $v0, $v1, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L800B14E8
     sll $v0, $t0, 16
    lui $v0, %hi(chocobo_path_next_row)
    lhu $v0, %lo(chocobo_path_next_row)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(chocobo_path_next_row)
    sh $v0, %lo(chocobo_path_next_row)($at)
    sll $v0, $v0, 16
    bgez $v0, .L800B14A8
     sll $v1, $t1, 16
    ori $v0, $zero, 0x1B
    lui $at, %hi(chocobo_path_next_row)
    sh $v0, %lo(chocobo_path_next_row)($at)
.L800B14A8:
    sll $v0, $t0, 16
    sra $v0, $v0, 16
    sra $v1, $v1, 16
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    lui $at, %hi(chocobo_path_entry)
    sh $v0, %lo(chocobo_path_entry)($at)
    ori $v0, $zero, 0x1FF6
    lui $at, %hi(D_8010CA58)
    sh $v0, %lo(D_8010CA58)($at)
    ori $v0, $zero, 0x2
    lui $at, %hi(chocobo_path_crossing)
    sw $v0, %lo(chocobo_path_crossing)($at)
    j .L800B1618
     nop
.L800B14E4:
    sll $v0, $t0, 16
.L800B14E8:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1FF7
    bne $v0, $zero, .L800B157C
     sll $v0, $a3, 16
    sll $v0, $t1, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1FF7
    bne $v0, $zero, .L800B157C
     sll $v0, $a3, 16
    lui $v0, %hi(chocobo_path_next_column)
    lhu $v0, %lo(chocobo_path_next_column)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(chocobo_path_next_column)
    sh $v0, %lo(chocobo_path_next_column)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x24
    bne $v0, $zero, .L800B1540
     sll $v1, $v1, 16
    lui $at, %hi(chocobo_path_next_column)
    sh $zero, %lo(chocobo_path_next_column)($at)
.L800B1540:
    ori $v0, $zero, 0xA
    lui $at, %hi(chocobo_path_entry)
    sh $v0, %lo(chocobo_path_entry)($at)
    sll $v0, $a3, 16
    sra $v0, $v0, 16
    sra $v1, $v1, 16
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    lui $at, %hi(D_8010CA58)
    sh $v0, %lo(D_8010CA58)($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(chocobo_path_crossing)
    sw $v0, %lo(chocobo_path_crossing)($at)
    j .L800B1618
     nop
.L800B157C:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1FF7
    bne $v0, $zero, .L800B160C
     sll $v0, $v1, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1FF7
    bne $v0, $zero, .L800B160C
     nop
    lui $v0, %hi(chocobo_path_next_row)
    lhu $v0, %lo(chocobo_path_next_row)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(chocobo_path_next_row)
    sh $v0, %lo(chocobo_path_next_row)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1C
    bne $v0, $zero, .L800B15D0
     sll $v1, $t1, 16
    lui $at, %hi(chocobo_path_next_row)
    sh $zero, %lo(chocobo_path_next_row)($at)
.L800B15D0:
    sll $v0, $t0, 16
    sra $v0, $v0, 16
    sra $v1, $v1, 16
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    lui $at, %hi(chocobo_path_entry)
    sh $v0, %lo(chocobo_path_entry)($at)
    ori $v0, $zero, 0xA
    lui $at, %hi(D_8010CA58)
    sh $v0, %lo(D_8010CA58)($at)
    ori $v0, $zero, 0x4
    lui $at, %hi(chocobo_path_crossing)
    sw $v0, %lo(chocobo_path_crossing)($at)
    j .L800B1618
     nop
.L800B160C:
    j .L800B1618
     ori $a1, $zero, 0x1
.L800B1614:
    ori $a1, $zero, 0x3
.L800B1618:
    jr $ra
     addu $v0, $a1, $zero

# @routine world 800B1620 IsFirstEdgeBetter
# WHAT IT DOES: Says which of two edges of the last triangle the path should cross.
# HOW: Near the farm it is the edge with its middle nearer to the farm's gate, else the one farther from the player.
#      Distances are those along x and z added.
# Entry: three corners; the edges are the first to the second and the second to the third. Exit: 1 for the first edge,
#        0 for the other.
.section .text.IsFirstEdgeBetter, "ax", @progbits
.globl IsFirstEdgeBetter
IsFirstEdgeBetter:
    addiu $sp, $sp, -0x38
    sw $s3, 0x2C($sp)
    addu $s3, $a0, $zero
    lui $a0, %hi(chocobo_path_last)
    lw $a0, %lo(chocobo_path_last)($a0)
    sw $s1, 0x24($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x28($sp)
    sw $ra, 0x30($sp)
    sw $s0, 0x20($sp)
    lw $v0, 0x0($a0)
    lui $v1, %hi(chocobo_path_by_farm)
    lw $v1, %lo(chocobo_path_by_farm)($v1)
    lw $s0, 0x8($v0)
    beq $v1, $zero, .L800B1798
     addu $s2, $a2, $zero
    lui $a1, 0x3
    ori $a1, $a1, 0xA681
    lui $t2, 0x2
    ori $t2, $t2, 0x195F
    andi $v0, $s1, 0xFF
    sll $v0, $v0, 3
    addu $t1, $v0, $s0
    andi $v0, $s2, 0xFF
    sll $v0, $v0, 3
    addu $v0, $v0, $s0
    sw $a1, 0x10($sp)
    sw $t2, 0x18($sp)
    lh $a2, 0x0($t1)
    lh $v0, 0x0($v0)
    lw $t0, 0x0($a0)
    addu $v0, $a2, $v0
    sra $v0, $v0, 1
    lh $v1, 0x10($t0)
    subu $v0, $a1, $v0
    sll $v1, $v1, 13
    subu $a3, $v0, $v1
    bgtz $a3, .L800B16C0
     nop
    subu $a3, $v1, $v0
.L800B16C0:
    andi $v0, $s3, 0xFF
    sll $v0, $v0, 3
    addu $a0, $v0, $s0
    lh $v0, 0x0($a0)
    nop
    addu $v0, $v0, $a2
    sra $v0, $v0, 1
    subu $v0, $a1, $v0
    subu $a1, $v0, $v1
    bgtz $a1, .L800B16F0
     nop
    subu $a1, $v1, $v0
.L800B16F0:
    lh $v0, 0x4($a0)
    lh $v1, 0x4($t1)
    nop
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    lh $v1, 0x12($t0)
    subu $a2, $t2, $v0
    sll $v0, $v1, 13
    subu $a0, $a2, $v0
    blez $a0, .L800B1724
     subu $v0, $v0, $a2
    j .L800B1728
     addu $a1, $a1, $a0
.L800B1724:
    addu $a1, $a1, $v0
.L800B1728:
    andi $v1, $s1, 0xFF
    sll $v1, $v1, 3
    addu $v1, $v1, $s0
    andi $v0, $s2, 0xFF
    sll $v0, $v0, 3
    addu $v0, $v0, $s0
    lh $v1, 0x4($v1)
    lh $v0, 0x4($v0)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(chocobo_path_last)
    lw $v0, %lo(chocobo_path_last)($v0)
    lw $a0, 0x18($sp)
    lw $v0, 0x0($v0)
    sra $v1, $v1, 1
    lh $v0, 0x12($v0)
    subu $a0, $a0, $v1
    sll $v0, $v0, 13
    subu $v1, $a0, $v0
    blez $v1, .L800B1788
     nop
    addu $v0, $a3, $v1
    j .L800B18BC
     slt $v0, $a1, $v0
.L800B1788:
    subu $v0, $v0, $a0
    addu $v0, $a3, $v0
    j .L800B18BC
     slt $v0, $a1, $v0
.L800B1798:
    jal GetPlayerEntityPosition
     addiu $a0, $sp, 0x10
    andi $v0, $s1, 0xFF
    sll $v0, $v0, 3
    addu $t1, $v0, $s0
    andi $v0, $s2, 0xFF
    sll $v0, $v0, 3
    addu $v0, $v0, $s0
    lh $a2, 0x0($t1)
    lh $v0, 0x0($v0)
    lui $v1, %hi(chocobo_path_last)
    lw $v1, %lo(chocobo_path_last)($v1)
    lw $a1, 0x10($sp)
    addu $v0, $a2, $v0
    lw $t0, 0x0($v1)
    sra $v0, $v0, 1
    lh $v1, 0x10($t0)
    subu $v0, $a1, $v0
    sll $v1, $v1, 13
    subu $a3, $v0, $v1
    bgtz $a3, .L800B17F4
     nop
    subu $a3, $v1, $v0
.L800B17F4:
    andi $v0, $s3, 0xFF
    sll $v0, $v0, 3
    addu $a0, $v0, $s0
    lh $v0, 0x0($a0)
    nop
    addu $v0, $v0, $a2
    sra $v0, $v0, 1
    subu $v0, $a1, $v0
    subu $a2, $v0, $v1
    bgtz $a2, .L800B1824
     nop
    subu $a2, $v1, $v0
.L800B1824:
    lh $v0, 0x4($a0)
    lh $v1, 0x4($t1)
    lh $a0, 0x12($t0)
    addu $v0, $v0, $v1
    lw $v1, 0x18($sp)
    sra $v0, $v0, 1
    subu $v1, $v1, $v0
    sll $v0, $a0, 13
    subu $a1, $v1, $v0
    bgtz $a1, .L800B1858
     addu $a1, $a2, $a1
    subu $v0, $v0, $v1
    addu $a1, $a2, $v0
.L800B1858:
    andi $v1, $s1, 0xFF
    sll $v1, $v1, 3
    addu $v1, $v1, $s0
    andi $v0, $s2, 0xFF
    sll $v0, $v0, 3
    addu $v0, $v0, $s0
    lh $v1, 0x4($v1)
    lh $v0, 0x4($v0)
    nop
    addu $v1, $v1, $v0
    lui $v0, %hi(chocobo_path_last)
    lw $v0, %lo(chocobo_path_last)($v0)
    lw $a0, 0x18($sp)
    lw $v0, 0x0($v0)
    sra $v1, $v1, 1
    lh $v0, 0x12($v0)
    subu $a0, $a0, $v1
    sll $v0, $v0, 13
    subu $v1, $a0, $v0
    blez $v1, .L800B18B4
     subu $v0, $v0, $a0
    j .L800B18B8
     addu $v0, $a3, $v1
.L800B18B4:
    addu $v0, $a3, $v0
.L800B18B8:
    slt $v0, $v0, $a1
.L800B18BC:
    lw $ra, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine world 800B18DC SearchChocoboPath
# WHAT IT DOES: One step of the search for the path.
# HOW: The first triangle chooses its edge by the direction. Every other one was come into over one edge and tries the
#      better of the other two, then the last; when all three have been tried the path goes back by one triangle.
#      It ends when it is full, when it has come back before its start, when it leaves the meshes that are in memory, or
#      when it comes to its last triangle again.
# Entry: nothing. Exit: at the end chocobo_path_state is 2 with a path and 3 without; chocobo_path_end is its last triangle.
.section .text.SearchChocoboPath, "ax", @progbits
.globl SearchChocoboPath
SearchChocoboPath:
    lui $v1, %hi(chocobo_path_last)
    lw $v1, %lo(chocobo_path_last)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    ori $s1, $zero, 0x1
    sw $ra, 0x18($sp)
    beq $v1, $zero, .L800B1B70
     sw $s0, 0x10($sp)
    lui $v0, %hi(chocobo_path_crossing)
    lw $v0, %lo(chocobo_path_crossing)($v0)
    nop
    bne $v0, $zero, .L800B1B78
     nop
    lui $v0, %hi(world_path_triangle)
    lw $v0, %lo(world_path_triangle)($v0)
    nop
    beq $v0, $zero, .L800B1938
     nop
    lui $v0, %hi(chocobo_path_by_farm)
    lw $v0, %lo(chocobo_path_by_farm)($v0)
    nop
    beq $v0, $zero, .L800B1B70
     nop
.L800B1938:
    lw $s0, 0x4($v1)
    nop
    lui $at, %hi(world_path_triangle)
    sw $s0, %lo(world_path_triangle)($at)
    lbu $v0, 0x8($v1)
    nop
    andi $v1, $v0, 0x7
    sltiu $v0, $v1, 0x8
    beq $v0, $zero, .L800B1BD8
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0748)
    addiu $at, $at, %lo(D_800A0748)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800B197C:
    lui $a0, %hi(chocobo_path_last)
    lw $a0, %lo(chocobo_path_last)($a0)
    jal GetBestPathEdge
     nop
    lui $v1, %hi(chocobo_path_last)
    lw $v1, %lo(chocobo_path_last)($v1)
    addu $a1, $v0, $zero
    lbu $a0, 0x8($v1)
    ori $v0, $zero, 0x2
    or $a0, $a0, $a1
    beq $a1, $v0, .L800B19DC
     sb $a0, 0x8($v1)
    slti $v0, $a1, 0x3
    beq $v0, $zero, .L800B19C8
     ori $v0, $zero, 0x1
    beq $a1, $v0, .L800B1B40
     addiu $v0, $s1, -0x3
    j .L800B1BDC
     nop
.L800B19C8:
    ori $v0, $zero, 0x4
    beq $a1, $v0, .L800B19EC
     addiu $v0, $s1, -0x3
    j .L800B1BDC
     nop
.L800B19DC:
    lbu $a0, 0x1($s0)
    lbu $a1, 0x2($s0)
    j .L800B1B48
     nop
.L800B19EC:
    lbu $a0, 0x2($s0)
    lbu $a1, 0x0($s0)
    j .L800B1B48
     nop
.L800B19FC:
    lui $v1, %hi(chocobo_path_last)
    lw $v1, %lo(chocobo_path_last)($v1)
    j .L800B1B3C
     ori $v0, $zero, 0x7
.L800B1A0C:
    lui $v1, %hi(chocobo_path_last)
    lw $v1, %lo(chocobo_path_last)($v1)
    ori $v0, $zero, 0x7
    sb $v0, 0x8($v1)
    lbu $a0, 0x1($s0)
    lbu $a1, 0x2($s0)
    j .L800B1B48
     nop
.L800B1A2C:
    lui $v1, %hi(chocobo_path_last)
    lw $v1, %lo(chocobo_path_last)($v1)
    ori $v0, $zero, 0x7
    sb $v0, 0x8($v1)
    lbu $a0, 0x2($s0)
    lbu $a1, 0x0($s0)
    j .L800B1B48
     nop
.L800B1A4C:
    lbu $a0, 0x0($s0)
    lbu $a1, 0x1($s0)
    lbu $a2, 0x2($s0)
    jal IsFirstEdgeBetter
     nop
    beq $v0, $zero, .L800B1A78
     ori $v0, $zero, 0x5
    lui $v1, %hi(chocobo_path_last)
    lw $v1, %lo(chocobo_path_last)($v1)
    j .L800B1B40
     sb $v0, 0x8($v1)
.L800B1A78:
    lui $v1, %hi(chocobo_path_last)
    lw $v1, %lo(chocobo_path_last)($v1)
    ori $v0, $zero, 0x6
    sb $v0, 0x8($v1)
    lbu $a0, 0x1($s0)
    lbu $a1, 0x2($s0)
    j .L800B1B48
     nop
.L800B1A98:
    lbu $a0, 0x1($s0)
    lbu $a1, 0x2($s0)
    lbu $a2, 0x0($s0)
    jal IsFirstEdgeBetter
     nop
    beq $v0, $zero, .L800B1AD4
     ori $v0, $zero, 0x3
    lui $v1, %hi(chocobo_path_last)
    lw $v1, %lo(chocobo_path_last)($v1)
    nop
    sb $v0, 0x8($v1)
    lbu $a0, 0x1($s0)
    lbu $a1, 0x2($s0)
    j .L800B1B48
     nop
.L800B1AD4:
    lui $v1, %hi(chocobo_path_last)
    lw $v1, %lo(chocobo_path_last)($v1)
    ori $v0, $zero, 0x5
    sb $v0, 0x8($v1)
    lbu $a0, 0x2($s0)
    lbu $a1, 0x0($s0)
    j .L800B1B48
     nop
.L800B1AF4:
    lbu $a0, 0x2($s0)
    lbu $a1, 0x0($s0)
    lbu $a2, 0x1($s0)
    jal IsFirstEdgeBetter
     nop
    beq $v0, $zero, .L800B1B30
     ori $v0, $zero, 0x6
    lui $v1, %hi(chocobo_path_last)
    lw $v1, %lo(chocobo_path_last)($v1)
    nop
    sb $v0, 0x8($v1)
    lbu $a0, 0x2($s0)
    lbu $a1, 0x0($s0)
    j .L800B1B48
     nop
.L800B1B30:
    lui $v1, %hi(chocobo_path_last)
    lw $v1, %lo(chocobo_path_last)($v1)
    ori $v0, $zero, 0x3
.L800B1B3C:
    sb $v0, 0x8($v1)
.L800B1B40:
    lbu $a0, 0x0($s0)
    lbu $a1, 0x1($s0)
.L800B1B48:
    jal CrossPathEdge
     nop
    j .L800B1BD8
     addu $s1, $v0, $zero
.L800B1B58:
    lui $v0, %hi(chocobo_path_last)
    lw $v0, %lo(chocobo_path_last)($v0)
    lui $v1, %hi(chocobo_path)
    addiu $v1, $v1, %lo(chocobo_path)
    j .L800B1BA0
     addiu $v0, $v0, -0xC
.L800B1B70:
    lui $v0, %hi(chocobo_path_crossing)
    lw $v0, %lo(chocobo_path_crossing)($v0)
.L800B1B78:
    nop
    bgez $v0, .L800B1BBC
     nop
    lui $v0, %hi(chocobo_path_last)
    lw $v0, %lo(chocobo_path_last)($v0)
    lui $v1, %hi(chocobo_path)
    addiu $v1, $v1, %lo(chocobo_path)
    lui $at, %hi(chocobo_path_crossing)
    sw $zero, %lo(chocobo_path_crossing)($at)
    addiu $v0, $v0, -0xC
.L800B1BA0:
    lui $at, %hi(chocobo_path_last)
    sw $v0, %lo(chocobo_path_last)($at)
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800B1BDC
     addiu $v0, $s1, -0x3
    j .L800B1BD8
     ori $s1, $zero, 0x4
.L800B1BBC:
    lui $v0, %hi(chocobo_path_last)
    lw $v0, %lo(chocobo_path_last)($v0)
    lui $at, %hi(chocobo_path_crossing)
    sw $zero, %lo(chocobo_path_crossing)($at)
    beq $v0, $zero, .L800B1BDC
     addiu $v0, $s1, -0x3
    ori $s1, $zero, 0x3
.L800B1BD8:
    addiu $v0, $s1, -0x3
.L800B1BDC:
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800B1C38
     nop
    lui $v1, %hi(chocobo_path_last)
    lw $v1, %lo(chocobo_path_last)($v1)
    lui $v0, %hi(chocobo_path_last)
    addiu $v0, $v0, %lo(chocobo_path_last)
    lui $at, %hi(chocobo_path_last)
    sw $zero, %lo(chocobo_path_last)($at)
    sltu $v0, $v1, $v0
    lui $at, %hi(chocobo_path_end)
    sw $v1, %lo(chocobo_path_end)($at)
    bne $v0, $zero, .L800B1C24
     ori $v0, $zero, 0x3
    addiu $v0, $v1, -0xC
    lui $at, %hi(chocobo_path_end)
    sw $v0, %lo(chocobo_path_end)($at)
    ori $v0, $zero, 0x3
.L800B1C24:
    bne $s1, $v0, .L800B1C30
     nop
    ori $v0, $zero, 0x2
.L800B1C30:
    lui $at, %hi(chocobo_path_state)
    sw $v0, %lo(chocobo_path_state)($at)
.L800B1C38:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @table world 800A0748 D_800A0748
.section .rodata.D_800A0748, "a", @progbits
.globl D_800A0748
D_800A0748:
    .word .L800B197C
    .word .L800B1A98
    .word .L800B1AF4
    .word .L800B1A2C
    .word .L800B1A4C
    .word .L800B1A0C
    .word .L800B19FC
    .word .L800B1B58

# @routine world 800B1C50 ExtendChocoboPath
# WHAT IT DOES: Continues the path of triangles in the next mesh.
# HOW: Does so when the mesh at hand is the one CrossPathEdge has asked for. Finds the triangle at the point where the
#      path comes in, and the edge of it that lies on the rim. Where a chocobo cannot walk, the path has to go back.
#      Error 72 when no edge lies on the rim, 73 when the path is full.
# Entry: the mesh. Exit: chocobo_path_crossing is 0 when the path goes on, -1 when it goes back.
.section .text.ExtendChocoboPath, "ax", @progbits
.globl ExtendChocoboPath
ExtendChocoboPath:
    lui $v0, %hi(chocobo_path_crossing)
    lw $v0, %lo(chocobo_path_crossing)($v0)
    addiu $sp, $sp, -0x38
    sw $s1, 0x2C($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x30($sp)
    beq $v0, $zero, .L800B219C
     sw $s0, 0x28($sp)
    beq $s1, $zero, .L800B219C
     nop
    lui $v1, %hi(chocobo_path_next_column)
    lh $v1, %lo(chocobo_path_next_column)($v1)
    lh $v0, 0x10($s1)
    nop
    bne $v1, $v0, .L800B219C
     nop
    lui $v1, %hi(chocobo_path_next_row)
    lh $v1, %lo(chocobo_path_next_row)($v1)
    lh $v0, 0x12($s1)
    nop
    bne $v1, $v0, .L800B219C
     nop
    jal ClearPathMarks
     nop
    addu $a0, $s1, $zero
    addiu $v0, $sp, 0x24
    lui $a1, %hi(chocobo_path_entry)
    addiu $a1, $a1, %lo(chocobo_path_entry)
    addu $a2, $zero, $zero
    addiu $a3, $sp, 0x20
    sw $v0, 0x10($sp)
    sw $zero, 0x14($sp)
    jal FindWorldGround
     sw $zero, 0x18($sp)
    beq $v0, $zero, .L800B2194
     addiu $v0, $zero, -0x1
    lw $a0, 0x24($sp)
    nop
    lbu $v0, 0xB($a0)
    nop
    andi $v0, $v0, 0x40
    bne $v0, $zero, .L800B2194
     addiu $v0, $zero, -0x1
    lbu $a1, 0x3($a0)
    ori $v0, $zero, 0xE0
    andi $v1, $a1, 0xE0
    beq $v1, $v0, .L800B2190
     lui $v0, 0x321B
    ori $v0, $v0, 0x6F83
    andi $v1, $a1, 0x1F
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800B2194
     addiu $v0, $zero, -0x1
    lui $v0, %hi(chocobo_path_last)
    lw $v0, %lo(chocobo_path_last)($v0)
    lui $v1, %hi(chocobo_path_last)
    addiu $v1, $v1, %lo(chocobo_path_last)
    addiu $v0, $v0, 0xC
    lui $at, %hi(chocobo_path_last)
    sw $v0, %lo(chocobo_path_last)($at)
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800B2180
     ori $v0, $zero, 0x2
    lui $v1, %hi(chocobo_path_crossing)
    lw $v1, %lo(chocobo_path_crossing)($v1)
    nop
    beq $v1, $v0, .L800B1E84
     addu $s0, $zero, $zero
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L800B1D80
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L800B1D9C
     nop
    j .L800B2148
     nop
.L800B1D80:
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800B1F7C
     ori $v0, $zero, 0x4
    beq $v1, $v0, .L800B2054
     nop
    j .L800B2148
     nop
.L800B1D9C:
    lbu $v0, 0x0($a0)
    lw $v1, 0x8($s1)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x0($v0)
    nop
    slti $v0, $v0, 0x1FF7
    bne $v0, $zero, .L800B1DEC
     nop
    lbu $v0, 0x1($a0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x0($v0)
    nop
    slti $v0, $v0, 0x1FF7
    bne $v0, $zero, .L800B1E2C
     nop
    j .L800B2148
     ori $s0, $zero, 0x1
.L800B1DEC:
    lbu $v0, 0x1($a0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x0($v0)
    nop
    slti $v0, $v0, 0x1FF7
    bne $v0, $zero, .L800B1E2C
     nop
    lbu $v0, 0x2($a0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x0($v0)
    j .L800B1F14
     slti $v0, $v0, 0x1FF7
.L800B1E2C:
    lw $v1, 0x24($sp)
    nop
    lbu $v0, 0x2($v1)
    lw $a0, 0x8($s1)
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    lh $v0, 0x0($v0)
    nop
    slti $v0, $v0, 0x1FF7
    bne $v0, $zero, .L800B2148
     nop
    lbu $v0, 0x0($v1)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    lh $v0, 0x0($v0)
    nop
    slti $v0, $v0, 0x1FF7
    bne $v0, $zero, .L800B2148
     nop
    j .L800B2148
     ori $s0, $zero, 0x4
.L800B1E84:
    lbu $v0, 0x0($a0)
    lw $v1, 0x8($s1)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x4($v0)
    nop
    slti $v0, $v0, 0x1FF7
    bne $v0, $zero, .L800B1ED4
     nop
    lbu $v0, 0x1($a0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x4($v0)
    nop
    slti $v0, $v0, 0x1FF7
    bne $v0, $zero, .L800B1F24
     nop
    j .L800B2148
     ori $s0, $zero, 0x1
.L800B1ED4:
    lbu $v0, 0x1($a0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x4($v0)
    nop
    slti $v0, $v0, 0x1FF7
    bne $v0, $zero, .L800B1F24
     nop
    lbu $v0, 0x2($a0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x4($v0)
    nop
    slti $v0, $v0, 0x1FF7
.L800B1F14:
    bne $v0, $zero, .L800B2148
     nop
    j .L800B2148
     ori $s0, $zero, 0x2
.L800B1F24:
    lw $v1, 0x24($sp)
    nop
    lbu $v0, 0x2($v1)
    lw $a0, 0x8($s1)
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    lh $v0, 0x4($v0)
    nop
    slti $v0, $v0, 0x1FF7
    bne $v0, $zero, .L800B2148
     nop
    lbu $v0, 0x0($v1)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    lh $v0, 0x4($v0)
    nop
    slti $v0, $v0, 0x1FF7
    bne $v0, $zero, .L800B2148
     nop
    j .L800B2148
     ori $s0, $zero, 0x4
.L800B1F7C:
    lbu $v0, 0x0($a0)
    lw $v1, 0x8($s1)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x0($v0)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L800B1FCC
     nop
    lbu $v0, 0x1($a0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x0($v0)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L800B200C
     nop
    j .L800B2148
     ori $s0, $zero, 0x1
.L800B1FCC:
    lbu $v0, 0x1($a0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x0($v0)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L800B200C
     nop
    lbu $v0, 0x2($a0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x0($v0)
    j .L800B20E4
     slti $v0, $v0, 0xA
.L800B200C:
    lw $v1, 0x24($sp)
    nop
    lbu $v0, 0x2($v1)
    lw $a0, 0x8($s1)
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    lh $v0, 0x0($v0)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L800B2148
     nop
    lbu $v0, 0x0($v1)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    lh $v0, 0x0($v0)
    j .L800B213C
     slti $v0, $v0, 0xA
.L800B2054:
    lbu $v0, 0x0($a0)
    lw $v1, 0x8($s1)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x4($v0)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L800B20A4
     nop
    lbu $v0, 0x1($a0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x4($v0)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L800B20F4
     nop
    j .L800B2148
     ori $s0, $zero, 0x1
.L800B20A4:
    lbu $v0, 0x1($a0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x4($v0)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L800B20F4
     nop
    lbu $v0, 0x2($a0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x4($v0)
    nop
    slti $v0, $v0, 0xA
.L800B20E4:
    beq $v0, $zero, .L800B2148
     nop
    j .L800B2148
     ori $s0, $zero, 0x2
.L800B20F4:
    lw $v1, 0x24($sp)
    nop
    lbu $v0, 0x2($v1)
    lw $a0, 0x8($s1)
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    lh $v0, 0x4($v0)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L800B2148
     nop
    lbu $v0, 0x0($v1)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    lh $v0, 0x4($v0)
    nop
    slti $v0, $v0, 0xA
.L800B213C:
    beq $v0, $zero, .L800B2148
     nop
    ori $s0, $zero, 0x4
.L800B2148:
    bne $s0, $zero, .L800B2158
     nop
    jal ReportWorldError
     ori $a0, $zero, 0x48
.L800B2158:
    lui $v0, %hi(chocobo_path_last)
    lw $v0, %lo(chocobo_path_last)($v0)
    lw $v1, 0x24($sp)
    sw $s1, 0x0($v0)
    sw $v1, 0x4($v0)
    sb $s0, 0x8($v0)
    lui $at, %hi(chocobo_path_crossing)
    sw $zero, %lo(chocobo_path_crossing)($at)
    j .L800B219C
     nop
.L800B2180:
    jal ReportWorldError
     ori $a0, $zero, 0x49
    j .L800B219C
     nop
.L800B2190:
    addiu $v0, $zero, -0x1
.L800B2194:
    lui $at, %hi(chocobo_path_crossing)
    sw $v0, %lo(chocobo_path_crossing)($at)
.L800B219C:
    lw $ra, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine world 800B21B4 StartChocoboPath
# WHAT IT DOES: Starts the search for the path of a chocobo.
# HOW: Only when no search runs. The path begins with the triangle given. The search is told whether the farm is near.
# Entry: the mesh and the triangle in it. Exit: chocobo_path_state is 1 while the search runs.
.section .text.StartChocoboPath, "ax", @progbits
.globl StartChocoboPath
StartChocoboPath:
    lui $v0, %hi(chocobo_path_state)
    lw $v0, %lo(chocobo_path_state)($v0)
    addiu $sp, $sp, -0x28
    sw $s0, 0x20($sp)
    addu $s0, $a1, $zero
    beq $v0, $zero, .L800B21E0
     sw $ra, 0x24($sp)
    addiu $v0, $v0, -0x2
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800B22A0
     nop
.L800B21E0:
    lui $v0, %hi(chocobo_path)
    addiu $v0, $v0, %lo(chocobo_path)
    lui $at, %hi(chocobo_path_last)
    sw $v0, %lo(chocobo_path_last)($at)
    sw $a0, 0x0($v0)
    lui $v0, %hi(chocobo_path_meshes)
    addiu $v0, $v0, %lo(chocobo_path_meshes)
    lui $at, %hi(D_8010C810)
    sw $s0, %lo(D_8010C810)($at)
    lui $at, %hi(D_8010C814)
    sb $zero, %lo(D_8010C814)($at)
    lui $at, %hi(chocobo_path_end)
    sw $zero, %lo(chocobo_path_end)($at)
    lui $at, %hi(chocobo_path_crossing)
    sw $zero, %lo(chocobo_path_crossing)($at)
    lui $at, %hi(chocobo_path_meshes_end)
    sw $v0, %lo(chocobo_path_meshes_end)($at)
    jal ClearPathMarks
     nop
    beq $s0, $zero, .L800B2248
     ori $v0, $zero, 0x1
    lbu $v0, 0xB($s0)
    nop
    ori $v0, $v0, 0x40
    sb $v0, 0xB($s0)
    ori $v0, $zero, 0x1
.L800B2248:
    lui $at, %hi(world_path_triangle)
    sw $zero, %lo(world_path_triangle)($at)
    lui $at, %hi(chocobo_path_state)
    sw $v0, %lo(chocobo_path_state)($at)
    jal GetPlayerEntityPosition
     addiu $a0, $sp, 0x10
    lui $v1, 0xFFFC
    ori $v1, $v1, 0xA000
    lw $v0, 0x10($sp)
    ori $a1, $zero, 0x9FFF
    addu $v0, $v0, $v1
    sltu $v0, $a1, $v0
    bne $v0, $zero, .L800B2298
     addu $a0, $zero, $zero
    lui $v1, 0xFFFE
    lw $v0, 0x18($sp)
    ori $v1, $v1, 0x4000
    addu $v0, $v0, $v1
    sltu $v0, $a1, $v0
    xori $a0, $v0, 0x1
.L800B2298:
    lui $at, %hi(chocobo_path_by_farm)
    sw $a0, %lo(chocobo_path_by_farm)($at)
.L800B22A0:
    lw $ra, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine world 800B22D4 GetBestPathEdge
# WHAT IT DOES: Chooses the edge over which the path leaves its first triangle.
# HOW: Takes the one whose middle, seen from the middle of the triangle, lies nearest to a direction: near the farm
#      the one to its gate, else the way the view looks.
# Entry: the first step of the path. Exit: the edge, 1, 2 or 4.
.section .text.GetBestPathEdge, "ax", @progbits
.globl GetBestPathEdge
GetBestPathEdge:
    addiu $sp, $sp, -0x60
    sw $s2, 0x48($sp)
    addu $s2, $a0, $zero
    sw $ra, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    lw $v0, 0x0($s2)
    lw $s0, 0x4($s2)
    lw $s1, 0x8($v0)
    jal GetWorldViewAngle
     ori $s5, $zero, 0x1
    lui $a1, 0x5555
    ori $a1, $a1, 0x5556
    lbu $v0, 0x0($s0)
    lbu $a0, 0x1($s0)
    lbu $v1, 0x2($s0)
    sll $v0, $v0, 3
    addu $v0, $v0, $s1
    sll $a0, $a0, 3
    addu $a0, $a0, $s1
    sll $v1, $v1, 3
    addu $v1, $v1, $s1
    lh $v0, 0x0($v0)
    lh $a0, 0x0($a0)
    lh $v1, 0x0($v1)
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    mult $v0, $a1
    sra $v0, $v0, 31
    mfhi $v1
    subu $t0, $v1, $v0
    sw $t0, 0x10($sp)
    lbu $v0, 0x0($s0)
    lbu $a0, 0x1($s0)
    lbu $v1, 0x2($s0)
    sll $v0, $v0, 3
    addu $v0, $v0, $s1
    sll $a0, $a0, 3
    addu $a0, $a0, $s1
    sll $v1, $v1, 3
    addu $v1, $v1, $s1
    lh $v0, 0x4($v0)
    lh $a0, 0x4($a0)
    lh $v1, 0x4($v1)
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    mult $v0, $a1
    sra $v0, $v0, 31
    lui $a0, %hi(chocobo_path_by_farm)
    lw $a0, %lo(chocobo_path_by_farm)($a0)
    mfhi $v1
    subu $a3, $v1, $v0
    beq $a0, $zero, .L800B2410
     sw $a3, 0x18($sp)
    lui $a2, 0x3
    ori $a2, $a2, 0xA681
    lw $v0, 0x0($s2)
    lui $v1, 0x2
    lh $v0, 0x10($v0)
    ori $v1, $v1, 0x195F
    sll $v0, $v0, 13
    addu $v0, $v0, $t0
    sw $v0, 0x30($sp)
    lw $v0, 0x0($s2)
    addiu $a0, $sp, 0x30
    lh $v0, 0x12($v0)
    addiu $a1, $sp, 0x20
    sw $a2, 0x20($sp)
    sw $v1, 0x28($sp)
    sll $v0, $v0, 13
    addu $v0, $v0, $a3
    jal GetAngleToWorldPoint
     sw $v0, 0x38($sp)
    sll $v0, $v0, 16
    j .L800B241C
     sra $s4, $v0, 16
.L800B2410:
    jal GetWorldViewAngle
     nop
    addu $s4, $v0, $zero
.L800B241C:
    addiu $a0, $sp, 0x10
    lbu $v0, 0x0($s0)
    lbu $v1, 0x1($s0)
    sll $v0, $v0, 3
    addu $v0, $v0, $s1
    sll $v1, $v1, 3
    addu $v1, $v1, $s1
    lh $v0, 0x0($v0)
    lh $v1, 0x0($v1)
    addiu $s3, $sp, 0x20
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    sw $v0, 0x20($sp)
    lbu $v0, 0x0($s0)
    lbu $v1, 0x1($s0)
    sll $v0, $v0, 3
    addu $v0, $v0, $s1
    sll $v1, $v1, 3
    addu $v1, $v1, $s1
    lh $v0, 0x4($v0)
    lh $v1, 0x4($v1)
    addu $a1, $s3, $zero
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    jal GetAngleToWorldPoint
     sw $v0, 0x28($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $s4
    andi $s2, $v0, 0xFFF
    slti $v0, $s2, 0x800
    bne $v0, $zero, .L800B24A8
     addiu $a0, $sp, 0x10
    ori $v0, $zero, 0x1000
    subu $s2, $v0, $s2
.L800B24A8:
    lbu $v0, 0x1($s0)
    lbu $v1, 0x2($s0)
    sll $v0, $v0, 3
    addu $v0, $v0, $s1
    sll $v1, $v1, 3
    addu $v1, $v1, $s1
    lh $v0, 0x0($v0)
    lh $v1, 0x0($v1)
    nop
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    sw $v0, 0x20($sp)
    lbu $v1, 0x1($s0)
    lbu $v0, 0x2($s0)
    sll $v1, $v1, 3
    addu $v1, $v1, $s1
    sll $v0, $v0, 3
    addu $v0, $v0, $s1
    lh $v1, 0x4($v1)
    lh $v0, 0x4($v0)
    addu $a1, $s3, $zero
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    jal GetAngleToWorldPoint
     sw $v1, 0x28($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $s4
    andi $v1, $v0, 0xFFF
    slti $v0, $v1, 0x800
    bne $v0, $zero, .L800B2534
     slt $v0, $v1, $s2
    ori $v0, $zero, 0x1000
    subu $v1, $v0, $v1
    slt $v0, $v1, $s2
.L800B2534:
    beq $v0, $zero, .L800B2544
     addiu $a0, $sp, 0x10
    addu $s2, $v1, $zero
    ori $s5, $zero, 0x2
.L800B2544:
    lbu $v0, 0x2($s0)
    lbu $v1, 0x0($s0)
    sll $v0, $v0, 3
    addu $v0, $v0, $s1
    sll $v1, $v1, 3
    addu $v1, $v1, $s1
    lh $v0, 0x0($v0)
    lh $v1, 0x0($v1)
    nop
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    sw $v0, 0x20($sp)
    lbu $v1, 0x2($s0)
    lbu $v0, 0x0($s0)
    sll $v1, $v1, 3
    addu $v1, $v1, $s1
    sll $v0, $v0, 3
    addu $v0, $v0, $s1
    lh $v1, 0x4($v1)
    lh $v0, 0x4($v0)
    addu $a1, $s3, $zero
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    jal GetAngleToWorldPoint
     sw $v1, 0x28($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $s4
    andi $v1, $v0, 0xFFF
    slti $v0, $v1, 0x800
    bne $v0, $zero, .L800B25D0
     slt $v0, $v1, $s2
    ori $v0, $zero, 0x1000
    subu $v1, $v0, $v1
    slt $v0, $v1, $s2
.L800B25D0:
    beq $v0, $zero, .L800B25E0
     addu $v0, $s5, $zero
    ori $s5, $zero, 0x4
    addu $v0, $s5, $zero
.L800B25E0:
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
