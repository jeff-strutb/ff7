# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_magma 801B0118 RunMagmaFountain
# WHAT IT DOES: Draws and moves the drops of the fountain and starts new ones.
# HOW: In the first 60 frames new drops start, thirteen in the first one and then fewer. Each begins at a random place within a circle round the
#      attacker's part and gets a random step to the side; its step up gets weaker with time and swings a little, and later drops are smaller. A drop
#      falls faster in every frame. When it stops rising it begins to fade, and is gone 16 frames later. After the last one the task ends. While the
#      battle is paused the drops are drawn but do not move.
# Entry: nothing; the running task holds the frame. Exit: the packet pointer moves on.
.section .text.RunMagmaFountain, "ax", @progbits
.globl RunMagmaFountain
RunMagmaFountain:
    addiu $sp, $sp, -0x38
    sw $s3, 0x24($sp)
    addu $s3, $zero, $zero
    sw $s0, 0x18($sp)
    lui $s0, %hi(D_801B0D84)
    addiu $s0, $s0, %lo(D_801B0D84)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    sll $v1, $s3, 16
.L801B0164:
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a1, $v0, 3
    lui $at, %hi(magma_drops)
    addiu $at, $at, %lo(magma_drops)
    addu $at, $at, $a1
    lh $v1, 0x0($at)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B0208
     addiu $v0, $s3, 0x1
    lui $a0, %hi(D_801C8DA4)
    addiu $a0, $a0, %lo(D_801C8DA4)
    addu $a0, $a1, $a0
    lui $at, %hi(D_801C8D9E)
    addiu $at, $at, %lo(D_801C8D9E)
    addu $at, $at, $a1
    lh $v1, 0x0($at)
    addiu $v0, $zero, -0x80
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    sb $v0, 0x2($s0)
    sb $v0, 0x1($s0)
    sb $v0, 0x0($s0)
    lui $at, %hi(D_801C8DA0)
    addiu $at, $at, %lo(D_801C8DA0)
    addu $at, $at, $a1
    lh $a1, 0x0($at)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    addiu $a0, $s0, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(magma_packet_pointer)
    lw $a3, %lo(magma_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(magma_packet_pointer)
    sw $v0, %lo(magma_packet_pointer)($at)
    addiu $v0, $s3, 0x1
.L801B0208:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x12C
    bne $v0, $zero, .L801B0164
     sll $v1, $s3, 16
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    andi $a1, $v0, 0xFF
    bne $a1, $zero, .L801B0594
     nop
    lh $a0, 0x2($s4)
    nop
    slti $v0, $a0, 0x3C
    beq $v0, $zero, .L801B0494
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    ori $v1, $zero, 0x3C
    subu $v1, $v1, $a0
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1
    slt $v0, $a1, $v0
    beq $v0, $zero, .L801B0494
     addu $s3, $zero, $zero
    lui $s5, 0x51EB
    ori $s5, $s5, 0x851F
    lui $s6, %hi(magma_fountain_place)
    addiu $s6, $s6, %lo(magma_fountain_place)
.L801B028C:
    jal TakeMagmaDrop
     nop
    addu $s2, $v0, $zero
    beq $s2, $zero, .L801B0450
     lui $v1, 0x6666
    jal func_80042DA8
     nop
    bgez $v0, .L801B02B4
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B02B4:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    jal func_80042DA8
     subu $s0, $v0, $s0
    addu $s1, $v0, $zero
    mult $s1, $s5
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    sra $v0, $s1, 31
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    jal rcos
     subu $s1, $s1, $v0
    sll $s1, $s1, 16
    sra $s1, $s1, 16
    mult $v0, $s1
    addu $a0, $s0, $zero
    lhu $v1, 0x0($s6)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rsin
     sh $v1, 0x8($s2)
    mult $v0, $s1
    lhu $v1, 0x4($s6)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0xC($s2)
    lhu $v0, 0x2($s6)
    jal func_80042DA8
     sh $v0, 0xA($s2)
    bgez $v0, .L801B035C
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B035C:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    jal func_80042DA8
     subu $s0, $v0, $s0
    addu $s1, $v0, $zero
    mult $s1, $s5
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    sra $v0, $s1, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    jal rcos
     subu $s1, $s1, $v0
    sll $s1, $s1, 16
    sra $s1, $s1, 16
    mult $v0, $s1
    addu $a0, $s0, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal rsin
     sh $v0, 0x10($s2)
    mult $v0, $s1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x14($s2)
    lh $a0, 0x2($s4)
    jal rsin
     sll $a0, $a0, 10
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lh $v0, 0x2($s4)
    sra $v1, $v1, 12
    sll $v0, $v0, 1
    addiu $v0, $v0, -0x15E
    addu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0x12($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0424
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B0424:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    sll $v0, $v0, 9
    lh $a0, 0x2($s4)
    addiu $v0, $v0, 0xC00
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    sh $v0, 0x4($s2)
    lui $v1, 0x6666
.L801B0450:
    ori $v1, $v1, 0x6667
    lh $v0, 0x2($s4)
    ori $a0, $zero, 0x3C
    subu $a0, $a0, $v0
    mult $a0, $v1
    addiu $v1, $s3, 0x1
    addu $s3, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sra $a0, $a0, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x1
    slt $v1, $v1, $v0
    bne $v1, $zero, .L801B028C
     nop
.L801B0494:
    addu $s3, $zero, $zero
    addu $a3, $zero, $zero
    lui $s2, %hi(magma_drops)
    addiu $s2, $s2, %lo(magma_drops)
    ori $t0, $zero, 0x1
    addiu $a2, $s2, 0x2
.L801B04AC:
    lh $v0, 0x0($s2)
    nop
    bne $v0, $t0, .L801B0544
     nop
    lhu $v0, 0x6($a2)
    lhu $v1, 0xE($a2)
    lhu $a0, 0x10($a2)
    lhu $a1, 0x12($a2)
    addu $v0, $v0, $v1
    sh $v0, 0x6($a2)
    lhu $v0, 0x8($a2)
    lhu $v1, 0xA($a2)
    addu $v0, $v0, $a0
    lhu $a0, 0x10($a2)
    sh $v0, 0x8($a2)
    lh $v0, 0x0($a2)
    addu $v1, $v1, $a1
    sh $v1, 0xA($a2)
    addiu $a1, $a0, 0x14
    addu $v1, $v0, $zero
    bne $v0, $zero, .L801B0520
     sh $a1, 0x10($a2)
    sll $v0, $a0, 16
    bgez $v0, .L801B0540
     sll $v0, $a1, 16
    bltz $v0, .L801B0540
     nop
    j .L801B0540
     sh $t0, 0x0($a2)
.L801B0520:
    addiu $v0, $v1, 0x1
    sh $v0, 0x0($a2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x10
    bne $v0, $v1, .L801B0540
     nop
    sh $zero, 0x0($s2)
.L801B0540:
    addiu $a3, $a3, 0x1
.L801B0544:
    addiu $a2, $a2, 0x18
    addiu $v0, $s3, 0x1
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x12C
    bne $v0, $zero, .L801B04AC
     addiu $s2, $s2, 0x18
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3D
    bne $v0, $zero, .L801B0594
     sll $v0, $a3, 16
    bne $v0, $zero, .L801B0594
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B0594:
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

# @routine m_magma 801B05C0 RunMagma
# WHAT IT DOES: Runs the attack against one target.
# HOW: The screen gets redder in the first 16 frames and goes back from frame 65 on; the red is drawn while the battle is paused too. The first frame
#      starts the fountain, frame 60 shows the hit, and the task ends at 80. Every frame moves the point the camera looks at up or down by 32.
# Entry: nothing; the running task holds the target in valueD. Exit: the battle's packet pointer moves on.
.section .text.RunMagma, "ax", @progbits
.globl RunMagma
RunMagma:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $a1, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(magma_screen_red)
    lh $a0, %lo(magma_screen_red)($a0)
    addu $a2, $zero, $zero
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    jal AddScreenColour
     addu $s0, $v0, $v1
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0708
     nop
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B063C
     slti $v0, $v0, 0x10
    lui $a0, %hi(RunMagmaFountain)
    addiu $a0, $a0, %lo(RunMagmaFountain)
    jal StartEffectTask
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x10
.L801B063C:
    beq $v0, $zero, .L801B065C
     nop
    lui $v0, %hi(magma_screen_red)
    lhu $v0, %lo(magma_screen_red)($v0)
    nop
    addiu $v0, $v0, 0x4
    lui $at, %hi(magma_screen_red)
    sh $v0, %lo(magma_screen_red)($at)
.L801B065C:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x41
    bne $v0, $zero, .L801B0688
     nop
    lui $v0, %hi(magma_screen_red)
    lhu $v0, %lo(magma_screen_red)($v0)
    nop
    addiu $v0, $v0, -0x4
    lui $at, %hi(magma_screen_red)
    sh $v0, %lo(magma_screen_red)($at)
.L801B0688:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x3C
    bne $v1, $v0, .L801B06A4
     nop
    lh $a0, 0x18($s0)
    jal ShowTargetHit
     nop
.L801B06A4:
    lui $a1, %hi(D_801031EA)
    addiu $a1, $a1, %lo(D_801031EA)
    lhu $a0, 0x0($a1)
    lhu $v0, 0x2($s0)
    addiu $a0, $a0, 0x20
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    sll $v1, $v1, 16
    sra $v1, $v1, 10
    subu $a0, $a0, $v1
    sh $a0, 0x0($a1)
    lhu $v0, 0x2($s0)
    ori $v1, $zero, 0x50
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0708
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0708:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_magma 801B07E0 StartMagmaTargets
# WHAT IT DOES: Starts Magma.
# HOW: Starts the task for the drawing memory, loads the textures, starts one attack for each target with four frames between them, plays the sound
#      and frees all drops.
# Entry: the targets as bits, the attacker. Exit: nothing.
.section .text.StartMagmaTargets, "ax", @progbits
.globl StartMagmaTargets
StartMagmaTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(MagmaPacketBufferTask)
    addiu $a0, $a0, %lo(MagmaPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(magma_textures)
    addiu $a0, $a0, %lo(magma_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartMagmaOnTarget)
    addiu $a3, $a3, %lo(StartMagmaOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x165
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    addu $a0, $zero, $zero
    sll $v1, $a0, 16
.L801B084C:
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(magma_drops)
    addiu $at, $at, %lo(magma_drops)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $v0, $a0, 0x1
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x12C
    bne $v0, $zero, .L801B084C
     sll $v1, $a0, 16
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
