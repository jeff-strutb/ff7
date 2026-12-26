# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_odin2 801B379C DrawOdinSwordSmoke
# WHAT IT DOES: Draws one puff of smoke from the summon until its animation ends.
# HOW: It does not move. The request brings the palette.
# Entry: nothing; the running task has the place, the size in target and counts the frames. Exit: the packet pointer moves on.
.section .text.DrawOdinSwordSmoke, "ax", @progbits
.globl DrawOdinSwordSmoke
DrawOdinSwordSmoke:
    addiu $sp, $sp, -0x18
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x1C($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801F1D10)
    addiu $v1, $v1, %lo(D_801F1D10)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x2($s0)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    ori $v0, $v0, 0x8000
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B384C
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801DC840)
    lbu $v1, %lo(D_801DC840)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B384C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B384C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_odin2 801B3860 StartOdinSwordSmoke
# WHAT IT DOES: Starts some puffs of smoke at the summon.
# HOW: Each lies up to 200 from one of six parts of the body, taken by chance, and has a size between one and two.
# Entry: how many. Exit: nothing.
.section .text.StartOdinSwordSmoke, "ax", @progbits
.globl StartOdinSwordSmoke
StartOdinSwordSmoke:
    addiu $sp, $sp, -0x30
    sw $s3, 0x24($sp)
    addu $s3, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $zero, $zero
    sw $ra, 0x28($sp)
    sw $s2, 0x20($sp)
    blez $s3, .L801B39F0
     sw $s0, 0x18($sp)
    lui $s2, 0x51EB
    ori $s2, $s2, 0x851F
.L801B388C:
    lui $a0, %hi(DrawOdinSwordSmoke)
    addiu $a0, $a0, %lo(DrawOdinSwordSmoke)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s0, $v0, $v1
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    ori $a0, $zero, 0x3
    sra $v1, $v0, 31
    mfhi $a1
    subu $a1, $a1, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(odin_sword_smoke_parts)
    addiu $at, $at, %lo(odin_sword_smoke_parts)
    addu $at, $at, $v0
    lh $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    jal func_80042BE0
     nop
    mult $v0, $s2
    lhu $a1, 0x4($s0)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0xC8
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s0)
    mult $v0, $s2
    lhu $a1, 0x6($s0)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0xC8
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s0)
    mult $v0, $s2
    lhu $a1, 0x8($s0)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0xC8
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x8($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B39D0
     addiu $s1, $s1, 0x1
    addiu $v0, $v1, 0xFFF
.L801B39D0:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x1000
    sh $v0, 0x1C($s0)
    slt $v0, $s1, $s3
    bne $v0, $zero, .L801B388C
     nop
.L801B39F0:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_odin2 801B3A10 DrawOdinSwordAfterimage
# WHAT IT DOES: Draws one faint copy of the sword, which fades out in nine frames.
# HOW: The later a copy was made, the sooner it goes: the 15th frame of the swing ends them all.
# Entry: nothing; the running task has the copy's number and matrix and counts the frames. Exit: the packet pointer moves on.
.section .text.DrawOdinSwordAfterimage, "ax", @progbits
.globl DrawOdinSwordAfterimage
DrawOdinSwordAfterimage:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    lh $v0, 0x0($s0)
    nop
    addu $v0, $v1, $v0
    slti $v0, $v0, 0xF
    beq $v0, $zero, .L801B3A84
     slti $v0, $v1, 0x9
    beq $v0, $zero, .L801B3A84
     lui $v0, 0x38E3
    ori $v0, $v0, 0x8E39
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    lui $at, %hi(D_801F1D2A)
    sh $v0, %lo(D_801F1D2A)($at)
    j .L801B3A90
     nop
.L801B3A84:
    addiu $v0, $zero, -0x1
    j .L801B3B28
     sh $v0, 0x0($s0)
.L801B3A90:
    lw $a1, 0x14($s0)
    lui $a2, %hi(odin_sword_afterimage_work)
    lw $a2, %lo(odin_sword_afterimage_work)($a2)
    lui $a0, %hi(odin_sword_view_matrix)
    addiu $a0, $a0, %lo(odin_sword_view_matrix)
    jal CompMatrix
     nop
    lui $a0, %hi(odin_sword_afterimage_work)
    lw $a0, %lo(odin_sword_afterimage_work)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(odin_sword_afterimage_work)
    lw $a0, %lo(odin_sword_afterimage_work)($a0)
    jal SetTransMatrix
     nop
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(odin_sword_afterimage_request)
    addiu $a0, $a0, %lo(odin_sword_afterimage_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B3B28
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B3B28:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_odin2 801B3B3C StartOdinSwordAfterimages
# WHAT IT DOES: A task that leaves a faint copy of the sword in each of the nine frames of a swing.
# HOW: The matrix of the summon's hand is brought back into the summon's space and kept for the copy.
# Entry: nothing; the running task counts the frames. Exit: the tasks it starts.
.section .text.StartOdinSwordAfterimages, "ax", @progbits
.globl StartOdinSwordAfterimages
StartOdinSwordAfterimages:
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
    bne $v1, $zero, .L801B3BF8
     addu $s2, $v0, $s1
    lui $a0, %hi(DrawOdinSwordAfterimage)
    addiu $a0, $a0, %lo(DrawOdinSwordAfterimage)
    jal StartEffectTask
     nop
    sll $s0, $v0, 5
    addu $s0, $s0, $s1
    lui $a0, %hi(odin_sword_view_matrix)
    addiu $a0, $a0, %lo(odin_sword_view_matrix)
    lhu $v0, 0x2($s2)
    lui $s1, %hi(odin_sword_afterimage_matrices)
    addiu $s1, $s1, %lo(odin_sword_afterimage_matrices)
    sh $v0, 0x0($s0)
    lh $a2, 0x2($s2)
    lui $a1, %hi(D_801544D0)
    addiu $a1, $a1, %lo(D_801544D0)
    sll $a2, $a2, 5
    jal MakeMatrixRelative
     addu $a2, $a2, $s1
    lh $v0, 0x2($s2)
    nop
    sll $v0, $v0, 5
    addu $v0, $v0, $s1
    sw $v0, 0x14($s0)
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x9
    bne $v0, $zero, .L801B3BF8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B3BF8:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_odin2 801B3D10 DrawOdinSwordTrailPiece
# WHAT IT DOES: Draws one piece of the trail behind the sword.
# HOW: A shaded quad between two edges of the trail, mixed with the picture. It fades to the far colour within 36 frames and moves on by four in
#      each frame, as the swing makes four pieces in one. After the 36th piece the whole trail stops moving and goes.
# Entry: nothing; the running task has the piece's number, its edge and the frame. Exit: the packet pointer moves on.
.section .text.DrawOdinSwordTrailPiece, "ax", @progbits
.globl DrawOdinSwordTrailPiece
DrawOdinSwordTrailPiece:
    addiu $sp, $sp, -0x58
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x54($sp)
    sw $s6, 0x50($sp)
    sw $s5, 0x4C($sp)
    sw $s4, 0x48($sp)
    sw $s3, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    sw $s0, 0x38($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $a0, 0x2($s3)
    lh $v0, 0x0($s3)
    nop
    addu $v1, $a0, $v0
    slti $v0, $v1, 0x24
    beq $v0, $zero, .L801B3DAC
     slti $v0, $a0, 0x24
    beq $v0, $zero, .L801B3DFC
     lui $a1, 0x38E3
    ori $a1, $a1, 0x8E39
    addiu $v0, $a0, 0x1
    sll $v0, $v0, 12
    mult $v0, $a1
    mfhi $v1
    sll $a0, $a0, 12
    mult $a0, $a1
    sra $v0, $v0, 31
    sra $v1, $v1, 3
    subu $s6, $v1, $v0
    sra $a0, $a0, 31
    mfhi $v0
    sra $v0, $v0, 3
    j .L801B3E08
     subu $s5, $v0, $a0
.L801B3DAC:
    addiu $v1, $v1, -0x24
    slti $v0, $v1, 0x18
    beq $v0, $zero, .L801B3DFC
     lui $a1, 0x38E3
    ori $a1, $a1, 0x8E39
    subu $v1, $a0, $v1
    addiu $v0, $v1, 0x1
    sll $v0, $v0, 12
    mult $v0, $a1
    mfhi $a0
    sll $v1, $v1, 12
    mult $v1, $a1
    sra $v0, $v0, 31
    sra $a0, $a0, 3
    subu $s6, $a0, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    j .L801B3E08
     subu $s5, $v0, $v1
.L801B3DFC:
    addiu $v0, $zero, -0x1
    j .L801B3F28
     sh $v0, 0x0($s3)
.L801B3E08:
    lui $s0, %hi(odin_sword_view_matrix)
    addiu $s0, $s0, %lo(odin_sword_view_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lw $a3, 0x18($s3)
    lui $s2, %hi(battle_packet_pointer)
    lw $s2, %lo(battle_packet_pointer)($s2)
    addiu $v0, $sp, 0x28
    sw $v0, 0x20($sp)
    addiu $v0, $sp, 0x2C
    sw $v0, 0x24($sp)
    addiu $a0, $a3, -0x10
    addiu $a1, $a3, -0x8
    addiu $v0, $s2, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $s2, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s2, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s2, 0x20
    sw $v0, 0x1C($sp)
    lw $a2, 0x18($s3)
    jal RotAverage4
     addiu $a3, $a3, 0x8
    addu $s4, $v0, $zero
    lw $v0, 0x2C($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B3F04
     addu $a1, $s6, $zero
    lui $s1, %hi(odin_sword_trail_colour)
    addiu $s1, $s1, %lo(odin_sword_trail_colour)
    addu $a0, $s1, $zero
    addiu $s0, $sp, 0x30
    addu $a2, $s0, $zero
    lui $v0, 0x800
    jal DpqColor
     sw $v0, 0x0($s2)
    addu $a0, $s1, $zero
    addu $a1, $s5, $zero
    addu $a2, $s0, $zero
    lw $v0, 0x30($sp)
    lui $v1, 0x3A00
    or $v0, $v0, $v1
    sw $v0, 0xC($s2)
    jal DpqColor
     sw $v0, 0x4($s2)
    addu $a1, $s2, $zero
    sra $a0, $s4, 2
    lw $v0, 0x30($sp)
    sll $a0, $a0, 2
    sw $v0, 0x1C($s2)
    sw $v0, 0x14($s2)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s2, 0x24
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B3F04:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3F28
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x4
    sh $v0, 0x2($s3)
.L801B3F28:
    lw $ra, 0x54($sp)
    lw $s6, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_odin2 801B3F54 BuildOdinSwordTrail
# WHAT IT DOES: A task that builds the trail of the sword during the nine frames of a swing.
# HOW: In every frame the two ends of the blade are brought into the summon's space. Four edges are put between the last place of the blade and
#      the new one, and each is drawn out beyond the blade by 1400, the outer end twice as far. Each edge gets a task that draws the piece before
#      it. The first frame only stores the place of the blade.
# Entry: nothing; the running task has the number of edges in state and counts the frames. Exit: the edges, the tasks it starts.
.section .text.BuildOdinSwordTrail, "ax", @progbits
.globl BuildOdinSwordTrail
BuildOdinSwordTrail:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B4410
     addu $s3, $v0, $v1
    lui $a0, %hi(odin_sword_view_matrix)
    addiu $a0, $a0, %lo(odin_sword_view_matrix)
    lui $a2, %hi(odin_sword_trail_work)
    lw $a2, %lo(odin_sword_trail_work)($a2)
    lui $a1, %hi(D_801544D0)
    addiu $a1, $a1, %lo(D_801544D0)
    jal MakeMatrixRelative
     addiu $a2, $a2, 0x48
    lui $a0, %hi(odin_sword_trail_work)
    lw $a0, %lo(odin_sword_trail_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x48
    lui $a0, %hi(odin_sword_trail_work)
    lw $a0, %lo(odin_sword_trail_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x48
    lui $s0, %hi(odin_sword_blade_ends)
    addiu $s0, $s0, %lo(odin_sword_blade_ends)
    lui $a2, %hi(odin_sword_trail_work)
    lw $a2, %lo(odin_sword_trail_work)($a2)
    addu $a0, $s0, $zero
    addiu $a1, $a2, 0x28
    jal RotTrans
     addiu $a2, $a2, 0x68
    lui $a2, %hi(odin_sword_trail_work)
    lw $a2, %lo(odin_sword_trail_work)($a2)
    addiu $a0, $s0, 0x8
    addiu $a1, $a2, 0x38
    jal RotTrans
     addiu $a2, $a2, 0x68
    lh $v0, 0x0($s3)
    nop
    beq $v0, $zero, .L801B4330
     addiu $v0, $v0, -0x1
    sll $v0, $v0, 4
    lui $v1, %hi(odin_sword_trail_edges)
    addiu $v1, $v1, %lo(odin_sword_trail_edges)
    addu $v0, $v0, $v1
    ori $s4, $zero, 0x1
    lui $a0, %hi(odin_sword_trail_work)
    lw $a0, %lo(odin_sword_trail_work)($a0)
    addiu $v1, $v1, 0x8
    lwl $a1, 0x3($v0)
    lwr $a1, 0x0($v0)
    lwl $a2, 0x7($v0)
    lwr $a2, 0x4($v0)
    swl $a1, 0x3($a0)
    swr $a1, 0x0($a0)
    swl $a2, 0x7($a0)
    swr $a2, 0x4($a0)
    lh $v0, 0x0($s3)
    lui $a0, %hi(odin_sword_trail_work)
    lw $a0, %lo(odin_sword_trail_work)($a0)
    addiu $v0, $v0, -0x1
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a1, 0x7($v0)
    lwr $a1, 0x4($v0)
    swl $v1, 0xB($a0)
    swr $v1, 0x8($a0)
    swl $a1, 0xF($a0)
    swr $a1, 0xC($a0)
    sll $v1, $s4, 12
.L801B4098:
    bgez $v1, .L801B40A4
     ori $t0, $zero, 0x1000
    addiu $v1, $v1, 0x3
.L801B40A4:
    lui $a3, %hi(odin_sword_trail_work)
    lw $a3, %lo(odin_sword_trail_work)($a3)
    nop
    lw $v0, 0x28($a3)
    sra $v1, $v1, 2
    mult $v1, $v0
    mflo $t5
    lh $v0, 0x0($a3)
    subu $t0, $t0, $v1
    mult $v0, $t0
    mflo $s1
    lw $v0, 0x2C($a3)
    nop
    mult $v1, $v0
    mflo $t4
    lh $v0, 0x2($a3)
    nop
    mult $v0, $t0
    mflo $s2
    lw $v0, 0x30($a3)
    nop
    mult $v1, $v0
    mflo $t3
    lh $v0, 0x4($a3)
    nop
    mult $v0, $t0
    mflo $s0
    lw $v0, 0x38($a3)
    nop
    mult $v1, $v0
    mflo $t2
    lh $v0, 0x8($a3)
    nop
    mult $v0, $t0
    mflo $t7
    lw $v0, 0x3C($a3)
    nop
    mult $v1, $v0
    mflo $t1
    lh $v0, 0xA($a3)
    nop
    mult $v0, $t0
    mflo $t6
    lw $v0, 0x40($a3)
    nop
    mult $v1, $v0
    ori $a2, $zero, 0x578
    addiu $a0, $a3, 0x10
    addiu $a1, $a3, 0x18
    addu $t5, $t5, $s1
    sra $t5, $t5, 12
    sh $t5, 0x10($a3)
    mflo $v1
    lh $v0, 0xC($a3)
    addu $t4, $t4, $s2
    mult $v0, $t0
    sra $t4, $t4, 12
    sh $t4, 0x12($a3)
    addu $t3, $t3, $s0
    sra $t3, $t3, 12
    sh $t3, 0x14($a3)
    addu $t2, $t2, $t7
    sra $t2, $t2, 12
    sh $t2, 0x18($a3)
    addu $t1, $t1, $t6
    sra $t1, $t1, 12
    sh $t1, 0x1A($a3)
    mflo $v0
    addu $v1, $v1, $v0
    sra $v1, $v1, 12
    sh $v1, 0x1C($a3)
    jal PushOdinSwordTrailEdge
     addiu $a3, $a3, 0x20
    lui $a2, %hi(odin_sword_trail_work)
    lw $a2, %lo(odin_sword_trail_work)($a2)
    lh $v1, 0x0($s3)
    lhu $v0, 0x10($a2)
    lhu $a0, 0x20($a2)
    sll $v1, $v1, 4
    addu $v0, $v0, $a0
    lui $at, %hi(odin_sword_trail_edges)
    addiu $at, $at, %lo(odin_sword_trail_edges)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lh $v1, 0x0($s3)
    lhu $v0, 0x12($a2)
    lhu $a0, 0x22($a2)
    sll $v1, $v1, 4
    addu $v0, $v0, $a0
    lui $at, %hi(D_801F5FC6)
    addiu $at, $at, %lo(D_801F5FC6)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lh $v1, 0x0($s3)
    lhu $v0, 0x14($a2)
    lhu $a0, 0x24($a2)
    sll $v1, $v1, 4
    addu $v0, $v0, $a0
    lui $at, %hi(D_801F5FC8)
    addiu $at, $at, %lo(D_801F5FC8)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lh $a0, 0x0($s3)
    lh $v0, 0x20($a2)
    lhu $v1, 0x18($a2)
    sll $a0, $a0, 4
    sll $v0, $v0, 1
    addu $v1, $v1, $v0
    lui $at, %hi(D_801F5FCC)
    addiu $at, $at, %lo(D_801F5FCC)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    lh $a0, 0x0($s3)
    lh $v0, 0x22($a2)
    lhu $v1, 0x1A($a2)
    sll $a0, $a0, 4
    sll $v0, $v0, 1
    addu $v1, $v1, $v0
    lui $at, %hi(D_801F5FCE)
    addiu $at, $at, %lo(D_801F5FCE)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    lui $a0, %hi(DrawOdinSwordTrailPiece)
    addiu $a0, $a0, %lo(DrawOdinSwordTrailPiece)
    lh $a1, 0x0($s3)
    lh $v0, 0x24($a2)
    lhu $v1, 0x1C($a2)
    sll $a1, $a1, 4
    sll $v0, $v0, 1
    addu $v1, $v1, $v0
    lui $at, %hi(D_801F5FD0)
    addiu $at, $at, %lo(D_801F5FD0)
    addu $at, $at, $a1
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    ori $a0, $zero, 0x4
    lh $v1, 0x2($s3)
    subu $a0, $a0, $s4
    sh $a0, 0x2($v0)
    sll $v1, $v1, 2
    addu $v1, $v1, $s4
    addiu $v1, $v1, -0x1
    sh $v1, 0x0($v0)
    lh $v1, 0x0($s3)
    lui $a0, %hi(odin_sword_trail_edges)
    addiu $a0, $a0, %lo(odin_sword_trail_edges)
    sll $v1, $v1, 4
    addu $v1, $v1, $a0
    sw $v1, 0x18($v0)
    lhu $v0, 0x0($s3)
    addiu $s4, $s4, 0x1
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($s3)
    slti $v0, $s4, 0x5
    bne $v0, $zero, .L801B4098
     sll $v1, $s4, 12
    j .L801B43E8
     nop
.L801B4330:
    lui $a0, %hi(odin_sword_trail_work)
    lw $a0, %lo(odin_sword_trail_work)($a0)
    nop
    lhu $v0, 0x28($a0)
    nop
    lui $at, %hi(odin_sword_trail_edges)
    sh $v0, %lo(odin_sword_trail_edges)($at)
    lh $v0, 0x0($s3)
    lhu $v1, 0x2C($a0)
    sll $v0, $v0, 4
    lui $at, %hi(D_801F5FC6)
    addiu $at, $at, %lo(D_801F5FC6)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $v0, 0x0($s3)
    lhu $v1, 0x30($a0)
    sll $v0, $v0, 4
    lui $at, %hi(D_801F5FC8)
    addiu $at, $at, %lo(D_801F5FC8)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $v0, 0x0($s3)
    lhu $v1, 0x38($a0)
    sll $v0, $v0, 4
    lui $at, %hi(D_801F5FCC)
    addiu $at, $at, %lo(D_801F5FCC)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $v0, 0x0($s3)
    lhu $v1, 0x3C($a0)
    sll $v0, $v0, 4
    lui $at, %hi(D_801F5FCE)
    addiu $at, $at, %lo(D_801F5FCE)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $v0, 0x0($s3)
    lhu $v1, 0x40($a0)
    sll $v0, $v0, 4
    lui $at, %hi(D_801F5FD0)
    addiu $at, $at, %lo(D_801F5FD0)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lhu $v0, 0x0($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($s3)
.L801B43E8:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x9
    bne $v0, $zero, .L801B4410
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B4410:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
