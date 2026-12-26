# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800B104C ResetChocoboPath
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
    lui $at, %hi(D_8010CAC8)
    sw $zero, %lo(D_8010CAC8)($at)
    lui $at, %hi(D_8010CAC4)
    sw $zero, %lo(D_8010CAC4)($at)
    lui $at, %hi(chocobo_walk_steps)
    sw $zero, %lo(chocobo_walk_steps)($at)
    lui $at, %hi(chocobo_walk_follow)
    sw $zero, %lo(chocobo_walk_follow)($at)
    jr $ra
     nop

# @routine world 800B10AC ClearPathMarks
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
    beq $s0, $zero, .L800B11B0
     sw $ra, 0x14($sp)
    lui $a0, %hi(chocobo_path_meshes_end)
    lw $a0, %lo(chocobo_path_meshes_end)($a0)
    lui $v1, %hi(chocobo_path_meshes)
    addiu $v1, $v1, %lo(chocobo_path_meshes)
    sltu $v0, $v1, $a0
    beq $v0, $zero, .L800B1114
     nop
.L800B10DC:
    lw $v0, 0x0($v1)
    nop
    beq $v0, $s0, .L800B10FC
     nop
    addiu $v1, $v1, 0x4
    sltu $v0, $v1, $a0
    bne $v0, $zero, .L800B10DC
     nop
.L800B10FC:
    lui $v0, %hi(chocobo_path_meshes_end)
    lw $v0, %lo(chocobo_path_meshes_end)($v0)
    nop
    sltu $v0, $v1, $v0
    bne $v0, $zero, .L800B11B0
     nop
.L800B1114:
    lui $v0, %hi(chocobo_path_meshes_end)
    lw $v0, %lo(chocobo_path_meshes_end)($v0)
    lui $v1, %hi(chocobo_path_meshes_end)
    addiu $v1, $v1, %lo(chocobo_path_meshes_end)
    sltu $v0, $v0, $v1
    bne $v0, $zero, .L800B1138
     nop
    jal ReportWorldError
     ori $a0, $zero, 0x47
.L800B1138:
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
    beq $v0, $zero, .L800B11B0
     addiu $a0, $a1, 0xB
.L800B1178:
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
    bne $v0, $zero, .L800B1178
     addiu $a0, $a0, 0xC
.L800B11B0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800B11C4 CrossPathEdge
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
    beq $v0, $zero, .L800B130C
     addu $t2, $zero, $zero
    andi $t1, $t3, 0xFF
    andi $a3, $t4, 0xFF
    addiu $a1, $a2, 0x2
.L800B120C:
    lw $v0, 0x4($t0)
    nop
    beq $a2, $v0, .L800B12C8
     nop
    lbu $v1, 0x0($a2)
    nop
    bne $t1, $v1, .L800B123C
     nop
    lbu $v0, -0x1($a1)
    nop
    beq $a3, $v0, .L800B1254
     nop
.L800B123C:
    lbu $v0, -0x1($a1)
    nop
    bne $t1, $v0, .L800B126C
     nop
    bne $a3, $v1, .L800B125C
     nop
.L800B1254:
    j .L800B12C8
     ori $t2, $zero, 0x1
.L800B125C:
    lbu $v0, 0x0($a1)
    nop
    beq $a3, $v0, .L800B128C
     nop
.L800B126C:
    lbu $v0, 0x0($a1)
    nop
    bne $t1, $v0, .L800B12A4
     nop
    lbu $v0, -0x1($a1)
    nop
    bne $a3, $v0, .L800B1294
     nop
.L800B128C:
    j .L800B12C8
     ori $t2, $zero, 0x2
.L800B1294:
    lbu $v0, 0x0($a2)
    nop
    beq $a3, $v0, .L800B12C4
     nop
.L800B12A4:
    lbu $v0, 0x0($a2)
    nop
    bne $t1, $v0, .L800B12C8
     nop
    lbu $v0, 0x0($a1)
    nop
    bne $a3, $v0, .L800B12C8
     nop
.L800B12C4:
    ori $t2, $zero, 0x4
.L800B12C8:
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
    beq $v0, $zero, .L800B130C
     addiu $a1, $a1, 0xC
    beq $t2, $zero, .L800B120C
     nop
.L800B130C:
    beq $t2, $zero, .L800B1394
     addiu $a2, $a2, -0xC
    lbu $a1, 0xB($a2)
    nop
    andi $v0, $a1, 0x40
    bne $v0, $zero, .L800B163C
     ori $v0, $zero, 0xE0
    lbu $a0, 0x3($a2)
    nop
    andi $v1, $a0, 0xE0
    beq $v1, $v0, .L800B163C
     lui $v0, 0x321B
    ori $v0, $v0, 0x6F83
    andi $v1, $a0, 0x1F
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800B163C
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
    beq $v0, $zero, .L800B1644
     addu $a1, $zero, $zero
    lw $v0, 0x0($a0)
    sw $a2, 0x10($a0)
    sb $t2, 0x14($a0)
    j .L800B1648
     sw $v0, 0xC($a0)
.L800B1394:
    lui $a2, %hi(chocobo_path_last)
    lw $a2, %lo(chocobo_path_last)($a2)
    lui $v0, %hi(D_8010CA10)
    addiu $v0, $v0, %lo(D_8010CA10)
    sltu $v0, $a2, $v0
    beq $v0, $zero, .L800B1644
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
    lui $at, %hi(D_8010CA86)
    sh $zero, %lo(D_8010CA86)($at)
    lui $at, %hi(chocobo_path_next_row)
    sh $v0, %lo(chocobo_path_next_row)($at)
    sll $v0, $t0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L800B1484
     ori $a1, $zero, 0x2
    sll $v0, $t1, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L800B1484
     addiu $v0, $a0, -0x1
    lui $at, %hi(chocobo_path_next_column)
    sh $v0, %lo(chocobo_path_next_column)($at)
    sll $v0, $v0, 16
    bgez $v0, .L800B1448
     sll $v1, $v1, 16
    ori $v0, $zero, 0x23
    lui $at, %hi(chocobo_path_next_column)
    sh $v0, %lo(chocobo_path_next_column)($at)
.L800B1448:
    ori $v0, $zero, 0x1FF6
    lui $at, %hi(chocobo_path_entry)
    sh $v0, %lo(chocobo_path_entry)($at)
    sll $v0, $a3, 16
    sra $v0, $v0, 16
    sra $v1, $v1, 16
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    lui $at, %hi(D_8010CA88)
    sh $v0, %lo(D_8010CA88)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(chocobo_path_crossing)
    sw $v0, %lo(chocobo_path_crossing)($at)
    j .L800B1648
     nop
.L800B1484:
    sll $v0, $a3, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L800B1514
     sll $v0, $v1, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L800B1518
     sll $v0, $t0, 16
    lui $v0, %hi(chocobo_path_next_row)
    lhu $v0, %lo(chocobo_path_next_row)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(chocobo_path_next_row)
    sh $v0, %lo(chocobo_path_next_row)($at)
    sll $v0, $v0, 16
    bgez $v0, .L800B14D8
     sll $v1, $t1, 16
    ori $v0, $zero, 0x1B
    lui $at, %hi(chocobo_path_next_row)
    sh $v0, %lo(chocobo_path_next_row)($at)
.L800B14D8:
    sll $v0, $t0, 16
    sra $v0, $v0, 16
    sra $v1, $v1, 16
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    lui $at, %hi(chocobo_path_entry)
    sh $v0, %lo(chocobo_path_entry)($at)
    ori $v0, $zero, 0x1FF6
    lui $at, %hi(D_8010CA88)
    sh $v0, %lo(D_8010CA88)($at)
    ori $v0, $zero, 0x2
    lui $at, %hi(chocobo_path_crossing)
    sw $v0, %lo(chocobo_path_crossing)($at)
    j .L800B1648
     nop
.L800B1514:
    sll $v0, $t0, 16
.L800B1518:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1FF7
    bne $v0, $zero, .L800B15AC
     sll $v0, $a3, 16
    sll $v0, $t1, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1FF7
    bne $v0, $zero, .L800B15AC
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
    bne $v0, $zero, .L800B1570
     sll $v1, $v1, 16
    lui $at, %hi(chocobo_path_next_column)
    sh $zero, %lo(chocobo_path_next_column)($at)
.L800B1570:
    ori $v0, $zero, 0xA
    lui $at, %hi(chocobo_path_entry)
    sh $v0, %lo(chocobo_path_entry)($at)
    sll $v0, $a3, 16
    sra $v0, $v0, 16
    sra $v1, $v1, 16
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    lui $at, %hi(D_8010CA88)
    sh $v0, %lo(D_8010CA88)($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(chocobo_path_crossing)
    sw $v0, %lo(chocobo_path_crossing)($at)
    j .L800B1648
     nop
.L800B15AC:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1FF7
    bne $v0, $zero, .L800B163C
     sll $v0, $v1, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1FF7
    bne $v0, $zero, .L800B163C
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
    bne $v0, $zero, .L800B1600
     sll $v1, $t1, 16
    lui $at, %hi(chocobo_path_next_row)
    sh $zero, %lo(chocobo_path_next_row)($at)
.L800B1600:
    sll $v0, $t0, 16
    sra $v0, $v0, 16
    sra $v1, $v1, 16
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    lui $at, %hi(chocobo_path_entry)
    sh $v0, %lo(chocobo_path_entry)($at)
    ori $v0, $zero, 0xA
    lui $at, %hi(D_8010CA88)
    sh $v0, %lo(D_8010CA88)($at)
    ori $v0, $zero, 0x4
    lui $at, %hi(chocobo_path_crossing)
    sw $v0, %lo(chocobo_path_crossing)($at)
    j .L800B1648
     nop
.L800B163C:
    j .L800B1648
     ori $a1, $zero, 0x1
.L800B1644:
    ori $a1, $zero, 0x3
.L800B1648:
    jr $ra
     addu $v0, $a1, $zero

# @routine world 800B1650 IsFirstEdgeBetter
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
    beq $v1, $zero, .L800B17C8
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
    bgtz $a3, .L800B16F0
     nop
    subu $a3, $v1, $v0
.L800B16F0:
    andi $v0, $s3, 0xFF
    sll $v0, $v0, 3
    addu $a0, $v0, $s0
    lh $v0, 0x0($a0)
    nop
    addu $v0, $v0, $a2
    sra $v0, $v0, 1
    subu $v0, $a1, $v0
    subu $a1, $v0, $v1
    bgtz $a1, .L800B1720
     nop
    subu $a1, $v1, $v0
.L800B1720:
    lh $v0, 0x4($a0)
    lh $v1, 0x4($t1)
    nop
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    lh $v1, 0x12($t0)
    subu $a2, $t2, $v0
    sll $v0, $v1, 13
    subu $a0, $a2, $v0
    blez $a0, .L800B1754
     subu $v0, $v0, $a2
    j .L800B1758
     addu $a1, $a1, $a0
.L800B1754:
    addu $a1, $a1, $v0
.L800B1758:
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
    blez $v1, .L800B17B8
     nop
    addu $v0, $a3, $v1
    j .L800B18EC
     slt $v0, $a1, $v0
.L800B17B8:
    subu $v0, $v0, $a0
    addu $v0, $a3, $v0
    j .L800B18EC
     slt $v0, $a1, $v0
.L800B17C8:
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
    bgtz $a3, .L800B1824
     nop
    subu $a3, $v1, $v0
.L800B1824:
    andi $v0, $s3, 0xFF
    sll $v0, $v0, 3
    addu $a0, $v0, $s0
    lh $v0, 0x0($a0)
    nop
    addu $v0, $v0, $a2
    sra $v0, $v0, 1
    subu $v0, $a1, $v0
    subu $a2, $v0, $v1
    bgtz $a2, .L800B1854
     nop
    subu $a2, $v1, $v0
.L800B1854:
    lh $v0, 0x4($a0)
    lh $v1, 0x4($t1)
    lh $a0, 0x12($t0)
    addu $v0, $v0, $v1
    lw $v1, 0x18($sp)
    sra $v0, $v0, 1
    subu $v1, $v1, $v0
    sll $v0, $a0, 13
    subu $a1, $v1, $v0
    bgtz $a1, .L800B1888
     addu $a1, $a2, $a1
    subu $v0, $v0, $v1
    addu $a1, $a2, $v0
.L800B1888:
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
    blez $v1, .L800B18E4
     subu $v0, $v0, $a0
    j .L800B18E8
     addu $v0, $a3, $v1
.L800B18E4:
    addu $v0, $a3, $v0
.L800B18E8:
    slt $v0, $v0, $a1
.L800B18EC:
    lw $ra, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine world 800B190C SearchChocoboPath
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
    beq $v1, $zero, .L800B1BA0
     sw $s0, 0x10($sp)
    lui $v0, %hi(chocobo_path_crossing)
    lw $v0, %lo(chocobo_path_crossing)($v0)
    nop
    bne $v0, $zero, .L800B1BA8
     nop
    lui $v0, %hi(world_path_triangle)
    lw $v0, %lo(world_path_triangle)($v0)
    nop
    beq $v0, $zero, .L800B1968
     nop
    lui $v0, %hi(chocobo_path_by_farm)
    lw $v0, %lo(chocobo_path_by_farm)($v0)
    nop
    beq $v0, $zero, .L800B1BA0
     nop
.L800B1968:
    lw $s0, 0x4($v1)
    nop
    lui $at, %hi(world_path_triangle)
    sw $s0, %lo(world_path_triangle)($at)
    lbu $v0, 0x8($v1)
    nop
    andi $v1, $v0, 0x7
    sltiu $v0, $v1, 0x8
    beq $v0, $zero, .L800B1C08
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0748)
    addiu $at, $at, %lo(D_800A0748)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800B19AC:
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
    beq $a1, $v0, .L800B1A0C
     sb $a0, 0x8($v1)
    slti $v0, $a1, 0x3
    beq $v0, $zero, .L800B19F8
     ori $v0, $zero, 0x1
    beq $a1, $v0, .L800B1B70
     addiu $v0, $s1, -0x3
    j .L800B1C0C
     nop
.L800B19F8:
    ori $v0, $zero, 0x4
    beq $a1, $v0, .L800B1A1C
     addiu $v0, $s1, -0x3
    j .L800B1C0C
     nop
.L800B1A0C:
    lbu $a0, 0x1($s0)
    lbu $a1, 0x2($s0)
    j .L800B1B78
     nop
.L800B1A1C:
    lbu $a0, 0x2($s0)
    lbu $a1, 0x0($s0)
    j .L800B1B78
     nop
.L800B1A2C:
    lui $v1, %hi(chocobo_path_last)
    lw $v1, %lo(chocobo_path_last)($v1)
    j .L800B1B6C
     ori $v0, $zero, 0x7
.L800B1A3C:
    lui $v1, %hi(chocobo_path_last)
    lw $v1, %lo(chocobo_path_last)($v1)
    ori $v0, $zero, 0x7
    sb $v0, 0x8($v1)
    lbu $a0, 0x1($s0)
    lbu $a1, 0x2($s0)
    j .L800B1B78
     nop
.L800B1A5C:
    lui $v1, %hi(chocobo_path_last)
    lw $v1, %lo(chocobo_path_last)($v1)
    ori $v0, $zero, 0x7
    sb $v0, 0x8($v1)
    lbu $a0, 0x2($s0)
    lbu $a1, 0x0($s0)
    j .L800B1B78
     nop
.L800B1A7C:
    lbu $a0, 0x0($s0)
    lbu $a1, 0x1($s0)
    lbu $a2, 0x2($s0)
    jal IsFirstEdgeBetter
     nop
    beq $v0, $zero, .L800B1AA8
     ori $v0, $zero, 0x5
    lui $v1, %hi(chocobo_path_last)
    lw $v1, %lo(chocobo_path_last)($v1)
    j .L800B1B70
     sb $v0, 0x8($v1)
.L800B1AA8:
    lui $v1, %hi(chocobo_path_last)
    lw $v1, %lo(chocobo_path_last)($v1)
    ori $v0, $zero, 0x6
    sb $v0, 0x8($v1)
    lbu $a0, 0x1($s0)
    lbu $a1, 0x2($s0)
    j .L800B1B78
     nop
.L800B1AC8:
    lbu $a0, 0x1($s0)
    lbu $a1, 0x2($s0)
    lbu $a2, 0x0($s0)
    jal IsFirstEdgeBetter
     nop
    beq $v0, $zero, .L800B1B04
     ori $v0, $zero, 0x3
    lui $v1, %hi(chocobo_path_last)
    lw $v1, %lo(chocobo_path_last)($v1)
    nop
    sb $v0, 0x8($v1)
    lbu $a0, 0x1($s0)
    lbu $a1, 0x2($s0)
    j .L800B1B78
     nop
.L800B1B04:
    lui $v1, %hi(chocobo_path_last)
    lw $v1, %lo(chocobo_path_last)($v1)
    ori $v0, $zero, 0x5
    sb $v0, 0x8($v1)
    lbu $a0, 0x2($s0)
    lbu $a1, 0x0($s0)
    j .L800B1B78
     nop
.L800B1B24:
    lbu $a0, 0x2($s0)
    lbu $a1, 0x0($s0)
    lbu $a2, 0x1($s0)
    jal IsFirstEdgeBetter
     nop
    beq $v0, $zero, .L800B1B60
     ori $v0, $zero, 0x6
    lui $v1, %hi(chocobo_path_last)
    lw $v1, %lo(chocobo_path_last)($v1)
    nop
    sb $v0, 0x8($v1)
    lbu $a0, 0x2($s0)
    lbu $a1, 0x0($s0)
    j .L800B1B78
     nop
.L800B1B60:
    lui $v1, %hi(chocobo_path_last)
    lw $v1, %lo(chocobo_path_last)($v1)
    ori $v0, $zero, 0x3
.L800B1B6C:
    sb $v0, 0x8($v1)
.L800B1B70:
    lbu $a0, 0x0($s0)
    lbu $a1, 0x1($s0)
.L800B1B78:
    jal CrossPathEdge
     nop
    j .L800B1C08
     addu $s1, $v0, $zero
.L800B1B88:
    lui $v0, %hi(chocobo_path_last)
    lw $v0, %lo(chocobo_path_last)($v0)
    lui $v1, %hi(chocobo_path)
    addiu $v1, $v1, %lo(chocobo_path)
    j .L800B1BD0
     addiu $v0, $v0, -0xC
.L800B1BA0:
    lui $v0, %hi(chocobo_path_crossing)
    lw $v0, %lo(chocobo_path_crossing)($v0)
.L800B1BA8:
    nop
    bgez $v0, .L800B1BEC
     nop
    lui $v0, %hi(chocobo_path_last)
    lw $v0, %lo(chocobo_path_last)($v0)
    lui $v1, %hi(chocobo_path)
    addiu $v1, $v1, %lo(chocobo_path)
    lui $at, %hi(chocobo_path_crossing)
    sw $zero, %lo(chocobo_path_crossing)($at)
    addiu $v0, $v0, -0xC
.L800B1BD0:
    lui $at, %hi(chocobo_path_last)
    sw $v0, %lo(chocobo_path_last)($at)
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800B1C0C
     addiu $v0, $s1, -0x3
    j .L800B1C08
     ori $s1, $zero, 0x4
.L800B1BEC:
    lui $v0, %hi(chocobo_path_last)
    lw $v0, %lo(chocobo_path_last)($v0)
    lui $at, %hi(chocobo_path_crossing)
    sw $zero, %lo(chocobo_path_crossing)($at)
    beq $v0, $zero, .L800B1C0C
     addiu $v0, $s1, -0x3
    ori $s1, $zero, 0x3
.L800B1C08:
    addiu $v0, $s1, -0x3
.L800B1C0C:
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800B1C68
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
    bne $v0, $zero, .L800B1C54
     ori $v0, $zero, 0x3
    addiu $v0, $v1, -0xC
    lui $at, %hi(chocobo_path_end)
    sw $v0, %lo(chocobo_path_end)($at)
    ori $v0, $zero, 0x3
.L800B1C54:
    bne $s1, $v0, .L800B1C60
     nop
    ori $v0, $zero, 0x2
.L800B1C60:
    lui $at, %hi(chocobo_path_state)
    sw $v0, %lo(chocobo_path_state)($at)
.L800B1C68:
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
    .word .L800B19AC
    .word .L800B1AC8
    .word .L800B1B24
    .word .L800B1A5C
    .word .L800B1A7C
    .word .L800B1A3C
    .word .L800B1A2C
    .word .L800B1B88

# @routine world 800B1C80 ExtendChocoboPath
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
    beq $v0, $zero, .L800B21CC
     sw $s0, 0x28($sp)
    beq $s1, $zero, .L800B21CC
     nop
    lui $v1, %hi(chocobo_path_next_column)
    lh $v1, %lo(chocobo_path_next_column)($v1)
    lh $v0, 0x10($s1)
    nop
    bne $v1, $v0, .L800B21CC
     nop
    lui $v1, %hi(chocobo_path_next_row)
    lh $v1, %lo(chocobo_path_next_row)($v1)
    lh $v0, 0x12($s1)
    nop
    bne $v1, $v0, .L800B21CC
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
    beq $v0, $zero, .L800B21C4
     addiu $v0, $zero, -0x1
    lw $a0, 0x24($sp)
    nop
    lbu $v0, 0xB($a0)
    nop
    andi $v0, $v0, 0x40
    bne $v0, $zero, .L800B21C4
     addiu $v0, $zero, -0x1
    lbu $a1, 0x3($a0)
    ori $v0, $zero, 0xE0
    andi $v1, $a1, 0xE0
    beq $v1, $v0, .L800B21C0
     lui $v0, 0x321B
    ori $v0, $v0, 0x6F83
    andi $v1, $a1, 0x1F
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800B21C4
     addiu $v0, $zero, -0x1
    lui $v0, %hi(chocobo_path_last)
    lw $v0, %lo(chocobo_path_last)($v0)
    lui $v1, %hi(chocobo_path_last)
    addiu $v1, $v1, %lo(chocobo_path_last)
    addiu $v0, $v0, 0xC
    lui $at, %hi(chocobo_path_last)
    sw $v0, %lo(chocobo_path_last)($at)
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800B21B0
     ori $v0, $zero, 0x2
    lui $v1, %hi(chocobo_path_crossing)
    lw $v1, %lo(chocobo_path_crossing)($v1)
    nop
    beq $v1, $v0, .L800B1EB4
     addu $s0, $zero, $zero
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L800B1DB0
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L800B1DCC
     nop
    j .L800B2178
     nop
.L800B1DB0:
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800B1FAC
     ori $v0, $zero, 0x4
    beq $v1, $v0, .L800B2084
     nop
    j .L800B2178
     nop
.L800B1DCC:
    lbu $v0, 0x0($a0)
    lw $v1, 0x8($s1)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x0($v0)
    nop
    slti $v0, $v0, 0x1FF7
    bne $v0, $zero, .L800B1E1C
     nop
    lbu $v0, 0x1($a0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x0($v0)
    nop
    slti $v0, $v0, 0x1FF7
    bne $v0, $zero, .L800B1E5C
     nop
    j .L800B2178
     ori $s0, $zero, 0x1
.L800B1E1C:
    lbu $v0, 0x1($a0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x0($v0)
    nop
    slti $v0, $v0, 0x1FF7
    bne $v0, $zero, .L800B1E5C
     nop
    lbu $v0, 0x2($a0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x0($v0)
    j .L800B1F44
     slti $v0, $v0, 0x1FF7
.L800B1E5C:
    lw $v1, 0x24($sp)
    nop
    lbu $v0, 0x2($v1)
    lw $a0, 0x8($s1)
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    lh $v0, 0x0($v0)
    nop
    slti $v0, $v0, 0x1FF7
    bne $v0, $zero, .L800B2178
     nop
    lbu $v0, 0x0($v1)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    lh $v0, 0x0($v0)
    nop
    slti $v0, $v0, 0x1FF7
    bne $v0, $zero, .L800B2178
     nop
    j .L800B2178
     ori $s0, $zero, 0x4
.L800B1EB4:
    lbu $v0, 0x0($a0)
    lw $v1, 0x8($s1)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x4($v0)
    nop
    slti $v0, $v0, 0x1FF7
    bne $v0, $zero, .L800B1F04
     nop
    lbu $v0, 0x1($a0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x4($v0)
    nop
    slti $v0, $v0, 0x1FF7
    bne $v0, $zero, .L800B1F54
     nop
    j .L800B2178
     ori $s0, $zero, 0x1
.L800B1F04:
    lbu $v0, 0x1($a0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x4($v0)
    nop
    slti $v0, $v0, 0x1FF7
    bne $v0, $zero, .L800B1F54
     nop
    lbu $v0, 0x2($a0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x4($v0)
    nop
    slti $v0, $v0, 0x1FF7
.L800B1F44:
    bne $v0, $zero, .L800B2178
     nop
    j .L800B2178
     ori $s0, $zero, 0x2
.L800B1F54:
    lw $v1, 0x24($sp)
    nop
    lbu $v0, 0x2($v1)
    lw $a0, 0x8($s1)
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    lh $v0, 0x4($v0)
    nop
    slti $v0, $v0, 0x1FF7
    bne $v0, $zero, .L800B2178
     nop
    lbu $v0, 0x0($v1)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    lh $v0, 0x4($v0)
    nop
    slti $v0, $v0, 0x1FF7
    bne $v0, $zero, .L800B2178
     nop
    j .L800B2178
     ori $s0, $zero, 0x4
.L800B1FAC:
    lbu $v0, 0x0($a0)
    lw $v1, 0x8($s1)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x0($v0)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L800B1FFC
     nop
    lbu $v0, 0x1($a0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x0($v0)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L800B203C
     nop
    j .L800B2178
     ori $s0, $zero, 0x1
.L800B1FFC:
    lbu $v0, 0x1($a0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x0($v0)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L800B203C
     nop
    lbu $v0, 0x2($a0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x0($v0)
    j .L800B2114
     slti $v0, $v0, 0xA
.L800B203C:
    lw $v1, 0x24($sp)
    nop
    lbu $v0, 0x2($v1)
    lw $a0, 0x8($s1)
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    lh $v0, 0x0($v0)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L800B2178
     nop
    lbu $v0, 0x0($v1)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    lh $v0, 0x0($v0)
    j .L800B216C
     slti $v0, $v0, 0xA
.L800B2084:
    lbu $v0, 0x0($a0)
    lw $v1, 0x8($s1)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x4($v0)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L800B20D4
     nop
    lbu $v0, 0x1($a0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x4($v0)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L800B2124
     nop
    j .L800B2178
     ori $s0, $zero, 0x1
.L800B20D4:
    lbu $v0, 0x1($a0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x4($v0)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L800B2124
     nop
    lbu $v0, 0x2($a0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lh $v0, 0x4($v0)
    nop
    slti $v0, $v0, 0xA
.L800B2114:
    beq $v0, $zero, .L800B2178
     nop
    j .L800B2178
     ori $s0, $zero, 0x2
.L800B2124:
    lw $v1, 0x24($sp)
    nop
    lbu $v0, 0x2($v1)
    lw $a0, 0x8($s1)
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    lh $v0, 0x4($v0)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L800B2178
     nop
    lbu $v0, 0x0($v1)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    lh $v0, 0x4($v0)
    nop
    slti $v0, $v0, 0xA
.L800B216C:
    beq $v0, $zero, .L800B2178
     nop
    ori $s0, $zero, 0x4
.L800B2178:
    bne $s0, $zero, .L800B2188
     nop
    jal ReportWorldError
     ori $a0, $zero, 0x48
.L800B2188:
    lui $v0, %hi(chocobo_path_last)
    lw $v0, %lo(chocobo_path_last)($v0)
    lw $v1, 0x24($sp)
    sw $s1, 0x0($v0)
    sw $v1, 0x4($v0)
    sb $s0, 0x8($v0)
    lui $at, %hi(chocobo_path_crossing)
    sw $zero, %lo(chocobo_path_crossing)($at)
    j .L800B21CC
     nop
.L800B21B0:
    jal ReportWorldError
     ori $a0, $zero, 0x49
    j .L800B21CC
     nop
.L800B21C0:
    addiu $v0, $zero, -0x1
.L800B21C4:
    lui $at, %hi(chocobo_path_crossing)
    sw $v0, %lo(chocobo_path_crossing)($at)
.L800B21CC:
    lw $ra, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine world 800B21E4 StartChocoboPath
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
    beq $v0, $zero, .L800B2210
     sw $ra, 0x24($sp)
    addiu $v0, $v0, -0x2
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800B22D0
     nop
.L800B2210:
    lui $v0, %hi(chocobo_path)
    addiu $v0, $v0, %lo(chocobo_path)
    lui $at, %hi(chocobo_path_last)
    sw $v0, %lo(chocobo_path_last)($at)
    sw $a0, 0x0($v0)
    lui $v0, %hi(chocobo_path_meshes)
    addiu $v0, $v0, %lo(chocobo_path_meshes)
    lui $at, %hi(D_8010C840)
    sw $s0, %lo(D_8010C840)($at)
    lui $at, %hi(D_8010C844)
    sb $zero, %lo(D_8010C844)($at)
    lui $at, %hi(chocobo_path_end)
    sw $zero, %lo(chocobo_path_end)($at)
    lui $at, %hi(chocobo_path_crossing)
    sw $zero, %lo(chocobo_path_crossing)($at)
    lui $at, %hi(chocobo_path_meshes_end)
    sw $v0, %lo(chocobo_path_meshes_end)($at)
    jal ClearPathMarks
     nop
    beq $s0, $zero, .L800B2278
     ori $v0, $zero, 0x1
    lbu $v0, 0xB($s0)
    nop
    ori $v0, $v0, 0x40
    sb $v0, 0xB($s0)
    ori $v0, $zero, 0x1
.L800B2278:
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
    bne $v0, $zero, .L800B22C8
     addu $a0, $zero, $zero
    lui $v1, 0xFFFE
    lw $v0, 0x18($sp)
    ori $v1, $v1, 0x4000
    addu $v0, $v0, $v1
    sltu $v0, $a1, $v0
    xori $a0, $v0, 0x1
.L800B22C8:
    lui $at, %hi(chocobo_path_by_farm)
    sw $a0, %lo(chocobo_path_by_farm)($at)
.L800B22D0:
    lw $ra, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine world 800B2304 GetBestPathEdge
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
    beq $a0, $zero, .L800B2440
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
    j .L800B244C
     sra $s4, $v0, 16
.L800B2440:
    jal GetWorldViewAngle
     nop
    addu $s4, $v0, $zero
.L800B244C:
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
    bne $v0, $zero, .L800B24D8
     addiu $a0, $sp, 0x10
    ori $v0, $zero, 0x1000
    subu $s2, $v0, $s2
.L800B24D8:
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
    bne $v0, $zero, .L800B2564
     slt $v0, $v1, $s2
    ori $v0, $zero, 0x1000
    subu $v1, $v0, $v1
    slt $v0, $v1, $s2
.L800B2564:
    beq $v0, $zero, .L800B2574
     addiu $a0, $sp, 0x10
    addu $s2, $v1, $zero
    ori $s5, $zero, 0x2
.L800B2574:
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
    bne $v0, $zero, .L800B2600
     slt $v0, $v1, $s2
    ori $v0, $zero, 0x1000
    subu $v1, $v0, $v1
    slt $v0, $v1, $s2
.L800B2600:
    beq $v0, $zero, .L800B2610
     addu $v0, $s5, $zero
    ori $s5, $zero, 0x4
    addu $v0, $s5, $zero
.L800B2610:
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
