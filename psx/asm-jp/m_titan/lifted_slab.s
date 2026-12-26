# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_titan 801B3E80 TiltTitanTargets
# WHAT IT DOES: Puts the enemies on the tilted slab.
# HOW: An enemy's own place is brought into the scene's space and seen from the slab's hinge. While it still lies on the slab it is turned with it
#      and brought back. How far it has slid is added to its way along z first. Every lifted enemy is tilted with the slab.
# Entry: the slab's angles, how far the enemies have slid, in steps of 100. Exit: the places and turns of the lifted enemies.
.section .text.TiltTitanTargets, "ax", @progbits
.globl TiltTitanTargets
TiltTitanTargets:
    addiu $sp, $sp, -0x38
    sw $s5, 0x24($sp)
    addu $s5, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    sw $fp, 0x30($sp)
    lui $fp, 0x1F80
    ori $fp, $fp, 0x300
    sw $s7, 0x2C($sp)
    lui $s7, 0x1F80
    ori $s7, $s7, 0x320
    sw $s2, 0x18($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x340
    sw $s1, 0x14($sp)
    lui $s1, %hi(titan_scene_matrix)
    addiu $s1, $s1, %lo(titan_scene_matrix)
    addu $a0, $s1, $zero
    lui $a1, 0x1F80
    ori $a1, $a1, 0x300
    sw $ra, 0x34($sp)
    sw $s6, 0x28($sp)
    sw $s4, 0x20($sp)
    jal TransposeMatrix
     sw $s3, 0x1C($sp)
    addu $a0, $s5, $zero
    lui $a1, 0x1F80
    jal RotMatrixYXZ
     ori $a1, $a1, 0x320
    ori $s3, $zero, 0x4
    addiu $s4, $s1, 0x14
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v0, $v0, 3
    addu $v0, $v0, $s0
    sll $s6, $v0, 2
    ori $s0, $zero, 0x2E70
    ori $s1, $zero, 0x20
.L801B3F18:
    lui $v0, %hi(titan_lifted)
    lw $v0, %lo(titan_lifted)($v0)
    nop
    srav $v0, $v0, $s3
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B4058
     addu $a0, $fp, $zero
    lui $at, %hi(titan_actor_places)
    addiu $at, $at, %lo(titan_actor_places)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lhu $v1, 0x0($s4)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($s2)
    lui $at, %hi(D_801D3DB6)
    addiu $at, $at, %lo(D_801D3DB6)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lhu $v1, 0x4($s4)
    addu $a1, $s2, $zero
    subu $v0, $v0, $v1
    sh $v0, 0x2($s2)
    lui $at, %hi(D_801D3DB8)
    addiu $at, $at, %lo(D_801D3DB8)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lhu $v1, 0x8($s4)
    addu $a2, $s2, $zero
    subu $v0, $v0, $v1
    jal ApplyMatrixSV
     sh $v0, 0x4($s2)
    lhu $v0, 0x4($s2)
    nop
    addiu $v0, $v0, -0x1388
    addu $v0, $v0, $s6
    sh $v0, 0x4($s2)
    sll $v0, $v0, 16
    bgez $v0, .L801B4040
     addu $a0, $s7, $zero
    addu $a1, $s2, $zero
    jal ApplyMatrixSV
     addu $a2, $s2, $zero
    addiu $a0, $s4, -0x14
    addu $a1, $s2, $zero
    lhu $v0, 0x4($s2)
    addu $a2, $s2, $zero
    addiu $v0, $v0, 0x1388
    jal ApplyMatrixSV
     sh $v0, 0x4($s2)
    lhu $v0, 0x0($s2)
    lhu $v1, 0x0($s4)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lhu $v0, 0x2($s2)
    lhu $v1, 0x4($s4)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_80151E4A)
    addiu $at, $at, %lo(D_80151E4A)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lhu $v0, 0x4($s2)
    lhu $v1, 0x8($s4)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
.L801B4040:
    lhu $v0, 0x0($s5)
    nop
    lui $at, %hi(actor_stands)
    addiu $at, $at, %lo(actor_stands)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
.L801B4058:
    addiu $s0, $s0, 0xB9C
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0xA
    bne $v0, $zero, .L801B3F18
     addiu $s1, $s1, 0x8
    lw $ra, 0x34($sp)
    lw $fp, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_titan 801B4244 LiftTitanSlabTask
# WHAT IT DOES: Lifts the slab, holds it, throws it over and lets it burst.
# HOW: The tilt grows to 176 in ten frames, stays for 20 and then grows with the square of the time for 35; the enemies go with it, one frame ahead
#      of the slab. Dust rises at the beginning and smoke is blown out when the slab is down. It is drawn whole for 65 frames, and then for 15 as
#      loose pieces that turn, move slower and slower, and fade. The pit is drawn all the time and fades with them. Two clods fall off the slab
#      in every frame but the last while it is whole.
# Entry: nothing; the running task holds the slab's hinge in the scene and counts the frames. Exit: the packet pointer moves on.
.section .text.LiftTitanSlabTask, "ax", @progbits
.globl LiftTitanSlabTask
LiftTitanSlabTask:
    addiu $sp, $sp, -0x40
    sw $s3, 0x24($sp)
    lui $s3, 0x1F80
    ori $s3, $s3, 0x20
    sw $s5, 0x2C($sp)
    lui $s5, 0x1F80
    ori $s5, $s5, 0x40
    sw $s7, 0x34($sp)
    lui $s7, 0x1F80
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    ori $s7, $s7, 0x50
    sw $s0, 0x18($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x38($sp)
    sw $s6, 0x30($sp)
    sw $s4, 0x28($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $s0
    lh $s2, 0x2($s4)
    nop
    slti $v0, $s2, 0xA
    beq $v0, $zero, .L801B4368
     lui $s6, %hi(D_1F80001C)
    bne $s2, $zero, .L801B42F0
     lui $s1, 0x6666
    lui $a0, %hi(RaiseTitanSlabDustTask)
    addiu $a0, $a0, %lo(RaiseTitanSlabDustTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s0
    lwl $v0, 0x7($s4)
    lwr $v0, 0x4($s4)
    lwl $v1, 0xB($s4)
    lwr $v1, 0x8($s4)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
.L801B42F0:
    ori $s1, $s1, 0x6667
    addiu $v0, $s2, 0x1
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $v1, $v1, 4
    mult $v1, $s1
    lui $s0, %hi(titan_slab_angles)
    addiu $s0, $s0, %lo(titan_slab_angles)
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    subu $v0, $zero, $v0
    jal TiltTitanTargets
     sh $v0, 0x0($s0)
    sll $v1, $s2, 1
    addu $v1, $v1, $s2
    sll $v1, $v1, 2
    subu $v1, $v1, $s2
    sll $v1, $v1, 4
    mult $v1, $s1
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    j .L801B4400
     subu $v0, $v0, $v1
.L801B4368:
    addiu $s2, $s2, -0xA
    slti $v0, $s2, 0x14
    beq $v0, $zero, .L801B4394
     addiu $v0, $zero, -0xB0
    lui $a0, %hi(titan_slab_angles)
    addiu $a0, $a0, %lo(titan_slab_angles)
    sh $v0, 0x0($a0)
    jal TiltTitanTargets
     addu $a1, $zero, $zero
    j .L801B4450
     nop
.L801B4394:
    addiu $s2, $s2, -0x14
    slti $v0, $s2, 0x23
    beq $v0, $zero, .L801B440C
     addiu $v0, $s2, 0x1
    mult $v0, $v0
    lui $s0, %hi(titan_slab_angles)
    addiu $s0, $s0, %lo(titan_slab_angles)
    addu $a0, $s0, $zero
    addu $a1, $s2, $zero
    mflo $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    addiu $v0, $v0, 0xB0
    subu $v0, $zero, $v0
    jal TiltTitanTargets
     sh $v0, 0x0($s0)
    mult $s2, $s2
    mflo $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    addiu $v0, $v0, 0xB0
.L801B4400:
    subu $v0, $zero, $v0
    j .L801B4450
     sh $v0, 0x0($s0)
.L801B440C:
    addiu $s2, $s2, -0x23
    bne $s2, $zero, .L801B4450
     nop
    lui $a0, %hi(BlowTitanSmokeTask)
    addiu $a0, $a0, %lo(BlowTitanSmokeTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s0
    lwl $v0, 0x7($s4)
    lwr $v0, 0x4($s4)
    lwl $v1, 0xB($s4)
    lwr $v1, 0x8($s4)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
.L801B4450:
    lui $a0, %hi(titan_slab_angles)
    addiu $a0, $a0, %lo(titan_slab_angles)
    jal RotMatrix
     addu $a1, $s6, $zero
    lh $v0, 0x4($s4)
    lui $a0, %hi(titan_scene_matrix)
    addiu $a0, $a0, %lo(titan_scene_matrix)
    sw $v0, %lo(D_1F800014)($s6)
    lui $at, %hi(D_801D3978)
    sw $v0, %lo(D_801D3978)($at)
    lh $v0, 0x6($s4)
    addu $a1, $s6, $zero
    sw $v0, %lo(D_1F800018)($s6)
    lui $at, %hi(D_801D397C)
    sw $v0, %lo(D_801D397C)($at)
    lh $v0, 0x8($s4)
    nop
    sw $v0, %lo(D_1F80001C)($s6)
    lui $at, %hi(D_801D3980)
    sw $v0, %lo(D_801D3980)($at)
    jal CompMatrix
     addu $a2, $s6, $zero
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s6, $zero
    jal CompMatrix
     addu $a2, $s3, $zero
    lh $s2, 0x2($s4)
    nop
    slti $v0, $s2, 0x41
    beq $v0, $zero, .L801B451C
     addiu $s2, $s2, -0x41
    jal SetRotMatrix
     addu $a0, $s3, $zero
    jal SetTransMatrix
     addu $a0, $s3, $zero
    lui $a0, %hi(titan_slab_request)
    addiu $a0, $a0, %lo(titan_slab_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0xB0
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lui $at, %hi(D_801D3956)
    sh $zero, %lo(D_801D3956)($at)
    j .L801B45AC
     nop
.L801B451C:
    slti $v0, $s2, 0xF
    beq $v0, $zero, .L801B45A8
     addiu $v0, $zero, -0x1
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(titan_slab_request)
    addiu $a0, $a0, %lo(titan_slab_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $v0, %hi(titan_slab_pieces)
    addiu $v0, $v0, %lo(titan_slab_pieces)
    sw $s3, 0x10($sp)
    sw $v0, 0x14($sp)
    jal DrawTitanSlabPieces
     addiu $a1, $a1, 0x70
    lui $a0, 0x8888
    ori $a0, $a0, 0x8889
    sll $v1, $s2, 12
    mult $v1, $a0
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D3956)
    sh $v0, %lo(D_801D3956)($at)
    j .L801B45AC
     nop
.L801B45A8:
    sh $v0, 0x0($s4)
.L801B45AC:
    lui $a0, %hi(titan_scene_matrix)
    addiu $a0, $a0, %lo(titan_scene_matrix)
    lui $a1, %hi(titan_pit_matrix)
    addiu $a1, $a1, %lo(titan_pit_matrix)
    jal CompMatrix
     addu $a2, $s3, $zero
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s3, $zero
    jal CompMatrix
     addu $a2, $s3, $zero
    jal SetRotMatrix
     addu $a0, $s3, $zero
    jal SetTransMatrix
     addu $a0, $s3, $zero
    lui $a0, %hi(titan_pit_request)
    addiu $a0, $a0, %lo(titan_pit_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x406C
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    ori $a1, $zero, 0x40
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal ChangeTexturePage
     addiu $a0, $a0, 0x406C
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B48E0
     nop
    lh $s2, 0x2($s4)
    nop
    slti $v0, $s2, 0x40
    beq $v0, $zero, .L801B478C
     addiu $s2, $s2, -0x40
    jal SetRotMatrix
     addu $a0, $s6, $zero
    jal SetTransMatrix
     addu $a0, $s6, $zero
    lui $s2, %hi(titan_slab_corners)
    addiu $s2, $s2, %lo(titan_slab_corners)
    addu $s1, $zero, $zero
.L801B466C:
    lui $a0, %hi(DrawTitanClodTask)
    addiu $a0, $a0, %lo(DrawTitanClodTask)
    jal StartEffectTask
     addiu $s1, $s1, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s0, $v0, $v1
    lui $v1, 0x4BDA
    ori $v1, $v1, 0x12F7
    mult $v0, $v1
    addu $a1, $s5, $zero
    addu $a2, $s7, $zero
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    jal RotTrans
     addu $a0, $s2, $v0
    lhu $v0, 0x0($s5)
    nop
    sh $v0, 0x4($s0)
    lhu $v0, 0x4($s5)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s5)
    sh $zero, 0xC($s0)
    sh $zero, 0xE($s0)
    sh $zero, 0x10($s0)
    jal func_80042BE0
     sh $v0, 0x8($s0)
    jal func_80042BE0
     sb $v0, 0x18($s0)
    jal func_80042BE0
     sb $v0, 0x19($s0)
    jal func_80042BE0
     sb $v0, 0x1A($s0)
    andi $v0, $v0, 0xF
    jal func_80042BE0
     sb $v0, 0x1C($s0)
    andi $v0, $v0, 0xF
    jal func_80042BE0
     sb $v0, 0x1D($s0)
    andi $v0, $v0, 0xF
    jal func_80042BE0
     sb $v0, 0x1E($s0)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 10
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x400
    sh $v0, 0x14($s0)
    slti $v0, $s1, 0x2
    beq $v0, $zero, .L801B48D0
     nop
    j .L801B466C
     nop
.L801B478C:
    slti $v0, $s2, 0xF
    beq $v0, $zero, .L801B48D0
     nop
    addu $s1, $zero, $zero
    lui $a0, %hi(titan_slab_pieces)
    addiu $a0, $a0, %lo(titan_slab_pieces)
    addiu $t6, $a0, 0x18
    addiu $t5, $a0, 0x16
    addiu $t4, $a0, 0x14
    addiu $t0, $a0, 0x10
    addiu $a3, $a0, 0xE
    addiu $a2, $a0, 0xC
    addiu $t3, $a0, 0x8
    addiu $t2, $a0, 0x6
    addiu $t1, $a0, 0x4
    addu $a1, $zero, $zero
.L801B47CC:
    lhu $v0, 0x0($t1)
    lhu $v1, 0x0($a2)
    addiu $s1, $s1, 0x1
    addu $v0, $v0, $v1
    sh $v0, 0x0($t1)
    lhu $v0, 0x0($t2)
    lhu $v1, 0x0($a3)
    addiu $t1, $t1, 0x24
    addu $v0, $v0, $v1
    sh $v0, 0x0($t2)
    lhu $v0, 0x0($t3)
    lhu $v1, 0x0($t0)
    addiu $t2, $t2, 0x24
    addu $v0, $v0, $v1
    sh $v0, 0x0($t3)
    lh $v1, 0x0($a2)
    addiu $t3, $t3, 0x24
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sra $v0, $v0, 4
    sh $v0, 0x0($a2)
    lh $v1, 0x0($a3)
    addiu $a2, $a2, 0x24
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sra $v0, $v0, 4
    sh $v0, 0x0($a3)
    lh $v1, 0x0($t0)
    addiu $a3, $a3, 0x24
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sra $v0, $v0, 4
    sh $v0, 0x0($t0)
    lhu $v0, 0x0($t4)
    lui $at, %hi(D_801D5640)
    addiu $at, $at, %lo(D_801D5640)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    addiu $t0, $t0, 0x24
    addu $v0, $v0, $v1
    sh $v0, 0x0($t4)
    lhu $v0, 0x0($t5)
    lui $at, %hi(D_801D5642)
    addiu $at, $at, %lo(D_801D5642)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    addiu $t4, $t4, 0x24
    addu $v0, $v0, $v1
    sh $v0, 0x0($t5)
    addiu $t5, $t5, 0x24
    lhu $v0, 0x0($t6)
    lui $at, %hi(D_801D5644)
    addiu $at, $at, %lo(D_801D5644)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    addiu $a1, $a1, 0x24
    addu $v0, $v0, $v1
    sh $v0, 0x0($t6)
    lhu $v0, 0x0($a0)
    addiu $t6, $t6, 0x24
    addiu $v0, $v0, 0x111
    sh $v0, 0x0($a0)
    slti $v0, $s1, 0xCC
    bne $v0, $zero, .L801B47CC
     addiu $a0, $a0, 0x24
.L801B48D0:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B48E0:
    lw $ra, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop
