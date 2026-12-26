# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_magma2 801B0118 RunMagma2Fountain
# WHAT IT DOES: Draws and moves the drops of the fountain and starts new ones.
# HOW: In the first 60 frames new drops start, thirteen in the first one and then fewer. Each begins at the attacker's part, moved by the angle and
#      the distance of the drop before it; for the first drop of a frame these two are not set. Its step to the side is random, its step up gets
#      weaker with time and swings a little, and later drops are smaller. A drop falls faster in every frame. When it stops rising it begins to fade,
#      and is gone 16 frames later. After the last one the task ends. While the battle is paused the drops are drawn but do not move.
# Entry: nothing; the running task holds the frame. Exit: the packet pointer moves on.
.section .text.RunMagma2Fountain, "ax", @progbits
.globl RunMagma2Fountain
RunMagma2Fountain:
    addiu $sp, $sp, -0x40
    sw $s5, 0x2C($sp)
    addu $s5, $zero, $zero
    sw $s4, 0x28($sp)
    lui $s4, %hi(D_801B0CF0)
    addiu $s4, $s4, %lo(D_801B0CF0)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x38($sp)
    sw $s7, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s6, $v0, $v1
    sll $v1, $s5, 16
.L801B0168:
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a1, $v0, 3
    lui $at, %hi(magma2_drops)
    addiu $at, $at, %lo(magma2_drops)
    addu $at, $at, $a1
    lh $v1, 0x0($at)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B020C
     addiu $v0, $s5, 0x1
    lui $a0, %hi(D_801C8D14)
    addiu $a0, $a0, %lo(D_801C8D14)
    addu $a0, $a1, $a0
    lui $at, %hi(D_801C8D0E)
    addiu $at, $at, %lo(D_801C8D0E)
    addu $at, $at, $a1
    lh $v1, 0x0($at)
    addiu $v0, $zero, -0x80
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    sb $v0, 0x2($s4)
    sb $v0, 0x1($s4)
    sb $v0, 0x0($s4)
    lui $at, %hi(D_801C8D10)
    addiu $at, $at, %lo(D_801C8D10)
    addu $at, $at, $a1
    lh $a1, 0x0($at)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    addiu $a0, $s4, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(magma2_packet_pointer)
    lw $a3, %lo(magma2_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(magma2_packet_pointer)
    sw $v0, %lo(magma2_packet_pointer)($at)
    addiu $v0, $s5, 0x1
.L801B020C:
    addu $s5, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x12C
    bne $v0, $zero, .L801B0168
     sll $v1, $s5, 16
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    andi $a1, $v0, 0xFF
    bne $a1, $zero, .L801B0548
     nop
    lh $a0, 0x2($s6)
    nop
    slti $v0, $a0, 0x3C
    beq $v0, $zero, .L801B0448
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
    beq $v0, $zero, .L801B0448
     addu $s5, $zero, $zero
    lui $s7, %hi(magma2_fountain_place)
    addiu $s7, $s7, %lo(magma2_fountain_place)
.L801B0288:
    jal TakeMagma2Drop
     nop
    addu $s4, $v0, $zero
    beq $s4, $zero, .L801B0404
     lui $v1, 0x6666
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    sll $s1, $s1, 16
    sra $s1, $s1, 16
    mult $v0, $s1
    addu $a0, $s0, $zero
    lhu $v1, 0x0($s7)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rsin
     sh $v1, 0x8($s4)
    mult $v0, $s1
    lhu $v1, 0x4($s7)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0xC($s4)
    lhu $v0, 0x2($s7)
    jal func_80042DA8
     sh $v0, 0xA($s4)
    bgez $v0, .L801B0304
     addu $s3, $v0, $zero
    addiu $s3, $v0, 0xFFF
.L801B0304:
    sra $s3, $s3, 12
    sll $s3, $s3, 12
    jal func_80042DA8
     subu $s3, $v0, $s3
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    addu $s2, $v0, $zero
    mult $s2, $v1
    sll $s1, $s3, 16
    sra $s1, $s1, 16
    addu $a0, $s1, $zero
    sra $v0, $s2, 31
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    jal rcos
     subu $s2, $s2, $v0
    sll $s0, $s2, 16
    sra $s0, $s0, 16
    mult $v0, $s0
    addu $a0, $s1, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal rsin
     sh $v0, 0x10($s4)
    mult $v0, $s0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x14($s4)
    lh $a0, 0x2($s6)
    jal rsin
     sll $a0, $a0, 10
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lh $v0, 0x2($s6)
    sra $v1, $v1, 12
    sll $v0, $v0, 1
    addiu $v0, $v0, -0x15E
    addu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0x12($s4)
    addu $v1, $v0, $zero
    addu $s0, $s3, $zero
    bgez $v1, .L801B03D4
     addu $s1, $s2, $zero
    addiu $v0, $v1, 0x3
.L801B03D4:
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    sll $v0, $v0, 9
    lh $a0, 0x2($s6)
    addiu $v0, $v0, 0x1800
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    sh $v0, 0x4($s4)
    lui $v1, 0x6666
.L801B0404:
    ori $v1, $v1, 0x6667
    lh $v0, 0x2($s6)
    ori $a0, $zero, 0x3C
    subu $a0, $a0, $v0
    mult $a0, $v1
    addiu $v1, $s5, 0x1
    addu $s5, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sra $a0, $a0, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x1
    slt $v1, $v1, $v0
    bne $v1, $zero, .L801B0288
     nop
.L801B0448:
    addu $s5, $zero, $zero
    addu $a3, $zero, $zero
    lui $s4, %hi(magma2_drops)
    addiu $s4, $s4, %lo(magma2_drops)
    ori $t0, $zero, 0x1
    addiu $a2, $s4, 0x2
.L801B0460:
    lh $v0, 0x0($s4)
    nop
    bne $v0, $t0, .L801B04F8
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
    bne $v0, $zero, .L801B04D4
     sh $a1, 0x10($a2)
    sll $v0, $a0, 16
    bgez $v0, .L801B04F4
     sll $v0, $a1, 16
    bltz $v0, .L801B04F4
     nop
    j .L801B04F4
     sh $t0, 0x0($a2)
.L801B04D4:
    addiu $v0, $v1, 0x1
    sh $v0, 0x0($a2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x10
    bne $v0, $v1, .L801B04F4
     nop
    sh $zero, 0x0($s4)
.L801B04F4:
    addiu $a3, $a3, 0x1
.L801B04F8:
    addiu $a2, $a2, 0x18
    addiu $v0, $s5, 0x1
    addu $s5, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x12C
    bne $v0, $zero, .L801B0460
     addiu $s4, $s4, 0x18
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s6)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3D
    bne $v0, $zero, .L801B0548
     sll $v0, $a3, 16
    bne $v0, $zero, .L801B0548
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s6)
.L801B0548:
    lw $ra, 0x38($sp)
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

# @routine m_magma2 801B0578 RunMagma2
# WHAT IT DOES: Runs the attack against all targets.
# HOW: The screen gets redder in the first 16 frames and goes back from frame 65 on; the red is drawn while the battle is paused too. The first frame
#      starts the fountain, frame 60 shows the hit on every target, and the task ends at 80. Every frame moves the point the camera looks at up or
#      down by 64.
# Entry: nothing; the targets are in a global. Exit: the battle's packet pointer moves on.
.section .text.RunMagma2, "ax", @progbits
.globl RunMagma2
RunMagma2:
    addiu $sp, $sp, -0x20
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $a1, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(magma2_screen_red)
    lh $a0, %lo(magma2_screen_red)($a0)
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    jal AddScreenColour
     addu $s1, $v0, $v1
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0700
     nop
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B05F8
     slti $v0, $v0, 0x10
    lui $a0, %hi(RunMagma2Fountain)
    addiu $a0, $a0, %lo(RunMagma2Fountain)
    jal StartEffectTask
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x10
.L801B05F8:
    beq $v0, $zero, .L801B0618
     nop
    lui $v0, %hi(magma2_screen_red)
    lhu $v0, %lo(magma2_screen_red)($v0)
    nop
    addiu $v0, $v0, 0x8
    lui $at, %hi(magma2_screen_red)
    sh $v0, %lo(magma2_screen_red)($at)
.L801B0618:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x41
    bne $v0, $zero, .L801B0644
     nop
    lui $v0, %hi(magma2_screen_red)
    lhu $v0, %lo(magma2_screen_red)($v0)
    nop
    addiu $v0, $v0, -0x8
    lui $at, %hi(magma2_screen_red)
    sh $v0, %lo(magma2_screen_red)($at)
.L801B0644:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x3C
    bne $v1, $v0, .L801B069C
     nop
    addu $s0, $zero, $zero
.L801B0658:
    lui $v1, %hi(magma2_targets)
    lh $v1, %lo(magma2_targets)($v1)
    sll $v0, $s0, 16
    sra $a0, $v0, 16
    srav $v1, $v1, $a0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B0684
     addiu $v0, $s0, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s0, 0x1
.L801B0684:
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0658
     nop
.L801B069C:
    lui $a1, %hi(D_801031EA)
    addiu $a1, $a1, %lo(D_801031EA)
    lhu $a0, 0x0($a1)
    lhu $v0, 0x2($s1)
    addiu $a0, $a0, 0x40
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    sll $v1, $v1, 16
    sra $v1, $v1, 9
    subu $a0, $a0, $v1
    sh $a0, 0x0($a1)
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x50
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0700
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0700:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_magma2 801B0718 StartMagma2Task
# WHAT IT DOES: Starts this kind of Magma.
# HOW: Starts the task for the drawing memory, loads the textures, plays the sound, frees all drops, keeps the place of the attacker's part for the
#      fountain and starts the attack.
# Entry: the targets as bits, the attacker. Exit: targets and place in globals.
.section .text.StartMagma2Task, "ax", @progbits
.globl StartMagma2Task
StartMagma2Task:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $at, %hi(magma2_targets)
    sh $a0, %lo(magma2_targets)($at)
    lui $a0, %hi(Magma2PacketBufferTask)
    addiu $a0, $a0, %lo(Magma2PacketBufferTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    lui $a0, %hi(magma2_textures)
    addiu $a0, $a0, %lo(magma2_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    ori $a0, $zero, 0x165
    addu $a1, $s0, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    addu $a0, $zero, $zero
    sll $v1, $a0, 16
.L801B076C:
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(magma2_drops)
    addiu $at, $at, %lo(magma2_drops)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $v0, $a0, 0x1
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x12C
    bne $v0, $zero, .L801B076C
     sll $v1, $a0, 16
    addu $a0, $s0, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151917)
    addiu $at, $at, %lo(D_80151917)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    lui $a2, %hi(magma2_fountain_place)
    addiu $a2, $a2, %lo(magma2_fountain_place)
    jal GetActorBonePosition
     nop
    lui $a0, %hi(RunMagma2)
    addiu $a0, $a0, %lo(RunMagma2)
    jal StartEffectTask
     nop
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
