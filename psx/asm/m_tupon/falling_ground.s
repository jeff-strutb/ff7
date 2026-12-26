# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tupon 801B4A6C DrawTyphonImpactSmoke
# WHAT IT DOES: Draws the smoke where a piece of ground strikes, one picture of it in each frame.
# HOW: The picture faces the camera, has the piece's size and is drawn 1000 nearer than its place. The piece ends
#      itself after the last one; while the battle is paused the picture stays the same.
# Entry: the smoke. Exit: the packet pointer moves on. The value a piece's routine gives back is not used and not set.
.section .text.DrawTyphonImpactSmoke, "ax", @progbits
.globl DrawTyphonImpactSmoke
DrawTyphonImpactSmoke:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    addiu $a0, $s0, 0x4
    sw $ra, 0x14($sp)
    lh $a1, 0x18($s0)
    jal PlaceTyphonBillboard
     addiu $a2, $zero, -0x3E8
    lui $v1, %hi(D_801EDC30)
    addiu $v1, $v1, %lo(D_801EDC30)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B4B08
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801D83F0)
    lbu $v1, %lo(D_801D83F0)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B4B08
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B4B08:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_tupon 801B4B1C DrawTyphonTargetSmoke
# WHAT IT DOES: Draws the smoke where a target strikes, one picture of it in each frame.
# HOW: As the routine before, with the camera's view in place of the scene's, and a request of its own for the sprite.
# Entry: the smoke. Exit: the packet pointer moves on.
.section .text.DrawTyphonTargetSmoke, "ax", @progbits
.globl DrawTyphonTargetSmoke
DrawTyphonTargetSmoke:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    addiu $a0, $s0, 0x4
    sw $ra, 0x14($sp)
    lh $a1, 0x18($s0)
    jal PlaceScaledBillboard
     addiu $a2, $zero, -0x3E8
    lui $v1, %hi(D_801EDC3C)
    addiu $v1, $v1, %lo(D_801EDC3C)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B4BB8
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801D83F0)
    lbu $v1, %lo(D_801D83F0)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B4BB8
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B4BB8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_tupon 801B4BCC DrawTyphonFallingPiece
# WHAT IT DOES: Draws a piece of ground that falls into the sky and moves it on.
# HOW: It falls faster and faster and tumbles. Where it strikes there is smoke. The first time it bounces, the second time it is gone.
# Entry: the piece. Exit: the packet pointer moves on.
.section .text.DrawTyphonFallingPiece, "ax", @progbits
.globl DrawTyphonFallingPiece
DrawTyphonFallingPiece:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lbu $v0, 0x14($s0)
    lui $a0, %hi(typhon_falling_piece_work)
    lw $a0, %lo(typhon_falling_piece_work)($a0)
    sll $v0, $v0, 4
    sh $v0, 0x0($a0)
    lbu $v0, 0x15($s0)
    nop
    sll $v0, $v0, 4
    sh $v0, 0x2($a0)
    lbu $v0, 0x16($s0)
    addiu $a1, $a0, 0x18
    sll $v0, $v0, 4
    jal RotMatrixYXZ
     sh $v0, 0x4($a0)
    lui $v0, %hi(typhon_falling_piece_work)
    lw $v0, %lo(typhon_falling_piece_work)($v0)
    lh $v1, 0x4($s0)
    nop
    sw $v1, 0x2C($v0)
    lh $v1, 0x6($s0)
    nop
    sw $v1, 0x30($v0)
    lh $v1, 0x8($s0)
    addiu $a0, $v0, 0x18
    sw $v1, 0x34($v0)
    lh $v1, 0x18($s0)
    addiu $a1, $v0, 0x8
    sw $v1, 0x10($v0)
    sw $v1, 0xC($v0)
    jal ScaleMatrix
     sw $v1, 0x8($v0)
    lui $a1, %hi(typhon_falling_piece_work)
    lw $a1, %lo(typhon_falling_piece_work)($a1)
    lui $a0, %hi(typhon_scene_view_matrix)
    addiu $a0, $a0, %lo(typhon_scene_view_matrix)
    addiu $a1, $a1, 0x18
    jal CompMatrix
     addu $a2, $a1, $zero
    lh $a1, 0x0($s0)
    lui $a0, %hi(typhon_falling_piece_work)
    lw $a0, %lo(typhon_falling_piece_work)($a0)
    lhu $a2, 0x1A($s0)
    jal DrawTyphonGroundPiece
     addiu $a0, $a0, 0x18
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B4DE8
     nop
    lhu $v0, 0x6($s0)
    lhu $v1, 0xE($s0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, -0x4E1F
    beq $v0, $zero, .L801B4DA8
     nop
    lui $a0, %hi(DrawTyphonImpactSmoke)
    addiu $a0, $a0, %lo(DrawTyphonImpactSmoke)
    jal TakeTyphonPiece
     nop
    addu $s1, $v0, $zero
    beq $s1, $zero, .L801B4D34
     addiu $v0, $zero, -0x4E20
    lhu $v1, 0x4($s0)
    sh $v0, 0x6($s1)
    sh $v1, 0x4($s1)
    lhu $v0, 0x8($s0)
    jal func_80042DA8
     sh $v0, 0x8($s1)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 13
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 12
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x3000
    sh $v0, 0x18($s1)
.L801B4D34:
    lhu $v0, 0x2($s0)
    ori $v1, $zero, 0x1
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B4DA0
     addiu $v0, $zero, -0x1
    addiu $v0, $zero, -0x4E20
    jal func_80042DA8
     sh $v0, 0x6($s0)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x64
    j .L801B4DE8
     sh $v0, 0xE($s0)
.L801B4DA0:
    j .L801B4DE8
     sh $v0, 0x0($s0)
.L801B4DA8:
    lh $v1, 0xE($s0)
    nop
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sra $v0, $v0, 5
    lbu $v1, 0x14($s0)
    addiu $v0, $v0, -0x32
    sh $v0, 0xE($s0)
    lbu $v0, 0x15($s0)
    addiu $v1, $v1, 0x1
    sb $v1, 0x14($s0)
    lbu $v1, 0x16($s0)
    addiu $v0, $v0, 0x8
    sb $v0, 0x15($s0)
    addiu $v1, $v1, 0x10
    sb $v1, 0x16($s0)
.L801B4DE8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_tupon 801B4E00 DrawTyphonHoles
# WHAT IT DOES: Draws the black holes that the pieces leave in the ground, for 45 frames.
# HOW: Each hole has six corners and is drawn as two black faces with four, behind everything else.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawTyphonHoles, "ax", @progbits
.globl DrawTyphonHoles
DrawTyphonHoles:
    addiu $sp, $sp, -0x58
    sw $s0, 0x30($sp)
    lui $s0, %hi(typhon_scene_view_matrix)
    addiu $s0, $s0, %lo(typhon_scene_view_matrix)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addu $a0, $s0, $zero
    sw $s1, 0x34($sp)
    lui $s1, %hi(battle_packet_pointer)
    lw $s1, %lo(battle_packet_pointer)($s1)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x54($sp)
    sw $fp, 0x50($sp)
    sw $s7, 0x4C($sp)
    sw $s6, 0x48($sp)
    sw $s5, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    sll $v0, $v0, 5
    jal SetRotMatrix
     addu $fp, $v0, $v1
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(typhon_hole_count)
    lw $v0, %lo(typhon_hole_count)($v0)
    nop
    blez $v0, .L801B4FDC
     addu $s4, $zero, $zero
    lui $s5, %hi(D_801F500C)
    addiu $s5, $s5, %lo(D_801F500C)
    addiu $s7, $s5, 0x18
    addu $s6, $s5, $zero
    addu $s0, $zero, $zero
.L801B4E8C:
    addu $a0, $s6, $zero
    addiu $a1, $s5, 0x8
    addu $a1, $s0, $a1
    addiu $v0, $s5, -0x8
    addu $s3, $s0, $v0
    addu $a2, $s3, $zero
    addiu $v0, $s5, 0x10
    addu $s2, $s0, $v0
    addu $a3, $s2, $zero
    lui $v1, %hi(typhon_holes_work)
    lw $v1, %lo(typhon_holes_work)($v1)
    addiu $v0, $s1, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $s1, 0xC
    sw $v0, 0x14($sp)
    addiu $v0, $s1, 0x10
    sw $v0, 0x18($sp)
    addiu $v0, $s1, 0x14
    sw $v0, 0x1C($sp)
    sw $v1, 0x20($sp)
    addiu $v1, $v1, 0x4
    jal RotTransPers4
     sw $v1, 0x24($sp)
    lui $v0, %hi(typhon_holes_work)
    lw $v0, %lo(typhon_holes_work)($v0)
    nop
    lw $v0, 0x4($v0)
    lui $t0, 0x6
    and $v0, $v0, $t0
    bne $v0, $zero, .L801B4F2C
     addu $a1, $s1, $zero
    lui $v0, 0x500
    sw $v0, 0x0($s1)
    lui $v0, 0x2800
    sw $v0, 0x4($s1)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addiu $s1, $s1, 0x18
    jal AddPrim
     addiu $a0, $a0, 0x406C
.L801B4F2C:
    addu $a0, $s3, $zero
    addu $a1, $s2, $zero
    addiu $a2, $s5, 0x20
    addu $a2, $s0, $a2
    addu $a3, $s7, $zero
    lui $v1, %hi(typhon_holes_work)
    lw $v1, %lo(typhon_holes_work)($v1)
    addiu $v0, $s1, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $s1, 0xC
    sw $v0, 0x14($sp)
    addiu $v0, $s1, 0x10
    sw $v0, 0x18($sp)
    addiu $v0, $s1, 0x14
    sw $v0, 0x1C($sp)
    sw $v1, 0x20($sp)
    addiu $v1, $v1, 0x4
    jal RotTransPers4
     sw $v1, 0x24($sp)
    lui $v0, %hi(typhon_holes_work)
    lw $v0, %lo(typhon_holes_work)($v0)
    nop
    lw $v0, 0x4($v0)
    lui $t0, 0x6
    and $v0, $v0, $t0
    bne $v0, $zero, .L801B4FC0
     addiu $s7, $s7, 0x30
    addu $a1, $s1, $zero
    lui $v0, 0x500
    sw $v0, 0x0($s1)
    lui $v0, 0x2800
    sw $v0, 0x4($s1)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addiu $s1, $s1, 0x18
    jal AddPrim
     addiu $a0, $a0, 0x406C
.L801B4FC0:
    addiu $s6, $s6, 0x30
    lui $v0, %hi(typhon_hole_count)
    lw $v0, %lo(typhon_hole_count)($v0)
    addiu $s4, $s4, 0x1
    slt $v0, $s4, $v0
    bne $v0, $zero, .L801B4E8C
     addiu $s0, $s0, 0x30
.L801B4FDC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $at, %hi(battle_packet_pointer)
    sw $s1, %lo(battle_packet_pointer)($at)
    bne $v0, $zero, .L801B501C
     nop
    lhu $v0, 0x2($fp)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($fp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2D
    bne $v0, $zero, .L801B501C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($fp)
.L801B501C:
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

# @routine m_tupon 801B5050 DrawTyphonCrumb
# WHAT IT DOES: Draws a crumb of ground, one dot on the screen, that falls into the sky, and moves it on. No code calls it.
# HOW: The dot is a textured face with the picture of the ground on it. The texture coordinates of its last corner are those of the second. It
#      falls faster and faster until it strikes.
# Entry: the crumb. Exit: the packet pointer moves on.
.section .text.DrawTyphonCrumb, "ax", @progbits
.globl DrawTyphonCrumb
DrawTyphonCrumb:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    lui $s2, 0x2C80
    sw $s0, 0x10($sp)
    lui $s0, %hi(battle_packet_pointer)
    lw $s0, %lo(battle_packet_pointer)($s0)
    lui $a3, %hi(typhon_crumb_work)
    lw $a3, %lo(typhon_crumb_work)($a3)
    addiu $a0, $s1, 0x4
    sw $ra, 0x1C($sp)
    addiu $a1, $s0, 0x8
    addiu $a2, $a3, 0x4
    jal RotTransPers
     addiu $a3, $a3, 0x8
    lui $a2, %hi(typhon_crumb_work)
    lw $a2, %lo(typhon_crumb_work)($a2)
    nop
    sw $v0, 0x0($a2)
    lw $v0, 0x8($a2)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B515C
     ori $s2, $s2, 0x8080
    lui $a1, 0x1
    ori $a1, $a1, 0x1
    lw $v1, 0x8($s0)
    lui $v0, 0x900
    sw $v0, 0x0($s0)
    lw $v0, 0x8($s0)
    lui $a0, 0x1
    sw $s2, 0x4($s0)
    addiu $v1, $v1, 0x1
    sw $v1, 0x10($s0)
    lw $v1, 0x8($s0)
    addu $v0, $v0, $a0
    sw $v0, 0x18($s0)
    addu $v1, $v1, $a1
    sw $v1, 0x20($s0)
    lhu $v0, 0x1A($s1)
    nop
    sh $v0, 0xC($s0)
    lhu $v0, 0x1A($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x14($s0)
    lhu $v0, 0x1A($s1)
    ori $v1, $zero, 0x12E
    addiu $v0, $v0, 0x100
    sh $v0, 0x1C($s0)
    lhu $v0, 0x1A($s1)
    addu $a1, $s0, $zero
    sh $v1, 0x16($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x24($s0)
    lw $a0, 0x0($a2)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s0, 0x28
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B515C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B51C4
     nop
    lhu $v0, 0x2($s1)
    lhu $v1, 0x6($s1)
    lhu $a0, 0xE($s1)
    addiu $v0, $v0, 0x1
    addu $v1, $v1, $a0
    sh $v1, 0x6($s1)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, -0x4E1F
    beq $v1, $zero, .L801B51A8
     sh $v0, 0x2($s1)
    addiu $v0, $zero, -0x1
    j .L801B51C4
     sh $v0, 0x0($s1)
.L801B51A8:
    lh $v1, 0xE($s1)
    nop
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sra $v0, $v0, 4
    addiu $v0, $v0, -0x32
    sh $v0, 0xE($s1)
.L801B51C4:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_tupon 801B51E0 StartTyphonGroundPieces
# WHAT IT DOES: Lets pieces of the ground break away for 50 frames.
# HOW: Five in each frame, 3000 to 10000 away from the middle of the targets. Each leaves a hole with six corners that is as large as the piece
#      and has a chance shape.
# Entry: nothing; the running task counts the frames. Exit: the pieces, the corners of the holes, how many holes there are.
.section .text.StartTyphonGroundPieces, "ax", @progbits
.globl StartTyphonGroundPieces
StartTyphonGroundPieces:
    addiu $sp, $sp, -0x40
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x3C($sp)
    sw $fp, 0x38($sp)
    sw $s7, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    bne $a0, $zero, .L801B54D8
     sw $v0, 0x10($sp)
    addu $s7, $zero, $zero
    lui $fp, 0x1062
    ori $fp, $fp, 0x4DD3
.L801B5240:
    lui $a0, %hi(DrawTyphonFallingPiece)
    addiu $a0, $a0, %lo(DrawTyphonFallingPiece)
    jal TakeTyphonPiece
     addu $s3, $zero, $zero
    jal func_80042DA8
     addu $s0, $v0, $zero
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x0($s0)
    jal func_80042DA8
     andi $s1, $v0, 0xFFF
    lui $v1, 0x2572
    ori $v1, $v1, 0xFB07
    mult $v0, $v1
    addu $a0, $s1, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 10
    subu $a1, $a1, $v1
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    addu $v1, $v1, $a1
    sll $a1, $v1, 3
    subu $a1, $a1, $v1
    sll $a1, $a1, 3
    subu $v0, $v0, $a1
    jal rsin
     addiu $s2, $v0, 0xBB8
    mult $s2, $v0
    addu $a0, $s1, $zero
    mflo $v0
    jal rcos
     sra $s6, $v0, 12
    mult $s2, $v0
    sh $s6, 0x4($s0)
    sh $zero, 0x6($s0)
    sh $zero, 0xE($s0)
    mflo $v0
    sra $s5, $v0, 12
    addiu $v0, $s5, 0x1B58
    jal func_80042DA8
     sh $v0, 0x8($s0)
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    and $v0, $v0, $v1
    jal func_80042DA8
     sw $v0, 0x14($s0)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    mfhi $a0
    addiu $a2, $s6, 0x2710
    mult $a2, $fp
    sra $v1, $v0, 31
    addiu $a1, $s5, 0x2710
    addu $s4, $zero, $zero
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x100
    sra $a2, $a2, 31
    mfhi $a0
    sh $v0, 0x18($s0)
    lh $v1, 0x18($s0)
    mult $a1, $fp
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    sra $s2, $v0, 9
    sra $a0, $a0, 4
    subu $a0, $a0, $a2
    sra $a1, $a1, 31
    andi $a0, $a0, 0xFF
    mfhi $v0
    sra $v0, $v0, 4
    subu $v0, $v0, $a1
    andi $v0, $v0, 0xFF
    sll $v0, $v0, 8
    or $a0, $a0, $v0
    sh $a0, 0x1A($s0)
.L801B53BC:
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B53D4
     sll $s0, $s3, 3
    addiu $v0, $v1, 0x1FF
.L801B53D4:
    sra $v0, $v0, 9
    sll $v0, $v0, 9
    subu $v0, $v1, $v0
    addu $s1, $s4, $v0
    jal rsin
     addu $a0, $s1, $zero
    mult $s2, $v0
    lui $v0, %hi(typhon_hole_count)
    lw $v0, %lo(typhon_hole_count)($v0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    addu $v1, $s0, $v1
    lui $at, %hi(D_801F5006)
    addiu $at, $at, %lo(D_801F5006)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $s6
    lui $at, %hi(typhon_holes)
    addiu $at, $at, %lo(typhon_holes)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal rcos
     addu $a0, $s1, $zero
    mult $s2, $v0
    lui $v1, %hi(typhon_hole_count)
    lw $v1, %lo(typhon_hole_count)($v1)
    addiu $s3, $s3, 0x1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $s0, $s0, $v0
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $s5
    addiu $v0, $v0, 0x1B58
    lui $at, %hi(D_801F5008)
    addiu $at, $at, %lo(D_801F5008)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    slti $v0, $s3, 0x6
    bne $v0, $zero, .L801B53BC
     addiu $s4, $s4, 0x2AA
    addiu $v0, $v1, 0x1
    lui $at, %hi(typhon_hole_count)
    sw $v0, %lo(typhon_hole_count)($at)
    addiu $s7, $s7, 0x1
    slti $v0, $s7, 0x5
    bne $v0, $zero, .L801B5240
     nop
    lw $a3, 0x10($sp)
    nop
    lhu $v0, 0x2($a3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($a3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x32
    bne $v0, $zero, .L801B54D8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($a3)
.L801B54D8:
    lw $ra, 0x3C($sp)
    lw $fp, 0x38($sp)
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
