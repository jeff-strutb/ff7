# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800A59A0 ResetWorldUnpackQueue
# WHAT IT DOES: Sets the list of meshes that wait for their section up.
# HOW: Chains the 64 records to the list of free ones.
# Entry: nothing. Exit: the lists are ready.
.section .text.ResetWorldUnpackQueue, "ax", @progbits
.globl ResetWorldUnpackQueue
ResetWorldUnpackQueue:
    addu $a0, $zero, $zero
    lui $a1, %hi(D_800E5804)
    addiu $a1, $a1, %lo(D_800E5804)
    sll $v0, $a0, 16
.L800A59B0:
    sra $v0, $v0, 13
    addu $v1, $v0, $a1
    lui $at, %hi(mesh_request_records)
    addiu $at, $at, %lo(mesh_request_records)
    addu $at, $at, $v0
    sw $v1, 0x0($at)
    addiu $v0, $a0, 0x1
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    slti $v0, $v1, 0x3F
    bne $v0, $zero, .L800A59B0
     sll $v0, $a0, 16
    sll $v0, $v1, 3
    lui $at, %hi(mesh_request_records)
    addiu $at, $at, %lo(mesh_request_records)
    addu $at, $at, $v0
    sw $zero, 0x0($at)
    lui $v0, %hi(mesh_request_records)
    addiu $v0, $v0, %lo(mesh_request_records)
    lui $at, %hi(free_mesh_requests)
    sw $v0, %lo(free_mesh_requests)($at)
    lui $at, %hi(mesh_requests)
    sw $zero, %lo(mesh_requests)($at)
    lui $at, %hi(first_meshes_are_done)
    sw $zero, %lo(first_meshes_are_done)($at)
    jr $ra
     nop

# @routine world 800A5A20 FindLoadedWorldBlock
# WHAT IT DOES: Finds a section among the ready ones.
# HOW: The one found comes to the front of the list, so that its place is not soon taken for another.
# Entry: the section's number. Exit: the section, or NULL.
.section .text.FindLoadedWorldBlock, "ax", @progbits
.globl FindLoadedWorldBlock
FindLoadedWorldBlock:
    lui $a1, %hi(ready_sections)
    lw $a1, %lo(ready_sections)($a1)
    nop
    beq $a1, $zero, .L800A5A8C
     addu $a2, $zero, $zero
    sll $v0, $a0, 16
    sra $v1, $v0, 16
.L800A5A3C:
    lh $v0, 0x4($a1)
    nop
    beq $v0, $v1, .L800A5A60
     nop
    addu $a2, $a1, $zero
    lw $a1, 0x0($a1)
    nop
    bne $a1, $zero, .L800A5A3C
     nop
.L800A5A60:
    beq $a1, $zero, .L800A5A8C
     nop
    beq $a2, $zero, .L800A5A8C
     nop
    lw $v0, 0x0($a1)
    lui $v1, %hi(ready_sections)
    lw $v1, %lo(ready_sections)($v1)
    lui $at, %hi(ready_sections)
    sw $a1, %lo(ready_sections)($at)
    sw $v0, 0x0($a2)
    sw $v1, 0x0($a1)
.L800A5A8C:
    jr $ra
     addu $v0, $a1, $zero

# @routine world 800A5A94 IsWorldBlockPending
# WHAT IT DOES: Tells whether a section already has a place and is still to be read.
# HOW: Looks for its number in the list.
# Entry: the section's number. Exit: 1 or 0.
.section .text.IsWorldBlockPending, "ax", @progbits
.globl IsWorldBlockPending
IsWorldBlockPending:
    lui $v1, %hi(unread_sections)
    lw $v1, %lo(unread_sections)($v1)
    nop
    beq $v1, $zero, .L800A5AD0
     nop
    sll $v0, $a0, 16
    sra $a0, $v0, 16
.L800A5AB0:
    lh $v0, 0x4($v1)
    nop
    beq $v0, $a0, .L800A5AD0
     nop
    lw $v1, 0x0($v1)
    nop
    bne $v1, $zero, .L800A5AB0
     nop
.L800A5AD0:
    jr $ra
     sltu $v0, $zero, $v1

# @routine world 800A5AD8 QueueWorldMeshUnpack
# WHAT IT DOES: Asks for a mesh to be unpacked.
# HOW: Nothing happens when one for the same place is already asked for. Else a free record goes to the front of
#      the list.
# Entry: the mesh. Exit: nothing.
.section .text.QueueWorldMeshUnpack, "ax", @progbits
.globl QueueWorldMeshUnpack
QueueWorldMeshUnpack:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(mesh_requests)
    lw $a0, %lo(mesh_requests)($a0)
    nop
    beq $a0, $zero, .L800A5B2C
     sw $ra, 0x14($sp)
    lw $v1, 0x10($s0)
.L800A5AFC:
    lw $v0, 0x4($a0)
    nop
    lw $v0, 0x10($v0)
    nop
    beq $v0, $v1, .L800A5B24
     nop
    lw $a0, 0x0($a0)
    nop
    bne $a0, $zero, .L800A5AFC
     nop
.L800A5B24:
    bne $a0, $zero, .L800A5B74
     nop
.L800A5B2C:
    lui $v0, %hi(free_mesh_requests)
    lw $v0, %lo(free_mesh_requests)($v0)
    nop
    bne $v0, $zero, .L800A5B48
     nop
    jal ReportWorldError
     ori $a0, $zero, 0x16
.L800A5B48:
    lui $a0, %hi(free_mesh_requests)
    lw $a0, %lo(free_mesh_requests)($a0)
    lui $v0, %hi(mesh_requests)
    lw $v0, %lo(mesh_requests)($v0)
    lw $v1, 0x0($a0)
    sw $v0, 0x0($a0)
    lui $at, %hi(mesh_requests)
    sw $a0, %lo(mesh_requests)($at)
    sw $s0, 0x4($a0)
    lui $at, %hi(free_mesh_requests)
    sw $v1, %lo(free_mesh_requests)($at)
.L800A5B74:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A5B88 QueueWorldBlockMeshes
# WHAT IT DOES: Asks for the waiting meshes of a section that has just been read.
# HOW: Goes through the meshes that wait.
# Entry: the section. Exit: nothing.
.section .text.QueueWorldBlockMeshes, "ax", @progbits
.globl QueueWorldBlockMeshes
QueueWorldBlockMeshes:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    lui $s0, %hi(waiting_meshes)
    lw $s0, %lo(waiting_meshes)($s0)
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    beq $s0, $zero, .L800A5BF0
     sw $ra, 0x18($sp)
.L800A5BA8:
    lhu $v0, 0x12($s0)
    lhu $v1, 0x10($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 18
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    sll $v1, $v1, 16
    sra $v1, $v1, 18
    lh $v0, 0x4($s1)
    addu $a0, $a0, $v1
    bne $a0, $v0, .L800A5BE0
     nop
    jal QueueWorldMeshUnpack
     addu $a0, $s0, $zero
.L800A5BE0:
    lw $s0, 0x0($s0)
    nop
    bne $s0, $zero, .L800A5BA8
     nop
.L800A5BF0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine world 800A5C08 UnpackWorldMesh
# WHAT IT DOES: Unpacks data.
# HOW: The packed data begins with its length. A byte of flags follows for each eight parts, lowest bit first.
#      1 is a byte as it stands. 0 is a copy of 3 to 18 bytes from the last 4096 written; what lies
#      before the start counts as 0.
# Entry: the packed data and where it goes. Exit: nothing.
.section .text.UnpackWorldMesh, "ax", @progbits
.globl UnpackWorldMesh
UnpackWorldMesh:
    addu $a2, $a0, $zero
    addu $a3, $zero, $zero
    lw $v0, 0x0($a2)
    addu $t1, $a1, $zero
    addu $v0, $a2, $v0
    addiu $t2, $v0, 0x3
    addiu $a2, $a2, 0x4
.L800A5C24:
    bne $a3, $zero, .L800A5C44
     andi $v0, $t0, 0x1
    sltu $v0, $a2, $t2
    beq $v0, $zero, .L800A5CF8
     ori $a3, $zero, 0x8
    lbu $t0, 0x0($a2)
    addiu $a2, $a2, 0x1
    andi $v0, $t0, 0x1
.L800A5C44:
    beq $v0, $zero, .L800A5C68
     sltu $v0, $a2, $t2
    beq $v0, $zero, .L800A5CF8
     nop
    lbu $v0, 0x0($a2)
    addiu $a2, $a2, 0x1
    sb $v0, 0x0($a1)
    j .L800A5CEC
     addiu $a1, $a1, 0x1
.L800A5C68:
    beq $v0, $zero, .L800A5CF8
     nop
    lbu $a0, 0x0($a2)
    addiu $a2, $a2, 0x1
    lbu $v1, 0x0($a2)
    addiu $a2, $a2, 0x1
    andi $v0, $v1, 0xF0
    sll $v0, $v0, 4
    or $a0, $a0, $v0
    subu $v0, $a1, $t1
    addiu $v0, $v0, 0xFEE
    subu $v0, $v0, $a0
    andi $v0, $v0, 0xFFF
    subu $a0, $a1, $v0
    andi $v1, $v1, 0xF
    addu $v1, $a1, $v1
    sltu $v0, $a0, $t1
    beq $v0, $zero, .L800A5CE0
     addiu $v1, $v1, 0x3
.L800A5CB4:
    sb $zero, 0x0($a1)
    addiu $a0, $a0, 0x1
    sltu $v0, $a0, $t1
    bne $v0, $zero, .L800A5CB4
     addiu $a1, $a1, 0x1
    j .L800A5CE4
     sltu $v0, $a1, $v1
.L800A5CD0:
    lbu $v0, 0x0($a0)
    addiu $a0, $a0, 0x1
    sb $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
.L800A5CE0:
    sltu $v0, $a1, $v1
.L800A5CE4:
    bne $v0, $zero, .L800A5CD0
     nop
.L800A5CEC:
    sra $t0, $t0, 1
    j .L800A5C24
     addiu $a3, $a3, -0x1
.L800A5CF8:
    jr $ra
     nop

# @routine world 800A5D00 PrepareWorldMesh
# WHAT IT DOES: Unpacks a mesh from its section.
# HOW: A section begins with the offsets of its 16 meshes. Each mesh has its own memory of 0x1200 bytes, by the
#      place of its record. The record gets the addresses of the triangles, the corners and the normals.
# Entry: the mesh and the section. Exit: the mesh can be drawn.
.section .text.PrepareWorldMesh, "ax", @progbits
.globl PrepareWorldMesh
PrepareWorldMesh:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    lui $v0, %hi(world_section_places)
    addiu $v0, $v0, %lo(world_section_places)
    subu $a1, $a1, $v0
    sra $a1, $a1, 3
    sll $a2, $a1, 1
    addu $a2, $a2, $a1
    sll $a2, $a2, 3
    subu $a2, $a2, $a1
    sll $a2, $a2, 11
    lui $v1, %hi(world_mesh_records)
    addiu $v1, $v1, %lo(world_mesh_records)
    subu $v1, $s1, $v1
    lui $v0, %hi(worldBlockBuffer)
    lw $v0, %lo(worldBlockBuffer)($v0)
    lui $a1, %hi(unpacked_meshes)
    addiu $a1, $a1, %lo(unpacked_meshes)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    addu $a2, $a2, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v1, $v0, 4
    addu $v0, $v0, $v1
    sll $v1, $v0, 8
    addu $v0, $v0, $v1
    sll $v1, $v0, 16
    addu $v0, $v0, $v1
    subu $v0, $zero, $v0
    sra $v0, $v0, 3
    sll $s0, $v0, 3
    addu $s0, $s0, $v0
    sll $s0, $s0, 9
    addu $s0, $s0, $a1
    lhu $v0, 0x12($s1)
    lhu $v1, 0x10($s1)
    andi $v0, $v0, 0x3
    sll $v0, $v0, 2
    andi $v1, $v1, 0x3
    or $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    lw $a0, 0x0($v0)
    addu $a1, $s0, $zero
    srl $a0, $a0, 2
    sll $a0, $a0, 2
    jal UnpackWorldMesh
     addu $a0, $a2, $a0
    addiu $v0, $s0, 0x4
    sw $v0, 0x4($s1)
    lhu $v0, 0x0($s0)
    nop
    sh $v0, 0x14($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lw $v0, 0x4($s1)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sw $v1, 0x8($s1)
    lh $v0, 0x2($s0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sw $v0, 0xC($s1)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine world 800A5E28 UnpackWorldMeshes
# WHAT IT DOES: Unpacks the meshes asked for whose section is ready.
# HOW: The mesh goes to the ready ones and its request is free again. The first time all are done in one call,
#      after that one in each frame.
# Entry: nothing. Exit: nothing.
.section .text.UnpackWorldMeshes, "ax", @progbits
.globl UnpackWorldMeshes
UnpackWorldMeshes:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    lui $s0, %hi(mesh_requests)
    lw $s0, %lo(mesh_requests)($s0)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    beq $s0, $zero, .L800A5F8C
     sw $s1, 0x14($sp)
.L800A5E48:
    lw $v0, 0x4($s0)
    nop
    bne $v0, $zero, .L800A5E64
     addu $s2, $s0, $zero
    jal ReportWorldError
     ori $a0, $zero, 0xC
    lw $v0, 0x4($s0)
.L800A5E64:
    lui $a1, %hi(ready_sections)
    lw $a1, %lo(ready_sections)($a1)
    lhu $v1, 0x12($v0)
    lhu $v0, 0x10($v0)
    sll $v1, $v1, 16
    sra $v1, $v1, 18
    sll $a0, $v1, 3
    addu $a0, $a0, $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 18
    beq $a1, $zero, .L800A5F6C
     addu $a0, $a0, $v0
.L800A5E94:
    lh $v0, 0x4($a1)
    nop
    beq $v0, $a0, .L800A5EB4
     nop
    lw $a1, 0x0($a1)
    nop
    bne $a1, $zero, .L800A5E94
     nop
.L800A5EB4:
    beq $a1, $zero, .L800A5F6C
     nop
    lw $a0, 0x4($s2)
    jal PrepareWorldMesh
     addu $s1, $zero, $zero
    lui $s0, %hi(waiting_meshes)
    lw $s0, %lo(waiting_meshes)($s0)
    nop
    beq $s0, $zero, .L800A5F08
     nop
    lw $v0, 0x4($s2)
.L800A5EE0:
    nop
    beq $s0, $v0, .L800A5F00
     nop
    addu $s1, $s0, $zero
    lw $s0, 0x0($s0)
    nop
    bne $s0, $zero, .L800A5EE0
     nop
.L800A5F00:
    bne $s0, $zero, .L800A5F10
     nop
.L800A5F08:
    jal ReportWorldError
     ori $a0, $zero, 0x17
.L800A5F10:
    beq $s1, $zero, .L800A5F24
     nop
    lw $v0, 0x0($s0)
    j .L800A5F34
     sw $v0, 0x0($s1)
.L800A5F24:
    lw $v0, 0x0($s0)
    nop
    lui $at, %hi(waiting_meshes)
    sw $v0, %lo(waiting_meshes)($at)
.L800A5F34:
    lui $v0, %hi(ready_meshes)
    lw $v0, %lo(ready_meshes)($v0)
    nop
    sw $v0, 0x0($s0)
    lw $v1, 0x0($s2)
    lui $v0, %hi(free_mesh_requests)
    lw $v0, %lo(free_mesh_requests)($v0)
    lui $at, %hi(ready_meshes)
    sw $s0, %lo(ready_meshes)($at)
    lui $at, %hi(free_mesh_requests)
    sw $s2, %lo(free_mesh_requests)($at)
    sw $v0, 0x0($s2)
    lui $at, %hi(mesh_requests)
    sw $v1, %lo(mesh_requests)($at)
.L800A5F6C:
    lui $s0, %hi(mesh_requests)
    lw $s0, %lo(mesh_requests)($s0)
    lui $v0, %hi(first_meshes_are_done)
    lw $v0, %lo(first_meshes_are_done)($v0)
    beq $s0, $zero, .L800A5F8C
     nop
    beq $v0, $zero, .L800A5E48
     nop
.L800A5F8C:
    ori $v0, $zero, 0x1
    lui $at, %hi(first_meshes_are_done)
    sw $v0, %lo(first_meshes_are_done)($at)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine world 800A5FB4 DropOldWorldMeshes
# WHAT IT DOES: Counts the meshes that wait for their section, and gives up those that wait too long.
# HOW: Each gets one frame older. After 150 frames its record and its request are free again.
# Entry: nothing. Exit: how many still wait.
.section .text.DropOldWorldMeshes, "ax", @progbits
.globl DropOldWorldMeshes
DropOldWorldMeshes:
    addu $a3, $zero, $zero
    lui $a0, %hi(waiting_meshes)
    lw $a0, %lo(waiting_meshes)($a0)
    nop
    beq $a0, $zero, .L800A60D0
     addu $a2, $zero, $zero
.L800A5FCC:
    lhu $v0, 0x16($a0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x96
    bne $v0, $zero, .L800A60BC
     sh $v1, 0x16($a0)
    beq $a2, $zero, .L800A6000
     nop
    lw $v0, 0x0($a0)
    j .L800A6010
     sw $v0, 0x0($a2)
.L800A6000:
    lw $v0, 0x0($a0)
    nop
    lui $at, %hi(waiting_meshes)
    sw $v0, %lo(waiting_meshes)($at)
.L800A6010:
    lui $v1, %hi(mesh_requests)
    lw $v1, %lo(mesh_requests)($v1)
    lui $v0, %hi(free_meshes)
    lw $v0, %lo(free_meshes)($v0)
    addu $a1, $zero, $zero
    lui $at, %hi(free_meshes)
    sw $a0, %lo(free_meshes)($at)
    beq $v1, $zero, .L800A6098
     sw $v0, 0x0($a0)
.L800A6034:
    lw $v0, 0x4($v1)
    nop
    beq $v0, $a0, .L800A6058
     nop
    addu $a1, $v1, $zero
    lw $v1, 0x0($v1)
    nop
    bne $v1, $zero, .L800A6034
     nop
.L800A6058:
    beq $v1, $zero, .L800A6098
     nop
    beq $a1, $zero, .L800A6074
     nop
    lw $v0, 0x0($v1)
    j .L800A6084
     sw $v0, 0x0($a1)
.L800A6074:
    lw $v0, 0x0($v1)
    nop
    lui $at, %hi(mesh_requests)
    sw $v0, %lo(mesh_requests)($at)
.L800A6084:
    lui $v0, %hi(free_mesh_requests)
    lw $v0, %lo(free_mesh_requests)($v0)
    lui $at, %hi(free_mesh_requests)
    sw $v1, %lo(free_mesh_requests)($at)
    sw $v0, 0x0($v1)
.L800A6098:
    beq $a2, $zero, .L800A60AC
     nop
    lw $a0, 0x0($a2)
    j .L800A60C8
     nop
.L800A60AC:
    lui $a0, %hi(waiting_meshes)
    lw $a0, %lo(waiting_meshes)($a0)
    j .L800A60C8
     nop
.L800A60BC:
    addu $a2, $a0, $zero
    lw $a0, 0x0($a0)
    addiu $a3, $a3, 0x1
.L800A60C8:
    bne $a0, $zero, .L800A5FCC
     nop
.L800A60D0:
    jr $ra
     addu $v0, $a3, $zero

# @routine world 800A60D8 ResetWorldMeshes
# WHAT IT DOES: Sets the lists of meshes up.
# HOW: Chains the 32 records to the list of free ones. None is ready and none waits.
# Entry: nothing. Exit: the lists are ready.
.section .text.ResetWorldMeshes, "ax", @progbits
.globl ResetWorldMeshes
ResetWorldMeshes:
    addu $a0, $zero, $zero
    lui $a1, %hi(D_80109A20)
    addiu $a1, $a1, %lo(D_80109A20)
.L800A60E4:
    sll $v1, $a0, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v1, $v0, $a1
    lui $at, %hi(world_mesh_records)
    addiu $at, $at, %lo(world_mesh_records)
    addu $at, $at, $v0
    sw $v1, 0x0($at)
    addiu $v0, $a0, 0x1
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    slti $v0, $v1, 0x1F
    bne $v0, $zero, .L800A60E4
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(world_mesh_records)
    addiu $at, $at, %lo(world_mesh_records)
    addu $at, $at, $v0
    sw $zero, 0x0($at)
    lui $v0, %hi(world_mesh_records)
    addiu $v0, $v0, %lo(world_mesh_records)
    lui $at, %hi(free_meshes)
    sw $v0, %lo(free_meshes)($at)
    lui $at, %hi(waiting_meshes)
    sw $zero, %lo(waiting_meshes)($at)
    lui $at, %hi(ready_meshes)
    sw $zero, %lo(ready_meshes)($at)
    jr $ra
     nop

# @routine world 800A6168 FindVisibleWorldMeshes
# WHAT IT DOES: Finds which of the 25 meshes round a place the view can see.
# HOW: The nine nearest always count. Of the others, those between two lines count that go out from the place, 79
#      degrees to the left and to the right of the view. The sign of the cross product tells the side.
# Entry: the place, the angle of the view, and the table to fill, rows first. Exit: 1 for each mesh in view.
.section .text.FindVisibleWorldMeshes, "ax", @progbits
.globl FindVisibleWorldMeshes
FindVisibleWorldMeshes:
    addiu $sp, $sp, -0xE0
    sw $s4, 0xC8($sp)
    addu $s4, $a0, $zero
    sw $s0, 0xB8($sp)
    addu $s0, $a1, $zero
    sw $s7, 0xD4($sp)
    addu $s7, $a2, $zero
    sw $ra, 0xD8($sp)
    sw $s6, 0xD0($sp)
    sw $s5, 0xCC($sp)
    sw $s3, 0xC4($sp)
    sw $s2, 0xC0($sp)
    sw $s1, 0xBC($sp)
    lui $a1, %hi(D_800A01D8)
    addiu $a1, $a1, %lo(D_800A01D8)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x33($sp)
    swr $v0, 0x30($sp)
    swl $v1, 0x37($sp)
    swr $v1, 0x34($sp)
    lui $a1, %hi(D_800A01E0)
    addiu $a1, $a1, %lo(D_800A01E0)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x3B($sp)
    swr $v0, 0x38($sp)
    swl $v1, 0x3F($sp)
    swr $v1, 0x3C($sp)
    lui $a1, %hi(D_800A01E8)
    addiu $a1, $a1, %lo(D_800A01E8)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0xA0($sp)
    sw $v1, 0xA4($sp)
    sw $a0, 0xA8($sp)
    lw $v0, 0xC($a1)
    nop
    sw $v0, 0xAC($sp)
    addiu $a0, $sp, 0x10
    jal TransMatrix
     addiu $a1, $sp, 0xA0
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addiu $s3, $sp, 0x38
    addu $a0, $s3, $zero
    addiu $a1, $sp, 0x10
    subu $s0, $zero, $s0
    addiu $v0, $s0, 0x380
    jal RotMatrix
     sh $v0, 0x3A($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    addiu $s2, $sp, 0x30
    addu $a0, $s2, $zero
    addiu $a1, $sp, 0x80
    addiu $s1, $sp, 0xB0
    jal RotTrans
     addu $a2, $s1, $zero
    addu $a0, $s3, $zero
    addiu $a1, $sp, 0x10
    addiu $s0, $s0, -0x380
    jal RotMatrix
     sh $s0, 0x3A($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $s2, $zero
    addiu $a1, $sp, 0x90
    jal RotTrans
     addu $a2, $s1, $zero
    lw $v0, 0x0($s4)
    addiu $s6, $zero, -0x2
    sw $zero, 0x44($sp)
    andi $v0, $v0, 0x1FFF
    addiu $v0, $v0, -0x1000
    sw $v0, 0x40($sp)
    lw $v0, 0x8($s4)
    addiu $s4, $sp, 0x50
    sw $zero, 0x54($sp)
    andi $v0, $v0, 0x1FFF
    addiu $v0, $v0, -0x1000
    sw $v0, 0x48($sp)
    addiu $s1, $zero, -0x2
.L800A62C8:
    sll $v0, $s6, 16
    sra $s2, $v0, 16
    bgez $s2, .L800A62DC
     addu $v0, $s2, $zero
    subu $v0, $zero, $v0
.L800A62DC:
    slti $s5, $v0, 0x2
    sll $v0, $s2, 2
    addu $v0, $v0, $s2
    sll $v0, $v0, 2
    addu $s3, $v0, $s7
    sll $v0, $s1, 16
.L800A62F4:
    sra $v1, $v0, 16
    bgez $v1, .L800A6304
     addu $v0, $v1, $zero
    subu $v0, $zero, $v0
.L800A6304:
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L800A6328
     addiu $a0, $sp, 0x80
    beq $s5, $zero, .L800A6328
     sll $v0, $v1, 2
    addu $v0, $s3, $v0
    ori $v1, $zero, 0x1
    j .L800A6394
     sw $v1, 0x30($v0)
.L800A6328:
    addu $a1, $s4, $zero
    sll $s0, $s1, 16
    sra $s0, $s0, 16
    lw $v1, 0x40($sp)
    sll $v0, $s0, 13
    subu $v0, $v0, $v1
    lw $v1, 0x48($sp)
    addiu $a2, $sp, 0x60
    sw $v0, 0x50($sp)
    sll $v0, $s2, 13
    subu $v0, $v0, $v1
    jal OuterProduct12
     sw $v0, 0x58($sp)
    addiu $a0, $sp, 0x90
    addu $a1, $s4, $zero
    jal OuterProduct12
     addiu $a2, $sp, 0x70
    addu $v1, $zero, $zero
    sll $s0, $s0, 2
    lw $v0, 0x64($sp)
    nop
    bgez $v0, .L800A6390
     addu $a0, $s3, $s0
    lw $v0, 0x74($sp)
    nop
    slt $v1, $zero, $v0
.L800A6390:
    sw $v1, 0x30($a0)
.L800A6394:
    addiu $v0, $s1, 0x1
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L800A62F4
     sll $v0, $s1, 16
    addiu $v0, $s6, 0x1
    addu $s6, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L800A62C8
     addiu $s1, $zero, -0x2
    lw $ra, 0xD8($sp)
    lw $s7, 0xD4($sp)
    lw $s6, 0xD0($sp)
    lw $s5, 0xCC($sp)
    lw $s4, 0xC8($sp)
    lw $s3, 0xC4($sp)
    lw $s2, 0xC0($sp)
    lw $s1, 0xBC($sp)
    lw $s0, 0xB8($sp)
    addiu $sp, $sp, 0xE0
    jr $ra
     nop

# @routine world 800A63FC GetWorldMeshOffset
# WHAT IT DOES: Gives how far a mesh lies from a column and row, and whether that is within two.
# HOW: The map has no edge, so the shorter way round counts.
# Entry: the mesh, the column and row, and where the two distances go. Exit: 1 when both are at most 2.
.section .text.GetWorldMeshOffset, "ax", @progbits
.globl GetWorldMeshOffset
GetWorldMeshOffset:
    lhu $v0, 0x10($a0)
    lw $t0, 0x10($sp)
    subu $v1, $v0, $a1
    sll $v0, $v1, 16
    sra $a1, $v0, 16
    slti $v0, $a1, 0x13
    bne $v0, $zero, .L800A6424
     sh $v1, 0x0($a3)
    j .L800A6430
     addiu $v0, $v1, -0x24
.L800A6424:
    slti $v0, $a1, -0x12
    beq $v0, $zero, .L800A6434
     addiu $v0, $v1, 0x24
.L800A6430:
    sh $v0, 0x0($a3)
.L800A6434:
    lhu $v0, 0x12($a0)
    nop
    subu $a2, $v0, $a2
    sll $v0, $a2, 16
    sra $v1, $v0, 16
    slti $v0, $v1, 0xF
    bne $v0, $zero, .L800A645C
     sh $a2, 0x0($t0)
    j .L800A6468
     addiu $v0, $a2, -0x1C
.L800A645C:
    slti $v0, $v1, -0xE
    beq $v0, $zero, .L800A646C
     addiu $v0, $a2, 0x1C
.L800A6468:
    sh $v0, 0x0($t0)
.L800A646C:
    lh $v0, 0x0($a3)
    nop
    bgez $v0, .L800A6480
     nop
    subu $v0, $zero, $v0
.L800A6480:
    slti $v0, $v0, 0x3
    beq $v0, $zero, .L800A64A4
     addu $v1, $zero, $zero
    lh $v0, 0x0($t0)
    nop
    bgez $v0, .L800A64A0
     nop
    subu $v0, $zero, $v0
.L800A64A0:
    slti $v1, $v0, 0x3
.L800A64A4:
    jr $ra
     addu $v0, $v1, $zero

# @routine world 800A64AC RequestWorldMeshesAround
# WHAT IT DOES: Asks for the meshes round a place that the view can see and that are not there.
# HOW: Not while 16 or more wait. The meshes in view that are ready or already wait are struck out. Each of the others
#      gets a record. When its section is ready it is asked for at once. Else the section is asked for,
#      unless it is already on its way.
# Entry: the place and the angle of the view. Exit: nothing.
.section .text.RequestWorldMeshesAround, "ax", @progbits
.globl RequestWorldMeshesAround
RequestWorldMeshesAround:
    addiu $sp, $sp, -0xA8
    sw $s0, 0x90($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x94($sp)
    addu $s1, $a1, $zero
    sw $ra, 0xA0($sp)
    sw $s3, 0x9C($sp)
    jal DropOldWorldMeshes
     sw $s2, 0x98($sp)
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L800A6788
     addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    addiu $a2, $sp, 0x80
    jal GetWorldMeshPlace
     addiu $a3, $sp, 0x82
    addu $a0, $s0, $zero
    sll $a1, $s1, 16
    sra $a1, $a1, 16
    jal FindVisibleWorldMeshes
     addiu $a2, $sp, 0x18
    lui $s1, %hi(ready_meshes)
    lw $s1, %lo(ready_meshes)($s1)
    nop
    beq $s1, $zero, .L800A6570
     addu $a0, $s1, $zero
.L800A6514:
    addiu $a3, $sp, 0x84
    lh $a1, 0x80($sp)
    lh $a2, 0x82($sp)
    addiu $v0, $sp, 0x86
    jal GetWorldMeshOffset
     sw $v0, 0x10($sp)
    beq $v0, $zero, .L800A6560
     nop
    lh $v1, 0x86($sp)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v1, $sp, $v0
    lh $v0, 0x84($sp)
    addiu $v1, $v1, 0x40
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sw $zero, 0x8($v0)
.L800A6560:
    lw $s1, 0x0($s1)
    nop
    bne $s1, $zero, .L800A6514
     addu $a0, $s1, $zero
.L800A6570:
    lui $s1, %hi(waiting_meshes)
    lw $s1, %lo(waiting_meshes)($s1)
    nop
    beq $s1, $zero, .L800A65E0
     addu $a0, $s1, $zero
.L800A6584:
    addiu $a3, $sp, 0x84
    lh $a1, 0x80($sp)
    lh $a2, 0x82($sp)
    addiu $v0, $sp, 0x86
    jal GetWorldMeshOffset
     sw $v0, 0x10($sp)
    beq $v0, $zero, .L800A65D0
     nop
    lh $v1, 0x86($sp)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v1, $sp, $v0
    lh $v0, 0x84($sp)
    addiu $v1, $v1, 0x40
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sw $zero, 0x8($v0)
.L800A65D0:
    lw $s1, 0x0($s1)
    nop
    bne $s1, $zero, .L800A6584
     addu $a0, $s1, $zero
.L800A65E0:
    sh $zero, 0x86($sp)
.L800A65E4:
    sh $zero, 0x84($sp)
.L800A65E8:
    lh $v0, 0x86($sp)
    lh $a0, 0x84($sp)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addiu $v0, $sp, 0x18
    addu $v1, $v1, $v0
    sll $v0, $a0, 2
    addu $v0, $v0, $v1
    lw $v0, 0x0($v0)
    nop
    beq $v0, $zero, .L800A6740
     nop
    lhu $v0, 0x80($sp)
    nop
    addu $a0, $a0, $v0
    addiu $v0, $a0, -0x2
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bgez $v0, .L800A6648
     slti $v0, $v0, 0x24
    j .L800A6654
     addiu $s3, $a0, 0x22
.L800A6648:
    bne $v0, $zero, .L800A6654
     nop
    addiu $s3, $a0, -0x26
.L800A6654:
    lhu $v1, 0x86($sp)
    lhu $v0, 0x82($sp)
    nop
    addu $v1, $v1, $v0
    addiu $v0, $v1, -0x2
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bgez $v0, .L800A6684
     slti $v0, $v0, 0x1C
    j .L800A6690
     addiu $s2, $v1, 0x1A
.L800A6684:
    bne $v0, $zero, .L800A6690
     nop
    addiu $s2, $v1, -0x1E
.L800A6690:
    jal TakeWorldMesh
     nop
    addu $s1, $v0, $zero
    beq $s1, $zero, .L800A6740
     sll $v0, $s2, 16
    sra $v0, $v0, 18
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v0, $s3, 16
    sra $v0, $v0, 18
    addu $v1, $v1, $v0
    sll $v0, $v1, 16
    sra $s0, $v0, 16
    addu $a0, $s0, $zero
    sh $s2, 0x12($s1)
    addu $s2, $v1, $zero
    jal FindLoadedWorldBlock
     sh $s3, 0x10($s1)
    beq $v0, $zero, .L800A66F0
     nop
    jal QueueWorldMeshUnpack
     addu $a0, $s1, $zero
    j .L800A6740
     nop
.L800A66F0:
    jal IsWorldBlockPending
     addu $a0, $s0, $zero
    bne $v0, $zero, .L800A6740
     nop
    lui $v0, %hi(free_wanted_sections)
    lw $v0, %lo(free_wanted_sections)($v0)
    nop
    bne $v0, $zero, .L800A671C
     nop
    jal ReportWorldError
     ori $a0, $zero, 0xF
.L800A671C:
    lui $a0, %hi(free_wanted_sections)
    lw $a0, %lo(free_wanted_sections)($a0)
    nop
    lw $v0, 0x0($a0)
    sh $s2, 0x4($a0)
    lui $at, %hi(free_wanted_sections)
    sw $v0, %lo(free_wanted_sections)($at)
    jal QueueWorldBlockRequest
     nop
.L800A6740:
    lhu $v0, 0x84($sp)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x84($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x5
    bne $v0, $zero, .L800A65E8
     nop
    lhu $v0, 0x86($sp)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x86($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x5
    bne $v0, $zero, .L800A65E4
     nop
.L800A6788:
    lw $ra, 0xA0($sp)
    lw $s3, 0x9C($sp)
    lw $s2, 0x98($sp)
    lw $s1, 0x94($sp)
    lw $s0, 0x90($sp)
    addiu $sp, $sp, 0xA8
    jr $ra
     nop

# @routine world 800A67A8 TakeWorldMesh
# WHAT IT DOES: Finds a record for a mesh.
# HOW: Takes a free one, else the last of the ready ones, which was not drawn for the longest time. The models
#      forget the ground of a mesh that is given up. The record goes to those that wait.
# Entry: nothing. Exit: the record, or NULL.
.section .text.TakeWorldMesh, "ax", @progbits
.globl TakeWorldMesh
TakeWorldMesh:
    lui $v0, %hi(free_meshes)
    lw $v0, %lo(free_meshes)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    beq $v0, $zero, .L800A67E0
     sw $ra, 0x14($sp)
    addu $s0, $v0, $zero
    lw $v0, 0x0($s0)
    nop
    lui $at, %hi(free_meshes)
    sw $v0, %lo(free_meshes)($at)
    j .L800A684C
     nop
.L800A67E0:
    lui $v0, %hi(ready_meshes)
    lw $v0, %lo(ready_meshes)($v0)
    nop
    beq $v0, $zero, .L800A684C
     nop
    addu $s0, $v0, $zero
    lw $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L800A6824
     addu $v1, $zero, $zero
.L800A6808:
    addu $v1, $s0, $zero
    lw $s0, 0x0($s0)
    nop
    lw $v0, 0x0($s0)
    nop
    bne $v0, $zero, .L800A6808
     nop
.L800A6824:
    beq $v1, $zero, .L800A6834
     nop
    j .L800A683C
     sw $zero, 0x0($v1)
.L800A6834:
    lui $at, %hi(ready_meshes)
    sw $zero, %lo(ready_meshes)($at)
.L800A683C:
    lh $a0, 0x10($s0)
    lh $a1, 0x12($s0)
    jal ForgetWorldMeshGround
     nop
.L800A684C:
    beq $s0, $zero, .L800A6870
     addu $v0, $s0, $zero
    lui $v0, %hi(waiting_meshes)
    lw $v0, %lo(waiting_meshes)($v0)
    lui $at, %hi(waiting_meshes)
    sw $s0, %lo(waiting_meshes)($at)
    sh $zero, 0x16($s0)
    sw $v0, 0x0($s0)
    addu $v0, $s0, $zero
.L800A6870:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
