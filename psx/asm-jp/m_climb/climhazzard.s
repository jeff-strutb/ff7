# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_climb 801B0028 GetClimhazzardEdgeStretch
# WHAT IT DOES: Tells how far an edge of the trail is moved out so that it seems to come from a longer blade.
# HOW: Goes the given length from the first end towards the second and takes the second end away from that place.
# Entry: the two ends of the blade, the length, where the result goes. Exit: reach is the way from the second end to the new place.
.section .text.GetClimhazzardEdgeStretch, "ax", @progbits
.globl GetClimhazzardEdgeStretch
GetClimhazzardEdgeStretch:
    addiu $sp, $sp, -0x38
    sw $s0, 0x20($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x24($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x28($sp)
    addu $s2, $a2, $zero
    sw $ra, 0x30($sp)
    sw $s3, 0x2C($sp)
    lh $v0, 0x0($s1)
    lh $v1, 0x0($s0)
    addu $s3, $a3, $zero
    subu $v0, $v0, $v1
    sw $v0, 0x10($sp)
    lh $v0, 0x2($s1)
    lh $v1, 0x2($s0)
    addiu $a0, $sp, 0x10
    subu $v0, $v0, $v1
    sw $v0, 0x14($sp)
    lh $v0, 0x4($s1)
    lh $v1, 0x4($s0)
    addu $a1, $a0, $zero
    subu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, 0x18($sp)
    lw $v0, 0x10($sp)
    nop
    mult $s2, $v0
    lhu $a0, 0x0($s1)
    lhu $v0, 0x0($s0)
    mflo $v1
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    subu $v0, $v0, $a0
    sh $v0, 0x0($s3)
    lw $v0, 0x14($sp)
    nop
    mult $s2, $v0
    lhu $a0, 0x2($s1)
    lhu $v0, 0x2($s0)
    mflo $v1
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    subu $v0, $v0, $a0
    sh $v0, 0x2($s3)
    lw $v0, 0x18($sp)
    nop
    mult $s2, $v0
    lhu $a0, 0x4($s1)
    lhu $v0, 0x4($s0)
    mflo $v1
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    subu $v0, $v0, $a0
    sh $v0, 0x4($s3)
    lw $ra, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_climb 801B0124 DrawClimhazzardTrail
# WHAT IT DOES: Draws one piece of the trail behind the sword.
# HOW: A shaded quad between two edges of the trail, mixed with the picture. It fades to the far colour within 40 frames and moves on by four in
#      each frame, as the swing makes four pieces in one.
# Entry: nothing; the running task has the piece's edge and its frame. Exit: the packet pointer moves on.
.section .text.DrawClimhazzardTrail, "ax", @progbits
.globl DrawClimhazzardTrail
DrawClimhazzardTrail:
    addiu $sp, $sp, -0x58
    lui $a0, 0x6666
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
    lh $v1, 0x2($s3)
    ori $a0, $a0, 0x6667
    addiu $v0, $v1, 0x1
    sll $v0, $v0, 12
    mult $v0, $a0
    mfhi $a1
    sll $v1, $v1, 12
    mult $v1, $a0
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    sra $v0, $v0, 31
    addu $a0, $s0, $zero
    sra $a1, $a1, 4
    subu $s5, $a1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 4
    jal SetRotMatrix
     subu $s6, $v0, $v1
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lw $a3, 0xC($s3)
    lui $s2, %hi(climhazzard_packet_pointer)
    lw $s2, %lo(climhazzard_packet_pointer)($s2)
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
    lw $a2, 0xC($s3)
    jal RotAverage4
     addiu $a3, $a3, 0x8
    addu $s4, $v0, $zero
    lw $v0, 0x2C($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B029C
     addu $a1, $s5, $zero
    lui $s1, %hi(climhazzard_trail_colour)
    addiu $s1, $s1, %lo(climhazzard_trail_colour)
    addu $a0, $s1, $zero
    addiu $s0, $sp, 0x30
    addu $a2, $s0, $zero
    lui $v0, 0x800
    jal DpqColor
     sw $v0, 0x0($s2)
    addu $a0, $s1, $zero
    addu $a1, $s6, $zero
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
    lui $at, %hi(climhazzard_packet_pointer)
    sw $v0, %lo(climhazzard_packet_pointer)($at)
.L801B029C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B02D8
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x4
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x28
    bne $v0, $zero, .L801B02D8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B02D8:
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

# @routine m_climb 801B0304 TraceClimhazzardSword
# WHAT IT DOES: A task that builds the trail of the sword for 15 frames.
# HOW: In every frame the two ends of the blade are taken from the matrix of the attacker's weapon. Four edges are put between the last place of
#      the blade and the new one, and each is drawn out beyond the blade, the outer end twice as far. Each edge gets a task that draws the piece
#      before it. The first frame only stores the place of the blade.
# Entry: nothing; the running task has the number of edges in state and counts the frames. Exit: the edges, the tasks it starts.
.section .text.TraceClimhazzardSword, "ax", @progbits
.globl TraceClimhazzardSword
TraceClimhazzardSword:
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
    bne $a0, $zero, .L801B07D0
     addu $s3, $v0, $v1
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $v0, %hi(actorWeapons)
    addiu $v0, $v0, %lo(actorWeapons)
    lui $a1, %hi(climhazzard_attacker)
    lw $a1, %lo(climhazzard_attacker)($a1)
    lui $a2, %hi(climhazzard_trail_work)
    lw $a2, %lo(climhazzard_trail_work)($a2)
    sll $a1, $a1, 6
    addu $a1, $a1, $v0
    jal MakeMatrixRelative
     addiu $a2, $a2, 0x48
    lui $a0, %hi(climhazzard_trail_work)
    lw $a0, %lo(climhazzard_trail_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x48
    lui $a0, %hi(climhazzard_trail_work)
    lw $a0, %lo(climhazzard_trail_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x48
    lui $s0, %hi(climhazzard_blade_ends)
    addiu $s0, $s0, %lo(climhazzard_blade_ends)
    lui $a2, %hi(climhazzard_trail_work)
    lw $a2, %lo(climhazzard_trail_work)($a2)
    addu $a0, $s0, $zero
    addiu $a1, $a2, 0x28
    jal RotTrans
     addiu $a2, $a2, 0x68
    lui $a2, %hi(climhazzard_trail_work)
    lw $a2, %lo(climhazzard_trail_work)($a2)
    addiu $a0, $s0, 0x8
    addiu $a1, $a2, 0x38
    jal RotTrans
     addiu $a2, $a2, 0x68
    lh $v0, 0x0($s3)
    nop
    beq $v0, $zero, .L801B06F0
     addiu $v0, $v0, -0x1
    sll $v0, $v0, 4
    lui $v1, %hi(climhazzard_trail_edges)
    addiu $v1, $v1, %lo(climhazzard_trail_edges)
    addu $v0, $v0, $v1
    ori $s4, $zero, 0x1
    lui $a0, %hi(climhazzard_trail_work)
    lw $a0, %lo(climhazzard_trail_work)($a0)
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
    lui $a0, %hi(climhazzard_trail_work)
    lw $a0, %lo(climhazzard_trail_work)($a0)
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
.L801B0458:
    bgez $v1, .L801B0464
     ori $t0, $zero, 0x1000
    addiu $v1, $v1, 0x3
.L801B0464:
    lui $a3, %hi(climhazzard_trail_work)
    lw $a3, %lo(climhazzard_trail_work)($a3)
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
    ori $a2, $zero, 0x3E8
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
    jal GetClimhazzardEdgeStretch
     addiu $a3, $a3, 0x20
    lui $a2, %hi(climhazzard_trail_work)
    lw $a2, %lo(climhazzard_trail_work)($a2)
    lh $v1, 0x0($s3)
    lhu $v0, 0x10($a2)
    lhu $a0, 0x20($a2)
    sll $v1, $v1, 4
    addu $v0, $v0, $a0
    lui $at, %hi(climhazzard_trail_edges)
    addiu $at, $at, %lo(climhazzard_trail_edges)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lh $v1, 0x0($s3)
    lhu $v0, 0x12($a2)
    lhu $a0, 0x22($a2)
    sll $v1, $v1, 4
    addu $v0, $v0, $a0
    lui $at, %hi(D_801B66EA)
    addiu $at, $at, %lo(D_801B66EA)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lh $v1, 0x0($s3)
    lhu $v0, 0x14($a2)
    lhu $a0, 0x24($a2)
    sll $v1, $v1, 4
    addu $v0, $v0, $a0
    lui $at, %hi(D_801B66EC)
    addiu $at, $at, %lo(D_801B66EC)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lh $a0, 0x0($s3)
    lh $v0, 0x20($a2)
    lhu $v1, 0x18($a2)
    sll $a0, $a0, 4
    sll $v0, $v0, 1
    addu $v1, $v1, $v0
    lui $at, %hi(D_801B66F0)
    addiu $at, $at, %lo(D_801B66F0)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    lh $a0, 0x0($s3)
    lh $v0, 0x22($a2)
    lhu $v1, 0x1A($a2)
    sll $a0, $a0, 4
    sll $v0, $v0, 1
    addu $v1, $v1, $v0
    lui $at, %hi(D_801B66F2)
    addiu $at, $at, %lo(D_801B66F2)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    lui $a0, %hi(DrawClimhazzardTrail)
    addiu $a0, $a0, %lo(DrawClimhazzardTrail)
    lh $a1, 0x0($s3)
    lh $v0, 0x24($a2)
    lhu $v1, 0x1C($a2)
    sll $a1, $a1, 4
    sll $v0, $v0, 1
    addu $v1, $v1, $v0
    lui $at, %hi(D_801B66F4)
    addiu $at, $at, %lo(D_801B66F4)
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
    lui $a0, %hi(climhazzard_trail_edges)
    addiu $a0, $a0, %lo(climhazzard_trail_edges)
    sll $v1, $v1, 4
    addu $v1, $v1, $a0
    sw $v1, 0xC($v0)
    lhu $v0, 0x0($s3)
    addiu $s4, $s4, 0x1
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($s3)
    slti $v0, $s4, 0x5
    bne $v0, $zero, .L801B0458
     sll $v1, $s4, 12
    j .L801B07A8
     nop
.L801B06F0:
    lui $a0, %hi(climhazzard_trail_work)
    lw $a0, %lo(climhazzard_trail_work)($a0)
    nop
    lhu $v0, 0x28($a0)
    nop
    lui $at, %hi(climhazzard_trail_edges)
    sh $v0, %lo(climhazzard_trail_edges)($at)
    lh $v0, 0x0($s3)
    lhu $v1, 0x2C($a0)
    sll $v0, $v0, 4
    lui $at, %hi(D_801B66EA)
    addiu $at, $at, %lo(D_801B66EA)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $v0, 0x0($s3)
    lhu $v1, 0x30($a0)
    sll $v0, $v0, 4
    lui $at, %hi(D_801B66EC)
    addiu $at, $at, %lo(D_801B66EC)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $v0, 0x0($s3)
    lhu $v1, 0x38($a0)
    sll $v0, $v0, 4
    lui $at, %hi(D_801B66F0)
    addiu $at, $at, %lo(D_801B66F0)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $v0, 0x0($s3)
    lhu $v1, 0x3C($a0)
    sll $v0, $v0, 4
    lui $at, %hi(D_801B66F2)
    addiu $at, $at, %lo(D_801B66F2)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $v0, 0x0($s3)
    lhu $v1, 0x40($a0)
    sll $v0, $v0, 4
    lui $at, %hi(D_801B66F4)
    addiu $at, $at, %lo(D_801B66F4)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lhu $v0, 0x0($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($s3)
.L801B07A8:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L801B07D0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B07D0:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_climb 801B07F4 DrawClimhazzardFlash
# WHAT IT DOES: Draws the flash at the sword until its animation ends.
# HOW: It does not move, but it is drawn nearer to the camera or farther away as its task says.
# Entry: nothing; the running task has the place and counts the frames. Exit: the packet pointer moves on.
.section .text.DrawClimhazzardFlash, "ax", @progbits
.globl DrawClimhazzardFlash
DrawClimhazzardFlash:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x1800
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a2, 0x12($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801B66E0)
    addiu $v1, $v1, %lo(D_801B66E0)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(climhazzard_packet_pointer)
    lw $a3, %lo(climhazzard_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(climhazzard_packet_pointer)
    sw $v0, %lo(climhazzard_packet_pointer)($at)
    bne $v1, $zero, .L801B08A0
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801B4C00)
    lbu $v1, %lo(D_801B4C00)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B08A0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B08A0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_climb 801B08B4 RunClimhazzard
# WHAT IT DOES: Runs Climhazzard frame by frame.
# HOW: The screen is white for a moment at frame 36. Frame 37 shows the flash at a point 500 along the attacker's weapon, frame 56 starts the
#      trail, frame 59 plays the sound of the swing. Frame 79 tells the battle of the hits and ends the task.
# Entry: nothing; the running task counts the frames. Exit: the tasks it starts.
.section .text.RunClimhazzard, "ax", @progbits
.globl RunClimhazzard
RunClimhazzard:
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
    bne $v1, $zero, .L801B0AC8
     addu $s1, $v0, $s2
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x24
    bne $v1, $v0, .L801B090C
     ori $v0, $zero, 0x25
    jal FadeScreenToWhite
     ori $a0, $zero, 0x1
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x25
.L801B090C:
    bne $v1, $v0, .L801B09E8
     nop
    lui $a0, %hi(DrawClimhazzardFlash)
    addiu $a0, $a0, %lo(DrawClimhazzardFlash)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s2
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $v0, %hi(actorWeapons)
    addiu $v0, $v0, %lo(actorWeapons)
    lui $a1, %hi(climhazzard_attacker)
    lw $a1, %lo(climhazzard_attacker)($a1)
    lui $a2, %hi(climhazzard_flash_work)
    lw $a2, %lo(climhazzard_flash_work)($a2)
    sll $a1, $a1, 6
    addu $a1, $a1, $v0
    jal MakeMatrixRelative
     addiu $a2, $a2, 0x8
    lui $a1, %hi(climhazzard_flash_work)
    lw $a1, %lo(climhazzard_flash_work)($a1)
    addiu $v0, $zero, -0x1F4
    addiu $a0, $a1, 0x8
    addu $a2, $a1, $zero
    sh $zero, 0x0($a1)
    sh $zero, 0x2($a1)
    jal ApplyMatrixSV
     sh $v0, 0x4($a1)
    lui $a1, %hi(climhazzard_flash_work)
    lw $a1, %lo(climhazzard_flash_work)($a1)
    nop
    lhu $v0, 0x0($a1)
    lhu $v1, 0x1C($a1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x2($a1)
    lhu $v1, 0x20($a1)
    ori $a0, $zero, 0x5
    addu $v0, $v0, $v1
    sh $v0, 0x6($s0)
    lhu $v1, 0x4($a1)
    lhu $a1, 0x24($a1)
    addiu $v0, $zero, -0x3E8
    sh $v0, 0x12($s0)
    addu $v1, $v1, $a1
    jal FadeScreenFromWhite
     sh $v1, 0x8($s0)
    jal GetSoundPan
     addiu $a0, $s0, 0x4
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x12
.L801B09E8:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x38
    bne $v1, $v0, .L801B0A1C
     ori $v0, $zero, 0x3B
    lui $a0, %hi(TraceClimhazzardSword)
    addiu $a0, $a0, %lo(TraceClimhazzardSword)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s2
    sh $zero, 0x0($s0)
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x3B
.L801B0A1C:
    bne $v1, $v0, .L801B0A6C
     nop
    lui $v1, %hi(climhazzard_attacker)
    lw $v1, %lo(climhazzard_attacker)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(D_80151E48)
    addiu $v0, $v0, %lo(D_80151E48)
    jal GetSoundPan
     addu $a0, $a0, $v0
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1B
.L801B0A6C:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x4F
    bne $v1, $v0, .L801B0AB8
     nop
    addu $s0, $zero, $zero
.L801B0A80:
    lui $v0, %hi(climhazzard_targets)
    lw $v0, %lo(climhazzard_targets)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0AA4
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B0AA4:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B0A80
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0AB8:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0AC8:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_climb 801B0B44 StartClimhazzard
# WHAT IT DOES: Starts Climhazzard.
# HOW: Loads the textures, keeps who takes part and starts the task of the packet buffer and the one that runs the show.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartClimhazzard, "ax", @progbits
.globl StartClimhazzard
StartClimhazzard:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(climhazzard_textures)
    addiu $a0, $a0, %lo(climhazzard_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(ClimhazzardPacketBufferTask)
    addiu $a0, $a0, %lo(ClimhazzardPacketBufferTask)
    lui $at, %hi(climhazzard_targets)
    sw $s0, %lo(climhazzard_targets)($at)
    lui $at, %hi(climhazzard_attacker)
    sw $s1, %lo(climhazzard_attacker)($at)
    jal StartEffectTask
     nop
    lui $a0, %hi(RunClimhazzard)
    addiu $a0, $a0, %lo(RunClimhazzard)
    jal StartEffectTask
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
