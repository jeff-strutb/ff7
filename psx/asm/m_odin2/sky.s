# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_odin2 801B2400 DrawOdinSwordSky
# WHAT IT DOES: Draws the clouds of the night sky for 160 frames.
# HOW: They get bright in ten frames. One picture is drawn three times side by side and goes to the left by 16 in every frame. For the last 25
#      frames it lies at another place.
# Entry: nothing; the running task counts the frames and has the place. Exit: the packet pointer moves on.
.section .text.DrawOdinSwordSky, "ax", @progbits
.globl DrawOdinSwordSky
DrawOdinSwordSky:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B2480
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    srl $v0, $v0, 5
    lui $at, %hi(D_801F1C62)
    sb $v0, %lo(D_801F1C62)($at)
    lui $at, %hi(D_801F1C61)
    sb $v0, %lo(D_801F1C61)($at)
    lui $at, %hi(D_801F1C60)
    sb $v0, %lo(D_801F1C60)($at)
    j .L801B24D8
     addiu $a0, $s2, 0x4
.L801B2480:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0x7D
    beq $v0, $zero, .L801B24A4
     lui $v0, 0x2E80
    ori $v0, $v0, 0x8080
    lui $at, %hi(D_801F1C60)
    sw $v0, %lo(D_801F1C60)($at)
    j .L801B24D8
     addiu $a0, $s2, 0x4
.L801B24A4:
    addiu $v1, $v1, -0x7D
    slti $v0, $v1, 0x19
    bne $v0, $zero, .L801B24BC
     addiu $v0, $zero, -0x1
    j .L801B25DC
     sh $v0, 0x0($s2)
.L801B24BC:
    bne $v1, $zero, .L801B24D8
     addiu $a0, $s2, 0x4
    addiu $v0, $zero, -0x1324
    sh $v0, 0x6($s2)
    addiu $v0, $zero, -0x1E0C
    sh $zero, 0x4($s2)
    sh $v0, 0x8($s2)
.L801B24D8:
    ori $a1, $zero, 0x2000
    jal PlaceOdinSwordBillboard
     addu $a2, $zero, $zero
    addu $s0, $v0, $zero
    lw $v0, 0x14($s0)
    lui $v1, %hi(odin_sword_cloud_scroll)
    lw $v1, %lo(odin_sword_cloud_scroll)($v1)
    addu $a0, $s0, $zero
    addu $v0, $v0, $v1
    jal SetTransMatrix
     sw $v0, 0x14($s0)
    lui $s1, %hi(odin_sword_cloud_request)
    addiu $s1, $s1, %lo(odin_sword_cloud_request)
    addu $a0, $s1, $zero
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x4068
    lw $v1, 0x14($s0)
    addu $a0, $s0, $zero
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    addiu $v1, $v1, -0x1000
    jal SetTransMatrix
     sw $v1, 0x14($s0)
    addu $a0, $s1, $zero
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x4068
    lw $v1, 0x14($s0)
    addu $a0, $s0, $zero
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    addiu $v1, $v1, 0x2000
    jal SetTransMatrix
     sw $v1, 0x14($a0)
    addu $a0, $s1, $zero
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x4068
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B25DC
     nop
    lhu $v0, 0x2($s2)
    lui $v1, %hi(odin_sword_cloud_scroll)
    lw $v1, %lo(odin_sword_cloud_scroll)($v1)
    addiu $v0, $v0, 0x1
    addiu $v1, $v1, -0x10
    sh $v0, 0x2($s2)
    lui $at, %hi(odin_sword_cloud_scroll)
    sw $v1, %lo(odin_sword_cloud_scroll)($at)
.L801B25DC:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_odin2 801B25F8 DrawOdinSwordMoon
# WHAT IT DOES: Draws the moon behind the clouds for 160 frames.
# HOW: For the last 25 frames it lies at another place, as the clouds do.
# Entry: nothing; the running task counts the frames and has the place. Exit: the packet pointer moves on.
.section .text.DrawOdinSwordMoon, "ax", @progbits
.globl DrawOdinSwordMoon
DrawOdinSwordMoon:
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
    nop
    slti $v0, $v1, 0x87
    bne $v0, $zero, .L801B2664
     addiu $a0, $s0, 0x4
    addiu $v1, $v1, -0x87
    slti $v0, $v1, 0x19
    bne $v0, $zero, .L801B2648
     addiu $v0, $zero, -0x1
    j .L801B26BC
     sh $v0, 0x0($s0)
.L801B2648:
    bne $v1, $zero, .L801B2664
     addiu $a0, $s0, 0x4
    addiu $v0, $zero, -0x1324
    sh $v0, 0x6($s0)
    addiu $v0, $zero, -0x1E0C
    sh $zero, 0x4($s0)
    sh $v0, 0x8($s0)
.L801B2664:
    ori $a1, $zero, 0x2000
    jal PlaceOdinSwordBillboard
     addu $a2, $zero, $zero
    lui $a0, %hi(odin_sword_moon_request)
    addiu $a0, $a0, %lo(odin_sword_moon_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x406C
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B26BC
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B26BC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_odin2 801B26D0 DrawOdinSwordRock
# WHAT IT DOES: Draws the rock the summon stands on for 60 frames.
# HOW: It does not move in the summon's space.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawOdinSwordRock, "ax", @progbits
.globl DrawOdinSwordRock
DrawOdinSwordRock:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(odin_sword_view_matrix)
    addiu $a0, $a0, %lo(odin_sword_view_matrix)
    lui $a1, %hi(odin_sword_rock_matrix)
    addiu $a1, $a1, %lo(odin_sword_rock_matrix)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a2, %hi(odin_sword_rock_work)
    lw $a2, %lo(odin_sword_rock_work)($a2)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    jal CompMatrix
     addu $s0, $v0, $v1
    lui $a0, %hi(odin_sword_rock_work)
    lw $a0, %lo(odin_sword_rock_work)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(odin_sword_rock_work)
    lw $a0, %lo(odin_sword_rock_work)($a0)
    jal SetTransMatrix
     nop
    lui $a0, %hi(odin_sword_rock_request)
    addiu $a0, $a0, %lo(odin_sword_rock_request)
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
    bne $v1, $zero, .L801B2794
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3C
    bne $v0, $zero, .L801B2794
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B2794:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_odin2 801B27A8 DrawOdinSwordMist
# WHAT IT DOES: Draws the mist at the rock for 60 frames.
# HOW: It is black for 35 frames, gets half bright in ten and stays so. One picture is drawn three times side by side behind all else and goes to
#      the right by 8 in every frame; after the width of one picture it begins again.
# Entry: nothing; the running task counts the frames and has the place. Exit: the packet pointer moves on.
.section .text.DrawOdinSwordMist, "ax", @progbits
.globl DrawOdinSwordMist
DrawOdinSwordMist:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x23
    beq $v0, $zero, .L801B27F8
     lui $v0, 0x2E00
    lui $at, %hi(D_801F1CB0)
    sw $v0, %lo(D_801F1CB0)($at)
    j .L801B286C
     addiu $a0, $s2, 0x4
.L801B27F8:
    addiu $v1, $v1, -0x23
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B2830
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 6
    j .L801B2840
     sra $v0, $v0, 12
.L801B2830:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L801B2860
     ori $v0, $zero, 0x40
.L801B2840:
    lui $at, %hi(D_801F1CB0)
    sb $v0, %lo(D_801F1CB0)($at)
    lui $at, %hi(D_801F1CB1)
    sb $v0, %lo(D_801F1CB1)($at)
    lui $at, %hi(D_801F1CB2)
    sb $v0, %lo(D_801F1CB2)($at)
    j .L801B286C
     addiu $a0, $s2, 0x4
.L801B2860:
    addiu $v0, $zero, -0x1
    j .L801B29AC
     sh $v0, 0x0($s2)
.L801B286C:
    addu $a1, $zero, $zero
    lui $s0, %hi(odin_sword_mist_matrix)
    addiu $s0, $s0, %lo(odin_sword_mist_matrix)
    jal PlaceOdinSwordMist
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(D_801F1CCC)
    lw $v0, %lo(D_801F1CCC)($v0)
    lui $v1, %hi(odin_sword_mist_scroll)
    lw $v1, %lo(odin_sword_mist_scroll)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_801F1CCC)
    sw $v0, %lo(D_801F1CCC)($at)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s1, %hi(odin_sword_mist_request)
    addiu $s1, $s1, %lo(odin_sword_mist_request)
    addu $a0, $s1, $zero
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x4084
    lui $v1, %hi(D_801F1CCC)
    lw $v1, %lo(D_801F1CCC)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    addiu $v1, $v1, 0x800
    lui $at, %hi(D_801F1CCC)
    sw $v1, %lo(D_801F1CCC)($at)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s1, $zero
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x4084
    lui $v1, %hi(D_801F1CCC)
    lw $v1, %lo(D_801F1CCC)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    addiu $v1, $v1, 0x800
    lui $at, %hi(D_801F1CCC)
    sw $v1, %lo(D_801F1CCC)($at)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s1, $zero
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x4084
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B29AC
     nop
    lhu $v0, 0x2($s2)
    lui $v1, %hi(odin_sword_mist_scroll)
    lw $v1, %lo(odin_sword_mist_scroll)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    addiu $v0, $v1, 0x8
    lui $at, %hi(odin_sword_mist_scroll)
    sw $v0, %lo(odin_sword_mist_scroll)($at)
    slti $v0, $v0, -0x400
    bne $v0, $zero, .L801B29AC
     addiu $v0, $v1, -0x7F8
    lui $at, %hi(odin_sword_mist_scroll)
    sw $v0, %lo(odin_sword_mist_scroll)($at)
.L801B29AC:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
