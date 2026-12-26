# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kona 801B008C TintKonaScreen
# WHAT IT DOES: Tints the whole screen while the powder is in the air.
# HOW: Adds as much red as blue and no green. The tint grows by 3 in each of the first 16 frames and goes back from frame 85 on. At frame 100
#      it tells the task of the puffs that all is over.
# Entry: nothing. Exit: the battle's packet pointer moves on.
.section .text.TintKonaScreen, "ax", @progbits
.globl TintKonaScreen
TintKonaScreen:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(kona_tint)
    lh $a0, %lo(kona_tint)($a0)
    addu $a1, $zero, $zero
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal AddScreenColour
     addu $a2, $a0, $zero
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0164
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L801B0108
     nop
    lui $v0, %hi(kona_tint)
    lhu $v0, %lo(kona_tint)($v0)
    nop
    addiu $v0, $v0, 0x3
    lui $at, %hi(kona_tint)
    sh $v0, %lo(kona_tint)($at)
.L801B0108:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x55
    bne $v0, $zero, .L801B0134
     ori $v1, $zero, 0x64
    lui $v0, %hi(kona_tint)
    lhu $v0, %lo(kona_tint)($v0)
    nop
    addiu $v0, $v0, -0x3
    lui $at, %hi(kona_tint)
    sh $v0, %lo(kona_tint)($at)
.L801B0134:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0164
     ori $v0, $zero, 0x1
    lui $at, %hi(kona_done)
    sh $v0, %lo(kona_done)($at)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0164:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_kona 801B0178 DrawKonaFlake
# WHAT IT DOES: Draws one flake of the burst and lets it sink.
# HOW: A sprite that faces the camera, played once from its first picture to its last. The first kind is half as large again and sinks by 20 a
#      frame; the burst starts no other kind.
# Entry: nothing; the running task has the place and, in stepD, the kind. Exit: the effect's packet pointer moves on.
.section .text.DrawKonaFlake, "ax", @progbits
.globl DrawKonaFlake
DrawKonaFlake:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x2000
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x1A($s0)
    nop
    bne $v0, $zero, .L801B01B8
     addiu $a0, $s0, 0x4
    ori $a1, $zero, 0x3000
.L801B01B8:
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801C9448)
    addiu $v1, $v1, %lo(D_801C9448)
    addiu $a0, $v1, -0x8
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    lh $v0, 0x1A($s0)
    lui $a3, %hi(kona_packet_pointer)
    lw $a3, %lo(kona_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(kona_flake_animations)
    addiu $at, $at, %lo(kona_flake_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $at, %hi(kona_packet_pointer)
    sw $v0, %lo(kona_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(kona_flake_animations)
    addiu $s1, $s1, %lo(kona_flake_animations)
    bne $v0, $zero, .L801B0280
     nop
    lh $v0, 0x1A($s0)
    nop
    bne $v0, $zero, .L801B024C
     nop
    lhu $v0, 0x6($s0)
    nop
    addiu $v0, $v0, 0x14
    sh $v0, 0x6($s0)
.L801B024C:
    lhu $v0, 0x2($s0)
    lh $v1, 0x1A($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sh $v0, 0x2($s0)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0280
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0280:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_kona 801B0298 DrawKonaBurst
# WHAT IT DOES: Draws the burst at the target and scatters flakes from it.
# HOW: The model always faces the camera: its place goes through the camera's matrix, and only its size and a fixed turn are left of the matrix
#      it is drawn with. It grows and goes to black. In the first 20 frames two flakes start in each frame, on a circle of 600 round it and
#      lower from frame to frame. It ends after 30 frames.
# Entry: nothing; the running task has the place. Exit: the effect's packet pointer moves on.
.section .text.DrawKonaBurst, "ax", @progbits
.globl DrawKonaBurst
DrawKonaBurst:
    addiu $sp, $sp, -0x70
    sw $s3, 0x64($sp)
    addu $s3, $zero, $zero
    addiu $a0, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
.L801B02D0:
    sll $v0, $s3, 16
    addiu $v1, $s3, 0x1
    addu $s3, $v1, $zero
    sra $v0, $v0, 15
    addu $v0, $v0, $a0
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x3
    sh $zero, 0xC($v0)
    sh $zero, 0x6($v0)
    bne $v1, $zero, .L801B02D0
     sh $zero, 0x0($v0)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s2, 0x4
    addiu $a1, $sp, 0x24
    jal RotTrans
     addiu $a2, $sp, 0x50
    lui $a0, %hi(kona_burst_turn)
    addiu $a0, $a0, %lo(kona_burst_turn)
    addiu $s0, $sp, 0x30
    lh $v0, 0x2($s2)
    addu $a1, $s0, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $v0, $v0, 0x800
    sh $v0, 0x20($sp)
    sh $v0, 0x18($sp)
    jal RotMatrixYXZ
     sh $v0, 0x10($sp)
    addiu $a0, $sp, 0x10
    jal MulMatrix
     addu $a1, $s0, $zero
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801C945E)
    addiu $v1, $v1, %lo(D_801C945E)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v0, 0x2($s2)
    lui $a3, %hi(kona_packet_pointer)
    lw $a3, %lo(kona_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 7
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(kona_packet_pointer)
    sw $v0, %lo(kona_packet_pointer)($at)
    bne $v1, $zero, .L801B0534
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x14
    beq $v0, $zero, .L801B0510
     nop
    addu $s3, $zero, $zero
.L801B03F4:
    jal func_80042DA8
     nop
    bgez $v0, .L801B0408
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0408:
    lui $a0, %hi(DrawKonaFlake)
    addiu $a0, $a0, %lo(DrawKonaFlake)
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    jal StartEffectTask
     subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    sll $s1, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal rsin
     addu $s1, $s1, $v0
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lhu $v1, 0x4($s2)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0x4($s1)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    addu $a0, $s0, $zero
    lh $a1, 0x2($s2)
    lhu $a2, 0x6($s2)
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    sll $v1, $v1, 1
    addu $a2, $a2, $v1
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 8
    subu $a1, $a1, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $v0, $v0, $a2
    addiu $v0, $v0, -0x3E8
    jal rcos
     sh $v0, 0x6($s1)
    addiu $a0, $s3, 0x1
    addu $s3, $a0, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    sra $v0, $v0, 12
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    lhu $a1, 0x8($s2)
    slti $a0, $a0, 0x2
    sh $zero, 0x1A($s1)
    addu $a1, $a1, $v0
    bne $a0, $zero, .L801B03F4
     sh $a1, 0x8($s1)
.L801B0510:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x1E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0534
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0534:
    lw $ra, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_kona 801B0554 DrawKonaPuff
# WHAT IT DOES: Draws one puff of the stream and moves it on.
# HOW: The first sprite stands at the puff's place and keeps its picture. The second goes round it, a sixteenth of a turn a frame, and is played
#      over and over. The puff lasts twice as many frames as its first sprite has pictures.
# Entry: nothing; a global says which puff. Exit: the effect's packet pointer moves on.
.section .text.DrawKonaPuff, "ax", @progbits
.globl DrawKonaPuff
DrawKonaPuff:
    addiu $sp, $sp, -0x20
    ori $a1, $zero, 0x2000
    addu $a2, $zero, $zero
    lui $v0, %hi(kona_puff_number)
    lh $v0, %lo(kona_puff_number)($v0)
    lui $v1, %hi(kona_puffs)
    addiu $v1, $v1, %lo(kona_puffs)
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801C9474)
    addiu $v1, $v1, %lo(D_801C9474)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lui $a3, %hi(kona_packet_pointer)
    lw $a3, %lo(kona_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x1A($s0)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lh $a0, 0x14($s0)
    lui $at, %hi(kona_packet_pointer)
    sw $v0, %lo(kona_packet_pointer)($at)
    jal rcos
     nop
    lh $v1, 0x16($s0)
    nop
    mult $v0, $v1
    lhu $v1, 0x4($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x10($sp)
    lh $a0, 0x14($s0)
    jal rsin
     nop
    lh $v1, 0x16($s0)
    nop
    mult $v0, $v1
    lhu $v1, 0x6($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x12($sp)
    lhu $v0, 0x8($s0)
    addiu $a0, $sp, 0x10
    sh $v0, 0x14($sp)
    lh $a1, 0x18($s0)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lh $v0, 0x2($s0)
    lui $v1, %hi(kona_puff_circle_length)
    lw $v1, %lo(kona_puff_circle_length)($v1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0650
     nop
    break 7
.L801B0650:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0668
     lui $at, 0x8000
    bne $v0, $at, .L801B0668
     nop
    break 6
.L801B0668:
    mfhi $v1
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(kona_packet_pointer)
    lw $a3, %lo(kona_packet_pointer)($a3)
    lui $v0, %hi(D_801C9480)
    addiu $v0, $v0, %lo(D_801C9480)
    addiu $a0, $v0, -0x8
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v1, 0x0($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(kona_packet_pointer)
    sw $v0, %lo(kona_packet_pointer)($at)
    bne $v1, $zero, .L801B0714
     nop
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $v1
    lhu $v1, 0x8($s0)
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s0)
    lhu $v1, 0x14($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s0)
    lhu $v0, 0x2($s0)
    addiu $v1, $v1, 0x100
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sh $v1, 0x14($s0)
    lui $v1, %hi(kona_puff_length)
    lw $v1, %lo(kona_puff_length)($v1)
    sra $v0, $v0, 17
    bne $v0, $v1, .L801B0714
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0714:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_kona 801B0728 RunKonaStream
# WHAT IT DOES: Sends out the stream of puffs.
# HOW: Starts one puff in every second frame for 32 frames. Circle and size grow up to frame 16 and shrink again; each puff shows a later picture.
#      The way of a puff is tilted up or down by a turn that swings with the frame, then laid in the direction of the target.
# Entry: nothing; the running task has the start, the direction in valueC and the way of one frame in valueD. Exit: nothing.
.section .text.RunKonaStream, "ax", @progbits
.globl RunKonaStream
RunKonaStream:
    addiu $sp, $sp, -0x58
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B08D0
     addu $s2, $v0, $v1
    lhu $v0, 0x2($s2)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B08AC
     nop
    lh $a0, 0x2($s2)
    jal rsin
     sll $a0, $a0, 6
    sll $s0, $v0, 2
    addu $s0, $s0, $v0
    sll $s0, $s0, 6
    sra $s0, $s0, 12
    jal TakeKonaPuff
     addiu $s0, $s0, 0x140
    sll $v0, $v0, 16
    sra $v0, $v0, 11
    lui $v1, %hi(kona_puffs)
    addiu $v1, $v1, %lo(kona_puffs)
    addu $s1, $v0, $v1
    lhu $a0, 0x4($s2)
    sll $v1, $s0, 16
    sh $a0, 0x4($s1)
    lhu $v0, 0x6($s2)
    sra $v1, $v1, 16
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s1)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lhu $v1, 0x2($s2)
    addiu $v0, $v0, 0x1000
    sh $v0, 0x18($s1)
    sh $s0, 0x16($s1)
    sll $v1, $v1, 16
    sra $v1, $v1, 17
    jal func_80042DA8
     sh $v1, 0x1A($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0810
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B0810:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x14($s1)
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    lhu $v0, 0x18($s2)
    sh $zero, 0x10($sp)
    sh $v0, 0x1C($sp)
    lh $v0, 0x2($s2)
    nop
    sll $a0, $v0, 4
    addu $a0, $a0, $v0
    jal rsin
     sll $a0, $a0, 3
    subu $v0, $zero, $v0
    bgez $v0, .L801B0858
     addiu $a0, $sp, 0x10
    addiu $v0, $v0, 0xF
.L801B0858:
    addiu $s0, $sp, 0x20
    addu $a1, $s0, $zero
    sra $v0, $v0, 4
    sh $v0, 0x12($sp)
    ori $v0, $zero, 0x200
    jal RotMatrixZYX
     sh $v0, 0x14($sp)
    lh $a0, 0x14($s2)
    jal RotMatrixY
     addu $a1, $s0, $zero
    addu $a0, $s0, $zero
    sw $zero, 0x3C($sp)
    sw $zero, 0x38($sp)
    jal SetRotMatrix
     sw $zero, 0x34($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x18
    addiu $a1, $s1, 0xC
    jal RotTransSV
     addiu $a2, $sp, 0x40
.L801B08AC:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x20
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B08D0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B08D0:
    lw $ra, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_kona 801B08EC RunKona
# WHAT IT DOES: Runs the powder against one target.
# HOW: Frame 0 starts the stream, turned to the target and as fast as it takes to be there in 24 frames. Frame 48 starts the burst with its
#      sound, frame 70 shows the hit, and frame 80 is the end.
# Entry: nothing; the running task has the start in place, the target's middle in step and the target's number. Exit: nothing.
.section .text.RunKona, "ax", @progbits
.globl RunKona
RunKona:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x50
    sw $s2, 0x48($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x4C($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0A94
     addu $s0, $v0, $s2
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B0A00
     nop
    lui $a0, %hi(RunKonaStream)
    addiu $a0, $a0, %lo(RunKonaStream)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s2
    lh $v1, 0xC($s0)
    lh $a0, 0x4($s0)
    lh $v0, 0x10($s0)
    lh $a1, 0x8($s0)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    sh $v0, 0x14($s1)
    lhu $v0, 0x4($s0)
    nop
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s0)
    nop
    sh $v0, 0x8($s1)
    lhu $v1, 0xC($s0)
    lhu $v0, 0x4($s1)
    nop
    subu $v1, $v1, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x18($sp)
    lhu $v1, 0x10($s0)
    lhu $v0, 0x8($s1)
    nop
    subu $v1, $v1, $v0
    mflo $a1
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x1C($sp)
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 2
    subu $v1, $v1, $v0
    sh $v1, 0x18($s1)
.L801B0A00:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x46
    bne $v1, $v0, .L801B0A24
     ori $v0, $zero, 0x30
    lh $a0, 0x1C($s0)
    jal ShowTargetHit
     nop
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x30
.L801B0A24:
    bne $v1, $v0, .L801B0A70
     nop
    lui $a0, %hi(DrawKonaBurst)
    addiu $a0, $a0, %lo(DrawKonaBurst)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0xC($s0)
    addu $s1, $v0, $s2
    sh $v1, 0x4($s1)
    lhu $v0, 0xE($s0)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x10($s0)
    ori $a0, $zero, 0x19B
    sh $v0, 0x8($s1)
    lh $a1, 0x1C($s0)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
.L801B0A70:
    lhu $v0, 0x2($s0)
    ori $v1, $zero, 0x50
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0A94
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0A94:
    lw $ra, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_kona 801B0AB0 StartKonaOnTarget
# WHAT IT DOES: Starts the powder at one target.
# HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.StartKonaOnTarget, "ax", @progbits
.globl StartKonaOnTarget
StartKonaOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunKona)
    addiu $a0, $a0, %lo(RunKona)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    addu $a0, $s0, $zero
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(D_80151918)
    addiu $at, $at, %lo(D_80151918)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s1, $zero
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0xC
    sh $s1, 0x1C($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_kona 801B0B70 RunKonaPuffs
# WHAT IT DOES: Draws and moves all puffs of the stream.
# HOW: Goes through the 150 places and frees those that are done. It ends when the tint of the screen is over.
# Entry: nothing. Exit: the global with the puff's number is 150.
.section .text.RunKonaPuffs, "ax", @progbits
.globl RunKonaPuffs
RunKonaPuffs:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    lui $s0, %hi(kona_puffs)
    addiu $s0, $s0, %lo(kona_puffs)
    sw $s3, 0x1C($sp)
    ori $s3, $zero, 0x1
    sw $s2, 0x18($sp)
    addiu $s2, $zero, -0x1
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x14($sp)
    lui $at, %hi(kona_puff_number)
    sh $zero, %lo(kona_puff_number)($at)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
.L801B0BB8:
    lh $v0, 0x0($s0)
    nop
    bne $v0, $s3, .L801B0BE8
     nop
    jal DrawKonaPuff
     nop
    lh $v0, 0x0($s0)
    nop
    bne $v0, $s2, .L801B0BE8
     nop
    sh $zero, 0x2($s0)
    sh $zero, 0x0($s0)
.L801B0BE8:
    lui $v0, %hi(kona_puff_number)
    lhu $v0, %lo(kona_puff_number)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(kona_puff_number)
    sh $v0, %lo(kona_puff_number)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x96
    bne $v0, $zero, .L801B0BB8
     addiu $s0, $s0, 0x20
    lui $v1, %hi(kona_done)
    lh $v1, %lo(kona_done)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B0C2C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0C2C:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_kona 801B0C4C ClearKonaPuffs
# WHAT IT DOES: Frees all places for puffs and starts the task that draws them.
# HOW: Clears the state and the frame of each.
# Entry: nothing. Exit: nothing.
.section .text.ClearKonaPuffs, "ax", @progbits
.globl ClearKonaPuffs
ClearKonaPuffs:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $v1, %hi(kona_puffs)
    addiu $v1, $v1, %lo(kona_puffs)
    addu $a0, $zero, $zero
.L801B0C60:
    sh $zero, 0x2($v1)
    sh $zero, 0x0($v1)
    addiu $v0, $a0, 0x1
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x96
    bne $v0, $zero, .L801B0C60
     addiu $v1, $v1, 0x20
    lui $a0, %hi(RunKonaPuffs)
    addiu $a0, $a0, %lo(RunKonaPuffs)
    jal StartEffectTask
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_kona 801B0CA4 TakeKonaPuff
# WHAT IT DOES: Takes a free place for a puff.
# HOW: The first one that is free is marked as used. When there is none it plays a sound and gives back no number of its own: the caller gets
#      whatever the sound routine left behind.
# Entry: nothing. Exit: the puff's number.
.section .text.TakeKonaPuff, "ax", @progbits
.globl TakeKonaPuff
TakeKonaPuff:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $v1, %hi(kona_puffs)
    addiu $v1, $v1, %lo(kona_puffs)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
.L801B0CBC:
    lh $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L801B0CD8
     sll $v0, $a0, 16
    sh $a1, 0x0($v1)
    j .L801B0D04
     sra $v0, $v0, 16
.L801B0CD8:
    addiu $v0, $a0, 0x1
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x96
    bne $v0, $zero, .L801B0CBC
     addiu $v1, $v1, 0x20
    ori $a0, $zero, 0x6
    addiu $a1, $zero, -0x1
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B0D04:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_kona 801B0D14 StartKonaTargets
# WHAT IT DOES: Starts the attack with the powder.
# HOW: Starts the task for the packet buffers, sends the pictures to the texture memory, starts the powder for each target, 4 frames apart,
#      then the sound, the puffs and the tint of the screen.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartKonaTargets, "ax", @progbits
.globl StartKonaTargets
StartKonaTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(KonaPacketBufferTask)
    addiu $a0, $a0, %lo(KonaPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(kona_textures)
    addiu $a0, $a0, %lo(kona_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartKonaOnTarget)
    addiu $a3, $a3, %lo(StartKonaOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x11E
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    jal ClearKonaPuffs
     nop
    lui $a0, %hi(TintKonaScreen)
    addiu $a0, $a0, %lo(TintKonaScreen)
    jal StartEffectTask
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
