# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_beast 801B0054 StartBeastFlare
# WHAT IT DOES: The way into the program: starts Beast Flare.
# HOW: Hands everything on.
# Entry: the targets as bits, the attacker. Exit: 0, as the effect gives no data back.
.section .text.StartBeastFlare, "ax", @progbits
.globl StartBeastFlare
StartBeastFlare:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartBeastFlareTasks
     nop
    addu $v0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_beast 801B0408 DrawBeastFlareFlash
# WHAT IT DOES: Draws one flash.
# HOW: It waits its own number of frames first. The model faces the camera, and a table gives its size in each of its five frames. While the battle
#      is paused it is drawn but does not go on. Only the burst of flashes starts it, and nothing is known to reach that one.
# Entry: nothing; the running task is the flash. Exit: the packet pointer moves on.
.section .text.DrawBeastFlareFlash, "ax", @progbits
.globl DrawBeastFlareFlash
DrawBeastFlareFlash:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x1C($s0)
    lh $v1, 0x12($s0)
    addu $a0, $v0, $zero
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B0460
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B053C
     addiu $v0, $a0, 0x1
    j .L801B053C
     sh $v0, 0x1C($s0)
.L801B0460:
    lh $v0, 0x2($s0)
    lh $v1, 0x18($s0)
    sll $v0, $v0, 2
    lui $at, %hi(beast_flare_flash_sizes)
    addiu $at, $at, %lo(beast_flare_flash_sizes)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    mult $v1, $v0
    addiu $a0, $s0, 0x4
    mflo $a2
    sll $a1, $a2, 4
    sra $a1, $a1, 16
    sra $a2, $a2, 14
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(beast_flare_packet_pointer)
    lw $a3, %lo(beast_flare_packet_pointer)($a3)
    lui $v0, %hi(beast_flare_flash_model)
    addiu $v0, $v0, %lo(beast_flare_flash_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x88
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s0)
    lui $at, %hi(beast_flare_packet_pointer)
    sw $v0, %lo(beast_flare_packet_pointer)($at)
    slti $v1, $v1, 0x4
    bne $v1, $zero, .L801B0518
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0518:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B053C
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B053C:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_beast 801B0550 UpdateBeastFlareBall
# WHAT IT DOES: Draws one ball and moves it.
# HOW: It waits its own number of frames first. It is drawn twice, the second time at two thirds of its size and turned the other way at half the
#      speed; both share the ball's own tilt. In 6 frames it flies from the attacker to its place, slower in every frame. Then it goes up and down
#      on a wave. From frame 20 on it bursts: it grows, less in every frame, and its colour goes to a pale red and then to black. The first ball that
#      bursts plays the sound. It ends after frame 42. While the battle is paused it is drawn but does not move.
# Entry: nothing; the running task is the ball. Exit: the packet pointer moves on.
.section .text.UpdateBeastFlareBall, "ax", @progbits
.globl UpdateBeastFlareBall
UpdateBeastFlareBall:
    addiu $sp, $sp, -0xA8
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0xA0($sp)
    sw $s3, 0x9C($sp)
    sw $s2, 0x98($sp)
    sw $s1, 0x94($sp)
    sw $s0, 0x90($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $v0, 0x1C($s3)
    lh $v1, 0x12($s3)
    addu $a0, $v0, $zero
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B05B4
     addiu $s1, $sp, 0x18
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0AA8
     addiu $v0, $a0, 0x1
    j .L801B0AA8
     sh $v0, 0x1C($s3)
.L801B05B4:
    addiu $a0, $sp, 0x10
    sh $zero, 0x10($sp)
    lhu $v0, 0x14($s3)
    addu $a1, $s1, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s3)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s3)
    addiu $a0, $sp, 0x10
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s3)
    addiu $s2, $sp, 0x58
    sh $zero, 0x10($sp)
    sw $v0, 0x34($sp)
    lhu $v0, 0x14($s3)
    addu $a1, $s2, $zero
    sh $zero, 0x14($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    subu $v0, $zero, $v0
    addiu $v0, $v0, -0x400
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s3)
    nop
    sw $v0, 0x6C($sp)
    lh $v0, 0x6($s3)
    nop
    sw $v0, 0x70($sp)
    lh $v0, 0x8($s3)
    nop
    sw $v0, 0x74($sp)
    lh $v0, 0x1E($s3)
    nop
    sll $v0, $v0, 3
    lui $at, %hi(beast_flare_tilts)
    addiu $at, $at, %lo(beast_flare_tilts)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addiu $a0, $sp, 0x10
    sh $zero, 0x12($sp)
    sh $v0, 0x10($sp)
    lh $v0, 0x1E($s3)
    addiu $s0, $sp, 0x38
    sll $v0, $v0, 3
    lui $at, %hi(D_801DB4D0)
    addiu $at, $at, %lo(D_801DB4D0)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addu $a1, $s0, $zero
    jal RotMatrix
     sh $v0, 0x14($sp)
    addu $a0, $s0, $zero
    jal MulMatrix2
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal MulMatrix2
     addu $a1, $s2, $zero
    addu $a0, $s1, $zero
    addiu $s0, $sp, 0x78
    lh $v0, 0x18($s3)
    addu $a1, $s0, $zero
    sw $v0, 0x80($sp)
    sw $v0, 0x7C($sp)
    jal ScaleMatrix
     sw $v0, 0x78($sp)
    lui $a0, 0x5555
    lhu $v1, 0x18($s3)
    ori $a0, $a0, 0x5556
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $a0
    addu $a1, $s0, $zero
    addu $a0, $s2, $zero
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 15
    sw $v0, 0x80($sp)
    sw $v0, 0x7C($sp)
    jal ScaleMatrix
     sw $v0, 0x78($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s1, $zero
    jal CompMatrix
     addu $a2, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $s1, %hi(D_1F8000E1)
    lui $v0, %hi(beast_flare_ball_model)
    addiu $v0, $v0, %lo(beast_flare_ball_model)
    sw $v0, %lo(D_1F800000)($s1)
    ori $v0, $zero, 0xC
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $v1, %hi(beast_flare_packet_pointer)
    lw $v1, %lo(beast_flare_packet_pointer)($v1)
    addiu $v0, $v0, 0x70
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F80000C)
    sw $v1, %lo(D_1F80000C)($at)
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x14
    bne $v0, $zero, .L801B081C
     ori $v0, $zero, 0x80
    lui $at, %hi(D_1F8000DE)
    sb $v0, %lo(D_1F8000DE)($at)
    lui $at, %hi(D_1F8000DD)
    sb $v0, %lo(D_1F8000DD)($at)
    lui $at, %hi(D_1F8000DC)
    sb $v0, %lo(D_1F8000DC)($at)
    ori $v0, $zero, 0xC0
    lui $at, %hi(D_1F8000E0)
    sb $v0, %lo(D_1F8000E0)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(D_1F8000E2)
    sb $v0, %lo(D_1F8000E2)($at)
    lui $at, %hi(D_1F8000E1)
    sb $v0, %lo(D_1F8000E1)($at)
    lh $v0, 0x2($s3)
    nop
    addiu $v0, $v0, -0x14
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(D_1F8000CC)
    sw $v0, %lo(D_1F8000CC)($at)
    lh $v1, 0x2($s3)
    nop
    slti $v0, $v1, 0x1A
    bne $v0, $zero, .L801B080C
     addiu $v0, $v1, -0x1A
    sll $v0, $v0, 8
    lui $at, %hi(D_1F8000D0)
    sw $v0, %lo(D_1F8000D0)($at)
    j .L801B0844
     nop
.L801B080C:
    lui $at, %hi(D_1F8000D0)
    sw $zero, %lo(D_1F8000D0)($at)
    j .L801B0844
     nop
.L801B081C:
    lui $at, %hi(D_1F8000DE)
    sb $v0, %lo(D_1F8000DE)($at)
    lui $at, %hi(D_1F8000DD)
    sb $v0, %lo(D_1F8000DD)($at)
    lui $at, %hi(D_1F8000DC)
    sb $v0, %lo(D_1F8000DC)($at)
    lui $at, %hi(D_1F8000D0)
    sw $zero, %lo(D_1F8000D0)($at)
    lui $at, %hi(D_1F8000CC)
    sw $zero, %lo(D_1F8000CC)($at)
.L801B0844:
    jal DrawBeastFlareModel
     addu $a0, $s1, $zero
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addiu $s0, $sp, 0x58
    addu $a1, $s0, $zero
    lui $at, %hi(beast_flare_packet_pointer)
    sw $v0, %lo(beast_flare_packet_pointer)($at)
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x14
    bne $v0, $zero, .L801B08B0
     ori $v0, $zero, 0x60
    sb $v0, %lo(D_1F8000DE)($s1)
    sb $v0, %lo(D_1F8000DD)($s1)
    sb $v0, %lo(D_1F8000DC)($s1)
    ori $v0, $zero, 0x50
    sb $v0, %lo(D_1F8000E0)($s1)
    ori $v0, $zero, 0x28
    sb $v0, %lo(D_1F8000E2)($s1)
    sb $v0, %lo(D_1F8000E1)($s1)
.L801B08B0:
    jal DrawBeastFlareModel
     addu $a0, $s1, $zero
    lh $v1, 0x2($s3)
    lui $at, %hi(beast_flare_packet_pointer)
    sw $v0, %lo(beast_flare_packet_pointer)($at)
    slti $v1, $v1, 0x2A
    bne $v1, $zero, .L801B08D4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B08D4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0AA8
     nop
    lhu $v0, 0x14($s3)
    lhu $v1, 0x16($s3)
    lh $a0, 0x2($s3)
    addu $v0, $v0, $v1
    sh $v0, 0x14($s3)
    slti $v0, $a0, 0x6
    beq $v0, $zero, .L801B0964
     slti $v0, $a0, 0x14
    lhu $v0, 0x4($s3)
    lhu $a0, 0xC($s3)
    lhu $v1, 0x6($s3)
    lhu $a1, 0xE($s3)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s3)
    lhu $v0, 0x8($s3)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s3)
    lhu $v1, 0x10($s3)
    lhu $a0, 0xC($s3)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s3)
    sll $v0, $a0, 16
    sra $v0, $v0, 18
    lhu $v1, 0x10($s3)
    subu $a0, $a0, $v0
    sh $a0, 0xC($s3)
    sll $v0, $v1, 16
    sra $v0, $v0, 18
    subu $v1, $v1, $v0
    j .L801B0A48
     sh $v1, 0x10($s3)
.L801B0964:
    beq $v0, $zero, .L801B09E4
     lui $v1, 0x6666
    lh $a0, 0xA($s3)
    jal rsin
     nop
    jal func_80042BE0
     addu $s0, $v0, $zero
    lui $v1, 0x2E8B
    ori $v1, $v1, 0xA2E9
    mult $v0, $v1
    sll $v1, $s0, 2
    addu $v1, $v1, $s0
    sll $v1, $v1, 4
    sra $v1, $v1, 12
    lhu $a0, 0x6($s3)
    lhu $a1, 0xA($s3)
    addu $a0, $a0, $v1
    addiu $a1, $a1, 0x96
    sra $v1, $v0, 31
    sh $a0, 0x6($s3)
    mfhi $a0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    j .L801B0A48
     sh $a1, 0xA($s3)
.L801B09E4:
    lhu $a1, 0x1A($s3)
    ori $v1, $v1, 0x6667
    sll $a2, $a1, 16
    sra $v0, $a2, 16
    mult $v0, $v1
    lhu $a0, 0x18($s3)
    lhu $a3, 0x1A($s3)
    nop
    addu $a0, $a0, $a3
    lhu $v1, 0x16($s3)
    sra $a2, $a2, 31
    sh $a0, 0x18($s3)
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    subu $v1, $v1, $v0
    sh $v1, 0x16($s3)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $a2
    subu $a1, $a1, $v0
    sh $a1, 0x1A($s3)
    sll $a1, $a1, 16
    bgez $a1, .L801B0A48
     nop
    sh $zero, 0x1A($s3)
.L801B0A48:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x14
    bne $v1, $v0, .L801B0A98
     nop
    lui $v0, %hi(beast_flare_burst_heard)
    lw $v0, %lo(beast_flare_burst_heard)($v0)
    nop
    bne $v0, $zero, .L801B0A98
     nop
    lui $a0, %hi(beast_flare_targets)
    lw $a0, %lo(beast_flare_targets)($a0)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x175
    ori $v0, $zero, 0x1
    lui $at, %hi(beast_flare_burst_heard)
    sw $v0, %lo(beast_flare_burst_heard)($at)
.L801B0A98:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B0AA8:
    lw $ra, 0xA0($sp)
    lw $s3, 0x9C($sp)
    lw $s2, 0x98($sp)
    lw $s1, 0x94($sp)
    lw $s0, 0x90($sp)
    addiu $sp, $sp, 0xA8
    jr $ra
     nop

# @routine m_beast 801B0AC8 RunBeastFlareFlashes
# WHAT IT DOES: Starts five or six flashes at random places around its own. Nothing is known to reach it.
# HOW: Frame 0 starts them all; each waits a little longer than the one before. They spread further and are larger when the task is larger. The task
#      ends after frame 16. Nothing happens while the battle is paused.
# Entry: nothing; the running task holds the place and the size. Exit: nothing.
.section .text.RunBeastFlareFlashes, "ax", @progbits
.globl RunBeastFlareFlashes
RunBeastFlareFlashes:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x38
    sw $ra, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    bne $v0, $zero, .L801B0D30
     sw $s0, 0x18($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lh $v0, 0x2($s4)
    nop
    bne $v0, $zero, .L801B0D14
     slti $v0, $v0, 0x10
    jal func_80042BE0
     nop
    lh $a0, 0x18($s4)
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $s5, $v0, 0x5
    addiu $s3, $a0, 0xE0
    slti $v0, $s3, 0x4F3
    bne $v0, $zero, .L801B0B58
     sll $v1, $a0, 12
    ori $s3, $zero, 0x4F2
.L801B0B58:
    lui $v0, 0x64D3
    ori $v0, $v0, 0x19FF
    mult $v1, $v0
    addu $s2, $zero, $zero
    sll $s1, $s3, 1
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 9
    blez $s5, .L801B0D08
     subu $s6, $v0, $v1
.L801B0B80:
    lui $a0, %hi(DrawBeastFlareFlash)
    addiu $a0, $a0, %lo(DrawBeastFlareFlash)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s4)
    lwr $v0, 0x4($s4)
    lwl $v1, 0xB($s4)
    lwr $v1, 0x8($s4)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042BE0
     nop
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B0BD8
     nop
    break 7
.L801B0BD8:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B0BF0
     lui $at, 0x8000
    bne $v0, $at, .L801B0BF0
     nop
    break 6
.L801B0BF0:
    mfhi $v1
    lhu $v0, 0x4($s0)
    subu $v1, $v1, $s3
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x4($s0)
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B0C18
     nop
    break 7
.L801B0C18:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B0C30
     lui $at, 0x8000
    bne $v0, $at, .L801B0C30
     nop
    break 6
.L801B0C30:
    mfhi $v1
    lhu $v0, 0x6($s0)
    subu $v1, $v1, $s3
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x6($s0)
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B0C58
     nop
    break 7
.L801B0C58:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B0C70
     lui $at, 0x8000
    bne $v0, $at, .L801B0C70
     nop
    break 6
.L801B0C70:
    mfhi $v1
    lhu $v0, 0x8($s0)
    subu $v1, $v1, $s3
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x8($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0C9C
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B0C9C:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    sll $v1, $s2, 1
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x12($s0)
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
    addiu $v0, $v0, 0xE00
    mult $s6, $v0
    addiu $s2, $s2, 0x1
    sh $zero, 0x1C($s0)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x18($s0)
    slt $v0, $s2, $s5
    bne $v0, $zero, .L801B0B80
     nop
.L801B0D08:
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x10
.L801B0D14:
    bne $v0, $zero, .L801B0D20
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B0D20:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B0D30:
    lw $ra, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_beast 801B0D5C RunBeastFlare
# WHAT IT DOES: Runs Beast Flare frame by frame.
# HOW: Frame 25 lets four balls fly off from the attacker, each to a random place of its own part of the circle around the targets, and plays the
#      sound. The stage goes to black from frame 8 to 16 and comes back from frame 66 on. Frame 62 tells the battle of the hits, frame 74 ends the
#      task. Nothing happens while the battle is paused.
# Entry: nothing; the running task holds the middle of the circle, how wide it is and how far the heights differ. Exit: nothing.
.section .text.RunBeastFlare, "ax", @progbits
.globl RunBeastFlare
RunBeastFlare:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x78
    sw $ra, 0x70($sp)
    sw $s7, 0x6C($sp)
    sw $s6, 0x68($sp)
    sw $s5, 0x64($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    bne $v0, $zero, .L801B12F0
     sw $s0, 0x50($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x19
    bne $v1, $v0, .L801B120C
     slti $v0, $v1, 0x8
    lui $a0, %hi(beast_flare_attacker)
    lw $a0, %lo(beast_flare_attacker)($a0)
    lui $s0, %hi(beast_flare_attacker_place)
    addiu $s0, $s0, %lo(beast_flare_attacker_place)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D15)
    addiu $at, $at, %lo(D_80151D15)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s0, $zero
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B0E14
     addu $s2, $zero, $zero
    addiu $v0, $v1, 0xFFF
.L801B0E14:
    sra $s4, $v0, 12
    sll $v0, $s4, 12
    subu $s4, $v1, $v0
    addu $s7, $s0, $zero
    lui $s6, 0x2AAA
    ori $s6, $s6, 0xAAAB
    lui $s5, 0x6666
    ori $s5, $s5, 0x6667
    sh $zero, 0x14($sp)
    sh $zero, 0x10($sp)
.L801B0E3C:
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B0E54
     addiu $a0, $s4, 0x200
    addiu $v0, $v1, 0x1FF
.L801B0E54:
    sra $v0, $v0, 9
    sll $v0, $v0, 9
    subu $v0, $v1, $v0
    addu $s4, $a0, $v0
    addiu $a0, $sp, 0x10
    addiu $s0, $sp, 0x20
    addu $a1, $s0, $zero
    jal RotMatrix
     sh $s4, 0x12($sp)
    addu $a0, $s0, $zero
    lui $a1, %hi(beast_flare_forward)
    addiu $a1, $a1, %lo(beast_flare_forward)
    jal ApplyMatrixLV
     addiu $a2, $sp, 0x40
    jal func_80042BE0
     nop
    lhu $a0, 0x18($s3)
    nop
    sll $a0, $a0, 16
    sra $v1, $a0, 17
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0EB4
     nop
    break 7
.L801B0EB4:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0ECC
     lui $at, 0x8000
    bne $v0, $at, .L801B0ECC
     nop
    break 6
.L801B0ECC:
    mfhi $v1
    sra $a0, $a0, 16
    lw $v0, 0x40($sp)
    addu $s0, $a0, $v1
    mult $s0, $v0
    lhu $v1, 0x4($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042BE0
     sh $v1, 0x18($sp)
    lhu $a1, 0x1A($s3)
    nop
    sll $a1, $a1, 16
    sra $v1, $a1, 16
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0F18
     nop
    break 7
.L801B0F18:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0F30
     lui $at, 0x8000
    bne $v0, $at, .L801B0F30
     nop
    break 6
.L801B0F30:
    mfhi $v1
    lw $v0, 0x48($sp)
    nop
    mult $s0, $v0
    lui $a0, %hi(UpdateBeastFlareBall)
    addiu $a0, $a0, %lo(UpdateBeastFlareBall)
    lhu $v0, 0x6($s3)
    sra $a1, $a1, 17
    addu $v0, $v0, $v1
    subu $v0, $v0, $a1
    sh $v0, 0x1A($sp)
    lhu $v1, 0x8($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal StartEffectTask
     sh $v1, 0x1C($sp)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    lwl $v0, 0x3($s7)
    lwr $v0, 0x0($s7)
    lwl $v1, 0x7($s7)
    lwr $v1, 0x4($s7)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    jal func_80042BE0
     nop
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    sll $v0, $v0, 11
    sh $v0, 0xA($s1)
    lh $v1, 0x18($sp)
    lh $v0, 0x0($s7)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s6
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    sh $v0, 0xC($s1)
    lh $v1, 0x1A($sp)
    lh $v0, 0x2($s7)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s6
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0xE($s1)
    lh $v1, 0x1C($sp)
    lh $v0, 0x4($s7)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s6
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    jal func_80042BE0
     sh $v0, 0x10($s1)
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    subu $v0, $v0, $a0
    addu $v0, $v0, $s2
    jal func_80042BE0
     sh $v0, 0x12($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B108C
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B108C:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042BE0
     sh $v0, 0x14($s1)
    mult $v0, $s5
    ori $v1, $zero, 0x1A00
    sh $v1, 0x18($s1)
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x100
    jal func_80042BE0
     sh $v0, 0x16($s1)
    mult $v0, $s5
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    lh $v1, 0x18($s1)
    addiu $s0, $v0, 0xD00
    mult $v1, $s0
    mflo $v1
    sra $v0, $v1, 12
    mult $v0, $s5
    sh $zero, 0x1C($s1)
    lui $v0, %hi(beast_flare_ball_count)
    lhu $v0, %lo(beast_flare_ball_count)($v0)
    sra $v1, $v1, 31
    sh $v0, 0x1E($s1)
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0x18($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    jal func_80042BE0
     sh $v1, 0x1A($s1)
    addu $v1, $v0, $zero
    lui $v0, %hi(beast_flare_ball_count)
    lw $v0, %lo(beast_flare_ball_count)($v0)
    addu $a0, $v1, $zero
    bgez $v1, .L801B116C
     sll $a1, $v0, 3
    addiu $a0, $v1, 0xFFF
.L801B116C:
    sra $v0, $a0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    lui $at, %hi(beast_flare_tilts)
    addiu $at, $at, %lo(beast_flare_tilts)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    lui $a0, %hi(beast_flare_ball_count)
    lw $a0, %lo(beast_flare_ball_count)($a0)
    bgez $v1, .L801B11A8
     sll $a1, $a0, 3
    addiu $v0, $v1, 0xFFF
.L801B11A8:
    addiu $s2, $s2, 0x1
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    lui $at, %hi(D_801DB4D0)
    addiu $at, $at, %lo(D_801DB4D0)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    addiu $v0, $a0, 0x1
    lui $at, %hi(beast_flare_ball_count)
    sw $v0, %lo(beast_flare_ball_count)($at)
    slti $v0, $s2, 0x4
    bne $v0, $zero, .L801B0E3C
     nop
    lui $a0, %hi(beast_flare_attacker_place)
    addiu $a0, $a0, %lo(beast_flare_attacker_place)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x14D
    lh $v1, 0x2($s3)
    nop
    slti $v0, $v1, 0x8
.L801B120C:
    beq $v0, $zero, .L801B1234
     addu $s0, $zero, $zero
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    j .L801B1274
     nop
.L801B1234:
    slti $v0, $v1, 0x10
    beq $v0, $zero, .L801B1254
     slti $v0, $v1, 0x42
    addiu $v1, $v1, -0x8
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    j .L801B1274
     sll $s0, $v0, 7
.L801B1254:
    bne $v0, $zero, .L801B1274
     ori $s0, $zero, 0xC00
    addiu $v0, $v1, -0x42
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 7
    ori $v0, $zero, 0xC00
    subu $s0, $v0, $v1
.L801B1274:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x3E
    bne $v1, $v0, .L801B12BC
     nop
    addu $s2, $zero, $zero
    ori $s1, $zero, 0x1
.L801B128C:
    lui $v1, %hi(beast_flare_targets)
    lw $v1, %lo(beast_flare_targets)($v1)
    sllv $v0, $s1, $s2
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B12AC
     nop
    jal ShowTargetHit
     addu $a0, $s2, $zero
.L801B12AC:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0xA
    bne $v0, $zero, .L801B128C
     nop
.L801B12BC:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x4A
    bne $v0, $zero, .L801B12D8
     addiu $v0, $zero, -0x1
    addu $s0, $zero, $zero
    sh $v0, 0x0($s3)
.L801B12D8:
    lui $at, %hi(stage_fade_level)
    sh $s0, %lo(stage_fade_level)($at)
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B12F0:
    lw $ra, 0x70($sp)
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

# @routine m_beast 801B1320 SetUpBeastFlare
# WHAT IT DOES: Prepares Beast Flare.
# HOW: A task that lives for one frame. It takes the attacker's middle and starts the timetable in the middle of the targets, 896 above the ground.
# Entry: nothing. Exit: the attacker's place in the effect's global.
.section .text.SetUpBeastFlare, "ax", @progbits
.globl SetUpBeastFlare
SetUpBeastFlare:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(beast_flare_attacker)
    lw $a0, %lo(beast_flare_attacker)($a0)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    lui $a2, %hi(beast_flare_attacker_place)
    addiu $a2, $a2, %lo(beast_flare_attacker_place)
    jal GetActorBonePosition
     nop
    lui $a0, %hi(RunBeastFlare)
    addiu $a0, $a0, %lo(RunBeastFlare)
    jal StartEffectTask
     nop
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $s0, $v0, 5
    addu $s0, $s0, $v1
    lui $a0, %hi(beast_flare_targets)
    lw $a0, %lo(beast_flare_targets)($a0)
    jal GetTargetsCentre
     addiu $a1, $s0, 0x4
    addiu $v0, $zero, -0x380
    sh $v0, 0x6($s0)
    ori $v0, $zero, 0x700
    sh $v0, 0x18($s0)
    ori $v0, $zero, 0x1C0
    sh $v0, 0x1A($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_beast 801B13EC StartBeastFlareTasks
# WHAT IT DOES: Starts the tasks of Beast Flare.
# HOW: Starts the task for the drawing memory, loads the textures and starts the task that prepares the effect.
# Entry: the targets as bits, the attacker. Exit: both in the effect's globals; no ball has been started and no burst heard.
.section .text.StartBeastFlareTasks, "ax", @progbits
.globl StartBeastFlareTasks
StartBeastFlareTasks:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(BeastFlarePacketBufferTask)
    addiu $a0, $a0, %lo(BeastFlarePacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(beast_flare_textures)
    addiu $a0, $a0, %lo(beast_flare_textures)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(beast_flare_packet_task)
    sw $v0, %lo(beast_flare_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(SetUpBeastFlare)
    addiu $a0, $a0, %lo(SetUpBeastFlare)
    jal StartEffectTask
     nop
    lui $at, %hi(beast_flare_targets)
    sw $s0, %lo(beast_flare_targets)($at)
    lui $at, %hi(beast_flare_attacker)
    sw $s1, %lo(beast_flare_attacker)($at)
    lui $at, %hi(beast_flare_ball_count)
    sw $zero, %lo(beast_flare_ball_count)($at)
    lui $at, %hi(beast_flare_burst_heard)
    sw $zero, %lo(beast_flare_burst_heard)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
