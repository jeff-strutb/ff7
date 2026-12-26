# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_gravide 801B0000 DrawDemiTrail
# WHAT IT DOES: Draws one ball of the trail that Demi leaves on its way.
# HOW: A sprite of five pictures that is drawn in every third of them, so it is seen for one or two frames. A change of the texture page comes
#      behind it, so that later packets add their light again. It gets the link that lies in the order table, not the address of the entry:
#      it takes effect behind the packet that was the first of that depth.
# Entry: nothing; the running task has the place and the picture to begin with. Exit: the packet pointer moves on.
.section .text.DrawDemiTrail, "ax", @progbits
.globl DrawDemiTrail
DrawDemiTrail:
    addiu $sp, $sp, -0x20
    ori $a1, $zero, 0x800
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s1, 0x14($sp)
    lui $s1, %hi(D_801D0A48)
    addiu $s1, $s1, %lo(D_801D0A48)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lhu $v0, 0x2($s0)
    addiu $a0, $s0, 0x4
    jal PlaceScaledBillboard
     sh $v0, 0x0($s1)
    lw $v0, 0x1C($v0)
    nop
    blez $v0, .L801B009C
     sra $v0, $v0, 4
    lui $v1, %hi(battle_frame)
    lw $v1, %lo(battle_frame)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $a0, 0x70($v0)
    jal ChangeTexturePage
     ori $a1, $zero, 0x20
    addiu $a0, $s1, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(demi_packet_pointer)
    lw $a3, %lo(demi_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(demi_packet_pointer)
    sw $v0, %lo(demi_packet_pointer)($at)
.L801B009C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B00D8
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x3
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x5
    bne $v0, $zero, .L801B00D8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B00D8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_gravide 801B00F0 DrawDemiBall
# WHAT IT DOES: Draws the ball that opens on the target and closes again.
# HOW: Its size grows by a step that gets 40 smaller in every frame and so turns round. It is moved towards the camera by a sixteenth of its
#      size. It ends after 36 frames. The texture page is changed as in DrawDemiTrail.
# Entry: nothing; the running task has the place, the size in valueC and its step in stepC. Exit: the packet pointer moves on.
.section .text.DrawDemiBall, "ax", @progbits
.globl DrawDemiBall
DrawDemiBall:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lhu $a2, 0x14($s0)
    addiu $a0, $s0, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 20
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lw $v0, 0x1C($v0)
    nop
    blez $v0, .L801B0188
     sra $v0, $v0, 4
    lui $v1, %hi(battle_frame)
    lw $v1, %lo(battle_frame)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $a0, 0x70($v0)
    jal ChangeTexturePage
     ori $a1, $zero, 0x20
    lui $a0, %hi(demi_ball_request)
    addiu $a0, $a0, %lo(demi_ball_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(demi_packet_pointer)
    lw $a3, %lo(demi_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(demi_packet_pointer)
    sw $v0, %lo(demi_packet_pointer)($at)
.L801B0188:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B01E0
     nop
    lhu $v0, 0x14($s0)
    lhu $v1, 0x16($s0)
    nop
    addu $v0, $v0, $v1
    lhu $v1, 0x16($s0)
    sh $v0, 0x14($s0)
    lhu $v0, 0x2($s0)
    addiu $v1, $v1, -0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x24
    bne $v0, $zero, .L801B01E0
     sh $v1, 0x16($s0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B01E0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_gravide 801B01F4 DrawDemiElectricity
# WHAT IT DOES: Draws the lightning round the ball for 36 frames.
# HOW: A sprite of 12 pictures, seen three times, 200 nearer to the camera than its place.
# Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
.section .text.DrawDemiElectricity, "ax", @progbits
.globl DrawDemiElectricity
DrawDemiElectricity:
    addiu $sp, $sp, -0x20
    lui $a0, 0x2AAA
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    ori $a0, $a0, 0xAAAB
    sll $v0, $v0, 16
    sra $a3, $v0, 16
    mult $a3, $a0
    ori $a1, $zero, 0x1000
    addiu $a2, $zero, -0xC8
    lui $s0, %hi(D_801D0A60)
    addiu $s0, $s0, %lo(D_801D0A60)
    addiu $a0, $s1, 0x4
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $a3, $a3, $v0
    jal PlaceScaledBillboard
     sh $a3, 0x0($s0)
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(demi_packet_pointer)
    lw $a3, %lo(demi_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(demi_packet_pointer)
    sw $v0, %lo(demi_packet_pointer)($at)
    bne $v1, $zero, .L801B02D0
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x24
    bne $v0, $zero, .L801B02D0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B02D0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_gravide 801B02E8 RunDemi
# WHAT IT DOES: Flies Demi to its target and lets it work there.
# HOW: Goes three steps in every frame and leaves a ball at each of them, the older ones with a later picture. After 8 frames it is there:
#      it starts the lightning and the large ball, tells the battle of the hit and plays the sound.
# Entry: nothing; the running task has the place, the step and in valueD the target. Exit: nothing.
.section .text.RunDemi, "ax", @progbits
.globl RunDemi
RunDemi:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B054C
     addu $s1, $v0, $s2
    lui $s0, %hi(DrawDemiTrail)
    addiu $s0, $s0, %lo(DrawDemiTrail)
    jal StartEffectTask
     addu $a0, $s0, $zero
    sll $v0, $v0, 5
    addu $a2, $v0, $s2
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    ori $v0, $zero, 0x2
    addu $a0, $s0, $zero
    sh $v0, 0x2($a2)
    lhu $v0, 0x4($s1)
    lhu $v1, 0xC($s1)
    lhu $a1, 0xE($s1)
    lhu $a2, 0x10($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s1)
    lhu $v1, 0x8($s1)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0x6($s1)
    jal StartEffectTask
     sh $v1, 0x8($s1)
    sll $v0, $v0, 5
    addu $a2, $v0, $s2
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    ori $v0, $zero, 0x1
    addu $a0, $s0, $zero
    sh $v0, 0x2($a2)
    lhu $v0, 0x4($s1)
    lhu $v1, 0xC($s1)
    lhu $a1, 0xE($s1)
    lhu $a2, 0x10($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s1)
    lhu $v1, 0x8($s1)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0x6($s1)
    jal StartEffectTask
     sh $v1, 0x8($s1)
    sll $v0, $v0, 5
    addu $a2, $v0, $s2
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lhu $v1, 0x8($s1)
    lhu $a0, 0x10($s1)
    sh $v0, 0x4($s1)
    lhu $v0, 0x2($s1)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L801B054C
     sh $v1, 0x8($s1)
    lui $a0, %hi(DrawDemiElectricity)
    addiu $a0, $a0, %lo(DrawDemiElectricity)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s2
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lui $a0, %hi(DrawDemiBall)
    addiu $a0, $a0, %lo(DrawDemiBall)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s2
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    ori $v0, $zero, 0x200
    sh $v0, 0x14($a2)
    ori $v0, $zero, 0x2D0
    sh $v0, 0x16($a2)
    lh $a0, 0x18($s1)
    jal ShowTargetHit
     nop
    lh $v1, 0x18($s1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(D_80151E48)
    addiu $v0, $v0, %lo(D_80151E48)
    jal GetSoundPan
     addu $a0, $a0, $v0
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1E
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B054C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_gravide 801B0568 StartDemiOnTarget
# WHAT IT DOES: Starts Demi at one target.
# HOW: The way from the middle of the caster to the middle of the target is cut into 24 steps, three for each of the 8 frames. Plays the
#      sound of the cast.
# Entry: target, caster. Exit: nothing.
.section .text.StartDemiOnTarget, "ax", @progbits
.globl StartDemiOnTarget
StartDemiOnTarget:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    lui $a0, %hi(RunDemi)
    addiu $a0, $a0, %lo(RunDemi)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     sw $s1, 0x14($sp)
    addu $a0, $s0, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $s1, $v1, 5
    subu $s1, $s1, $v1
    sll $s1, $s1, 3
    subu $s1, $s1, $a0
    sll $s1, $s1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s2, $zero
    sll $v1, $s2, 1
    addu $v1, $v1, $s2
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s2
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0xC
    lui $a0, 0x2AAA
    lh $t0, 0xC($s0)
    lh $v0, 0x4($s0)
    ori $a0, $a0, 0xAAAB
    subu $t0, $t0, $v0
    mult $t0, $a0
    lh $a2, 0xE($s0)
    lh $v0, 0x6($s0)
    mfhi $a1
    subu $a2, $a2, $v0
    mult $a2, $a0
    lh $a3, 0x10($s0)
    lh $v0, 0x8($s0)
    mfhi $v1
    sh $s2, 0x18($s0)
    subu $a3, $a3, $v0
    mult $a3, $a0
    sra $t0, $t0, 31
    sra $a1, $a1, 2
    subu $a1, $a1, $t0
    sra $a2, $a2, 31
    sh $a1, 0xC($s0)
    lui $a0, %hi(D_80151E48)
    addiu $a0, $a0, %lo(D_80151E48)
    addu $a0, $s1, $a0
    sra $v1, $v1, 2
    subu $v1, $v1, $a2
    sra $a3, $a3, 31
    sh $v1, 0xE($s0)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $a3
    jal GetSoundPan
     sh $v0, 0x10($s0)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x50
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_gravide 801B0730 StartDemi
# WHAT IT DOES: Starts the spell Demi.
# HOW: Brings its textures to the video memory, starts the task that hands out the packet buffers, and starts the spell at each target with
#      a pause of 8 frames between them.
# Entry: the targets as bits, the caster. Exit: nothing.
.section .text.StartDemi, "ax", @progbits
.globl StartDemi
StartDemi:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(demi_textures)
    addiu $a0, $a0, %lo(demi_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(DemiPacketBufferTask)
    addiu $a0, $a0, %lo(DemiPacketBufferTask)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartDemiOnTarget)
    addiu $a3, $a3, %lo(StartDemiOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x8
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
