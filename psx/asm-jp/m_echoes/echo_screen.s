# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_echoes 801B0020 DrawEchoScreenSprite
# WHAT IT DOES: Draws one sprite of the Echo Screen.
# HOW: The place is moved on the screen's two axes after it has gone through the camera's matrix. The sprite ends with its last picture.
# Entry: nothing; the running task holds the place, the way off it in stepX and stepY, the size in stepZ and how much nearer it is in valueB.
# Exit: the packet pointer moves on.
.section .text.DrawEchoScreenSprite, "ax", @progbits
.globl DrawEchoScreenSprite
DrawEchoScreenSprite:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x10($s0)
    lh $a2, 0x12($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lh $v1, 0xC($s0)
    lw $a0, 0x14($v0)
    lw $a1, 0x18($v0)
    addu $v1, $v1, $a0
    sw $v1, 0x14($v0)
    lh $v1, 0xE($s0)
    addu $a0, $v0, $zero
    addu $v1, $v1, $a1
    jal SetTransMatrix
     sw $v1, 0x18($a0)
    lui $v1, %hi(D_801B6878)
    addiu $v1, $v1, %lo(D_801B6878)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(echo_screen_packets)
    lw $a3, %lo(echo_screen_packets)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(echo_screen_packets)
    sw $v0, %lo(echo_screen_packets)($at)
    bne $v1, $zero, .L801B00F4
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801B64B8)
    lbu $v1, %lo(D_801B64B8)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B00F4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B00F4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_echoes 801B0108 RunEchoScreen
# WHAT IT DOES: Runs the Echo Screen on one target.
# HOW: For 15 frames it starts 7 sprites a frame at random places round the target's middle; few of them are near the middle. Then it tells the
#      battle of the effect on the target and ends.
# Entry: nothing; the running task holds the target in its state, the place, and how far the sprites go. Exit: nothing.
.section .text.RunEchoScreen, "ax", @progbits
.globl RunEchoScreen
RunEchoScreen:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B029C
     addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xF
    beq $v0, $zero, .L801B0278
     addu $s2, $zero, $zero
    ori $s3, $zero, 0x1000
.L801B015C:
    lui $a0, %hi(DrawEchoScreenSprite)
    addiu $a0, $a0, %lo(DrawEchoScreenSprite)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042BE0
     nop
    andi $a0, $v0, 0x7FF
    slti $v0, $a0, 0x400
    beq $v0, $zero, .L801B01C4
     nop
    jal rsin
     nop
    j .L801B01D0
     addiu $v1, $v0, -0x1000
.L801B01C4:
    jal rsin
     nop
    subu $v1, $s3, $v0
.L801B01D0:
    lh $v0, 0xC($s1)
    nop
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042BE0
     sh $v0, 0xC($s0)
    andi $a0, $v0, 0x7FF
    slti $v0, $a0, 0x400
    beq $v0, $zero, .L801B020C
     nop
    jal rsin
     nop
    j .L801B0218
     addiu $v1, $v0, -0x1000
.L801B020C:
    jal rsin
     nop
    subu $v1, $s3, $v0
.L801B0218:
    lh $v0, 0xE($s1)
    nop
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042BE0
     sh $v0, 0xE($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0244
     addiu $s2, $s2, 0x1
    addiu $v0, $v1, 0xFFF
.L801B0244:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x2000
    sh $v0, 0x10($s0)
    lhu $v0, 0x12($s1)
    nop
    sh $v0, 0x12($s0)
    slti $v0, $s2, 0x7
    beq $v0, $zero, .L801B028C
     nop
    j .L801B015C
     nop
.L801B0278:
    lh $a0, 0x0($s1)
    jal ShowTargetHit
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B028C:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B029C:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_echoes 801B02BC StartEchoScreenOnTarget
# WHAT IT DOES: Starts the Echo Screen on one target.
# HOW: The sprites may go one and a half times the body's radius off the middle, and are drawn that radius nearer to the camera.
# Entry: target. Exit: one task more; the sound plays from the target's side.
.section .text.StartEchoScreenOnTarget, "ax", @progbits
.globl StartEchoScreenOnTarget
StartEchoScreenOnTarget:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(RunEchoScreen)
    addiu $a0, $a0, %lo(RunEchoScreen)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    jal StartEffectTask
     sw $s1, 0x14($sp)
    addu $a0, $s0, $zero
    sll $s1, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s1, $s1, $v0
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $a0
    sll $s0, $s0, 2
    addiu $s2, $s1, 0x4
    sh $a0, 0x0($s1)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s2, $zero
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $s0
    lh $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    srl $v0, $v0, 1
    sh $v0, 0xE($s1)
    sh $v0, 0xC($s1)
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    addu $a0, $s2, $zero
    subu $v0, $zero, $v0
    jal GetSoundPan
     sh $v0, 0x12($s1)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x134
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
