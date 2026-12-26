# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_dynamite 801B04D0 DrawDynamiteFuseSparks
# WHAT IT DOES: Draws the sparks of the burning fuse of a stick of dynamite.
# HOW: Finds the end of the fuse with the turn of the stick. Ten times it draws a line from there in a random direction, bright at the fuse and
#      black at its end, and a bright point in another random direction. Each reaches 100 to 199 units.
# Entry: the stick's place, its turn, the angle of the actor who holds it. Exit: the packet pointer moves on.
.section .text.DrawDynamiteFuseSparks, "ax", @progbits
.globl DrawDynamiteFuseSparks
DrawDynamiteFuseSparks:
    addiu $sp, $sp, -0x78
    sw $s2, 0x58($sp)
    addu $s2, $a0, $zero
    addu $a0, $a1, $zero
    sw $s1, 0x54($sp)
    addiu $s1, $sp, 0x28
    addu $a1, $s1, $zero
    sw $s0, 0x50($sp)
    addu $s0, $a2, $zero
    sw $ra, 0x74($sp)
    sw $fp, 0x70($sp)
    sw $s7, 0x6C($sp)
    sw $s6, 0x68($sp)
    sw $s5, 0x64($sp)
    sw $s4, 0x60($sp)
    jal RotMatrix
     sw $s3, 0x5C($sp)
    sll $s0, $s0, 16
    sra $a0, $s0, 16
    jal RotMatrixY
     addu $a1, $s1, $zero
    addu $a0, $s1, $zero
    addu $fp, $zero, $zero
    lui $s7, 0x51EB
    ori $s7, $s7, 0x851F
    addiu $s4, $sp, 0x20
    addiu $v0, $sp, 0x48
    lh $v1, 0x0($s2)
    addu $s3, $v0, $zero
    sw $v1, 0x3C($sp)
    lh $v0, 0x2($s2)
    lui $s6, %hi(battle_camera_matrix)
    addiu $s6, $s6, %lo(battle_camera_matrix)
    sw $v0, 0x40($sp)
    lh $v0, 0x4($s2)
    addiu $s5, $sp, 0x4C
    jal SetRotMatrix
     sw $v0, 0x44($sp)
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $a0, %hi(dynamite_fuse_end)
    addiu $a0, $a0, %lo(dynamite_fuse_end)
    addiu $a1, $sp, 0x18
    jal RotTransSV
     addu $a2, $s3, $zero
.L801B0584:
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B05A0
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B05A0:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042BE0
     sh $v0, 0x10($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B05C0
     addiu $a0, $sp, 0x10
    addiu $v0, $v1, 0xFFF
.L801B05C0:
    addu $a1, $s1, $zero
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x12($sp)
    jal RotMatrixYXZ
     sh $zero, 0x14($sp)
    lh $v0, 0x18($sp)
    lh $v1, 0x1A($sp)
    lh $a1, 0x1C($sp)
    addu $a0, $s1, $zero
    sw $v0, 0x3C($sp)
    sw $v1, 0x40($sp)
    jal SetRotMatrix
     sw $a1, 0x44($sp)
    jal SetTransMatrix
     addu $a0, $s1, $zero
    jal func_80042BE0
     nop
    mult $v0, $s7
    lui $a0, %hi(dynamite_spark_reach)
    addiu $a0, $a0, %lo(dynamite_spark_reach)
    addu $a1, $s4, $zero
    sra $v1, $v0, 31
    mfhi $a3
    sra $a3, $a3, 5
    subu $a3, $a3, $v1
    sll $v1, $a3, 1
    addu $v1, $v1, $a3
    sll $v1, $v1, 3
    addu $v1, $v1, $a3
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x64
    lui $at, %hi(D_801C4864)
    sh $v0, %lo(D_801C4864)($at)
    jal RotTransSV
     addu $a2, $s3, $zero
    jal SetRotMatrix
     addu $a0, $s6, $zero
    jal SetTransMatrix
     addu $a0, $s6, $zero
    lui $s0, %hi(dynamite_packets)
    lw $s0, %lo(dynamite_packets)($s0)
    jal SetLineG2
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    addiu $a0, $sp, 0x18
    addiu $a1, $s0, 0x8
    addu $a2, $s5, $zero
    jal RotTransPers
     addu $a3, $s3, $zero
    addu $s2, $v0, $zero
    blez $s2, .L801B0700
     addu $a0, $s4, $zero
    addiu $a1, $s0, 0x10
    addu $a2, $s5, $zero
    addu $a3, $s3, $zero
    ori $v0, $zero, 0x40
    sb $v0, 0xD($s0)
    ori $v0, $zero, 0x80
    sb $zero, 0xE($s0)
    sb $zero, 0x6($s0)
    sb $zero, 0x5($s0)
    sb $zero, 0x4($s0)
    jal RotTransPers
     sb $v0, 0xC($s0)
    addu $a1, $s0, $zero
    sra $a0, $s2, 2
    sll $a0, $a0, 2
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s0, 0x14
    lui $at, %hi(dynamite_packets)
    sw $v0, %lo(dynamite_packets)($at)
.L801B0700:
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B071C
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B071C:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042BE0
     sh $v0, 0x10($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B073C
     addiu $a0, $sp, 0x10
    addiu $v0, $v1, 0xFFF
.L801B073C:
    addu $a1, $s1, $zero
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x12($sp)
    jal RotMatrixYXZ
     sh $zero, 0x14($sp)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    jal func_80042BE0
     nop
    mult $v0, $s7
    lui $a0, %hi(dynamite_spark_reach)
    addiu $a0, $a0, %lo(dynamite_spark_reach)
    addu $a1, $s4, $zero
    sra $v1, $v0, 31
    mfhi $a3
    sra $a3, $a3, 5
    subu $a3, $a3, $v1
    sll $v1, $a3, 1
    addu $v1, $v1, $a3
    sll $v1, $v1, 3
    addu $v1, $v1, $a3
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x64
    lui $at, %hi(D_801C4864)
    sh $v0, %lo(D_801C4864)($at)
    jal RotTransSV
     addu $a2, $s3, $zero
    jal SetRotMatrix
     addu $a0, $s6, $zero
    jal SetTransMatrix
     addu $a0, $s6, $zero
    lui $s0, %hi(dynamite_packets)
    lw $s0, %lo(dynamite_packets)($s0)
    jal SetTile1
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    addu $a0, $s4, $zero
    addiu $a1, $s0, 0x8
    addu $a2, $s5, $zero
    jal RotTransPers
     addu $a3, $s3, $zero
    addu $s2, $v0, $zero
    blez $s2, .L801B084C
     addiu $v0, $fp, 0x1
    addu $a1, $s0, $zero
    ori $v0, $zero, 0x80
    sb $v0, 0x4($s0)
    ori $v0, $zero, 0x40
    sra $a0, $s2, 2
    sll $a0, $a0, 2
    sb $v0, 0x5($s0)
    sb $zero, 0x6($s0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s0, 0xC
    lui $at, %hi(dynamite_packets)
    sw $v0, %lo(dynamite_packets)($at)
    addiu $v0, $fp, 0x1
.L801B084C:
    addu $fp, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0584
     nop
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

# @routine m_dynamite 801B0898 DrawThrownDynamiteTask
# WHAT IT DOES: Draws the thrown stick of dynamite and moves it on.
# HOW: The stick turns over as it flies and leaves sparks. It falls and ends after 20 frames, at its target.
# Entry: nothing; the running task holds the place, the step and the way it was thrown in valueC. Exit: the packet pointer moves on.
.section .text.DrawThrownDynamiteTask, "ax", @progbits
.globl DrawThrownDynamiteTask
DrawThrownDynamiteTask:
    addiu $sp, $sp, -0x80
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s0, 0x70($sp)
    addiu $s0, $sp, 0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addu $a1, $s0, $zero
    sw $ra, 0x7C($sp)
    sw $s2, 0x78($sp)
    sw $s1, 0x74($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lui $v1, %hi(D_801C488C)
    addiu $v1, $v1, %lo(D_801C488C)
    lh $v0, 0x2($s2)
    addiu $s1, $v1, -0x4
    subu $v0, $zero, $v0
    sll $v0, $v0, 9
    sh $v0, 0x0($v1)
    lhu $v0, 0x14($s2)
    nop
    addiu $v0, $v0, 0x400
    lui $at, %hi(D_801C488A)
    sh $v0, %lo(D_801C488A)($at)
    jal RotMatrix
     addu $a0, $s1, $zero
    lui $a1, %hi(dynamite_thrown_scale)
    addiu $a1, $a1, %lo(dynamite_thrown_scale)
    jal ScaleMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s2)
    addu $a1, $s0, $zero
    sw $v0, 0x44($sp)
    lh $v0, 0x6($s2)
    addiu $s0, $sp, 0x50
    sw $v0, 0x48($sp)
    lh $v0, 0x8($s2)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x4C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(dynamite_thrown_request)
    addiu $a0, $a0, %lo(dynamite_thrown_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(dynamite_packets)
    lw $a3, %lo(dynamite_packets)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addiu $a0, $s2, 0x4
    addu $a1, $s1, $zero
    lui $at, %hi(dynamite_packets)
    sw $v0, %lo(dynamite_packets)($at)
    jal DrawDynamiteFuseSparks
     addu $a2, $zero, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0A14
     nop
    lhu $v0, 0x4($s2)
    lhu $v1, 0xC($s2)
    lhu $a0, 0xE($s2)
    lhu $a1, 0x10($s2)
    addu $v0, $v0, $v1
    lhu $v1, 0x8($s2)
    sh $v0, 0x4($s2)
    lhu $v0, 0x6($s2)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s2)
    lhu $v1, 0xE($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s2)
    lhu $v0, 0x2($s2)
    addiu $v1, $v1, 0x14
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0xE($s2)
    ori $v1, $zero, 0x14
    bne $v0, $v1, .L801B0A14
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0A14:
    lw $ra, 0x7C($sp)
    lw $s2, 0x78($sp)
    lw $s1, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine m_dynamite 801B0A30 DrawHeldDynamiteTask
# WHAT IT DOES: Draws the stick of dynamite in the attacker's hand.
# HOW: The stick gets the place and the turn of the body part that holds it, set a little off the hand. The fuse gives sparks from frame 25 on.
#      It ends at 53, when the stick is thrown.
# Entry: nothing; the running task holds the attacker. Exit: the packet pointer moves on.
.section .text.DrawHeldDynamiteTask, "ax", @progbits
.globl DrawHeldDynamiteTask
DrawHeldDynamiteTask:
    addiu $sp, $sp, -0xC0
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0xB8($sp)
    sw $s5, 0xB4($sp)
    sw $s4, 0xB0($sp)
    sw $s3, 0xAC($sp)
    sw $s2, 0xA8($sp)
    sw $s1, 0xA4($sp)
    sw $s0, 0xA0($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $a0, 0x1E($s2)
    addiu $s5, $sp, 0x78
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D11)
    addiu $at, $at, %lo(D_80151D11)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s5, $zero
    lh $a0, 0x1E($s2)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151D11)
    addiu $at, $at, %lo(D_80151D11)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lui $at, %hi(D_80151E74)
    addiu $at, $at, %lo(D_80151E74)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x70($sp)
    lh $a0, 0x1E($s2)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151D11)
    addiu $at, $at, %lo(D_80151D11)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lui $at, %hi(D_80151E76)
    addiu $at, $at, %lo(D_80151E76)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x72($sp)
    lh $a0, 0x1E($s2)
    addiu $s4, $sp, 0x70
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151D11)
    addiu $at, $at, %lo(D_80151D11)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    addiu $s1, $sp, 0x30
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lui $at, %hi(D_80151E78)
    addiu $at, $at, %lo(D_80151E78)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addu $a1, $s1, $zero
    sh $v0, 0x74($sp)
    lh $a2, 0x1E($s2)
    nop
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $v0
    lhu $s0, 0x0($at)
    jal RotMatrix
     addu $a0, $s4, $zero
    addu $a1, $s1, $zero
    sll $s0, $s0, 16
    sra $s3, $s0, 16
    jal RotMatrixY
     addu $a0, $s3, $zero
    addu $a0, $s1, $zero
    lh $v1, 0x78($sp)
    lh $a1, 0x7A($sp)
    lh $a2, 0x7C($sp)
    ori $v0, $zero, 0x14
    sh $v0, 0x80($sp)
    addiu $v0, $zero, -0x32
    sh $v0, 0x82($sp)
    addiu $v0, $zero, -0x1E
    sh $v0, 0x84($sp)
    sw $v1, 0x44($sp)
    sw $a1, 0x48($sp)
    jal SetRotMatrix
     sw $a2, 0x4C($sp)
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addiu $a0, $sp, 0x80
    addu $a1, $s5, $zero
    jal RotTransSV
     addiu $a2, $sp, 0x88
    addu $a0, $s4, $zero
    addu $a1, $s1, $zero
    lhu $v0, 0x70($sp)
    lhu $v1, 0x74($sp)
    addiu $v0, $v0, -0x258
    addiu $v1, $v1, -0x190
    sh $v0, 0x70($sp)
    jal RotMatrix
     sh $v1, 0x74($sp)
    addu $a0, $s3, $zero
    jal RotMatrixY
     addu $a1, $s1, $zero
    lui $a1, %hi(dynamite_held_scale)
    addiu $a1, $a1, %lo(dynamite_held_scale)
    jal ScaleMatrix
     addu $a0, $s1, $zero
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s1, $zero
    addiu $s0, $sp, 0x50
    lh $v0, 0x78($sp)
    lh $v1, 0x7A($sp)
    lh $a3, 0x7C($sp)
    addu $a2, $s0, $zero
    sw $v0, 0x44($sp)
    sw $v1, 0x48($sp)
    jal CompMatrix
     sw $a3, 0x4C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(dynamite_held_request)
    addiu $a0, $a0, %lo(dynamite_held_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(dynamite_packets)
    lw $a3, %lo(dynamite_packets)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s2)
    lui $at, %hi(dynamite_packets)
    sw $v0, %lo(dynamite_packets)($at)
    slti $v1, $v1, 0x19
    bne $v1, $zero, .L801B0D54
     addu $a0, $s5, $zero
    addu $a1, $s4, $zero
    jal DrawDynamiteFuseSparks
     addu $a2, $s3, $zero
.L801B0D54:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0D8C
     ori $v1, $zero, 0x35
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0D8C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0D8C:
    lw $ra, 0xB8($sp)
    lw $s5, 0xB4($sp)
    lw $s4, 0xB0($sp)
    lw $s3, 0xAC($sp)
    lw $s2, 0xA8($sp)
    lw $s1, 0xA4($sp)
    lw $s0, 0xA0($sp)
    addiu $sp, $sp, 0xC0
    jr $ra
     nop

# @routine m_dynamite 801B0DB4 DrawDynamitePieceTask
# WHAT IT DOES: Draws one glowing piece of the burst stick and moves it on.
# HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight. It falls, bounces off the ground and
#      gets darker in its last 8 frames. It ends after 30 frames.
# Entry: nothing; the running task holds the place, the step, the turn in stepC and the picture in stepD. Exit: the packet pointer moves on.
.section .text.DrawDynamitePieceTask, "ax", @progbits
.globl DrawDynamitePieceTask
DrawDynamitePieceTask:
    addiu $sp, $sp, -0x78
    addu $a0, $zero, $zero
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x74($sp)
    sw $s2, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
.L801B0DE8:
    sll $v0, $a0, 16
    addiu $v1, $a0, 0x1
    addu $a0, $v1, $zero
    sra $v0, $v0, 15
    addu $v0, $v0, $a1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x3
    sh $zero, 0x2C($v0)
    sh $zero, 0x26($v0)
    bne $v1, $zero, .L801B0DE8
     sh $zero, 0x20($v0)
    lh $v0, 0x2($s1)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x16
    bne $v0, $zero, .L801B0E38
     ori $s2, $zero, 0x8
    ori $v0, $zero, 0x1E
    subu $s2, $v0, $v1
.L801B0E38:
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    sh $zero, 0x52($sp)
    sh $zero, 0x50($sp)
    lhu $v0, 0x16($s1)
    addu $a0, $s0, $zero
    jal SetRotMatrix
     sh $v0, 0x54($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    addiu $a1, $sp, 0x44
    jal RotTrans
     addiu $a2, $sp, 0x58
    addiu $a0, $sp, 0x50
    addiu $a1, $sp, 0x10
    ori $v0, $zero, 0x800
    sh $v0, 0x40($sp)
    sh $v0, 0x38($sp)
    jal RotMatrixYXZ
     sh $v0, 0x30($sp)
    addiu $s0, $sp, 0x30
    addu $a0, $s0, $zero
    jal MulMatrix
     addiu $a1, $sp, 0x10
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lhu $v0, 0x1A($s1)
    ori $v1, $zero, 0x8
    lui $at, %hi(D_801C48B8)
    sh $v0, %lo(D_801C48B8)($at)
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0ED0
     ori $v0, $zero, 0x2E
    ori $v0, $zero, 0x2C
.L801B0ED0:
    lui $at, %hi(D_801C48B7)
    sb $v0, %lo(D_801C48B7)($at)
    sll $v0, $s2, 4
    lui $v1, %hi(D_801C48B4)
    addiu $v1, $v1, %lo(D_801C48B4)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801C48B6)
    sb $v0, %lo(D_801C48B6)($at)
    lui $at, %hi(D_801C48B5)
    sb $v0, %lo(D_801C48B5)($at)
    sb $v0, 0x0($v1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0FB4
     nop
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s1)
    lhu $v0, 0x8($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lhu $v1, 0x10($s1)
    lh $a0, 0x6($s1)
    addu $v0, $v0, $v1
    blez $a0, .L801B0F78
     sh $v0, 0x8($s1)
    lh $v0, 0xE($s1)
    sh $zero, 0x6($s1)
    subu $v0, $zero, $v0
    sh $v0, 0xE($s1)
.L801B0F78:
    lhu $v0, 0xE($s1)
    lhu $v1, 0x16($s1)
    addiu $v0, $v0, 0x14
    sh $v0, 0xE($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x200
    sh $v1, 0x16($s1)
    ori $v1, $zero, 0x1E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0FB4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0FB4:
    lw $ra, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_dynamite 801B0FD0 DrawDynamiteBlastTask
# WHAT IT DOES: Draws the blast of the dynamite.
# HOW: A model that turns, grows and fades out in 30 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawDynamiteBlastTask, "ax", @progbits
.globl DrawDynamiteBlastTask
DrawDynamiteBlastTask:
    addiu $sp, $sp, -0x90
    addiu $a0, $sp, 0x50
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x88($sp)
    sw $s1, 0x84($sp)
    sw $s0, 0x80($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    addiu $a1, $sp, 0x10
    sh $zero, 0x54($sp)
    sh $zero, 0x50($sp)
    sll $v0, $v0, 5
    jal RotMatrix
     sh $v0, 0x52($sp)
    addiu $a0, $sp, 0x10
    lh $v1, 0x2($s1)
    addiu $a1, $sp, 0x70
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addiu $v0, $v0, 0x400
    sw $v0, 0x78($sp)
    sw $v0, 0x74($sp)
    jal ScaleMatrix
     sw $v0, 0x70($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $t0, %hi(D_801C48CA)
    addiu $t0, $t0, %lo(D_801C48CA)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v1, 0x2($s1)
    lui $a3, %hi(dynamite_packets)
    lw $a3, %lo(dynamite_packets)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    jal DrawEffectModel
     sh $v0, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(dynamite_packets)
    sw $v0, %lo(dynamite_packets)($at)
    bne $v1, $zero, .L801B1104
     ori $v1, $zero, 0x1E
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1104
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1104:
    lw $ra, 0x88($sp)
    lw $s1, 0x84($sp)
    lw $s0, 0x80($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_dynamite 801B111C DirectDynamiteTask
# WHAT IT DOES: Runs the limit break Dynamite frame by frame.
# HOW: Frame 17 shows the stick in the attacker's hand, 42 plays the fuse's sound, 70 throws the stick at the middle of the targets, 90 bursts it
#      into a blast and 20 pieces with a sound, 110 tells the battle of the hit on every target. It ends at 120.
# Entry: nothing; the running task holds the targets' middle where others have their step, and the attacker. Exit: nothing.
.section .text.DirectDynamiteTask, "ax", @progbits
.globl DirectDynamiteTask
DirectDynamiteTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B13DC
     addu $s2, $v0, $s1
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x11
    bne $v1, $v0, .L801B118C
     ori $v0, $zero, 0x2A
    lui $a0, %hi(DrawHeldDynamiteTask)
    addiu $a0, $a0, %lo(DrawHeldDynamiteTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x1E($s2)
    addu $s0, $v0, $s1
    sh $v1, 0x1E($s0)
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x2A
.L801B118C:
    bne $v1, $v0, .L801B11A0
     ori $a0, $zero, 0x116
    lh $a1, 0x1E($s2)
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B11A0:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x46
    bne $v1, $v0, .L801B1284
     ori $v0, $zero, 0x6E
    lui $a0, %hi(DrawThrownDynamiteTask)
    addiu $a0, $a0, %lo(DrawThrownDynamiteTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lh $a0, 0x1E($s2)
    addu $s0, $v0, $s1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D14)
    addiu $at, $at, %lo(D_80151D14)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    lh $v1, 0xC($s2)
    lh $a0, 0x4($s0)
    lh $v0, 0x10($s2)
    lh $a1, 0x8($s0)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    lui $a0, 0x6666
    sh $v0, 0x14($s0)
    lh $v1, 0xC($s2)
    lh $v0, 0x4($s0)
    ori $a0, $a0, 0x6667
    subu $v1, $v1, $v0
    mult $v1, $a0
    addiu $v0, $zero, -0xC8
    sra $v1, $v1, 31
    sh $v0, 0xE($s0)
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    lh $v1, 0x10($s2)
    lh $v0, 0x8($s0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0x10($s0)
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x6E
.L801B1284:
    bne $v1, $v0, .L801B12D4
     nop
    addu $s1, $zero, $zero
.L801B1290:
    lui $v1, %hi(dynamite_targets)
    lh $v1, %lo(dynamite_targets)($v1)
    sll $v0, $s1, 16
    sra $a0, $v0, 16
    srav $v1, $v1, $a0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B12BC
     addiu $v0, $s1, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s1, 0x1
.L801B12BC:
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B1290
     nop
.L801B12D4:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x5A
    bne $v1, $v0, .L801B13B8
     nop
    lui $a0, %hi(DrawDynamiteBlastTask)
    addiu $a0, $a0, %lo(DrawDynamiteBlastTask)
    jal StartEffectTask
     addu $s1, $zero, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0xC($s2)
    addu $s0, $v0, $v1
    sh $zero, 0x6($s0)
    sh $a0, 0x4($s0)
    lhu $v0, 0x10($s2)
    nop
    sh $v0, 0x8($s0)
.L801B131C:
    lui $a0, %hi(DrawDynamitePieceTask)
    addiu $a0, $a0, %lo(DrawDynamitePieceTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    addiu $a0, $zero, -0x12C
    lhu $v0, 0xC($s2)
    ori $a1, $zero, 0x32
    sh $v0, 0x4($s0)
    lhu $v0, 0x10($s2)
    addiu $a2, $s0, 0xC
    sh $zero, 0x6($s0)
    jal RandomPointOnSphere
     sh $v0, 0x8($s0)
    jal func_80042BE0
     nop
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    addiu $a1, $s1, 0x1
    addu $s1, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x14
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    bne $a1, $zero, .L801B131C
     sh $v0, 0x1A($s0)
    ori $a0, $zero, 0xFA
    addiu $a1, $zero, -0x1
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B13B8:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x78
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B13DC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B13DC:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_dynamite 801B13F8 StartDynamite
# WHAT IT DOES: Starts the limit break Dynamite.
# HOW: Starts the task that changes the packet buffers, keeps the targets, loads the textures and starts the timetable with the middle of the
#      targets.
# Entry: targets, a bit for each actor; attacker. Exit: the tasks run.
.section .text.StartDynamite, "ax", @progbits
.globl StartDynamite
StartDynamite:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(DynamitePacketBufferTask)
    addiu $a0, $a0, %lo(DynamitePacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(dynamite_textures)
    addiu $a0, $a0, %lo(dynamite_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(dynamite_targets)
    sh $s0, %lo(dynamite_targets)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(DirectDynamiteTask)
    addiu $a0, $a0, %lo(DirectDynamiteTask)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    jal GetTargetsCentre
     addiu $a1, $s0, 0xC
    sh $s1, 0x1E($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
