# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_gravira 801B0020 DrawDemi2Trail
# WHAT IT DOES: Draws one ball of the trail that Demi2 leaves on its way.
# HOW: A sprite of five pictures, one for each frame. Behind it the texture page is changed, so that later packets add their light again.
# Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
.section .text.DrawDemi2Trail, "ax", @progbits
.globl DrawDemi2Trail
DrawDemi2Trail:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0xD00
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x8
    lw $a0, 0x1C($v0)
    nop
    blez $a0, .L801B00B8
     ori $a1, $zero, 0x20
    sra $a0, $a0, 4
    sll $a0, $a0, 2
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal ChangeTexturePage
     addu $a0, $a0, $v0
    lui $v1, %hi(D_801D0F10)
    addiu $v1, $v1, %lo(D_801D0F10)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(demi_2_packet_pointer)
    lw $a3, %lo(demi_2_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $at, %hi(demi_2_packet_pointer)
    sw $v0, %lo(demi_2_packet_pointer)($at)
.L801B00B8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B00F4
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x5
    bne $v0, $zero, .L801B00F4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B00F4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_gravira 801B01E0 DrawDemi2Ball
# WHAT IT DOES: Draws the ball that closes over the target.
# HOW: It shrinks from three times its size to nothing in 40 frames and gets bright in the first 20.
# Entry: nothing; the running task has the place and how much nearer to the camera the ball is drawn. Exit: the packet pointer moves on.
.section .text.DrawDemi2Ball, "ax", @progbits
.globl DrawDemi2Ball
DrawDemi2Ball:
    addiu $sp, $sp, -0x18
    lui $a3, 0x6666
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a2, 0x2($s0)
    ori $a3, $a3, 0x6667
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $v0, $v0, 12
    subu $v0, $zero, $v0
    mult $v0, $a3
    addu $a0, $a2, $zero
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 4
    subu $v1, $v1, $v0
    slti $v0, $a0, 0x14
    beq $v0, $zero, .L801B0260
     addiu $a1, $v1, 0x3000
    sll $v1, $a0, 7
    mult $v1, $a3
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    j .L801B0270
     subu $v0, $v0, $v1
.L801B0260:
    addiu $a0, $a2, -0x14
    slti $v0, $a0, 0x14
    beq $v0, $zero, .L801B0290
     ori $v0, $zero, 0x80
.L801B0270:
    lui $at, %hi(D_801D0F1E)
    sb $v0, %lo(D_801D0F1E)($at)
    lui $at, %hi(D_801D0F1D)
    sb $v0, %lo(D_801D0F1D)($at)
    lui $at, %hi(D_801D0F1C)
    sb $v0, %lo(D_801D0F1C)($at)
    j .L801B029C
     addiu $a0, $s0, 0x8
.L801B0290:
    addiu $v0, $zero, -0x1
    j .L801B0328
     sh $v0, 0x0($s0)
.L801B029C:
    sll $a1, $a1, 16
    lh $a2, 0x18($s0)
    jal PlaceScaledBillboard
     sra $a1, $a1, 16
    lw $a0, 0x1C($v0)
    nop
    blez $a0, .L801B0304
     sra $a0, $a0, 4
    ori $a1, $zero, 0x20
    sll $a0, $a0, 2
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal ChangeTexturePage
     addu $a0, $a0, $v0
    lui $a0, %hi(demi_2_ball_request)
    addiu $a0, $a0, %lo(demi_2_ball_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(demi_2_packet_pointer)
    lw $a3, %lo(demi_2_packet_pointer)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $at, %hi(demi_2_packet_pointer)
    sw $v0, %lo(demi_2_packet_pointer)($at)
.L801B0304:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0328
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0328:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
