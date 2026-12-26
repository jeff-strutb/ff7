# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_beat 801B0028 DrawPulseOfLifeGlow
# WHAT IT DOES: Draws the glow at a target.
# HOW: It comes half out of black in 15 frames, stays for 25 and goes back in 15; the stage gets darker and lighter with it. While the battle is
#      paused it is drawn but does not go on.
# Entry: nothing; the running task holds the place and, in stepC, how much nearer it is drawn. Exit: the packet pointer moves on.
.section .text.DrawPulseOfLifeGlow, "ax", @progbits
.globl DrawPulseOfLifeGlow
DrawPulseOfLifeGlow:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $s0, 0x2($s1)
    nop
    slti $v0, $s0, 0xF
    beq $v0, $zero, .L801B00B4
     nop
    bne $s0, $zero, .L801B007C
     lui $v0, 0x8888
    ori $a0, $zero, 0x800
    jal FadeStageBrightness
     ori $a1, $zero, 0xF
    lui $v0, 0x8888
.L801B007C:
    ori $v0, $v0, 0x8889
    sll $v1, $s0, 11
    subu $v1, $zero, $v1
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1000
    lui $at, %hi(D_801BD50E)
    sh $v0, %lo(D_801BD50E)($at)
    j .L801B013C
     addiu $a0, $s1, 0x4
.L801B00B4:
    addiu $s0, $s0, -0xF
    slti $v0, $s0, 0x19
    beq $v0, $zero, .L801B00D4
     ori $v0, $zero, 0x800
    lui $at, %hi(D_801BD50E)
    sh $v0, %lo(D_801BD50E)($at)
    j .L801B013C
     addiu $a0, $s1, 0x4
.L801B00D4:
    addiu $s0, $s0, -0x19
    slti $v0, $s0, 0xF
    beq $v0, $zero, .L801B0130
     nop
    bne $s0, $zero, .L801B00FC
     lui $v0, 0x8888
    addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xF
    lui $v0, 0x8888
.L801B00FC:
    ori $v0, $v0, 0x8889
    sll $v1, $s0, 11
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x800
    lui $at, %hi(D_801BD50E)
    sh $v0, %lo(D_801BD50E)($at)
    j .L801B013C
     addiu $a0, $s1, 0x4
.L801B0130:
    addiu $v0, $zero, -0x1
    j .L801B01A4
     sh $v0, 0x0($s1)
.L801B013C:
    lh $a2, 0x16($s1)
    jal PlaceScaledBillboard
     ori $a1, $zero, 0x800
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(pulse_of_life_glow_request)
    addiu $a0, $a0, %lo(pulse_of_life_glow_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(pulse_of_life_packet_pointer)
    lw $a3, %lo(pulse_of_life_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(pulse_of_life_packet_pointer)
    sw $v0, %lo(pulse_of_life_packet_pointer)($at)
    bne $v1, $zero, .L801B01A4
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B01A4:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_beat 801B01BC DrawPulseOfLifeFlake
# WHAT IT DOES: Draws one flake of light and lets it sink.
# HOW: It comes out of black in 5 frames, stays for 20, and goes back in 5 while it shrinks to nothing. It sinks by 75 a frame and turns about the
#      line of sight, but not in its last 5 frames. While the battle is paused it is drawn but does not move.
# Entry: nothing; the running task holds the place, the turn in stepZ, the size in valueC and in stepC how much nearer it is drawn. Exit: the packet
#        pointer moves on.
.section .text.DrawPulseOfLifeFlake, "ax", @progbits
.globl DrawPulseOfLifeFlake
DrawPulseOfLifeFlake:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a2, 0x2($s0)
    nop
    slti $v0, $a2, 0x5
    beq $v0, $zero, .L801B0238
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $a2, 7
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    lui $at, %hi(D_801BD51A)
    sb $v0, %lo(D_801BD51A)($at)
    lui $at, %hi(D_801BD519)
    sb $v0, %lo(D_801BD519)($at)
    lui $at, %hi(D_801BD518)
    sb $v0, %lo(D_801BD518)($at)
    lh $s1, 0x14($s0)
    j .L801B02E8
     nop
.L801B0238:
    addiu $a2, $a2, -0x5
    slti $v0, $a2, 0x14
    beq $v0, $zero, .L801B0260
     lui $v0, 0x2E80
    lh $s1, 0x14($s0)
    ori $v0, $v0, 0x8080
    lui $at, %hi(D_801BD518)
    sw $v0, %lo(D_801BD518)($at)
    j .L801B02E8
     nop
.L801B0260:
    addiu $a2, $a2, -0x14
    slti $v0, $a2, 0x5
    beq $v0, $zero, .L801B02DC
     lui $a1, 0x6666
    ori $a1, $a1, 0x6667
    sll $v1, $a2, 7
    subu $v1, $zero, $v1
    mult $v1, $a1
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x80
    lui $at, %hi(D_801BD51A)
    sb $v0, %lo(D_801BD51A)($at)
    lui $at, %hi(D_801BD519)
    sb $v0, %lo(D_801BD519)($at)
    lui $at, %hi(D_801BD518)
    sb $v0, %lo(D_801BD518)($at)
    lh $a0, 0x14($s0)
    nop
    subu $v0, $zero, $a0
    mult $v0, $a2
    mflo $v1
    mult $v1, $a1
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    j .L801B02E8
     addu $s1, $a0, $v0
.L801B02DC:
    addiu $v0, $zero, -0x1
    j .L801B03D8
     sh $v0, 0x0($s0)
.L801B02E8:
    lui $a1, %hi(pulse_of_life_flake_work)
    lw $a1, %lo(pulse_of_life_flake_work)($a1)
    nop
    sh $zero, 0x20($a1)
    sh $zero, 0x22($a1)
    lhu $v0, 0x10($s0)
    addiu $a0, $a1, 0x20
    jal RotMatrixYXZ
     sh $v0, 0x24($a1)
    lui $a0, %hi(pulse_of_life_flake_work)
    lw $a0, %lo(pulse_of_life_flake_work)($a0)
    nop
    addiu $a1, $a0, 0x28
    sw $s1, 0x30($a0)
    sw $s1, 0x2C($a0)
    jal ScaleMatrix
     sw $s1, 0x28($a0)
    lh $a1, 0x16($s0)
    lui $a2, %hi(pulse_of_life_flake_work)
    lw $a2, %lo(pulse_of_life_flake_work)($a2)
    jal PlaceBillboard
     addiu $a0, $s0, 0x4
    lui $a0, %hi(pulse_of_life_flake_work)
    lw $a0, %lo(pulse_of_life_flake_work)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(pulse_of_life_flake_work)
    lw $a0, %lo(pulse_of_life_flake_work)($a0)
    jal SetTransMatrix
     nop
    lui $a0, %hi(pulse_of_life_flake_request)
    addiu $a0, $a0, %lo(pulse_of_life_flake_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(pulse_of_life_packet_pointer)
    lw $a3, %lo(pulse_of_life_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(pulse_of_life_packet_pointer)
    sw $v0, %lo(pulse_of_life_packet_pointer)($at)
    bne $v1, $zero, .L801B03D8
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x19
    beq $v0, $zero, .L801B03C8
     nop
    lhu $v0, 0x6($s0)
    lhu $v1, 0x10($s0)
    addiu $v0, $v0, 0x4B
    addiu $v1, $v1, 0x80
    sh $v0, 0x6($s0)
    sh $v1, 0x10($s0)
.L801B03C8:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B03D8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_beat 801B03F0 StartPulseOfLifeFlakes
# WHAT IT DOES: Lets the flakes over one target begin.
# HOW: One flake in each of 10 frames, near a random part of the target's body and about 1900 above it, with a random turn and size. Nothing happens
#      while the battle is paused.
# Entry: nothing; the running task has the target where others have their state. Exit: nothing.
.section .text.StartPulseOfLifeFlakes, "ax", @progbits
.globl StartPulseOfLifeFlakes
StartPulseOfLifeFlakes:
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
    bne $a0, $zero, .L801B0604
     addu $s1, $v0, $v1
    addu $s3, $zero, $zero
    lui $s2, 0x51EB
    ori $s2, $s2, 0x851F
.L801B0438:
    lui $a0, %hi(DrawPulseOfLifeFlake)
    addiu $a0, $a0, %lo(DrawPulseOfLifeFlake)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lhu $v1, 0x2($s1)
    ori $v0, $zero, 0xA
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x0($s0)
    lh $a0, 0x0($s1)
    nop
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $v1
    lh $v1, 0x0($at)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B04B4
     nop
    break 7
.L801B04B4:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B04CC
     lui $at, 0x8000
    bne $v0, $at, .L801B04CC
     nop
    break 6
.L801B04CC:
    mfhi $a1
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    jal func_80042DA8
     nop
    mult $v0, $s2
    lhu $a1, 0x4($s0)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x64
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x4($s0)
    mult $v0, $s2
    lhu $a1, 0x6($s0)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x7B7
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x6($s0)
    mult $v0, $s2
    lhu $a1, 0x8($s0)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x64
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x8($s0)
    andi $v0, $v0, 0xFFF
    jal func_80042DA8
     sh $v0, 0x10($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B05BC
     addiu $s3, $s3, 0x1
    addiu $v0, $v1, 0x3FF
.L801B05BC:
    sra $v0, $v0, 10
    sll $v0, $v0, 10
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x400
    sh $v0, 0x14($s0)
    lhu $v0, 0x16($s1)
    blez $s3, .L801B0438
     sh $v0, 0x16($s0)
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0604
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0604:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_beat 801B0624 DrawPulseOfLifeSpark
# WHAT IT DOES: Draws one spark and moves it.
# HOW: The sprite shows each picture for two frames and ends with the last one. The spark loses a quarter of its speed in each frame, an eighth of
#      the one up and down, and falls faster by 30. While the battle is paused it is drawn but does not move.
# Entry: nothing; the running task holds the place and the step. Exit: the packet pointer moves on.
.section .text.DrawPulseOfLifeSpark, "ax", @progbits
.globl DrawPulseOfLifeSpark
DrawPulseOfLifeSpark:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x1000
    addiu $a2, $zero, -0x100
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $t0, %hi(D_801BD52C)
    addiu $t0, $t0, %lo(D_801BD52C)
    addiu $a0, $t0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x2($s0)
    lui $a3, %hi(pulse_of_life_packet_pointer)
    lw $a3, %lo(pulse_of_life_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    jal DrawEffectSpriteFrame
     sh $v1, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(pulse_of_life_packet_pointer)
    sw $v0, %lo(pulse_of_life_packet_pointer)($at)
    bne $v1, $zero, .L801B0764
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    lui $v0, %hi(D_801BB418)
    lbu $v0, %lo(D_801BB418)($v0)
    sra $v1, $v1, 1
    slt $v1, $v1, $v0
    bne $v1, $zero, .L801B06F4
     addiu $v0, $zero, -0x1
    j .L801B0764
     sh $v0, 0x0($s0)
.L801B06F4:
    lhu $v0, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s0)
    lhu $v0, 0x8($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0x10($s0)
    lh $a0, 0xC($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    lh $v1, 0xE($s0)
    sra $v0, $v0, 2
    sh $v0, 0xC($s0)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sra $v0, $v0, 3
    lh $v1, 0x10($s0)
    addiu $v0, $v0, 0x1E
    sh $v0, 0xE($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sra $v0, $v0, 2
    sh $v0, 0x10($s0)
.L801B0764:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_beat 801B0778 DrawPulseOfLifeTwinkle
# WHAT IT DOES: Draws one twinkle that stays in its place. Only the spiral of twinkles starts it, and nothing is known to reach that one.
# HOW: One of two sprites, a new picture in every frame, until the last one has been shown.
# Entry: nothing; the running task holds the place, the size in valueC, in stepC how much nearer it is drawn, and which sprite it is where others
#        have their state. Exit: the packet pointer moves on.
.section .text.DrawPulseOfLifeTwinkle, "ax", @progbits
.globl DrawPulseOfLifeTwinkle
DrawPulseOfLifeTwinkle:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x14($s0)
    lh $a2, 0x16($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(pulse_of_life_second_twinkle_animation)
    addiu $v1, $v1, %lo(pulse_of_life_second_twinkle_animation)
    lh $v0, 0x0($s0)
    lui $a0, %hi(pulse_of_life_twinkle_request)
    addiu $a0, $a0, %lo(pulse_of_life_twinkle_request)
    bne $v0, $zero, .L801B07D0
     ori $a2, $zero, 0xC
    lui $v1, %hi(pulse_of_life_twinkle_animation)
    addiu $v1, $v1, %lo(pulse_of_life_twinkle_animation)
.L801B07D0:
    sw $v1, 0x0($a0)
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(pulse_of_life_packet_pointer)
    lw $a3, %lo(pulse_of_life_packet_pointer)($a3)
    lui $at, %hi(D_801BD538)
    sh $v0, %lo(D_801BD538)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(pulse_of_life_packet_pointer)
    sw $v0, %lo(pulse_of_life_packet_pointer)($at)
    bne $v1, $zero, .L801B0844
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    lui $v1, %hi(pulse_of_life_twinkle_request)
    lw $v1, %lo(pulse_of_life_twinkle_request)($v1)
    sll $v0, $v0, 16
    lbu $v1, 0x4($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0844
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0844:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_beat 801B0858 RunPulseOfLifeSpiral
# WHAT IT DOES: Leaves a spiral of twinkles that goes up round a place. Nothing is known to reach it.
# HOW: One twinkle in each of 20 frames, by turns of either kind. The angle grows by 640, the height by 40; the size is random. Nothing happens while
#      the battle is paused.
# Entry: nothing; the running task holds the place, the angle in stepY and the radius in stepC. Exit: nothing.
.section .text.RunPulseOfLifeSpiral, "ax", @progbits
.globl RunPulseOfLifeSpiral
RunPulseOfLifeSpiral:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B09C8
     addu $s0, $v0, $s1
    lui $a0, %hi(DrawPulseOfLifeTwinkle)
    addiu $a0, $a0, %lo(DrawPulseOfLifeTwinkle)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x2($s0)
    addu $s1, $v0, $s1
    andi $v1, $v1, 0x1
    sh $v1, 0x0($s1)
    lh $a0, 0xE($s0)
    jal rsin
     nop
    lh $v1, 0x16($s0)
    nop
    mult $v0, $v1
    lhu $v1, 0x4($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0x4($s1)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lhu $a0, 0x6($s0)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x32
    sh $a0, 0x6($s1)
    lh $a0, 0xE($s0)
    jal rcos
     nop
    lh $v1, 0x16($s0)
    nop
    mult $v0, $v1
    lhu $v1, 0x8($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0x8($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0968
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B0968:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x1000
    sh $v0, 0x14($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 12
    subu $v0, $zero, $v0
    sra $v0, $v0, 9
    sh $v0, 0x16($s1)
    lhu $v0, 0x6($s0)
    lhu $v1, 0xE($s0)
    addiu $v0, $v0, -0x28
    sh $v0, 0x6($s0)
    lhu $v0, 0x2($s0)
    addiu $v1, $v1, 0x280
    sh $v1, 0xE($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x14
    bne $v0, $zero, .L801B09C8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B09C8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_beat 801B09E0 RunPulseOfLifeOnTarget
# WHAT IT DOES: Runs Pulse of Life on one target frame by frame.
# HOW: Frame 56 starts the glow on the ground and the flakes. Frame 97 lets 20 sparks fly out of the target, up and to all sides, tells the battle of
#      the hit and ends the task. Nothing happens while the battle is paused.
# Entry: nothing; the running task holds the target where others have their state, its middle, and in stepC how much nearer the glow is drawn.
# Exit: nothing.
.section .text.RunPulseOfLifeOnTarget, "ax", @progbits
.globl RunPulseOfLifeOnTarget
RunPulseOfLifeOnTarget:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0BE0
     addu $s1, $v0, $s3
    lh $s2, 0x2($s1)
    ori $v0, $zero, 0x38
    bne $s2, $v0, .L801B0AA4
     nop
    lui $a0, %hi(DrawPulseOfLifeGlow)
    addiu $a0, $a0, %lo(DrawPulseOfLifeGlow)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $s0, $v0, $s3
    sh $zero, 0x6($s0)
    sh $v1, 0x4($s0)
    lhu $v0, 0x8($s1)
    nop
    sh $v0, 0x8($s0)
    lhu $v0, 0x16($s1)
    nop
    sh $v0, 0x16($s0)
    lh $v0, 0x2($s1)
    nop
    bne $v0, $s2, .L801B0AA4
     nop
    lui $a0, %hi(StartPulseOfLifeFlakes)
    addiu $a0, $a0, %lo(StartPulseOfLifeFlakes)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x0($s1)
    addu $s0, $v0, $s3
    sh $v1, 0x0($s0)
    lhu $v0, 0x16($s1)
    nop
    sh $v0, 0x16($s0)
.L801B0AA4:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x61
    bne $v1, $v0, .L801B0BD0
     nop
    addu $s2, $zero, $zero
.L801B0AB8:
    lui $a0, %hi(DrawPulseOfLifeSpark)
    addiu $a0, $a0, %lo(DrawPulseOfLifeSpark)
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
    lui $v0, %hi(pulse_of_life_spark_work)
    lw $v0, %lo(pulse_of_life_spark_work)($v0)
    jal func_80042DA8
     sh $zero, 0x0($v0)
    lui $v1, %hi(pulse_of_life_spark_work)
    lw $v1, %lo(pulse_of_life_spark_work)($v1)
    andi $v0, $v0, 0xFFF
    jal func_80042DA8
     sh $v0, 0x2($v1)
    addu $v1, $v0, $zero
    lui $a0, %hi(pulse_of_life_spark_work)
    lw $a0, %lo(pulse_of_life_spark_work)($a0)
    bgez $v1, .L801B0B34
     addiu $a1, $a0, 0x8
    addiu $v0, $v1, 0xFF
.L801B0B34:
    sra $v0, $v0, 8
    sll $v0, $v0, 8
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x200
    subu $v0, $zero, $v0
    jal RotMatrixYXZ
     sh $v0, 0x4($a0)
    jal func_80042DA8
     addiu $s2, $s2, 0x1
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    lui $a1, %hi(pulse_of_life_spark_work)
    lw $a1, %lo(pulse_of_life_spark_work)($a1)
    sra $v1, $v0, 31
    addiu $a0, $a1, 0x8
    sh $zero, 0x2($a1)
    sh $zero, 0x4($a1)
    mfhi $a2
    sra $a2, $a2, 6
    subu $a2, $a2, $v1
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v1, $v1, 3
    addu $v1, $v1, $a2
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x12C
    addiu $a2, $s0, 0xC
    jal ApplyMatrixSV
     sh $v0, 0x0($a1)
    slti $v0, $s2, 0x14
    bne $v0, $zero, .L801B0AB8
     nop
    lh $a0, 0x0($s1)
    jal ShowTargetHit
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0BD0:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0BE0:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_beat 801B0C00 StartPulseOfLifeOnTarget
# WHAT IT DOES: Starts Pulse of Life on one target.
# HOW: The task takes the target's middle. The glow is drawn nearer by the size of the body.
# Entry: the target. Exit: nothing.
.section .text.StartPulseOfLifeOnTarget, "ax", @progbits
.globl StartPulseOfLifeOnTarget
StartPulseOfLifeOnTarget:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(RunPulseOfLifeOnTarget)
    addiu $a0, $a0, %lo(RunPulseOfLifeOnTarget)
    sw $ra, 0x18($sp)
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
    sh $a0, 0x0($s1)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    subu $v0, $zero, $v0
    sh $v0, 0x16($s1)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_beat 801B0CA0 PlayPulseOfLifeSounds
# WHAT IT DOES: Plays the sounds of Pulse of Life.
# HOW: One in frame 5 and one in frame 56, both from where the attacker stands. Then the task ends. Nothing happens while the battle is paused.
# Entry: nothing; the running task holds the place. Exit: nothing.
.section .text.PlayPulseOfLifeSounds, "ax", @progbits
.globl PlayPulseOfLifeSounds
PlayPulseOfLifeSounds:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0D38
     addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x5
    bne $v1, $v0, .L801B0D00
     ori $v0, $zero, 0x38
    jal GetSoundPan
     addiu $a0, $s0, 0x4
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x15
    j .L801B0D28
     nop
.L801B0D00:
    bne $v1, $v0, .L801B0D28
     nop
    jal GetSoundPan
     addiu $a0, $s0, 0x4
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x11E
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0D28:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0D38:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_beat 801B0DAC StartPulseOfLife
# WHAT IT DOES: Starts Pulse of Life.
# HOW: Loads the textures, starts the task for the drawing memory, starts all targets in the same frame, and starts the sounds where the attacker is.
# Entry: the targets as bits, the attacker. Exit: nothing.
.section .text.StartPulseOfLife, "ax", @progbits
.globl StartPulseOfLife
StartPulseOfLife:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(pulse_of_life_textures)
    addiu $a0, $a0, %lo(pulse_of_life_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(PulseOfLifePacketBufferTask)
    addiu $a0, $a0, %lo(PulseOfLifePacketBufferTask)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartPulseOfLifeOnTarget)
    addiu $a3, $a3, %lo(StartPulseOfLifeOnTarget)
    jal ForEachTarget
     addu $a2, $zero, $zero
    lui $a0, %hi(PlayPulseOfLifeSounds)
    addiu $a0, $a0, %lo(PlayPulseOfLifeSounds)
    jal StartEffectTask
     nop
    addu $a0, $s1, $zero
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    sll $v0, $v0, 5
    lui $a2, %hi(D_8016297C)
    addiu $a2, $a2, %lo(D_8016297C)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $v0, $a2
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
