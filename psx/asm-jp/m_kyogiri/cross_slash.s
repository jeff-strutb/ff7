# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kyogiri 801B0000 DrawCrossSlashEcho
# WHAT IT DOES: Shows one echo of a stroke as it bursts.
# HOW: The later it was started, the larger it is and the further it is turned. It fades over eight frames.
# Entry: nothing. Exit: the effect's packet pointer moves on; the task ends itself.
.section .text.DrawCrossSlashEcho, "ax", @progbits
.globl DrawCrossSlashEcho
DrawCrossSlashEcho:
    addiu $sp, $sp, -0x68
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lw $v0, 0x10($s1)
    sh $zero, 0x18($sp)
    sw $v0, 0x10($sp)
    lh $v0, 0x2($s1)
    nop
    sll $v0, $v0, 7
    subu $v0, $zero, $v0
    bgez $v0, .L801B0050
     nop
    addiu $v0, $v0, 0x7
.L801B0050:
    sra $v0, $v0, 3
    addiu $v0, $v0, -0x80
    sb $v0, 0x16($sp)
    sb $v0, 0x15($sp)
    sb $v0, 0x14($sp)
    ori $v0, $zero, 0x2E
    sb $v0, 0x17($sp)
    lh $v1, 0x0($s1)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 12
    subu $v0, $v0, $v1
    bgez $v0, .L801B0090
     addiu $a0, $sp, 0x50
    addiu $v0, $v0, 0x7
.L801B0090:
    sra $v0, $v0, 3
    addiu $v0, $v0, 0x1000
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    sw $v0, 0x24($sp)
    sw $v0, 0x20($sp)
    sh $zero, 0x52($sp)
    sh $zero, 0x50($sp)
    lh $v0, 0x0($s1)
    addu $a1, $s0, $zero
    sll $v0, $v0, 8
    jal RotMatrixYXZ
     sh $v0, 0x54($sp)
    addu $a0, $s0, $zero
    jal ScaleMatrix
     addiu $a1, $sp, 0x20
    addiu $a0, $s1, 0x8
    lh $a1, 0x14($s1)
    jal PlaceBillboard
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x10
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(cross_slash_packet_pointer)
    lw $a3, %lo(cross_slash_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(cross_slash_packet_pointer)
    sw $v0, %lo(cross_slash_packet_pointer)($at)
    bne $v1, $zero, .L801B0150
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L801B0150
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0150:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_kyogiri 801B0168 DrawCrossSlashStroke
# WHAT IT DOES: Shows one stroke of the slash.
# HOW: It gets brighter and smaller for four frames, stands until the slash's 37th frame and then leaves an echo in each of
#      eight frames.
# Entry: nothing. Exit: the effect's packet pointer moves on; the task ends itself.
.section .text.DrawCrossSlashStroke, "ax", @progbits
.globl DrawCrossSlashStroke
DrawCrossSlashStroke:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $sp, $sp, -0x68
    sw $s2, 0x60($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x64($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $s2
    lw $v0, 0x10($s1)
    sh $zero, 0x18($sp)
    sw $v0, 0x10($sp)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x4
    beq $v0, $zero, .L801B0204
     sll $v0, $v1, 5
    sb $v0, 0x16($sp)
    sb $v0, 0x15($sp)
    sb $v0, 0x14($sp)
    ori $v0, $zero, 0x2E
    sb $v0, 0x17($sp)
    lh $v1, 0x2($s1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    subu $v0, $zero, $v0
    bgez $v0, .L801B01EC
     addiu $a0, $s1, 0x8
    addiu $v0, $v0, 0x3
.L801B01EC:
    sra $a1, $v0, 2
    addiu $a1, $a1, 0x4000
    sll $a1, $a1, 16
    lh $a2, 0x14($s1)
    j .L801B023C
     sra $a1, $a1, 16
.L801B0204:
    lh $v0, 0x0($s1)
    nop
    addu $s0, $v1, $v0
    slti $v0, $s0, 0x25
    beq $v0, $zero, .L801B0274
     addiu $a0, $s1, 0x8
    ori $v0, $zero, 0x80
    sb $v0, 0x16($sp)
    sb $v0, 0x15($sp)
    sb $v0, 0x14($sp)
    ori $v0, $zero, 0x2E
    sb $v0, 0x17($sp)
    lh $a2, 0x14($s1)
    ori $a1, $zero, 0x1000
.L801B023C:
    jal PlaceScaledBillboard
     nop
    addiu $a0, $sp, 0x10
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(cross_slash_packet_pointer)
    lw $a3, %lo(cross_slash_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(cross_slash_packet_pointer)
    sw $v0, %lo(cross_slash_packet_pointer)($at)
    j .L801B0308
     nop
.L801B0274:
    addiu $s0, $s0, -0x25
    slti $v0, $s0, 0x8
    beq $v0, $zero, .L801B0300
     addiu $v0, $zero, -0x1
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0308
     nop
    lui $a0, %hi(DrawCrossSlashEcho)
    addiu $a0, $a0, %lo(DrawCrossSlashEcho)
    jal StartEffectTask
     nop
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v0, $v0, 5
    bgez $v1, .L801B02C0
     addu $a2, $v0, $s2
    addiu $v1, $v1, 0x3
.L801B02C0:
    sra $v0, $v1, 2
    sh $v0, 0x2($a2)
    lwl $v0, 0xB($s1)
    lwr $v0, 0x8($s1)
    lwl $v1, 0xF($s1)
    lwr $v1, 0xC($s1)
    swl $v0, 0xB($a2)
    swr $v0, 0x8($a2)
    swl $v1, 0xF($a2)
    swr $v1, 0xC($a2)
    lw $v0, 0x10($s1)
    sh $s0, 0x0($a2)
    sw $v0, 0x10($a2)
    lhu $v0, 0x14($s1)
    j .L801B0308
     sh $v0, 0x14($a2)
.L801B0300:
    j .L801B032C
     sh $v0, 0x0($s1)
.L801B0308:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B032C
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B032C:
    lw $ra, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_kyogiri 801B0348 RunCrossSlash
# WHAT IT DOES: Runs the slash on one target: the three strokes with their sounds, then the hit.
# HOW: Counts frames from 0. The strokes start in frames 5, 15 and 26, each with its own picture, and each has its
#      sound four frames later. In frame 37 the battle is told of the hit, with a last sound. The sounds come from
#      the side the target is on.
# Entry: nothing. Exit: the battle shows the hit; the task ends itself.
.section .text.RunCrossSlash, "ax", @progbits
.globl RunCrossSlash
RunCrossSlash:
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
    bne $v1, $zero, .L801B0584
     addu $s0, $v0, $s1
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x5
    bne $v1, $v0, .L801B03F0
     ori $v0, $zero, 0x9
    lui $a0, %hi(DrawCrossSlashStroke)
    addiu $a0, $a0, %lo(DrawCrossSlashStroke)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lui $v0, %hi(cross_slash_stroke_a)
    addiu $v0, $v0, %lo(cross_slash_stroke_a)
    sw $v0, 0x10($a2)
    lhu $v0, 0x2($s0)
    nop
    sh $v0, 0x0($a2)
    lwl $v0, 0xB($s0)
    lwr $v0, 0x8($s0)
    lwl $v1, 0xF($s0)
    lwr $v1, 0xC($s0)
    swl $v0, 0xB($a2)
    swr $v0, 0x8($a2)
    swl $v1, 0xF($a2)
    swr $v1, 0xC($a2)
    lhu $v0, 0x14($s0)
    nop
    sh $v0, 0x14($a2)
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x9
.L801B03F0:
    bne $v1, $v0, .L801B0410
     nop
    jal GetSoundPan
     addiu $a0, $s0, 0x8
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x12
.L801B0410:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L801B0484
     ori $v0, $zero, 0x13
    lui $a0, %hi(DrawCrossSlashStroke)
    addiu $a0, $a0, %lo(DrawCrossSlashStroke)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lui $v0, %hi(cross_slash_stroke_b)
    addiu $v0, $v0, %lo(cross_slash_stroke_b)
    sw $v0, 0x10($a2)
    lhu $v0, 0x2($s0)
    nop
    sh $v0, 0x0($a2)
    lwl $v0, 0xB($s0)
    lwr $v0, 0x8($s0)
    lwl $v1, 0xF($s0)
    lwr $v1, 0xC($s0)
    swl $v0, 0xB($a2)
    swr $v0, 0x8($a2)
    swl $v1, 0xF($a2)
    swr $v1, 0xC($a2)
    lhu $v0, 0x14($s0)
    nop
    sh $v0, 0x14($a2)
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x13
.L801B0484:
    bne $v1, $v0, .L801B04A4
     nop
    jal GetSoundPan
     addiu $a0, $s0, 0x8
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x12
.L801B04A4:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x1A
    bne $v1, $v0, .L801B0518
     ori $v0, $zero, 0x1E
    lui $a0, %hi(DrawCrossSlashStroke)
    addiu $a0, $a0, %lo(DrawCrossSlashStroke)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lui $v0, %hi(cross_slash_stroke_c)
    addiu $v0, $v0, %lo(cross_slash_stroke_c)
    sw $v0, 0x10($a2)
    lhu $v0, 0x2($s0)
    nop
    sh $v0, 0x0($a2)
    lwl $v0, 0xB($s0)
    lwr $v0, 0x8($s0)
    lwl $v1, 0xF($s0)
    lwr $v1, 0xC($s0)
    swl $v0, 0xB($a2)
    swr $v0, 0x8($a2)
    swl $v1, 0xF($a2)
    swr $v1, 0xC($a2)
    lhu $v0, 0x14($s0)
    nop
    sh $v0, 0x14($a2)
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x1E
.L801B0518:
    bne $v1, $v0, .L801B0538
     nop
    jal GetSoundPan
     addiu $a0, $s0, 0x8
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1B
.L801B0538:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x25
    bne $v1, $v0, .L801B0574
     nop
    lh $a0, 0x4($s0)
    jal ShowTargetHit
     nop
    jal GetSoundPan
     addiu $a0, $s0, 0x8
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x21
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0574:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0584:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_kyogiri 801B059C StartCrossSlash
# WHAT IT DOES: Starts the slash on one target.
# HOW: Starts a task for the target. It takes the place of the middle part of the target's body, and is to be drawn
#      nearer to the camera by the body's radius.
# Entry: the target. Exit: nothing.
.section .text.StartCrossSlash, "ax", @progbits
.globl StartCrossSlash
StartCrossSlash:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(RunCrossSlash)
    addiu $a0, $a0, %lo(RunCrossSlash)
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
    sh $a0, 0x4($s1)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x8
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    subu $v0, $zero, $v0
    sh $v0, 0x14($s1)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_kyogiri 801B069C CrossSlashEntry
# WHAT IT DOES: The way into the program: loads the textures and starts the slash on every target.
# HOW: Sends the textures to the video memory, starts the task that changes the packet buffer, and has the slash
#      started on each target with no pause between them.
# Entry: the targets, the attack's action. Exit: the program's data the battle gets back.
.section .text.CrossSlashEntry, "ax", @progbits
.globl CrossSlashEntry
CrossSlashEntry:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(cross_slash_textures)
    addiu $a0, $a0, %lo(cross_slash_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(CrossSlashPacketBufferTask)
    addiu $a0, $a0, %lo(CrossSlashPacketBufferTask)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartCrossSlash)
    addiu $a3, $a3, %lo(StartCrossSlash)
    jal ForEachTarget
     addu $a2, $zero, $zero
    lui $v0, %hi(cross_slash_data)
    addiu $v0, $v0, %lo(cross_slash_data)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
