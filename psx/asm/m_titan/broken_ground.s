# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_titan 801B3358 BreakTitanGroundTask
# WHAT IT DOES: Breaks the ground where Titan comes up.
# HOW: For ten frames the ground's corners move from the flat ground to the bulge, slower and slower. The ground is drawn whole for 15 frames and
#      then as loose pieces for 60, with the hollow under them. Every fourth piece comes loose in each of the first four of these. A loose piece
#      moves, turns, falls 50 faster in each frame and fades. Dust rises meanwhile.
# Entry: nothing; the running task counts the frames and holds how flat the ground still is. Exit: the packet pointer moves on.
.section .text.BreakTitanGroundTask, "ax", @progbits
.globl BreakTitanGroundTask
BreakTitanGroundTask:
    addiu $sp, $sp, -0x40
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lh $v0, 0x2($s4)
    nop
    bne $v0, $zero, .L801B33F8
     lui $s1, 0x1F80
    addu $s0, $zero, $zero
    lui $a3, %hi(titan_flat_corners)
    addiu $a3, $a3, %lo(titan_flat_corners)
    lui $a2, %hi(titan_ground_corners)
    addiu $a2, $a2, %lo(titan_ground_corners)
.L801B33B4:
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    lwl $v1, 0x7($a2)
    lwr $v1, 0x4($a2)
    swl $v0, 0x3($a3)
    swr $v0, 0x0($a3)
    swl $v1, 0x7($a3)
    swr $v1, 0x4($a3)
    addiu $a3, $a3, 0x8
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x65
    bne $v0, $zero, .L801B33B4
     addiu $a2, $a2, 0x8
    ori $v0, $zero, 0x1000
    sh $v0, 0xC($s4)
    ori $v0, $zero, 0x500
    sh $v0, 0xE($s4)
.L801B33F8:
    lui $a0, %hi(titan_scene_matrix)
    addiu $a0, $a0, %lo(titan_scene_matrix)
    lui $a1, %hi(titan_ground_matrix)
    addiu $a1, $a1, %lo(titan_ground_matrix)
    jal CompMatrix
     addu $a2, $s1, $zero
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s1, $zero
    jal CompMatrix
     addu $a2, $s1, $zero
    lh $s0, 0x2($s4)
    nop
    slti $v0, $s0, 0xF
    beq $v0, $zero, .L801B347C
     addiu $s0, $s0, -0xF
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $a0, %hi(titan_ground_request)
    addiu $a0, $a0, %lo(titan_ground_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    j .L801B352C
     nop
.L801B347C:
    slti $v0, $s0, 0x3C
    bne $v0, $zero, .L801B3494
     addu $a0, $zero, $zero
    addiu $v0, $zero, -0x1
    j .L801B3788
     sh $v0, 0x0($s4)
.L801B3494:
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(titan_ground_request)
    addiu $a0, $a0, %lo(titan_ground_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $v0, %hi(titan_ground_pieces)
    addiu $v0, $v0, %lo(titan_ground_pieces)
    sw $s1, 0x10($sp)
    sw $v0, 0x14($sp)
    jal DrawTitanGroundPieces
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $a0, %hi(titan_hollow_request)
    addiu $a0, $a0, %lo(titan_hollow_request)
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
.L801B352C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3788
     nop
    lh $s0, 0x2($s4)
    nop
    slti $v0, $s0, 0xA
    beq $v0, $zero, .L801B35C8
     ori $s5, $zero, 0x1000
    addu $s0, $zero, $zero
    lui $s3, %hi(titan_ground_corners)
    addiu $s3, $s3, %lo(titan_ground_corners)
    lui $s2, %hi(titan_bulge_corners)
    addiu $s2, $s2, %lo(titan_bulge_corners)
    lui $s1, %hi(titan_flat_corners)
    addiu $s1, $s1, %lo(titan_flat_corners)
    lhu $v0, 0xC($s4)
    lhu $a0, 0xE($s4)
    lhu $v1, 0xE($s4)
    subu $v0, $v0, $a0
    addiu $v1, $v1, -0x94
    sh $v0, 0xC($s4)
    sh $v1, 0xE($s4)
    addu $a0, $s1, $zero
.L801B3590:
    lh $a2, 0xC($s4)
    addu $a1, $s2, $zero
    sw $s3, 0x10($sp)
    addiu $s3, $s3, 0x8
    addiu $s2, $s2, 0x8
    addiu $s1, $s1, 0x8
    addiu $s0, $s0, 0x1
    jal LoadAverageShort12
     subu $a3, $s5, $a2
    slti $v0, $s0, 0x65
    bne $v0, $zero, .L801B3590
     addu $a0, $s1, $zero
    j .L801B3778
     nop
.L801B35C8:
    addiu $s0, $s0, -0xA
    slti $v0, $s0, 0x5
    bne $v0, $zero, .L801B3778
     nop
    addiu $s0, $s0, -0x5
    slti $v0, $s0, 0x29
    beq $v0, $zero, .L801B35F4
     slti $v0, $s0, 0x4
    jal RaiseTitanDust
     nop
    slti $v0, $s0, 0x4
.L801B35F4:
    beq $v0, $zero, .L801B3630
     slti $v0, $s0, 0xAB
    beq $v0, $zero, .L801B3630
     ori $a0, $zero, 0x63
    sll $v0, $s0, 3
    addu $v0, $v0, $s0
    sll $v1, $v0, 2
.L801B3610:
    lui $at, %hi(titan_ground_pieces)
    addiu $at, $at, %lo(titan_ground_pieces)
    addu $at, $at, $v1
    sh $a0, 0x0($at)
    addiu $s0, $s0, 0x4
    slti $v0, $s0, 0xAB
    bne $v0, $zero, .L801B3610
     addiu $v1, $v1, 0x90
.L801B3630:
    addu $s0, $zero, $zero
    lui $a0, %hi(titan_ground_pieces)
    addiu $a0, $a0, %lo(titan_ground_pieces)
    addiu $t4, $a0, 0x18
    addiu $t3, $a0, 0x16
    addiu $t2, $a0, 0x14
    addiu $a2, $a0, 0xE
    addiu $t1, $a0, 0x8
    addiu $t0, $a0, 0x6
    addiu $a3, $a0, 0x4
    addu $a1, $zero, $zero
.L801B365C:
    lh $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L801B374C
     addiu $s0, $s0, 0x1
    lhu $v0, 0x0($a3)
    lui $at, %hi(D_801D3E24)
    addiu $at, $at, %lo(D_801D3E24)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($a3)
    lhu $v0, 0x0($t0)
    lhu $v1, 0x0($a2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($t0)
    lhu $v0, 0x0($t1)
    lui $at, %hi(D_801D3E28)
    addiu $at, $at, %lo(D_801D3E28)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($t1)
    lhu $v0, 0x0($a2)
    nop
    addiu $v0, $v0, 0x32
    sh $v0, 0x0($a2)
    lhu $v0, 0x0($t2)
    lui $at, %hi(D_801D3E34)
    addiu $at, $at, %lo(D_801D3E34)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($t2)
    lhu $v0, 0x0($t3)
    lui $at, %hi(D_801D3E36)
    addiu $at, $at, %lo(D_801D3E36)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($t3)
    lhu $v0, 0x0($t4)
    lui $at, %hi(D_801D3E38)
    addiu $at, $at, %lo(D_801D3E38)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($t4)
    lh $v0, 0x0($a0)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x1000
    beq $v0, $zero, .L801B374C
     addiu $v0, $v1, 0x63
    sh $v0, 0x0($a0)
.L801B374C:
    addiu $a0, $a0, 0x24
    addiu $t4, $t4, 0x24
    addiu $t3, $t3, 0x24
    addiu $t2, $t2, 0x24
    addiu $a2, $a2, 0x24
    addiu $t1, $t1, 0x24
    addiu $t0, $t0, 0x24
    addiu $a3, $a3, 0x24
    slti $v0, $s0, 0xAB
    bne $v0, $zero, .L801B365C
     addiu $a1, $a1, 0x24
.L801B3778:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B3788:
    lw $ra, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop
