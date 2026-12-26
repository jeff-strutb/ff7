# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sting 801B165C DrawRubyTentaclePart
# WHAT IT DOES: Draws one part of a tentacle's body, cut off flat where it meets the ground.
# HOW: Turns every point into the battle's space first and pulls each one that lies under the ground up to it. Then draws the shaded
#      triangles and quads as the camera sees them; the two lists of textured faces are taken to be empty.
# Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets, the
#      part's matrix in the battle, the camera's matrix. Exit: the place behind the last packet.
.section .text.DrawRubyTentaclePart, "ax", @progbits
.globl DrawRubyTentaclePart
DrawRubyTentaclePart:
    addiu $sp, $sp, -0x1068
    sw $s6, 0x1058($sp)
    addu $s6, $a0, $zero
    sw $fp, 0x1060($sp)
    addu $fp, $a3, $zero
    sw $s5, 0x1054($sp)
    addu $s5, $zero, $zero
    sw $s2, 0x1048($sp)
    addiu $s2, $sp, 0x10
    sw $s1, 0x1044($sp)
    addu $s1, $s2, $zero
    sw $ra, 0x1064($sp)
    sw $s7, 0x105C($sp)
    sw $s4, 0x1050($sp)
    sw $s3, 0x104C($sp)
    sw $s0, 0x1040($sp)
    sw $a1, 0x1020($sp)
    sw $a2, 0x1028($sp)
    lw $v0, 0x0($s6)
    lw $s0, 0x1078($sp)
    lw $s7, 0x107C($sp)
    addiu $s4, $v0, 0x4
    lw $v0, 0x0($v0)
    addu $a0, $s0, $zero
    jal SetRotMatrix
     addu $s3, $s4, $v0
    jal SetTransMatrix
     addu $a0, $s0, $zero
.L801B16CC:
    lw $v0, 0x0($s6)
    nop
    lw $v0, 0x0($v0)
    nop
    bgez $v0, .L801B16E8
     nop
    addiu $v0, $v0, 0x7
.L801B16E8:
    sra $v0, $v0, 3
    slt $v0, $s5, $v0
    beq $v0, $zero, .L801B173C
     addu $a0, $s4, $zero
    addu $a1, $s2, $zero
    jal RotTrans
     addiu $a2, $sp, 0x1010
    lhu $v0, 0x0($s2)
    nop
    sh $v0, 0x10($s1)
    lw $v0, 0x4($s2)
    nop
    blez $v0, .L801B1724
     addiu $s4, $s4, 0x8
    addu $v0, $zero, $zero
.L801B1724:
    sh $v0, 0x12($s1)
    lhu $v0, 0x8($s2)
    addiu $s5, $s5, 0x1
    sh $v0, 0x14($s1)
    j .L801B16CC
     addiu $s1, $s1, 0x8
.L801B173C:
    addiu $s4, $s2, 0x10
    addiu $s3, $s3, 0x8
    jal SetRotMatrix
     addu $a0, $s7, $zero
    jal SetTransMatrix
     addu $a0, $s7, $zero
    lh $s1, 0x0($s3)
    addiu $s3, $s3, 0x4
    addu $a3, $fp, $zero
    addu $s5, $zero, $zero
    lh $v0, 0x0($s3)
    lh $v1, 0x4($s3)
    addu $t3, $s4, $v0
    lh $v0, 0x2($s3)
    addu $t1, $s4, $v1
    blez $s1, .L801B19B0
     addu $t2, $s4, $v0
    ori $v0, $zero, 0xE
    lw $t8, 0x1028($sp)
    lui $t0, 0xFF
    ori $t0, $t0, 0xFFFF
    lui $s0, 0xFF00
    addiu $a1, $s3, 0x10
    addiu $a2, $a3, 0x7
    subu $s2, $v0, $t8
.L801B17A0:
    addu $t4, $t3, $zero
    addu $t5, $t2, $zero
    addu $t6, $t1, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lh $v0, 0x4($a1)
    lh $v1, 0x8($a1)
    addu $t3, $s4, $v0
    lh $v0, 0x6($a1)
    addu $t1, $s4, $v1
    addu $t2, $s4, $v0
    addiu $v0, $sp, 0x1010
    addu $t4, $v0, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x1010($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B199C
     nop
    lw $v0, 0x4($s6)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B182C
     ori $v0, $zero, 0x1
    j .L801B1844
     sw $v0, 0x1014($sp)
.L801B182C:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x1014
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B1844:
    lw $v0, 0x1014($sp)
    nop
    blez $v0, .L801B199C
     nop
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    lui $v0, 0x600
    sw $v0, 0x0($a3)
    addiu $v0, $sp, 0x1018
    addu $t4, $v0, $zero
    swc2 $7, 0x0($t4)
    lw $a0, 0x1018($sp)
    lw $t8, 0x1020($sp)
    lw $v1, 0x0($a3)
    srav $a0, $a0, $s2
    sll $a0, $a0, 2
    addu $a0, $a0, $t8
    lw $v0, 0x0($a0)
    and $v1, $v1, $s0
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t0
    and $v0, $v0, $s0
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    addiu $v0, $a3, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $a3, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $a3, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lh $v0, 0xA($s6)
    nop
    beq $v0, $zero, .L801B1950
     addiu $v0, $s3, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $s3, 0xC
    addu $t5, $v0, $zero
    addu $t6, $a1, $zero
    lwc2 $20, 0x0($t4)
    lwc2 $21, 0x0($t5)
    lwc2 $22, 0x0($t6)
    lwc2 $6, 0x0($t6)
    lhu $t8, 0xA($s6)
    nop
    addu $t4, $t8, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4AF8002A         # cop2 0x0F8002A
    addiu $v0, $a3, 0x4
    addu $t4, $v0, $zero
    addiu $v0, $a3, 0xC
    addu $t5, $v0, $zero
    addiu $v0, $a3, 0x14
    addu $t6, $v0, $zero
    swc2 $20, 0x0($t4)
    swc2 $21, 0x0($t5)
    swc2 $22, 0x0($t6)
    j .L801B1974
     nop
.L801B1950:
    lw $v0, -0x8($a1)
    nop
    sw $v0, -0x3($a2)
    lw $v0, -0x4($a1)
    nop
    sw $v0, 0x5($a2)
    lw $v0, 0x0($a1)
    nop
    sw $v0, 0xD($a2)
.L801B1974:
    lw $v0, 0x4($s6)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B1998
     addiu $a3, $a3, 0x1C
    lbu $v0, 0x0($a2)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($a2)
.L801B1998:
    addiu $a2, $a2, 0x1C
.L801B199C:
    addiu $a1, $a1, 0x14
    addiu $s5, $s5, 0x1
    slt $v0, $s5, $s1
    bne $v0, $zero, .L801B17A0
     addiu $s3, $s3, 0x14
.L801B19B0:
    lh $s1, 0x0($s3)
    addiu $s3, $s3, 0x4
    addu $s5, $zero, $zero
    lh $v0, 0x0($s3)
    lh $v1, 0x4($s3)
    addu $t3, $s4, $v0
    lh $v0, 0x2($s3)
    addu $t1, $s4, $v1
    blez $s1, .L801B1C70
     addu $t2, $s4, $v0
    lui $s2, 0x800
    ori $v0, $zero, 0xE
    lw $t8, 0x1028($sp)
    lui $s0, 0xFF
    ori $s0, $s0, 0xFFFF
    lui $s7, 0xFF00
    addiu $a1, $s3, 0x14
    addiu $t0, $a3, 0x7
    subu $a2, $v0, $t8
.L801B19FC:
    addu $t4, $t3, $zero
    addu $t5, $t2, $zero
    addu $t6, $t1, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lh $v0, 0x4($a1)
    lh $v1, 0x8($a1)
    addu $t3, $s4, $v0
    lh $v0, 0x6($a1)
    addu $t1, $s4, $v1
    addu $t2, $s4, $v0
    addiu $v0, $sp, 0x1010
    addu $t4, $v0, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    lw $v0, 0x1010($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B1C5C
     nop
    lw $v0, 0x4($s6)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801B1A88
     ori $v0, $zero, 0x1
    j .L801B1AA0
     sw $v0, 0x1014($sp)
.L801B1A88:
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $sp, 0x1014
    addu $t4, $v0, $zero
    swc2 $24, 0x0($t4)
.L801B1AA0:
    lw $v0, 0x1014($sp)
    nop
    blez $v0, .L801B1C5C
     addiu $v0, $a3, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $a3, 0x10
    addu $t5, $v0, $zero
    addiu $v0, $a3, 0x18
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    lh $v0, -0xE($a1)
    nop
    addu $v0, $s4, $v0
    addu $t4, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $a3, 0x20
    addu $t4, $v0, $zero
    swc2 $14, 0x0($t4)
    nop
    nop
    .word 0x4B68002E         # cop2 0x168002E
    addiu $v0, $sp, 0x1018
    addu $t4, $v0, $zero
    swc2 $7, 0x0($t4)
    lw $a0, 0x1018($sp)
    sw $s2, 0x0($a3)
    lw $t8, 0x1020($sp)
    srav $a0, $a0, $a2
    sll $a0, $a0, 2
    addu $a0, $a0, $t8
    lw $v0, 0x0($a0)
    nop
    and $v0, $v0, $s0
    or $v0, $v0, $s2
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $s0
    and $v0, $v0, $s7
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lh $v0, 0xA($s6)
    nop
    beq $v0, $zero, .L801B1C04
     addiu $v0, $s3, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $s3, 0xC
    addu $t5, $v0, $zero
    addiu $v0, $s3, 0x10
    addu $t6, $v0, $zero
    lwc2 $20, 0x0($t4)
    lwc2 $21, 0x0($t5)
    lwc2 $22, 0x0($t6)
    lwc2 $6, 0x0($t6)
    lhu $t8, 0xA($s6)
    nop
    addu $t4, $t8, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4AF8002A         # cop2 0x0F8002A
    addiu $v0, $a3, 0x4
    addu $t4, $v0, $zero
    addiu $v0, $a3, 0xC
    addu $t5, $v0, $zero
    addiu $v0, $a3, 0x14
    addu $t6, $v0, $zero
    swc2 $20, 0x0($t4)
    swc2 $21, 0x0($t5)
    swc2 $22, 0x0($t6)
    addu $t4, $a1, $zero
    lwc2 $6, 0x0($t4)
    lhu $t8, 0xA($s6)
    nop
    addu $t4, $t8, $zero
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $a3, 0x1C
    addu $t4, $v0, $zero
    swc2 $22, 0x0($t4)
    j .L801B1C34
     nop
.L801B1C04:
    lw $v0, -0xC($a1)
    nop
    sw $v0, -0x3($t0)
    lw $v0, -0x8($a1)
    nop
    sw $v0, 0x5($t0)
    lw $v0, -0x4($a1)
    nop
    sw $v0, 0xD($t0)
    lw $v0, 0x0($a1)
    nop
    sw $v0, 0x15($t0)
.L801B1C34:
    lw $v0, 0x4($s6)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L801B1C58
     addiu $a3, $a3, 0x24
    lbu $v0, 0x0($t0)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x0($t0)
.L801B1C58:
    addiu $t0, $t0, 0x24
.L801B1C5C:
    addiu $a1, $a1, 0x18
    addiu $s5, $s5, 0x1
    slt $v0, $s5, $s1
    bne $v0, $zero, .L801B19FC
     addiu $s3, $s3, 0x18
.L801B1C70:
    addu $v0, $a3, $zero
    lw $ra, 0x1064($sp)
    lw $fp, 0x1060($sp)
    lw $s7, 0x105C($sp)
    lw $s6, 0x1058($sp)
    lw $s5, 0x1054($sp)
    lw $s4, 0x1050($sp)
    lw $s3, 0x104C($sp)
    lw $s2, 0x1048($sp)
    lw $s1, 0x1044($sp)
    lw $s0, 0x1040($sp)
    addiu $sp, $sp, 0x1068
    jr $ra
     nop

# @routine m_sting 801B3AB0 DrawRubyTentacle
# WHAT IT DOES: Draws a whole tentacle.
# HOW: Goes through the parts of the actor's body. Each one that has a model is taken out of the camera's view into the battle's space and
#      drawn with its own model.
# Entry: the actor's number, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets. Exit: the
#      place behind the last packet.
.section .text.DrawRubyTentacle, "ax", @progbits
.globl DrawRubyTentacle
DrawRubyTentacle:
    addiu $sp, $sp, -0x78
    sw $s7, 0x6C($sp)
    addu $s7, $a1, $zero
    sw $fp, 0x70($sp)
    addu $fp, $a2, $zero
    sw $s5, 0x64($sp)
    addu $s5, $a3, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(battleModels)
    addiu $v1, $v1, %lo(battleModels)
    sw $s1, 0x54($sp)
    addu $s1, $v0, $v1
    sw $ra, 0x74($sp)
    sw $s6, 0x68($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s0, 0x50($sp)
    lh $v0, 0x10($s1)
    nop
    blez $v0, .L801B3BB4
     addu $s2, $zero, $zero
    lui $s6, %hi(battle_camera_matrix)
    addiu $s6, $s6, %lo(battle_camera_matrix)
    addiu $s4, $sp, 0x28
    ori $s3, $zero, 0x174
    addu $s0, $s1, $zero
.L801B3B34:
    lw $v0, 0x78($s0)
    nop
    beq $v0, $zero, .L801B3B9C
     addiu $s2, $s2, 0x1
    addu $a0, $s6, $zero
    addu $a1, $s1, $s3
    jal MakeMatrixRelative
     addu $a2, $s4, $zero
    addiu $a0, $sp, 0x18
    addu $a1, $s7, $zero
    lw $v1, 0x78($s0)
    ori $v0, $zero, 0x80
    sw $v0, 0x1C($sp)
    ori $v0, $zero, 0x20
    addu $a2, $fp, $zero
    sh $zero, 0x20($sp)
    sh $zero, 0x22($sp)
    sh $v0, 0x24($sp)
    sw $v1, 0x18($sp)
    lhu $v0, 0x16($s1)
    addu $a3, $s5, $zero
    sh $v0, 0x26($sp)
    sw $s4, 0x10($sp)
    jal DrawRubyTentaclePart
     sw $s6, 0x14($sp)
    addu $s5, $v0, $zero
.L801B3B9C:
    addiu $s3, $s3, 0x34
    lh $v0, 0x10($s1)
    nop
    slt $v0, $s2, $v0
    bne $v0, $zero, .L801B3B34
     addiu $s0, $s0, 0x4
.L801B3BB4:
    addu $v0, $s5, $zero
    lw $ra, 0x74($sp)
    lw $fp, 0x70($sp)
    lw $s7, 0x6C($sp)
    lw $s6, 0x68($sp)
    lw $s5, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_sting 801B3D20 RaiseRubyTentacleTask
# WHAT IT DOES: Lets one tentacle come out of the ground.
# HOW: The first frame puts the actor 5000 under the ground. Then it rises 333 in each of 14 frames, with smoke round it. The
#      last of them puts it on the ground exactly and lets the battle show it itself. Until the end this task draws it.
# Entry: nothing; the running task holds the actor's number in state. Exit: the packet pointer moves on.
.section .text.RaiseRubyTentacleTask, "ax", @progbits
.globl RaiseRubyTentacleTask
RaiseRubyTentacleTask:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B3EE0
     addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B3DA8
     slti $v0, $v0, 0xF
    lh $a0, 0x0($s0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    ori $v1, $zero, 0x1388
    lui $at, %hi(D_80151E4A)
    addu $at, $at, $v0
    sh $v1, %lo(D_80151E4A)($at)
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    j .L801B3F08
     sh $v0, 0x2($s0)
.L801B3DA8:
    beq $v0, $zero, .L801B3ECC
     addiu $v0, $zero, -0x1
    lh $a0, 0x0($s0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E4A)
    addu $at, $at, $v0
    lhu $v1, %lo(D_80151E4A)($at)
    nop
    addiu $v1, $v1, -0x14D
    lui $at, %hi(D_80151E4A)
    addu $at, $at, $v0
    sh $v1, %lo(D_80151E4A)($at)
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0xE
    bne $v1, $v0, .L801B3E78
     nop
    lh $a0, 0x0($s0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D05)
    addu $at, $at, $v0
    lbu $v1, %lo(D_80151D05)($at)
    nop
    andi $v1, $v1, 0xFB
    lui $at, %hi(D_80151D05)
    addu $at, $at, $v0
    sb $v1, %lo(D_80151D05)($at)
    lh $a0, 0x0($s0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E4A)
    addu $at, $at, $v0
    sh $zero, %lo(D_80151E4A)($at)
.L801B3E78:
    lh $v1, 0x0($s0)
    lui $a1, %hi(ruby_tentacle_rise_smoke)
    lw $a1, %lo(ruby_tentacle_rise_smoke)($a1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(D_80151E48)
    addiu $v0, $v0, %lo(D_80151E48)
    addiu $a1, $a1, 0x100
    lui $at, %hi(ruby_tentacle_rise_smoke)
    sw $a1, %lo(ruby_tentacle_rise_smoke)($at)
    jal SmokeRoundRubyTentacle
     addu $a0, $a0, $v0
    lui $at, %hi(ruby_tentacle_rise_smoke)
    sw $v0, %lo(ruby_tentacle_rise_smoke)($at)
    j .L801B3ED0
     nop
.L801B3ECC:
    sh $v0, 0x0($s0)
.L801B3ED0:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B3EE0:
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $a0, 0x0($s0)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawRubyTentacle
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B3F08:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_sting 801B3F1C SinkRubyTentacleTask
# WHAT IT DOES: Lets one tentacle go back into the ground.
# HOW: The first frame stops the battle from showing the actor. Then it goes down 166 in each of 29 frames, with smoke round it, and
#      this task draws it.
# Entry: nothing; the running task holds the actor's number in state. Exit: the packet pointer moves on.
.section .text.SinkRubyTentacleTask, "ax", @progbits
.globl SinkRubyTentacleTask
SinkRubyTentacleTask:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B4064
     addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B3FB4
     slti $v0, $v0, 0x1E
    lh $a0, 0x0($s0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D05)
    addu $at, $at, $v0
    lbu $v1, %lo(D_80151D05)($at)
    nop
    ori $v1, $v1, 0x4
    lui $at, %hi(D_80151D05)
    addu $at, $at, $v0
    sb $v1, %lo(D_80151D05)($at)
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    j .L801B408C
     sh $v0, 0x2($s0)
.L801B3FB4:
    beq $v0, $zero, .L801B4050
     addiu $v0, $zero, -0x1
    lh $a0, 0x0($s0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E4A)
    addu $at, $at, $v0
    lhu $v1, %lo(D_80151E4A)($at)
    lui $a1, %hi(ruby_tentacle_sink_smoke)
    lw $a1, %lo(ruby_tentacle_sink_smoke)($a1)
    addiu $v1, $v1, 0xA6
    lui $at, %hi(D_80151E4A)
    addu $at, $at, $v0
    sh $v1, %lo(D_80151E4A)($at)
    lh $v1, 0x0($s0)
    addiu $a1, $a1, 0x100
    lui $at, %hi(ruby_tentacle_sink_smoke)
    sw $a1, %lo(ruby_tentacle_sink_smoke)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(D_80151E48)
    addiu $v0, $v0, %lo(D_80151E48)
    jal SmokeRoundRubyTentacle
     addu $a0, $a0, $v0
    lui $at, %hi(ruby_tentacle_sink_smoke)
    sw $v0, %lo(ruby_tentacle_sink_smoke)($at)
    j .L801B4054
     nop
.L801B4050:
    sh $v0, 0x0($s0)
.L801B4054:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B4064:
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $a0, 0x0($s0)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawRubyTentacle
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B408C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_sting 801B40A0 TentacleRiseStart
# WHAT IT DOES: Starts the rise of one tentacle.
# HOW: Starts its task and gives it the actor.
# Entry: the actor's number. Exit: nothing.
.section .text.TentacleRiseStart, "ax", @progbits
.globl TentacleRiseStart
TentacleRiseStart:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(RaiseRubyTentacleTask)
    addiu $a0, $a0, %lo(RaiseRubyTentacleTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addu $at, $at, $v0
    sh $s0, %lo(effect_tasks)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_sting 801B40E4 TentacleSinkStart
# WHAT IT DOES: Starts the way back of one tentacle.
# HOW: Starts its task and gives it the actor.
# Entry: the actor's number. Exit: nothing.
.section .text.TentacleSinkStart, "ax", @progbits
.globl TentacleSinkStart
TentacleSinkStart:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(SinkRubyTentacleTask)
    addiu $a0, $a0, %lo(SinkRubyTentacleTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addu $at, $at, $v0
    sh $s0, %lo(effect_tasks)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
