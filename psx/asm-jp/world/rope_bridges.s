# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800B32D0 SetRopeBridges
# WHAT IT DOES: Puts back the state of the rope bridges from the save data.
# HOW: The three lower bytes are how much each swings, the upper one is the time.
# Entry: the packed state. Exit: the player is not moved by a bridge.
.section .text.SetRopeBridges, "ax", @progbits
.globl SetRopeBridges
SetRopeBridges:
    andi $v0, $a0, 0xFF
    lui $at, %hi(D_800C68BE)
    sh $v0, %lo(D_800C68BE)($at)
    srl $v0, $a0, 8
    andi $v0, $v0, 0xFF
    lui $at, %hi(D_800C68D2)
    sh $v0, %lo(D_800C68D2)($at)
    srl $v0, $a0, 16
    andi $v0, $v0, 0xFF
    srl $a0, $a0, 24
    lui $at, %hi(D_800C68E6)
    sh $v0, %lo(D_800C68E6)($at)
    lui $at, %hi(rope_bridge_time)
    sw $a0, %lo(rope_bridge_time)($at)
    lui $at, %hi(rope_bridge_shift_z)
    sw $zero, %lo(rope_bridge_shift_z)($at)
    lui $at, %hi(rope_bridge_shift_x)
    sw $zero, %lo(rope_bridge_shift_x)($at)
    jr $ra
     nop

# @routine world 800B3320 GetRopeBridges
# WHAT IT DOES: Gives the state of the rope bridges for the save data.
# HOW: Packs what SetRopeBridges takes apart.
# Entry: nothing. Exit: the packed state.
.section .text.GetRopeBridges, "ax", @progbits
.globl GetRopeBridges
GetRopeBridges:
    lui $v0, %hi(D_800C68D2)
    lh $v0, %lo(D_800C68D2)($v0)
    lui $a0, %hi(D_800C68BE)
    lh $a0, %lo(D_800C68BE)($a0)
    lui $v1, %hi(D_800C68E6)
    lh $v1, %lo(D_800C68E6)($v1)
    sll $v0, $v0, 8
    or $a0, $a0, $v0
    sll $v1, $v1, 16
    lui $v0, %hi(rope_bridge_time)
    lw $v0, %lo(rope_bridge_time)($v0)
    or $a0, $a0, $v1
    sll $v0, $v0, 24
    jr $ra
     or $v0, $a0, $v0

# @routine world 800B335C FindRopeBridge
# WHAT IT DOES: Gives the rope bridge in a mesh.
# HOW: Knows the three meshes: 5,18 and 4,17 and 4,14.
# Entry: column and row of the mesh. Exit: the bridge, NULL for none.
.section .text.FindRopeBridge, "ax", @progbits
.globl FindRopeBridge
FindRopeBridge:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    ori $v0, $zero, 0x5
    bne $a0, $v0, .L800B3384
     ori $a3, $zero, 0x4
    sll $v0, $a1, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x12
    beq $v0, $v1, .L800B33D8
     nop
.L800B3384:
    bne $a0, $a3, .L800B33A0
     addu $a2, $zero, $zero
    sll $v0, $a1, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x11
    beq $v0, $v1, .L800B33C8
     nop
.L800B33A0:
    bne $a0, $a3, .L800B33E0
     ori $v1, $zero, 0xE
    sll $v0, $a1, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L800B33E0
     nop
    lui $a2, %hi(D_800C68E0)
    addiu $a2, $a2, %lo(D_800C68E0)
    j .L800B33E0
     nop
.L800B33C8:
    lui $a2, %hi(D_800C68CC)
    addiu $a2, $a2, %lo(D_800C68CC)
    j .L800B33E0
     nop
.L800B33D8:
    lui $a2, %hi(rope_bridges)
    addiu $a2, $a2, %lo(rope_bridges)
.L800B33E0:
    jr $ra
     addu $v0, $a2, $zero

# @routine world 800B33E8 SwingRopeBridge
# WHAT IT DOES: Lets the rope bridge in a mesh swing and works out how the player on it is moved.
# HOW: Turns the bridge's corners in the fast RAM about a line 20000 above them, by the sine of the time. While the
#      player is held on a bridge he is pulled 40 to its middle. Else he goes sideways with it, the less the farther
#      from the middle, and not at all beyond 3500.
# Entry: column and row of the mesh whose corners are in the fast RAM. Exit: rope_bridge_shift_x and rope_bridge_shift_z, the step of
#        the player in x and z.
.section .text.SwingRopeBridge, "ax", @progbits
.globl SwingRopeBridge
SwingRopeBridge:
    addiu $sp, $sp, -0x80
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    sw $ra, 0x78($sp)
    sw $s3, 0x74($sp)
    sw $s2, 0x70($sp)
    sw $s1, 0x6C($sp)
    jal FindRopeBridge
     sw $s0, 0x68($sp)
    addu $s1, $v0, $zero
    beq $s1, $zero, .L800B3780
     nop
    lh $v0, 0x6($s1)
    nop
    beq $v0, $zero, .L800B3780
     nop
    lui $v1, %hi(rope_bridge_time)
    lw $v1, %lo(rope_bridge_time)($v1)
    sh $zero, 0x10($sp)
    sll $v0, $v1, 6
    andi $s3, $v0, 0xFFF
    addu $a0, $s3, $zero
    lhu $v0, 0x4($s1)
    addiu $v1, $v1, 0x1
    lui $at, %hi(rope_bridge_time)
    sw $v1, %lo(rope_bridge_time)($at)
    jal rsin
     sh $v0, 0x12($sp)
    lh $v1, 0x6($s1)
    nop
    mult $v1, $v0
    addiu $a0, $sp, 0x10
    addiu $s0, $sp, 0x40
    addu $a1, $s0, $zero
    mflo $v0
    sra $v0, $v0, 17
    jal RotMatrix
     sh $v0, 0x14($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    addiu $s2, $sp, 0x20
    addu $a1, $s2, $zero
    ori $v0, $zero, 0x4E20
    sw $zero, 0x28($sp)
    sw $zero, 0x20($sp)
    jal TransMatrix
     sw $v0, 0x24($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a2, $s1, 0x8
    addiu $a3, $s1, 0x14
    sltu $v0, $a2, $a3
    beq $v0, $zero, .L800B3584
     lui $t2, 0x1F80
    addiu $t1, $sp, 0x18
    addu $t0, $s2, $zero
.L800B34D4:
    lb $a0, 0x0($a2)
    nop
    bltz $a0, .L800B3584
     sll $a0, $a0, 3
    sh $zero, 0x18($sp)
    lui $at, %hi(D_1F800002)
    addu $at, $a0, $at
    lhu $v0, %lo(D_1F800002)($at)
    addu $a1, $a0, $t2
    sh $zero, 0x1C($sp)
    addiu $v0, $v0, -0x4E20
    sh $v0, 0x1A($sp)
    addu $t4, $t1, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addu $t4, $t0, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    lhu $v0, 0x0($a1)
    lhu $v1, 0x20($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($a1)
    lhu $v0, 0x24($sp)
    nop
    lui $at, %hi(D_1F800002)
    addu $at, $a0, $at
    sh $v0, %lo(D_1F800002)($at)
    lui $at, %hi(D_1F800004)
    addu $at, $a0, $at
    lhu $v0, %lo(D_1F800004)($at)
    lhu $v1, 0x28($sp)
    addiu $a2, $a2, 0x1
    addu $v0, $v0, $v1
    lui $at, %hi(D_1F800004)
    addu $at, $a0, $at
    sh $v0, %lo(D_1F800004)($at)
    sltu $v0, $a2, $a3
    bne $v0, $zero, .L800B34D4
     nop
.L800B3584:
    addiu $s0, $sp, 0x20
    jal GetPlayerEntityPosition
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x18
    addu $a2, $zero, $zero
    jal GetWorldMeshPlace
     addu $a3, $zero, $zero
    jal GetWorldBridgeHold
     nop
    beq $v0, $zero, .L800B3618
     nop
    lui $a1, %hi(D_800A0768)
    addiu $a1, $a1, %lo(D_800A0768)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x63($sp)
    swr $v0, 0x60($sp)
    swl $v1, 0x67($sp)
    swr $v1, 0x64($sp)
    lh $v1, 0x0($s1)
    lh $a0, 0x18($sp)
    lh $v0, 0x2($s1)
    lh $a1, 0x1C($sp)
    subu $a0, $v1, $a0
    jal GetWorldAngle
     subu $a1, $v0, $a1
    addiu $a0, $sp, 0x60
    sll $v0, $v0, 16
    jal RotateWorldOffset
     sra $a1, $v0, 16
    lh $v0, 0x60($sp)
    lh $v1, 0x64($sp)
    j .L800B3768
     nop
.L800B3618:
    lh $v0, 0x18($sp)
    lh $v1, 0x0($s1)
    nop
    subu $a0, $v0, $v1
    blez $a0, .L800B363C
     subu $v1, $v1, $v0
    ori $v0, $zero, 0xDAC
    j .L800B3644
     subu $a0, $v0, $a0
.L800B363C:
    ori $v0, $zero, 0xDAC
    subu $a0, $v0, $v1
.L800B3644:
    lh $a1, 0x1C($sp)
    lh $v0, 0x2($s1)
    nop
    subu $v1, $a1, $v0
    blez $v1, .L800B3670
     subu $v0, $v0, $a1
    subu $v0, $a0, $v1
    bgez $v0, .L800B367C
     addu $s0, $zero, $zero
    j .L800B36D8
     nop
.L800B3670:
    subu $v0, $a0, $v0
    bltz $v0, .L800B36D8
     addu $s0, $zero, $zero
.L800B367C:
    lh $v0, 0x18($sp)
    lh $v1, 0x0($s1)
    nop
    subu $a0, $v0, $v1
    blez $a0, .L800B36A0
     subu $v1, $v1, $v0
    ori $v0, $zero, 0xDAC
    j .L800B36A8
     subu $a0, $v0, $a0
.L800B36A0:
    ori $v0, $zero, 0xDAC
    subu $a0, $v0, $v1
.L800B36A8:
    lh $a1, 0x1C($sp)
    lh $v0, 0x2($s1)
    lh $a2, 0x6($s1)
    subu $v1, $a1, $v0
    blez $v1, .L800B36C8
     subu $v0, $v0, $a1
    j .L800B36CC
     subu $v0, $a0, $v1
.L800B36C8:
    subu $v0, $a0, $v0
.L800B36CC:
    mult $a2, $v0
    mflo $v0
    sra $s0, $v0, 12
.L800B36D8:
    sh $zero, 0x10($sp)
    lhu $v0, 0x4($s1)
    addu $a0, $s3, $zero
    jal rcos
     sh $v0, 0x12($sp)
    mult $s0, $v0
    addiu $a0, $sp, 0x10
    addiu $s0, $sp, 0x40
    addu $a1, $s0, $zero
    mflo $v0
    sra $v0, $v0, 16
    jal RotMatrix
     sh $v0, 0x14($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    lhu $v0, 0x24($sp)
    sh $zero, 0x18($sp)
    sh $zero, 0x1C($sp)
    addiu $v0, $v0, -0x4E20
    sh $v0, 0x1A($sp)
    addiu $v0, $sp, 0x18
    addu $t4, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $v0, $sp, 0x30
    addu $t4, $v0, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    lw $v0, 0x30($sp)
    lw $v1, 0x38($sp)
    sra $v0, $v0, 4
    sra $v1, $v1, 4
.L800B3768:
    lui $at, %hi(rope_bridge_shift_x)
    sw $v0, %lo(rope_bridge_shift_x)($at)
    lui $at, %hi(rope_bridge_shift_z)
    sw $v1, %lo(rope_bridge_shift_z)($at)
    j .L800B3790
     nop
.L800B3780:
    lui $at, %hi(rope_bridge_shift_z)
    sw $zero, %lo(rope_bridge_shift_z)($at)
    lui $at, %hi(rope_bridge_shift_x)
    sw $zero, %lo(rope_bridge_shift_x)($at)
.L800B3790:
    lw $ra, 0x78($sp)
    lw $s3, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine world 800B37B0 AddRopeBridgePush
# WHAT IT DOES: Adds the movement of the rope bridge to a step of the player.
# HOW: Adds what SwingRopeBridge has worked out. Either pointer may be NULL.
# Entry: the step in x and in z. Exit: both are changed.
.section .text.AddRopeBridgePush, "ax", @progbits
.globl AddRopeBridgePush
AddRopeBridgePush:
    beq $a0, $zero, .L800B37D0
     nop
    lw $v0, 0x0($a0)
    lui $v1, %hi(rope_bridge_shift_x)
    lw $v1, %lo(rope_bridge_shift_x)($v1)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x0($a0)
.L800B37D0:
    beq $a1, $zero, .L800B37F0
     nop
    lw $v0, 0x0($a1)
    lui $v1, %hi(rope_bridge_shift_z)
    lw $v1, %lo(rope_bridge_shift_z)($v1)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x0($a1)
.L800B37F0:
    jr $ra
     nop

# @routine world 800B37F8 UpdateRopeBridges
# WHAT IT DOES: One frame of the strength with which the rope bridges swing.
# HOW: While the player is on ground 14 and holds a direction key, the bridge below him gets 10 more, up to 100, and
#      its sound is wanted. All bridges lose 1. One that comes to 1 gives its sound back.
# Entry: nothing. Exit: nothing.
.section .text.UpdateRopeBridges, "ax", @progbits
.globl UpdateRopeBridges
UpdateRopeBridges:
    addiu $sp, $sp, -0x40
    sw $ra, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    jal GetPlayerTerrain
     sw $s0, 0x30($sp)
    ori $v1, $zero, 0xE
    bne $v0, $v1, .L800B388C
     nop
    jal PadReadInOwnOrder
     nop
    andi $v0, $v0, 0xF000
    beq $v0, $zero, .L800B388C
     nop
    jal GetPlayerEntityPosition
     addiu $a0, $sp, 0x10
    addiu $a0, $sp, 0x10
    addu $a1, $zero, $zero
    addiu $a2, $sp, 0x20
    jal GetWorldMeshPlace
     addiu $a3, $sp, 0x22
    lh $a0, 0x20($sp)
    lh $a1, 0x22($sp)
    jal FindRopeBridge
     nop
    addu $v1, $v0, $zero
    beq $v1, $zero, .L800B3884
     nop
    lh $v0, 0x6($v1)
    nop
    addu $a0, $v0, $zero
    slti $v0, $v0, 0x64
    beq $v0, $zero, .L800B3884
     addiu $v0, $a0, 0xA
    sh $v0, 0x6($v1)
.L800B3884:
    jal SetWorldVehicleSound
     ori $a0, $zero, 0xCB
.L800B388C:
    lui $v1, %hi(rope_bridges)
    addiu $v1, $v1, %lo(rope_bridges)
    ori $v0, $zero, 0x1
    beq $v0, $zero, .L800B38E0
     ori $s2, $zero, 0x1
    addiu $s0, $v1, 0x6
    addiu $s1, $v1, 0x42
.L800B38A8:
    lh $v0, 0x0($s0)
    nop
    slt $v1, $zero, $v0
    subu $v0, $v0, $v1
    sh $v0, 0x0($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $s2, .L800B38D4
     addiu $s0, $s0, 0x14
    jal SetWorldVehicleSound
     addiu $a0, $zero, -0xCB
.L800B38D4:
    sltu $v0, $s0, $s1
    bne $v0, $zero, .L800B38A8
     nop
.L800B38E0:
    lw $ra, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop
