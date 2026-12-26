# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tupon 801B3464 InitTyphonFunnelPackets
# WHAT IT DOES: Sets up the drawing commands of the funnel and its rings.
# HOW: The texture goes twice round each band, there and back in four faces each, so that it has no seam. Eight bands share the height of one
#      texture; the upper seven take another part of the page and another palette. All that stays the same is written here once, for both sets of
#      commands. The rings start one above the other, all 1000 wide.
# Entry: nothing. Exit: the packets and the rings.
.section .text.InitTyphonFunnelPackets, "ax", @progbits
.globl InitTyphonFunnelPackets
InitTyphonFunnelPackets:
    addiu $sp, $sp, -0x8
    sw $s0, 0x0($sp)
    addu $t1, $zero, $zero
    addiu $t9, $zero, -0x4
    lui $s0, %hi(typhon_funnel_packets)
    addiu $s0, $s0, %lo(typhon_funnel_packets)
    addu $t8, $zero, $zero
.L801B3480:
    slti $v0, $t1, 0x8
    beq $v0, $zero, .L801B3498
     addu $a0, $t1, $zero
    addu $t5, $zero, $zero
    j .L801B34A4
     ori $t6, $zero, 0x3FB0
.L801B3498:
    addiu $a0, $t1, -0x8
    ori $t5, $zero, 0x40
    ori $t6, $zero, 0x3F70
.L801B34A4:
    sll $v0, $a0, 12
    bgez $v0, .L801B34B8
     sra $v1, $v0, 3
    addiu $v0, $v0, 0x7
    sra $v1, $v0, 3
.L801B34B8:
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sra $v0, $v0, 12
    subu $t4, $t9, $v0
    addiu $v0, $a0, 0x1
    sll $v0, $v0, 12
    bgez $v0, .L801B34E4
     addu $a2, $zero, $zero
    addiu $v0, $v0, 0x7
.L801B34E4:
    sra $v1, $v0, 3
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sra $v0, $v0, 12
    subu $t3, $t9, $v0
    addu $t7, $t8, $zero
    addu $t2, $s0, $zero
.L801B3508:
    bgez $a2, .L801B3514
     addu $v0, $a2, $zero
    addiu $v0, $a2, 0x7
.L801B3514:
    sra $a0, $v0, 3
    sll $v0, $a0, 3
    subu $a0, $a2, $v0
    slti $v0, $a0, 0x4
    beq $v0, $zero, .L801B353C
     sll $v0, $a0, 4
    addu $v0, $t5, $v0
    addu $t0, $v0, $zero
    j .L801B3558
     ori $a3, $v0, 0xF
.L801B353C:
    ori $v0, $zero, 0x8
    subu $a0, $v0, $a0
    sll $v0, $a0, 4
    addiu $v0, $v0, -0x1
    addu $v0, $t5, $v0
    addu $t0, $v0, $zero
    addiu $a3, $v0, -0xF
.L801B3558:
    addu $a1, $zero, $zero
    addu $a0, $t7, $t2
.L801B3560:
    lui $v1, 0x2E80
    ori $v1, $v1, 0x8080
    lui $v0, 0x900
    sw $v0, 0x0($a0)
    ori $v0, $zero, 0xAF
    sw $v1, 0x4($a0)
    sb $t0, 0x1C($a0)
    sb $t0, 0xC($a0)
    sb $a3, 0x24($a0)
    sb $a3, 0x14($a0)
    sb $t3, 0x15($a0)
    sb $t3, 0xD($a0)
    sb $t4, 0x25($a0)
    sb $t4, 0x1D($a0)
    sh $t6, 0xE($a0)
    sh $v0, 0x16($a0)
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x2
    bne $v0, $zero, .L801B3560
     addiu $a0, $a0, 0x28
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x10
    bne $v0, $zero, .L801B3508
     addiu $t2, $t2, 0x50
    addiu $t1, $t1, 0x1
    slti $v0, $t1, 0xF
    bne $v0, $zero, .L801B3480
     addiu $t8, $t8, 0x500
    addu $t1, $zero, $zero
    lui $a2, 0x8888
    ori $a2, $a2, 0x8889
    ori $t0, $zero, 0x1B58
    ori $a3, $zero, 0x3E8
    addu $a1, $zero, $zero
    addu $a0, $zero, $zero
.L801B35EC:
    mult $a1, $a2
    addiu $t1, $t1, 0x1
    sra $v1, $a1, 31
    lui $at, %hi(typhon_funnel_rings)
    addiu $at, $at, %lo(typhon_funnel_rings)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    lui $at, %hi(D_801F03C8)
    addiu $at, $at, %lo(D_801F03C8)
    addu $at, $at, $a0
    sh $t0, 0x0($at)
    lui $at, %hi(D_801F03D4)
    addiu $at, $at, %lo(D_801F03D4)
    addu $at, $at, $a0
    sw $a3, 0x0($at)
    mfhi $v0
    addu $v0, $v0, $a1
    addiu $a1, $a1, 0x3E8
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    lui $at, %hi(D_801F03C6)
    addiu $at, $at, %lo(D_801F03C6)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    slti $v0, $t1, 0x10
    bne $v0, $zero, .L801B35EC
     addiu $a0, $a0, 0x14
    lw $s0, 0x0($sp)
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine m_tupon 801B3668 DrawTyphonFunnel
# WHAT IT DOES: Draws the funnel.
# HOW: Works out the 16 corners of one ring after the other and draws a band between each and the one before. Only the last two rings are kept.
#      Every ring is turned a little against the one below, so the bands wind round.
# Entry: the angle of the lowest ring, the brightness. Exit: nothing; the two sets of packets change places.
.section .text.DrawTyphonFunnel, "ax", @progbits
.globl DrawTyphonFunnel
DrawTyphonFunnel:
    addiu $sp, $sp, -0x58
    sw $s7, 0x4C($sp)
    addu $s7, $a0, $zero
    sw $s0, 0x30($sp)
    addu $s0, $a1, $zero
    sw $s1, 0x34($sp)
    lui $s1, %hi(typhon_scene_view_matrix)
    addiu $s1, $s1, %lo(typhon_scene_view_matrix)
    addu $a0, $s1, $zero
    sw $ra, 0x54($sp)
    sw $fp, 0x50($sp)
    sw $s6, 0x48($sp)
    sw $s5, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    jal SetRotMatrix
     sw $s2, 0x38($sp)
    jal SetTransMatrix
     addu $a0, $s1, $zero
    sll $v0, $s0, 8
    or $v0, $s0, $v0
    sll $s0, $s0, 16
    or $v0, $v0, $s0
    lui $v1, 0x2E00
    or $v0, $v0, $v1
    addu $s6, $zero, $zero
    addu $s2, $zero, $zero
    sw $v0, 0x28($sp)
    lui $v0, %hi(typhon_funnel_draw_work)
    lw $v0, %lo(typhon_funnel_draw_work)($v0)
    addu $s1, $s7, $zero
    lui $a2, %hi(typhon_funnel_rings)
    addiu $a2, $a2, %lo(typhon_funnel_rings)
    lwl $v1, 0x3($a2)
    lwr $v1, 0x0($a2)
    lwl $a0, 0x7($a2)
    lwr $a0, 0x4($a2)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lui $s4, %hi(D_801F03D4)
    lw $s4, %lo(D_801F03D4)($s4)
.L801B3714:
    jal rsin
     addu $a0, $s1, $zero
    mult $s4, $v0
    sll $s0, $s2, 3
    sll $v0, $s6, 7
    lui $a0, %hi(typhon_funnel_draw_work)
    lw $a0, %lo(typhon_funnel_draw_work)($a0)
    addu $s0, $s0, $v0
    addu $a1, $a0, $s0
    lhu $v1, 0x0($a0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x10($a1)
    lhu $v0, 0x2($a0)
    addu $a0, $s1, $zero
    jal rcos
     sh $v0, 0x12($a1)
    mult $s4, $v0
    addiu $s1, $s1, 0x100
    lui $v0, %hi(typhon_funnel_draw_work)
    lw $v0, %lo(typhon_funnel_draw_work)($v0)
    addiu $s2, $s2, 0x1
    addu $s0, $v0, $s0
    lhu $v1, 0x4($v0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    slti $v0, $s2, 0x10
    bne $v0, $zero, .L801B3714
     sh $v1, 0x14($s0)
    ori $fp, $zero, 0x500
    ori $s5, $zero, 0x14
.L801B3798:
    xori $s6, $s6, 0x1
    addiu $s7, $s7, -0x40
    addu $s1, $zero, $zero
    lui $v0, %hi(typhon_funnel_draw_work)
    lw $v0, %lo(typhon_funnel_draw_work)($v0)
    addu $s2, $s7, $zero
    lui $at, %hi(D_801F03C7)
    addiu $at, $at, %lo(D_801F03C7)
    addu $at, $at, $s5
    lwl $v1, 0x0($at)
    lui $at, %hi(typhon_funnel_rings)
    addiu $at, $at, %lo(typhon_funnel_rings)
    addu $at, $at, $s5
    lwr $v1, 0x0($at)
    lui $at, %hi(D_801F03CB)
    addiu $at, $at, %lo(D_801F03CB)
    addu $at, $at, $s5
    lwl $a0, 0x0($at)
    lui $at, %hi(D_801F03C8)
    addiu $at, $at, %lo(D_801F03C8)
    addu $at, $at, $s5
    lwr $a0, 0x0($at)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lui $at, %hi(D_801F03D4)
    addiu $at, $at, %lo(D_801F03D4)
    addu $at, $at, $s5
    lw $s4, 0x0($at)
.L801B3810:
    jal rsin
     addu $a0, $s2, $zero
    mult $s4, $v0
    sll $s0, $s1, 3
    sll $s3, $s6, 7
    lui $a0, %hi(typhon_funnel_draw_work)
    lw $a0, %lo(typhon_funnel_draw_work)($a0)
    addu $s0, $s0, $s3
    addu $a1, $a0, $s0
    lhu $v1, 0x0($a0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x10($a1)
    lhu $v0, 0x2($a0)
    addu $a0, $s2, $zero
    jal rcos
     sh $v0, 0x12($a1)
    mult $s4, $v0
    addiu $s2, $s2, 0x100
    lui $v0, %hi(typhon_funnel_draw_work)
    lw $v0, %lo(typhon_funnel_draw_work)($v0)
    addiu $s1, $s1, 0x1
    addu $s0, $v0, $s0
    lhu $v1, 0x4($v0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    slti $v0, $s1, 0x10
    bne $v0, $zero, .L801B3810
     sh $v1, 0x14($s0)
    addu $s1, $zero, $zero
    addu $s4, $fp, $zero
    addiu $s3, $s3, 0x10
.L801B3898:
    addiu $s2, $s1, 0x1
    addu $a3, $s2, $zero
    sll $v1, $s1, 2
    addu $v1, $v1, $s1
    sll $v1, $v1, 4
    lui $v0, %hi(D_801F0004)
    addiu $v0, $v0, %lo(D_801F0004)
    addu $v1, $v1, $v0
    addu $v1, $s4, $v1
    sll $t0, $s1, 3
    lui $a0, %hi(typhon_funnel_packet_set)
    lw $a0, %lo(typhon_funnel_packet_set)($a0)
    lui $a2, %hi(typhon_funnel_draw_work)
    lw $a2, %lo(typhon_funnel_draw_work)($a2)
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $s0, $v1, $v0
    addu $a1, $s3, $a2
    bgez $s2, .L801B38F0
     addu $a0, $a1, $t0
    addiu $a3, $s1, 0x10
.L801B38F0:
    sra $v1, $a3, 4
    sll $v1, $v1, 4
    subu $v1, $s2, $v1
    sll $v1, $v1, 3
    addu $a1, $a1, $v1
    addiu $v0, $s0, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $s0, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s0, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s0, 0x20
    sw $v0, 0x1C($sp)
    addiu $v0, $a2, 0x114
    sw $v0, 0x20($sp)
    addiu $v0, $a2, 0x118
    xori $a3, $s6, 0x1
    sll $a3, $a3, 7
    addiu $a3, $a3, 0x10
    addu $a3, $a3, $a2
    addu $a2, $a3, $t0
    addu $a3, $a3, $v1
    jal RotAverage4
     sw $v0, 0x24($sp)
    lui $a0, %hi(typhon_funnel_draw_work)
    lw $a0, %lo(typhon_funnel_draw_work)($a0)
    nop
    sw $v0, 0x110($a0)
    lw $v0, 0x118($a0)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B39A0
     addu $s1, $s2, $zero
    lw $t1, 0x28($sp)
    addu $a1, $s0, $zero
    sw $t1, 0x4($s0)
    lw $a0, 0x110($a0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
.L801B39A0:
    slti $v0, $s1, 0x10
    bne $v0, $zero, .L801B3898
     nop
    addiu $s5, $s5, 0x14
    slti $v0, $s5, 0x140
    bne $v0, $zero, .L801B3798
     addiu $fp, $fp, 0x500
    lui $v0, %hi(typhon_funnel_packet_set)
    lw $v0, %lo(typhon_funnel_packet_set)($v0)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(typhon_funnel_packet_set)
    sw $v0, %lo(typhon_funnel_packet_set)($at)
    lw $ra, 0x54($sp)
    lw $fp, 0x50($sp)
    lw $s7, 0x4C($sp)
    lw $s6, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_tupon 801B3A08 MoveTyphonFunnel
# WHAT IT DOES: Lets the funnel sway and gives its rings their places and widths.
# HOW: The angles of the lowest ring wander by chance. Every other ring takes over the angles of the one below, with a little chance added, so that a
#      movement runs up the funnel. The sines of the angles are a turn; a way to the side that grows with the height is turned by it and
#      added to the straight line. The width follows a sine, so the funnel is narrow at one height.
# Entry: the height, the width, how far it sways, where the sine of the width starts. Exit: the rings.
.section .text.MoveTyphonFunnel, "ax", @progbits
.globl MoveTyphonFunnel
MoveTyphonFunnel:
    addiu $sp, $sp, -0x58
    sw $s4, 0x40($sp)
    ori $s4, $zero, 0xF
    sw $s6, 0x48($sp)
    lui $s6, %hi(typhon_funnel_drift)
    addiu $s6, $s6, %lo(typhon_funnel_drift)
    sw $fp, 0x50($sp)
    addiu $fp, $s6, 0x2
    sw $s7, 0x4C($sp)
    addiu $s7, $s6, 0x4
    sw $s3, 0x3C($sp)
    lui $s3, %hi(typhon_funnel_drift_course)
    addiu $s3, $s3, %lo(typhon_funnel_drift_course)
    sw $s1, 0x34($sp)
    ori $s1, $zero, 0x12C
    sw $s5, 0x44($sp)
    ori $s5, $zero, 0x118
    sw $ra, 0x54($sp)
    sw $s2, 0x38($sp)
    sw $s0, 0x30($sp)
    sw $a0, 0x10($sp)
    sw $a1, 0x18($sp)
    sw $a2, 0x20($sp)
    sw $a3, 0x28($sp)
.L801B3A68:
    lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $s4, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    blez $s4, .L801B3B7C
     subu $s2, $v0, $v1
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    lui $at, %hi(D_801F03B8)
    addiu $at, $at, %lo(D_801F03B8)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    addu $a0, $v1, $zero
    bgez $v1, .L801B3ABC
     addiu $a1, $v0, -0x10
    addiu $a0, $v1, 0x1F
.L801B3ABC:
    sra $v0, $a0, 5
    sll $v0, $v0, 5
    subu $v0, $v1, $v0
    addu $v0, $a1, $v0
    lui $at, %hi(D_801F03CC)
    addiu $at, $at, %lo(D_801F03CC)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    lui $at, %hi(D_801F03CE)
    addiu $at, $at, %lo(D_801F03CE)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    addu $a0, $v1, $zero
    bgez $v1, .L801B3B08
     addiu $a1, $v0, -0x10
    addiu $a0, $v1, 0x1F
.L801B3B08:
    sra $v0, $a0, 5
    sll $v0, $v0, 5
    subu $v0, $v1, $v0
    addu $v0, $a1, $v0
    lui $at, %hi(D_801F03CE)
    addiu $at, $at, %lo(D_801F03CE)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    lui $at, %hi(D_801F03D0)
    addiu $at, $at, %lo(D_801F03D0)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    addu $a0, $v1, $zero
    bgez $v1, .L801B3B54
     addiu $a1, $v0, -0x10
    addiu $a0, $v1, 0x1F
.L801B3B54:
    sra $v0, $a0, 5
    sll $v0, $v0, 5
    subu $v0, $v1, $v0
    addu $v0, $a1, $v0
    lui $at, %hi(D_801F03D0)
    addiu $at, $at, %lo(D_801F03D0)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    j .L801B3CB4
     nop
.L801B3B7C:
    lhu $v0, 0x0($s6)
    nop
    lui $at, %hi(D_801F03CC)
    addiu $at, $at, %lo(D_801F03CC)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lhu $v0, 0x2($s6)
    nop
    lui $at, %hi(D_801F03CE)
    addiu $at, $at, %lo(D_801F03CE)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lhu $v0, 0x4($s6)
    nop
    lui $at, %hi(D_801F03D0)
    addiu $at, $at, %lo(D_801F03D0)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    lhu $v0, 0x0($s3)
    addu $a0, $v1, $zero
    bgez $v1, .L801B3BE4
     addiu $a1, $v0, -0x80
    addiu $a0, $v1, 0xFF
.L801B3BE4:
    sra $v0, $a0, 8
    sll $v0, $v0, 8
    subu $v0, $v1, $v0
    addu $v0, $a1, $v0
    jal func_80042DA8
     sh $v0, 0x0($s3)
    addu $v1, $v0, $zero
    lhu $v0, 0x2($s3)
    addu $a0, $v1, $zero
    bgez $v1, .L801B3C14
     addiu $a1, $v0, -0x80
    addiu $a0, $v1, 0xFF
.L801B3C14:
    sra $v0, $a0, 8
    sll $v0, $v0, 8
    subu $v0, $v1, $v0
    addu $v0, $a1, $v0
    jal func_80042DA8
     sh $v0, 0x2($s3)
    addu $v1, $v0, $zero
    lhu $v0, 0x4($s3)
    addu $a1, $v1, $zero
    bgez $v1, .L801B3C44
     addiu $a2, $v0, -0x80
    addiu $a1, $v1, 0xFF
.L801B3C44:
    sra $v0, $a1, 8
    sll $v0, $v0, 8
    subu $v0, $v1, $v0
    lh $a0, 0x0($s3)
    addu $v0, $a2, $v0
    jal rsin
     sh $v0, 0x4($s3)
    sll $v0, $v0, 9
    sra $v0, $v0, 12
    lhu $v1, 0x0($s6)
    lui $a0, %hi(D_801EDB72)
    lh $a0, %lo(D_801EDB72)($a0)
    addu $v1, $v1, $v0
    jal rsin
     sh $v1, 0x0($s6)
    sll $v0, $v0, 9
    sra $v0, $v0, 12
    lhu $v1, 0x0($fp)
    lui $a0, %hi(D_801EDB74)
    lh $a0, %lo(D_801EDB74)($a0)
    addu $v1, $v1, $v0
    jal rsin
     sh $v1, 0x0($fp)
    sll $v0, $v0, 9
    lhu $v1, 0x0($s7)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x0($s7)
.L801B3CB4:
    lui $at, %hi(D_801F03CC)
    addiu $at, $at, %lo(D_801F03CC)
    addu $at, $at, $s1
    lh $a0, 0x0($at)
    jal rsin
     addu $s0, $zero, $zero
    lui $v1, %hi(typhon_funnel_move_work)
    lw $v1, %lo(typhon_funnel_move_work)($v1)
    srl $v0, $v0, 3
    sh $v0, 0x0($v1)
    lui $at, %hi(D_801F03CE)
    addiu $at, $at, %lo(D_801F03CE)
    addu $at, $at, $s1
    lh $a0, 0x0($at)
    jal rsin
     nop
    lui $v1, %hi(typhon_funnel_move_work)
    lw $v1, %lo(typhon_funnel_move_work)($v1)
    srl $v0, $v0, 3
    sh $v0, 0x2($v1)
    lui $at, %hi(D_801F03D0)
    addiu $at, $at, %lo(D_801F03D0)
    addu $at, $at, $s1
    lh $a0, 0x0($at)
    jal rsin
     nop
    lui $a0, %hi(typhon_funnel_move_work)
    lw $a0, %lo(typhon_funnel_move_work)($a0)
    srl $v0, $v0, 3
    addiu $a1, $a0, 0x18
    jal RotMatrixYXZ
     sh $v0, 0x4($a0)
    sll $v0, $s2, 3
    subu $v0, $v0, $s2
    sll $v0, $v0, 9
    sra $v0, $v0, 12
    lw $t0, 0x20($sp)
    addiu $v0, $v0, 0x200
    mult $t0, $v0
    lui $a1, %hi(typhon_funnel_move_work)
    lw $a1, %lo(typhon_funnel_move_work)($a1)
    nop
    addiu $a0, $a1, 0x18
    addu $a2, $a1, $zero
    sh $zero, 0x2($a1)
    sh $zero, 0x4($a1)
    mflo $v0
    sra $v0, $v0, 12
    jal ApplyMatrixSV
     sh $v0, 0x0($a1)
    lw $t0, 0x10($sp)
    nop
    mult $t0, $s2
    lui $a1, %hi(typhon_funnel_move_work)
    lw $a1, %lo(typhon_funnel_move_work)($a1)
    nop
    lhu $v0, 0x0($a1)
    sll $a0, $s2, 11
    lui $at, %hi(typhon_funnel_rings)
    addiu $at, $at, %lo(typhon_funnel_rings)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lhu $v0, 0x2($a1)
    sra $a0, $a0, 12
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    mflo $v1
    sra $v1, $v1, 12
    subu $v0, $v0, $v1
    lui $at, %hi(D_801F03C6)
    addiu $at, $at, %lo(D_801F03C6)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lw $t0, 0x28($sp)
    lhu $v0, 0x4($a1)
    nop
    addiu $v0, $v0, 0x1B58
    lui $at, %hi(D_801F03C8)
    addiu $at, $at, %lo(D_801F03C8)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal rsin
     addu $a0, $a0, $t0
.L801B3E00:
    bgez $v0, .L801B3E0C
     addu $a0, $v0, $zero
    addiu $a0, $v0, 0x3
.L801B3E0C:
    jal rsin
     sra $a0, $a0, 2
    addiu $s0, $s0, 0x1
    blez $s0, .L801B3E00
     ori $v1, $zero, 0x1000
    sll $v0, $v0, 11
    sra $v0, $v0, 12
    lw $t0, 0x18($sp)
    subu $v1, $v1, $v0
    mult $t0, $v1
    addiu $s5, $s5, -0x14
    addiu $s4, $s4, -0x1
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801F03D4)
    addiu $at, $at, %lo(D_801F03D4)
    addu $at, $at, $s1
    sw $v0, 0x0($at)
    bgez $s4, .L801B3A68
     addiu $s1, $s1, -0x14
    lw $ra, 0x54($sp)
    lw $fp, 0x50($sp)
    lw $s7, 0x4C($sp)
    lw $s6, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_tupon 801B3E90 RunTyphonFunnel
# WHAT IT DOES: Runs the whirlwind from its rise to its end.
# HOW: It becomes bright in ten frames and grows to its full height, width and sway in 50. It stays for 120 frames and fades in 15.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.RunTyphonFunnel, "ax", @progbits
.globl RunTyphonFunnel
RunTyphonFunnel:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B3EF4
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3EF4
     nop
    jal InitTyphonFunnelPackets
     nop
.L801B3EF4:
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B3F28
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    j .L801B3F2C
     subu $s5, $v0, $v1
.L801B3F28:
    ori $s5, $zero, 0x80
.L801B3F2C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B40A8
     nop
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x32
    beq $v0, $zero, .L801B401C
     lui $v0, 0x51EB
    ori $v0, $v0, 0x851F
    sll $v1, $v1, 12
    mult $v1, $v0
    addu $s0, $zero, $zero
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 4
    subu $a1, $v0, $v1
    sll $a0, $a1, 3
    addu $v0, $a0, $a1
    sll $v1, $v0, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 3
    sra $v0, $v0, 12
    addiu $s4, $v0, 0x3E8
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 4
    subu $v0, $v0, $a1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 3
    sra $v0, $v0, 12
    addiu $s3, $v0, 0x3E8
    subu $a0, $a0, $a1
    sll $a0, $a0, 5
    addu $a0, $a0, $a1
    sll $a0, $a0, 2
    sra $a0, $a0, 12
    addiu $s1, $a0, 0x64
    ori $v0, $zero, 0x1000
    subu $a0, $v0, $a1
.L801B3FDC:
    bgez $a0, .L801B3FE8
     addu $v0, $a0, $zero
    addiu $v0, $a0, 0x3
.L801B3FE8:
    jal rsin
     sra $a0, $v0, 2
    addiu $s0, $s0, 0x1
    blez $s0, .L801B3FDC
     addu $a0, $v0, $zero
    ori $v0, $zero, 0x1000
    subu $a0, $v0, $a0
    sll $v0, $a0, 12
    sra $v0, $v0, 1
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    j .L801B4098
     addiu $a3, $v0, 0x800
.L801B401C:
    addiu $v1, $v1, -0x32
    slti $v0, $v1, 0x78
    beq $v0, $zero, .L801B403C
     ori $s4, $zero, 0x4E20
    ori $s3, $zero, 0xFA0
    ori $s1, $zero, 0x3E8
    j .L801B4098
     addu $a3, $zero, $zero
.L801B403C:
    addiu $v1, $v1, -0x78
    slti $v0, $v1, 0xF
    bne $v0, $zero, .L801B4058
     lui $v0, 0x8888
    addiu $v0, $zero, -0x1
    j .L801B40DC
     sh $v0, 0x0($s2)
.L801B4058:
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    ori $s4, $zero, 0x4E20
    ori $s3, $zero, 0xFA0
    ori $s1, $zero, 0x3E8
    addu $a3, $zero, $zero
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $a1, $v0, $v1
    sll $v0, $a1, 7
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $s5, $v0, 0x80
.L801B4098:
    addu $a0, $s4, $zero
    addu $a1, $s3, $zero
    jal MoveTyphonFunnel
     addu $a2, $s1, $zero
.L801B40A8:
    lh $a0, 0x2($s2)
    addu $a1, $s5, $zero
    jal DrawTyphonFunnel
     sll $a0, $a0, 7
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B40DC
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B40DC:
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
