# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_conf 801B0498 ConfusionStart
# WHAT IT DOES: Starts the spell Confusion.
# HOW: The common start with 0 for the kind.
# Entry: targets as bits, attacker. Exit: the creature's data for the battle.
.section .text.ConfusionStart, "ax", @progbits
.globl ConfusionStart
ConfusionStart:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal ConfusionOrChocobuckleStart
     addu $a2, $zero, $zero
    lui $v0, %hi(confusion_creature_data)
    addiu $v0, $v0, %lo(confusion_creature_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_conf 801B0D24 RunConfusionCreature
# WHAT IT DOES: Lets the creature come, sink, rise again and go.
# HOW: Frame 1 sends its place and turn to the battle with a sound. It moves down in frames 1 to 16 and up again in frames 42 to 57. The targets are
#      hit in frame 54. The task ends after frame 60. It goes on while the battle is paused.
# Entry: nothing; the running task is the creature. Exit: the creature's height.
.section .text.RunConfusionCreature, "ax", @progbits
.globl RunConfusionCreature
RunConfusionCreature:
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
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B0DB0
     ori $v0, $zero, 0x2A
    jal NewEffectMessage
     ori $a0, $zero, 0x1
    lwl $v1, 0x7($s1)
    lwr $v1, 0x4($s1)
    lwl $a0, 0xB($s1)
    lwr $a0, 0x8($s1)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    lhu $v1, 0xC($s1)
    addiu $a0, $s1, 0x4
    jal GetSoundPan
     sh $v1, 0x10($v0)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x19F
    j .L801B0DC0
     nop
.L801B0DB0:
    bne $v1, $v0, .L801B0DC0
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x2
.L801B0DC0:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0x10
    beq $v0, $zero, .L801B0DF4
     nop
    lui $v0, %hi(D_80153D22)
    addiu $v0, $v0, %lo(D_80153D22)
    lhu $v1, 0x0($v0)
    lhu $a0, 0x16($s1)
    nop
    addu $v1, $v1, $a0
    sh $v1, 0x0($v0)
.L801B0DF4:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x2A
    sltiu $v0, $v0, 0x10
    beq $v0, $zero, .L801B0E28
     nop
    lui $v0, %hi(D_80153D22)
    addiu $v0, $v0, %lo(D_80153D22)
    lhu $v1, 0x0($v0)
    lhu $a0, 0x16($s1)
    nop
    subu $v1, $v1, $a0
    sh $v1, 0x0($v0)
.L801B0E28:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x36
    bne $v1, $v0, .L801B0E70
     nop
    addu $s0, $zero, $zero
    ori $s2, $zero, 0x1
.L801B0E40:
    lui $v1, %hi(confusion_targets)
    lw $v1, %lo(confusion_targets)($v1)
    sllv $v0, $s2, $s0
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B0E60
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B0E60:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B0E40
     nop
.L801B0E70:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x3C
    bne $v0, $zero, .L801B0E88
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0E88:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_conf 801B18D8 DrawConfusionRingPicture
# WHAT IT DOES: Draws one of the pictures that go round a target and moves it on.
# HOW: It lies out from the middle by its radius and faces outward. It gets bright in 8 frames and dark again from frame 21 on. It ends after
#      frame 29.
# Entry: nothing; the running task is the picture. Exit: the packet pointer moves on.
.section .text.DrawConfusionRingPicture, "ax", @progbits
.globl DrawConfusionRingPicture
DrawConfusionRingPicture:
    addiu $sp, $sp, -0x60
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x50($sp)
    addiu $s0, $sp, 0x20
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0xC($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x18
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    lhu $v0, 0x14($s1)
    addiu $a2, $sp, 0x34
    jal ApplyMatrix
     sh $v0, 0x1C($sp)
    lh $v0, 0x4($s1)
    lw $v1, 0x34($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x34($sp)
    lh $v0, 0x6($s1)
    lw $v1, 0x38($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x38($sp)
    lh $v0, 0x8($s1)
    lw $v1, 0x3C($sp)
    addu $a0, $s0, $zero
    addu $v0, $v0, $v1
    sw $v0, 0x3C($sp)
    lh $v0, 0x10($s1)
    addiu $a1, $sp, 0x40
    sw $v0, 0x48($sp)
    sw $v0, 0x44($sp)
    jal ScaleMatrix
     sw $v0, 0x40($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B19DC
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    j .L801B1A08
     addu $v1, $v0, $v1
.L801B19DC:
    slti $v0, $v1, 0x15
    bne $v0, $zero, .L801B1A04
     addiu $v0, $v1, -0x15
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    ori $v0, $zero, 0x68
    j .L801B1A08
     subu $v1, $v0, $v1
.L801B1A04:
    ori $v1, $zero, 0x68
.L801B1A08:
    lui $v0, %hi(D_801C7470)
    addiu $v0, $v0, %lo(D_801C7470)
    addiu $a0, $v0, -0x4
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801C7472)
    sb $v1, %lo(D_801C7472)($at)
    lui $at, %hi(D_801C7471)
    sb $v1, %lo(D_801C7471)($at)
    sb $v1, 0x0($v0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(confusion_packet_pointer)
    lw $a3, %lo(confusion_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(confusion_packet_pointer)
    sw $v0, %lo(confusion_packet_pointer)($at)
    slti $v1, $v1, 0x1D
    bne $v1, $zero, .L801B1A60
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1A60:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1A90
     nop
    lhu $v0, 0xC($s1)
    lhu $v1, 0x2($s1)
    lhu $a0, 0xE($s1)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0xC($s1)
    sh $v1, 0x2($s1)
.L801B1A90:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_conf 801B1AA8 DrawConfusionScatterPicture
# WHAT IT DOES: Draws one of the pictures that fly out between several targets and moves it on.
# HOW: It lies turned the way it flies. It falls faster and faster, and at the ground it bounces up again and begins to spin. It gets bright in 6
#      frames and dark again from frame 21 on, and ends after frame 29.
# Entry: nothing; the running task is the picture. Exit: the packet pointer moves on.
.section .text.DrawConfusionScatterPicture, "ax", @progbits
.globl DrawConfusionScatterPicture
DrawConfusionScatterPicture:
    addiu $sp, $sp, -0x60
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x50($sp)
    addiu $s0, $sp, 0x20
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0x14($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x34($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x38($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x3C($sp)
    lh $v0, 0x18($s1)
    addiu $a1, $sp, 0x40
    sw $v0, 0x48($sp)
    sw $v0, 0x44($sp)
    jal ScaleMatrix
     sw $v0, 0x40($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x6
    beq $v0, $zero, .L801B1B6C
     sll $v0, $v1, 4
    j .L801B1B98
     addu $v1, $v0, $v1
.L801B1B6C:
    slti $v0, $v1, 0x15
    bne $v0, $zero, .L801B1B94
     addiu $v0, $v1, -0x15
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    ori $v0, $zero, 0x68
    j .L801B1B98
     subu $v1, $v0, $v1
.L801B1B94:
    ori $v1, $zero, 0x68
.L801B1B98:
    lui $v0, %hi(D_801C747C)
    addiu $v0, $v0, %lo(D_801C747C)
    addiu $a0, $v0, -0x4
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801C747E)
    sb $v1, %lo(D_801C747E)($at)
    lui $at, %hi(D_801C747D)
    sb $v1, %lo(D_801C747D)($at)
    sb $v1, 0x0($v0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(confusion_packet_pointer)
    lw $a3, %lo(confusion_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(confusion_packet_pointer)
    sw $v0, %lo(confusion_packet_pointer)($at)
    slti $v1, $v1, 0x1D
    bne $v1, $zero, .L801B1BF0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1BF0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1D4C
     nop
    lhu $v0, 0x4($s1)
    lhu $v1, 0xC($s1)
    lhu $a0, 0xE($s1)
    lhu $a1, 0x10($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s1)
    lhu $v1, 0x8($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s1)
    lhu $v0, 0xE($s1)
    lhu $a0, 0x1C($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s1)
    lhu $v1, 0x1C($s1)
    addu $v0, $v0, $a0
    sh $v0, 0xE($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    subu $v1, $v1, $v0
    lhu $v0, 0x14($s1)
    sh $v1, 0x1C($s1)
    lhu $v1, 0x16($s1)
    lh $a0, 0x6($s1)
    addu $v0, $v0, $v1
    bltz $a0, .L801B1D3C
     sh $v0, 0x14($s1)
    jal func_80042DA8
     nop
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xFA
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0xE($s1)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    lhu $a0, 0x1C($s1)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    jal func_80042DA8
     sh $a0, 0x1C($s1)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    lh $v1, 0x14($s1)
    addiu $v0, $v0, 0x10
    bgez $v1, .L801B1D3C
     sh $v0, 0x16($s1)
    subu $v0, $zero, $v0
    sh $v0, 0x16($s1)
.L801B1D3C:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B1D4C:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_conf 801B1D64 StartConfusionRing
# WHAT IT DOES: Starts the ring of eight pictures round a single target.
# HOW: In frame 17, an eighth of a turn apart, with a sound. The task ends after frame 60.
# Entry: nothing; the running task holds the middle and the radius. Exit: the pictures run as tasks.
.section .text.StartConfusionRing, "ax", @progbits
.globl StartConfusionRing
StartConfusionRing:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(effect_tasks)
    addiu $a0, $a0, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $a0
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x11
    bne $v1, $v0, .L801B1E30
     nop
    ori $s4, $zero, 0xAAA
    addu $s0, $zero, $zero
    addu $s3, $a0, $zero
    ori $s2, $zero, 0x55
.L801B1DB8:
    lui $a0, %hi(DrawConfusionRingPicture)
    addiu $a0, $a0, %lo(DrawConfusionRingPicture)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $v0, $v0, $s3
    lwl $v1, 0x7($s1)
    lwr $v1, 0x4($s1)
    lwl $a0, 0xB($s1)
    lwr $a0, 0x8($s1)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    sll $v1, $s0, 9
    sh $v1, 0xC($v0)
    sh $s2, 0xE($v0)
    sh $s4, 0x10($v0)
    lhu $v1, 0x10($s1)
    addiu $s0, $s0, 0x1
    sh $v1, 0x14($v0)
    slti $v0, $s0, 0x8
    bne $v0, $zero, .L801B1DB8
     nop
    jal GetSoundPan
     addiu $a0, $s1, 0x4
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x19E
.L801B1E30:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x3C
    bne $v0, $zero, .L801B1E48
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1E48:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_conf 801B1E7C ScatterConfusionPictures
# WHAT IT DOES: Throws pictures out from the middle of several targets.
# HOW: 18 in each of the frames 17 to 20. Each flies along the ground in a direction by chance and is turned that way. It gets there in 16 frames and
#      falls so that it reaches the ground in time. The task ends after frame 60.
# Entry: nothing; the running task holds the middle and the shortest way. Exit: the pictures run as tasks.
.section .text.ScatterConfusionPictures, "ax", @progbits
.globl ScatterConfusionPictures
ScatterConfusionPictures:
    addiu $sp, $sp, -0x58
    sw $ra, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    lui $a2, %hi(D_801B001C)
    addiu $a2, $a2, %lo(D_801B001C)
    lw $v1, 0x0($a2)
    lw $a0, 0x4($a2)
    lw $a1, 0x8($a2)
    sw $v1, 0x20($sp)
    sw $a0, 0x24($sp)
    sw $a1, 0x28($sp)
    lw $v1, 0xC($a2)
    nop
    sw $v1, 0x2C($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x11
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L801B2100
     nop
    ori $s3, $zero, 0xAAA
    addu $s2, $zero, $zero
.L801B1EF8:
    lui $a0, %hi(DrawConfusionScatterPicture)
    addiu $a0, $a0, %lo(DrawConfusionScatterPicture)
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
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B1F54
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B1F54:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    sw $v0, 0x10($sp)
    jal func_80042DA8
     sw $zero, 0x14($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1F7C
     addiu $a0, $sp, 0x10
    addiu $v0, $v1, 0xFFF
.L801B1F7C:
    addu $a1, $a0, $zero
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    jal func_8003A08C
     sw $v0, 0x18($sp)
    addiu $a0, $sp, 0x20
    addiu $a1, $sp, 0x10
    jal AngleBetweenVectors
     addiu $a2, $sp, 0x30
    addu $v1, $v0, $zero
    sh $v1, 0x14($s0)
    lw $v0, 0x34($sp)
    nop
    bgez $v0, .L801B1FC4
     subu $v0, $zero, $v1
    sh $v0, 0x14($s0)
.L801B1FC4:
    jal func_80042DA8
     sh $zero, 0x16($s0)
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 8
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 6
    subu $v0, $v0, $a0
    lh $a0, 0x10($s1)
    lw $v1, 0x10($sp)
    addu $a0, $a0, $v0
    mult $a0, $v1
    sh $zero, 0xE($s0)
    lhu $v1, 0x4($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0xC($s0)
    lw $v0, 0x18($sp)
    nop
    mult $a0, $v0
    lh $v1, 0xC($s0)
    lh $v0, 0x4($s0)
    nop
    subu $a0, $v1, $v0
    lhu $v1, 0x8($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    bgez $a0, .L801B205C
     sh $v1, 0x10($s0)
    addiu $a0, $a0, 0xF
.L801B205C:
    sra $v0, $a0, 4
    jal func_80042DA8
     sh $v0, 0xC($s0)
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    lh $a0, 0x10($s0)
    lh $v1, 0x8($s0)
    nop
    subu $a1, $a0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0xFA
    subu $v0, $zero, $v0
    bgez $a1, .L801B20BC
     sh $v0, 0xE($s0)
    addiu $a1, $a1, 0xF
.L801B20BC:
    lui $v0, 0x2AAA
    lh $v1, 0x6($s0)
    ori $v0, $v0, 0xAAAB
    subu $v1, $zero, $v1
    mult $v1, $v0
    addiu $s2, $s2, 0x1
    sh $s3, 0x18($s0)
    sra $v0, $a1, 4
    sra $v1, $v1, 31
    sh $v0, 0x10($s0)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0x1C($s0)
    slti $v0, $s2, 0x12
    bne $v0, $zero, .L801B1EF8
     nop
.L801B2100:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x11
    bne $v1, $v0, .L801B2128
     nop
    jal GetSoundPan
     addiu $a0, $s1, 0x4
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x19E
.L801B2128:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x3C
    bne $v0, $zero, .L801B2140
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B2140:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    lw $ra, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_conf 801B2170 SetUpConfusion
# WHAT IT DOES: Sets Confusion up: where the creature comes, and which way the pictures appear.
# HOW: A single target gets the ring round its head, several get pictures from their middle. The creature starts above that place, turned against
#      the attacker's own turn. The task ends itself.
# Entry: nothing; targets and attacker in the effect's globals. Exit: the creature and the pictures run as tasks.
.section .text.SetUpConfusion, "ax", @progbits
.globl SetUpConfusion
SetUpConfusion:
    addiu $sp, $sp, -0x30
    addu $v1, $zero, $zero
    sw $s0, 0x18($sp)
    addu $s0, $zero, $zero
    lui $a1, %hi(confusion_targets)
    lw $a1, %lo(confusion_targets)($a1)
    ori $a0, $zero, 0x1
    sw $ra, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sllv $v0, $a0, $v1
.L801B21A4:
    and $v0, $v0, $a1
    beq $v0, $zero, .L801B21C0
     nop
    addiu $s0, $s0, 0x1
    bne $s0, $a0, .L801B21C0
     nop
    addu $s2, $v1, $zero
.L801B21C0:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B21A4
     sllv $v0, $a0, $v1
    lui $a0, %hi(RunConfusionCreature)
    addiu $a0, $a0, %lo(RunConfusionCreature)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    lui $s4, %hi(effect_tasks)
    addiu $s4, $s4, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $s4
    ori $v0, $zero, 0x1
    bne $s0, $v0, .L801B2288
     addiu $a1, $s1, 0x4
    addu $a0, $s2, $zero
    addiu $a2, $s1, 0x4
    sll $v0, $s2, 1
    addu $v0, $v0, $s2
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $s2
    sll $s0, $s0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     ori $s3, $zero, 0x460
    addu $a0, $s2, $zero
    lui $at, %hi(D_80151919)
    addiu $at, $at, %lo(D_80151919)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $sp, 0x10
    lhu $v0, 0x12($sp)
    lui $a0, %hi(StartConfusionRing)
    addiu $a0, $a0, %lo(StartConfusionRing)
    j .L801B22A4
     addiu $v0, $v0, -0x1C0
.L801B2288:
    lui $a0, %hi(confusion_targets)
    lw $a0, %lo(confusion_targets)($a0)
    jal GetTargetsCentre
     ori $s3, $zero, 0xA80
    lui $a0, %hi(ScatterConfusionPictures)
    addiu $a0, $a0, %lo(ScatterConfusionPictures)
    addiu $v0, $zero, -0x620
.L801B22A4:
    jal StartEffectTask
     sh $v0, 0x6($s1)
    sll $v0, $v0, 5
    addu $a2, $v0, $s4
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    sh $s3, 0x10($a2)
    lhu $v0, 0x6($s1)
    lui $a0, %hi(confusion_attacker)
    lw $a0, %lo(confusion_attacker)($a0)
    addiu $v0, $v0, -0x2A0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, 0x6($s1)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    ori $v1, $zero, 0x2A
    sh $v1, 0x16($s1)
    addiu $v0, $v0, 0x800
    andi $v0, $v0, 0xFFF
    sh $v0, 0xC($s1)
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
