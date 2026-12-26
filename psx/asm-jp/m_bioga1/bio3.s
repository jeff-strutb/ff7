# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_bioga1 801B0020 RunBio3Blob
# WHAT IT DOES: Draws one blob of slime that wobbles.
# HOW: Its width and height swing round 1.125, each at its own speed, so it is never round. A wave runs over its points and moves them sideways from
#      their places in a second copy of the model. It grows in 5 frames, stays for 20 and shrinks in 10. While the battle is paused it is drawn but
#      does not go on.
# Entry: nothing; the running task holds the place, the size and, where others have their state, the number of the blob. Exit: the packet pointer
#        moves on.
.section .text.RunBio3Blob, "ax", @progbits
.globl RunBio3Blob
RunBio3Blob:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lh $a0, 0x0($s4)
    lh $v1, 0x2($s4)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    addu $v1, $v1, $v0
    sll $a0, $v1, 4
    addu $a0, $a0, $v1
    sll $a0, $a0, 4
    jal rsin
     addu $a0, $a0, $v1
    lui $s0, %hi(bio3_blob_matrix)
    addiu $s0, $s0, %lo(bio3_blob_matrix)
    sll $v0, $v0, 9
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x1200
    sh $v0, 0x0($s0)
    lh $a0, 0x0($s4)
    lh $v1, 0x2($s4)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    addu $v1, $v1, $v0
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $v0, $a0, 4
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    jal rsin
     addu $a0, $a0, $v1
    sll $v0, $v0, 9
    sra $v0, $v0, 12
    addiu $a3, $v0, 0x1200
    sh $a3, 0x8($s0)
    lh $v1, 0x2($s4)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B0144
     lui $a0, 0x6666
    lh $v0, 0x0($s0)
    nop
    mult $v0, $v1
    mflo $v1
    ori $a0, $a0, 0x6667
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    sh $v0, 0x0($s0)
    sll $v0, $a3, 16
    lh $v1, 0x2($s4)
    sra $v0, $v0, 16
    mult $v0, $v1
    mflo $v1
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    j .L801B01C0
     subu $v0, $v0, $v1
.L801B0144:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x14
    bne $v0, $zero, .L801B01C4
     addiu $v1, $v1, -0x14
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B016C
     ori $a0, $zero, 0xA
    addiu $v0, $zero, -0x1
    j .L801B0388
     sh $v0, 0x0($s4)
.L801B016C:
    lh $v0, 0x0($s0)
    subu $a0, $a0, $v1
    mult $v0, $a0
    mflo $a1
    lui $a2, 0x6666
    ori $a2, $a2, 0x6667
    mult $a1, $a2
    mfhi $v1
    sll $v0, $a3, 16
    sra $v0, $v0, 16
    mult $v0, $a0
    mflo $a0
    mult $a0, $a2
    sra $a1, $a1, 31
    sra $v1, $v1, 2
    subu $v1, $v1, $a1
    sh $v1, 0x0($s0)
    sra $a0, $a0, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $a0
.L801B01C0:
    sh $v0, 0x8($s0)
.L801B01C4:
    lui $a1, %hi(bio3_blob_matrix)
    addiu $a1, $a1, %lo(bio3_blob_matrix)
    lh $v1, 0x0($a1)
    lh $v0, 0x10($s4)
    nop
    mult $v1, $v0
    ori $a0, $zero, 0x7FFF
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v0, $zero
    slt $v0, $a0, $v1
    beq $v0, $zero, .L801B01FC
     nop
    ori $v1, $zero, 0x7FFF
.L801B01FC:
    sh $v1, 0x0($a1)
    lui $v1, %hi(D_801E1C98)
    lh $v1, %lo(D_801E1C98)($v1)
    lh $v0, 0x10($s4)
    nop
    mult $v1, $v0
    mflo $v0
    sra $v1, $v0, 12
    slt $v0, $a0, $v1
    beq $v0, $zero, .L801B022C
     nop
    ori $v1, $zero, 0x7FFF
.L801B022C:
    lui $at, %hi(D_801E1C98)
    sh $v1, %lo(D_801E1C98)($at)
    lh $v0, 0x0($s4)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(bio3_blob_models)
    addiu $at, $at, %lo(bio3_blob_models)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    lui $at, %hi(bio3_blob_rest_models)
    addiu $at, $at, %lo(bio3_blob_rest_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    lw $a0, 0x0($v1)
    addiu $v1, $v1, 0x4
    bgez $a0, .L801B0274
     addiu $v0, $v0, 0x4
    addiu $a0, $a0, 0x7
.L801B0274:
    sra $s5, $a0, 3
    blez $s5, .L801B02F8
     addu $s2, $zero, $zero
    addu $s1, $v1, $zero
    addu $s0, $v0, $zero
    addu $s3, $zero, $zero
.L801B028C:
    lh $v1, 0x2($s4)
    addiu $s2, $s2, 0x1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $a0, $v0, 4
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal rsin
     addu $a0, $s3, $a0
    addu $a0, $zero, $zero
    addiu $s3, $s3, 0x1F4
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    lhu $v0, 0x0($s0)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    jal rcos
     sh $v0, 0x0($s1)
    lh $v0, 0x2($s0)
    addiu $s0, $s0, 0x8
    sh $v0, 0x2($s1)
    slt $v0, $s2, $s5
    bne $v0, $zero, .L801B028C
     addiu $s1, $s1, 0x8
.L801B02F8:
    addiu $a0, $s4, 0x8
    addu $a1, $zero, $zero
    lui $s0, %hi(bio3_blob_matrix)
    addiu $s0, $s0, %lo(bio3_blob_matrix)
    jal PlaceBillboard
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(bio3_blob_request)
    addiu $a0, $a0, %lo(bio3_blob_request)
    ori $a2, $zero, 0xC
    lh $v0, 0x0($s4)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(bio3_packet_pointer)
    lw $a3, %lo(bio3_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(bio3_blob_models)
    addiu $at, $at, %lo(bio3_blob_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, 0x0($a0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(bio3_packet_pointer)
    sw $v0, %lo(bio3_packet_pointer)($at)
    bne $v1, $zero, .L801B0388
     nop
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B0388:
    lw $ra, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_bioga1 801B03B0 RunBio3Mass
# WHAT IT DOES: Draws the mass of slime over the target.
# HOW: Its points come from a list of 16 shapes, a new one in every frame. Its size swings a little; it grows in 10 frames, stays for 20 and shrinks
#      in 10. While the battle is paused it is drawn but keeps its shape.
# Entry: nothing; the running task holds the place and the size. Exit: the packet pointer moves on.
.section .text.RunBio3Mass, "ax", @progbits
.globl RunBio3Mass
RunBio3Mass:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    lui $s1, 0x1F80
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    ori $s1, $s1, 0x20
    sll $a0, $v0, 4
    addu $a0, $a0, $v0
    sll $a0, $a0, 4
    jal rsin
     addu $a0, $a0, $v0
    sll $v0, $v0, 8
    sra $v0, $v0, 13
    lh $v1, 0x2($s0)
    addiu $a0, $v0, 0xE80
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B043C
     lui $s2, 0x1F80
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    j .L801B048C
     subu $v0, $v0, $v1
.L801B043C:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0x14
    bne $v0, $zero, .L801B048C
     ori $v0, $zero, 0x1000
    addiu $v1, $v1, -0x14
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B0468
     lui $v0, 0x6666
    addiu $v0, $zero, -0x1
    j .L801B05E4
     sh $v0, 0x0($s0)
.L801B0468:
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    subu $v1, $zero, $v1
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1000
.L801B048C:
    mult $a0, $v0
    mflo $v0
    lh $v1, 0x10($s0)
    sra $v0, $v0, 12
    mult $v0, $v1
    mflo $v0
    sra $v1, $v0, 12
    ori $v0, $zero, 0x7FFF
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B04BC
     nop
    ori $v1, $zero, 0x7FFF
.L801B04BC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    sw $v1, 0x8($s1)
    sw $v1, 0x4($s1)
    bne $v0, $zero, .L801B0534
     sw $v1, 0x0($s1)
    addu $t0, $zero, $zero
    lhu $v0, 0x2($s0)
    lui $a3, %hi(bio3_mass_points)
    addiu $a3, $a3, %lo(bio3_mass_points)
    andi $v0, $v0, 0xF
    sll $v0, $v0, 2
    lui $at, %hi(bio3_mass_shapes)
    addiu $at, $at, %lo(bio3_mass_shapes)
    addu $at, $at, $v0
    lw $a2, 0x0($at)
.L801B04FC:
    nop
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    lwl $v1, 0x7($a2)
    lwr $v1, 0x4($a2)
    swl $v0, 0x3($a3)
    swr $v0, 0x0($a3)
    swl $v1, 0x7($a3)
    swr $v1, 0x4($a3)
    addiu $a3, $a3, 0x8
    addiu $t0, $t0, 0x1
    slti $v0, $t0, 0x146
    bne $v0, $zero, .L801B04FC
     addiu $a2, $a2, 0x8
.L801B0534:
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x8($s0)
    lui $a1, %hi(D_801E1CD4)
    addiu $a1, $a1, %lo(D_801E1CD4)
    sw $v0, 0x0($a1)
    lh $v0, 0xA($s0)
    addu $a2, $s2, $zero
    lui $at, %hi(D_801E1CD8)
    sw $v0, %lo(D_801E1CD8)($at)
    lh $v0, 0xC($s0)
    nop
    lui $at, %hi(D_801E1CDC)
    sw $v0, %lo(D_801E1CDC)($at)
    jal CompMatrix
     addiu $a1, $a1, -0x14
    addu $a0, $s2, $zero
    jal ScaleMatrix
     addu $a1, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s2, $zero
    jal SetTransMatrix
     addu $a0, $s2, $zero
    lui $a0, %hi(bio3_mass_request)
    addiu $a0, $a0, %lo(bio3_mass_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(bio3_packet_pointer)
    lw $a3, %lo(bio3_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(bio3_packet_pointer)
    sw $v0, %lo(bio3_packet_pointer)($at)
    bne $v1, $zero, .L801B05E4
     lui $v0, 0x8888
    lh $a1, 0x2($s0)
    ori $v0, $v0, 0x8889
    sll $a0, $a1, 2
    mult $a0, $v0
    addiu $v0, $a1, 0x1
    sh $v0, 0x2($s0)
.L801B05E4:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_bioga1 801B0778 RunBio3FumeSource
# WHAT IT DOES: Lets the fumes rise around the target.
# HOW: One cloud on the ground in each of 30 frames, at a random place, with a random size and speed. The place and the size grow with the target's
#      body. Nothing happens while the battle is paused.
# Entry: nothing; the running task holds the place and the size. Exit: nothing.
.section .text.RunBio3FumeSource, "ax", @progbits
.globl RunBio3FumeSource
RunBio3FumeSource:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B093C
     addu $s1, $v0, $s0
    lui $a0, %hi(RunBio3Fume)
    addiu $a0, $a0, %lo(RunBio3Fume)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    jal func_80042BE0
     addu $s2, $v0, $s0
    lui $s0, 0x1062
    ori $s0, $s0, 0x4DD3
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    lh $v1, 0x10($s1)
    addiu $v0, $v0, -0x3E8
    mult $v0, $v1
    lhu $v1, 0x8($s1)
    sh $zero, 0xA($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042BE0
     sh $v1, 0x8($s2)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    lh $v1, 0x10($s1)
    addiu $v0, $v0, -0x3E8
    mult $v0, $v1
    lhu $v1, 0xC($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042BE0
     sh $v1, 0xC($s2)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    lh $v1, 0x10($s1)
    addiu $v0, $v0, 0x1000
    mult $v0, $v1
    mflo $v0
    sra $v1, $v0, 12
    ori $v0, $zero, 0x7FFF
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B08CC
     nop
    ori $v1, $zero, 0x7FFF
.L801B08CC:
    jal func_80042BE0
     sh $v1, 0x10($s2)
    lui $v1, 0xEA0E
    ori $v1, $v1, 0xA0EB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xA
    sh $v0, 0x12($s2)
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B093C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B093C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_bioga1 801B0958 RunBio3Effect
# WHAT IT DOES: Runs Bio3 on one target frame by frame.
# HOW: The first frame starts the mass and the fumes. The frames 0, 2, 4 and 6 start a blob each, up to 1024 from the target's middle. Frame 30 tells
#      the battle of the hit and ends the task. Nothing happens while the battle is paused.
# Entry: nothing; the running task holds the target, its middle and its size. Exit: nothing.
.section .text.RunBio3Effect, "ax", @progbits
.globl RunBio3Effect
RunBio3Effect:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0B78
     addu $s0, $v0, $s2
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B09E4
     nop
    lui $a0, %hi(RunBio3Mass)
    addiu $a0, $a0, %lo(RunBio3Mass)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s2
    lwl $v0, 0xB($s0)
    lwr $v0, 0x8($s0)
    lwl $v1, 0xF($s0)
    lwr $v1, 0xC($s0)
    swl $v0, 0xB($s1)
    swr $v0, 0x8($s1)
    swl $v1, 0xF($s1)
    swr $v1, 0xC($s1)
    lhu $v0, 0x10($s0)
    nop
    sh $v0, 0x10($s1)
.L801B09E4:
    lhu $v0, 0x2($s0)
    nop
    sltiu $v0, $v0, 0x8
    beq $v0, $zero, .L801B0ADC
     nop
    lhu $v0, 0x2($s0)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B0ADC
     nop
    lui $a0, %hi(RunBio3Blob)
    addiu $a0, $a0, %lo(RunBio3Blob)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x2($s0)
    addu $s1, $v0, $s2
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    srl $v1, $v1, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    jal func_80042BE0
     sh $v0, 0x0($s1)
    addu $a0, $v0, $zero
    bgez $a0, .L801B0A58
     sra $v0, $v0, 11
    addiu $v0, $a0, 0x7FF
    sra $v0, $v0, 11
.L801B0A58:
    sll $v0, $v0, 11
    lhu $v1, 0x8($s0)
    subu $v0, $a0, $v0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x400
    jal func_80042BE0
     sh $v1, 0x8($s1)
    addu $a0, $v0, $zero
    bgez $a0, .L801B0A88
     sra $v0, $v0, 11
    addiu $v0, $a0, 0x7FF
    sra $v0, $v0, 11
.L801B0A88:
    sll $v0, $v0, 11
    lhu $v1, 0xA($s0)
    subu $v0, $a0, $v0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x400
    jal func_80042BE0
     sh $v1, 0xA($s1)
    addu $a0, $v0, $zero
    bgez $a0, .L801B0AB8
     sra $v0, $v0, 11
    addiu $v0, $a0, 0x7FF
    sra $v0, $v0, 11
.L801B0AB8:
    sll $v0, $v0, 11
    lhu $v1, 0xC($s0)
    subu $v0, $a0, $v0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x400
    sh $v1, 0xC($s1)
    lhu $v0, 0x10($s0)
    nop
    sh $v0, 0x10($s1)
.L801B0ADC:
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B0B38
     nop
    lui $a0, %hi(RunBio3FumeSource)
    addiu $a0, $a0, %lo(RunBio3FumeSource)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    lwl $v0, 0xB($s0)
    lwr $v0, 0x8($s0)
    lwl $v1, 0xF($s0)
    lwr $v1, 0xC($s0)
    swl $v0, 0xB($s1)
    swr $v0, 0x8($s1)
    swl $v1, 0xF($s1)
    swr $v1, 0xC($s1)
    lhu $v0, 0x10($s0)
    nop
    sh $v0, 0x10($s1)
.L801B0B38:
    lh $s1, 0x2($s0)
    ori $v0, $zero, 0x1E
    bne $s1, $v0, .L801B0B68
     nop
    lh $a0, 0x4($s0)
    jal ShowTargetHit
     nop
    lh $v0, 0x2($s0)
    nop
    bne $v0, $s1, .L801B0B68
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0B68:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0B78:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_bioga1 801B0B94 StartBio3OnTarget
# WHAT IT DOES: Starts Bio3 on one target.
# HOW: The task takes the target's middle and the size of its body.
# Entry: the target. Exit: nothing.
.section .text.StartBio3OnTarget, "ax", @progbits
.globl StartBio3OnTarget
StartBio3OnTarget:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(RunBio3Effect)
    addiu $a0, $a0, %lo(RunBio3Effect)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     sw $s1, 0x14($sp)
    addu $a0, $s0, $zero
    sll $s1, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s1, $s1, $v0
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    sh $s0, 0x4($s1)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x8
    jal GetActorScaledRadius
     addu $a0, $s0, $zero
    sh $v0, 0x10($s1)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_bioga1 801B0C24 Bio3PacketBufferTask
# WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
# HOW: A task that changes between two buffers, as the other one is still being drawn. The second buffer is the place of the textures, which are not
#      needed any more once they are loaded. It ends itself when fewer than two effects' tasks are left.
# Entry: nothing. Exit: the buffer's address in the effect's global.
.section .text.Bio3PacketBufferTask, "ax", @progbits
.globl Bio3PacketBufferTask
Bio3PacketBufferTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $a0, $v0, $v1
    lh $v0, 0x2($a0)
    lui $v1, %hi(bio3_textures)
    addiu $v1, $v1, %lo(bio3_textures)
    bne $v0, $zero, .L801B0C58
     nop
    lui $v1, %hi(bio3_packet_buffer)
    addiu $v1, $v1, %lo(bio3_packet_buffer)
.L801B0C58:
    lhu $v0, 0x2($a0)
    lui $at, %hi(bio3_packet_pointer)
    sw $v1, %lo(bio3_packet_pointer)($at)
    lui $v1, %hi(effect_task_count)
    lh $v1, %lo(effect_task_count)($v1)
    xori $v0, $v0, 0x1
    slti $v1, $v1, 0x2
    beq $v1, $zero, .L801B0C84
     sh $v0, 0x2($a0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($a0)
.L801B0C84:
    jr $ra
     nop

# @routine m_bioga1 801B0C8C StartBio3Effect
# WHAT IT DOES: Starts Bio3 on its targets.
# HOW: When the effect does not wait for its data any more, it loads the textures. Before that it makes 15 palettes from the first one of the
#      textures, each moved on by one more colour with the darkest colour behind; nothing is known to read them. Then it starts all targets in the
#      same frame and plays the sound from their direction.
# Entry: the targets as bits, the number of the action. Exit: nothing.
.section .text.StartBio3Effect, "ax", @progbits
.globl StartBio3Effect
StartBio3Effect:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(Bio3PacketBufferTask)
    addiu $a0, $a0, %lo(Bio3PacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $v0, %hi(actionEffectWaiting)
    lbu $v0, %lo(actionEffectWaiting)($v0)
    nop
    bne $v0, $zero, .L801B0D60
     addu $a0, $s0, $zero
    lui $t1, %hi(bio3_fade_colours)
    addiu $t1, $t1, %lo(bio3_fade_colours)
    addu $a2, $zero, $zero
    lui $t0, %hi(bio3_fade_rows)
    addiu $t0, $t0, %lo(bio3_fade_rows)
    addu $a3, $zero, $zero
.L801B0CDC:
    lui $at, %hi(bio3_fade_rows)
    addiu $at, $at, %lo(bio3_fade_rows)
    addu $at, $at, $a3
    sh $zero, 0x0($at)
    ori $a1, $zero, 0x1
    addiu $a0, $t0, 0x2
.L801B0CF4:
    subu $v1, $a1, $a2
    slti $v0, $v1, 0x2
    bne $v0, $zero, .L801B0D14
     sll $v0, $v1, 1
    addu $v0, $v0, $t1
    lhu $v0, 0x0($v0)
    j .L801B0D20
     sh $v0, 0x0($a0)
.L801B0D14:
    lhu $v0, 0x2($t1)
    nop
    sh $v0, 0x0($a0)
.L801B0D20:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x10
    bne $v0, $zero, .L801B0CF4
     addiu $a0, $a0, 0x2
    addiu $t0, $t0, 0x20
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0xF
    bne $v0, $zero, .L801B0CDC
     addiu $a3, $a3, 0x20
    lui $a0, %hi(bio3_textures)
    addiu $a0, $a0, %lo(bio3_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
.L801B0D60:
    addu $a1, $s1, $zero
    lui $a3, %hi(StartBio3OnTarget)
    addiu $a3, $a3, %lo(StartBio3OnTarget)
    jal ForEachTarget
     addu $a2, $zero, $zero
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x5A
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
