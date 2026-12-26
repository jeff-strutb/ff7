# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_boost 801B0028 DrawBoostJumpExplosion
# WHAT IT DOES: Draws the explosion at the target.
# HOW: A sprite twice as large as life. Ends after its last picture.
# Entry: nothing; the running task holds the place. Exit: the battle's packet pointer moves on.
.section .text.DrawBoostJumpExplosion, "ax", @progbits
.globl DrawBoostJumpExplosion
DrawBoostJumpExplosion:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x2000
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
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801BA26C)
    addiu $v1, $v1, %lo(D_801BA26C)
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
    bne $v1, $zero, .L801B00CC
     nop
    lhu $v0, 0x2($s0)
    lui $v1, %hi(boost_jump_explosion_pictures)
    lw $v1, %lo(boost_jump_explosion_pictures)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B00CC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B00CC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_boost 801B00E0 DrawBoostJumpDust
# WHAT IT DOES: Draws one puff of dust and moves it on.
# HOW: A sprite twice as large as life. Ends after its last picture.
# Entry: nothing; the running task holds place and step. Exit: the battle's packet pointer moves on.
.section .text.DrawBoostJumpDust, "ax", @progbits
.globl DrawBoostJumpDust
DrawBoostJumpDust:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x2000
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
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801BA278)
    addiu $v1, $v1, %lo(D_801BA278)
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
    bne $v1, $zero, .L801B01B4
     nop
    lhu $v0, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0x8($s0)
    lhu $a0, 0x10($s0)
    sh $v0, 0x4($s0)
    lhu $v0, 0x2($s0)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sh $v1, 0x8($s0)
    lui $v1, %hi(D_801B8530)
    lw $v1, %lo(D_801B8530)($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B01B4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B01B4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_boost 801B01C8 DirectBoostJumpTask
# WHAT IT DOES: Runs the limit break at one target.
# HOW: Frame 32 plays the sound of the jump. At 58 he lands: a hit mark, and sixteen puffs of dust that fly off in a circle and upwards. At 68
#      the explosion and the hit. Ends at 100.
# Entry: nothing; the running task holds the target's middle in step, and both actors. Exit: nothing.
.section .text.DirectBoostJumpTask, "ax", @progbits
.globl DirectBoostJumpTask
DirectBoostJumpTask:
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
    bne $a0, $zero, .L801B03B8
     addu $s2, $v0, $v1
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x20
    bne $v1, $v0, .L801B022C
     ori $v0, $zero, 0x3A
    ori $a0, $zero, 0x30
    lh $a1, 0x1E($s2)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x3A
.L801B022C:
    bne $v1, $v0, .L801B0328
     nop
    addu $s3, $zero, $zero
.L801B0238:
    lui $a0, %hi(DrawBoostJumpDust)
    addiu $a0, $a0, %lo(DrawBoostJumpDust)
    jal StartEffectTask
     sll $s0, $s3, 16
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    lhu $a0, 0xC($s2)
    sra $s0, $s0, 8
    sh $zero, 0x6($s1)
    sh $a0, 0x4($s1)
    lhu $v0, 0x10($s2)
    addu $a0, $s0, $zero
    jal rsin
     sh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 9
    jal rcos
     sh $v1, 0xC($s1)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 9
    jal func_80042DA8
     sh $v1, 0x10($s1)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    subu $v0, $zero, $v0
    mult $v0, $v1
    addiu $a1, $s3, 0x1
    addu $s3, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x10
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    bne $a1, $zero, .L801B0238
     sh $v0, 0xE($s1)
    ori $a1, $zero, 0x21
    lh $a0, 0x1C($s2)
    jal StartHitMarkScaled
     ori $a2, $zero, 0x1000
    ori $a0, $zero, 0x15A
    lh $a1, 0x1E($s2)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
.L801B0328:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x44
    bne $v1, $v0, .L801B0394
     nop
    lui $a0, %hi(DrawBoostJumpExplosion)
    addiu $a0, $a0, %lo(DrawBoostJumpExplosion)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0xC($s2)
    addu $s1, $v0, $v1
    sh $a0, 0x4($s1)
    lhu $v0, 0xE($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x10($s2)
    nop
    sh $v0, 0x8($s1)
    lh $a0, 0x1C($s2)
    jal ShowTargetHit
     nop
    ori $a0, $zero, 0x141
    lh $a1, 0x1E($s2)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
.L801B0394:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x64
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B03B8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B03B8:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_boost 801B03D8 StartBoostJumpOnTarget
# WHAT IT DOES: Starts the limit break at one target.
# HOW: The task gets the middle of the target's body in step, and the numbers of both actors.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.StartBoostJumpOnTarget, "ax", @progbits
.globl StartBoostJumpOnTarget
StartBoostJumpOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    lui $a0, %hi(DirectBoostJumpTask)
    addiu $a0, $a0, %lo(DirectBoostJumpTask)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    addu $a0, $s1, $zero
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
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
    sh $s2, 0x1E($s0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_boost 801B046C StartBoostJump
# WHAT IT DOES: Starts the limit break.
# HOW: Loads the textures and has the battle start it at every target in turn, four frames apart.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartBoostJump, "ax", @progbits
.globl StartBoostJump
StartBoostJump:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(boost_jump_textures)
    addiu $a0, $a0, %lo(boost_jump_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartBoostJumpOnTarget)
    addiu $a3, $a3, %lo(StartBoostJumpOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
