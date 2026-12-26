# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_conf 801B04C0 ChocobuckleStart
# WHAT IT DOES: Starts the enemy skill Chocobuckle.
# HOW: The common start with 1 for the kind.
# Entry: targets as bits, attacker. Exit: the creature's data for the battle.
.section .text.ChocobuckleStart, "ax", @progbits
.globl ChocobuckleStart
ChocobuckleStart:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal ConfusionOrChocobuckleStart
     ori $a2, $zero, 0x1
    lui $v0, %hi(confusion_creature_data)
    addiu $v0, $v0, %lo(confusion_creature_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_conf 801B04E8 DrawChocobuckleDust
# WHAT IT DOES: Draws one puff of the dust where the creature lands and moves it on.
# HOW: An animated sprite that faces the camera, one picture for each frame, a little nearer than it is. It moves along the ground only and ends
#      after its 12 pictures.
# Entry: nothing; the running task is the puff. Exit: the packet pointer moves on.
.section .text.DrawChocobuckleDust, "ax", @progbits
.globl DrawChocobuckleDust
DrawChocobuckleDust:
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
    lhu $v0, 0x2($s1)
    lui $s0, %hi(D_801C745C)
    addiu $s0, $s0, %lo(D_801C745C)
    sh $v0, 0x0($s0)
    lhu $a2, 0x18($s1)
    addiu $a0, $s1, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(confusion_packet_pointer)
    lw $a3, %lo(confusion_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(confusion_packet_pointer)
    sw $v0, %lo(confusion_packet_pointer)($at)
    slti $v1, $v1, 0xB
    bne $v1, $zero, .L801B0578
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0578:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B05B8
     nop
    lhu $a0, 0x2($s1)
    lhu $v0, 0x4($s1)
    lhu $a1, 0xC($s1)
    lhu $v1, 0x8($s1)
    lhu $a2, 0x10($s1)
    addiu $a0, $a0, 0x1
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0x4($s1)
    sh $v1, 0x8($s1)
    sh $a0, 0x2($s1)
.L801B05B8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_conf 801B05D0 StartChocobuckleDust
# WHAT IT DOES: Throws up the dust where the creature lands.
# HOW: Waits one frame and starts 22 puffs, each in a direction by chance along the ground and with a size by chance. It stops early when 96 effect
#      tasks are running.
# Entry: nothing; the running task holds the place, the reach and the size. Exit: the puffs run as tasks.
.section .text.StartChocobuckleDust, "ax", @progbits
.globl StartChocobuckleDust
StartChocobuckleDust:
    addiu $sp, $sp, -0x40
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x3C($sp)
    sw $s4, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    bgtz $v0, .L801B061C
     addu $v1, $v0, $zero
    j .L801B07D8
     addiu $v0, $v1, 0x1
.L801B061C:
    lh $s4, 0x12($s1)
    addu $s2, $zero, $zero
    lui $s3, 0x2AAA
    ori $s3, $s3, 0xAAAB
.L801B062C:
    lui $v0, %hi(effect_task_count)
    lh $v0, %lo(effect_task_count)($v0)
    nop
    slti $v0, $v0, 0x60
    beq $v0, $zero, .L801B07C8
     nop
    lui $a0, %hi(DrawChocobuckleDust)
    addiu $a0, $a0, %lo(DrawChocobuckleDust)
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
    lhu $v0, 0x6($s0)
    nop
    addiu $v0, $v0, -0x3C
    jal func_80042DA8
     sh $v0, 0x6($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B06AC
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B06AC:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    sw $v0, 0x10($sp)
    jal func_80042DA8
     sw $zero, 0x14($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B06D4
     addiu $a0, $sp, 0x10
    addiu $v0, $v1, 0xFFF
.L801B06D4:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    addu $a1, $a0, $zero
    jal func_8003A08C
     sw $v0, 0x18($sp)
    jal func_80042DA8
     nop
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
    lh $v1, 0x10($s1)
    lw $a0, 0x10($sp)
    addu $a1, $v1, $v0
    mult $a1, $a0
    mflo $v1
    sra $v0, $v1, 12
    mult $v0, $s3
    sh $zero, 0xE($s0)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    lw $v0, 0x18($sp)
    nop
    mult $a1, $v0
    mflo $v1
    sra $v0, $v1, 12
    mult $v0, $s3
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x10($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B079C
     addiu $s2, $s2, 0x1
    addiu $v0, $v1, 0x7FF
.L801B079C:
    sra $v0, $v0, 11
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $a1, $v0, 0xA00
    mult $s4, $a1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x18($s0)
    slti $v0, $s2, 0x16
    bne $v0, $zero, .L801B062C
     nop
.L801B07C8:
    lhu $v0, 0x2($s1)
    addiu $v1, $zero, -0x1
    sh $v1, 0x0($s1)
    addiu $v0, $v0, 0x1
.L801B07D8:
    sh $v0, 0x2($s1)
    lw $ra, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_conf 801B0800 DrawChocobuckleBurst
# WHAT IT DOES: Draws one of the pictures that burst out at the hit and moves it on.
# HOW: A sprite that faces the camera. It gets bright in 6 frames and dark from frame 12 on, and in one of every four frames it is twice as bright.
#      It falls and bounces at the ground. It ends after 20 frames.
# Entry: nothing; the running task is the picture. Exit: the packet pointer moves on.
.section .text.DrawChocobuckleBurst, "ax", @progbits
.globl DrawChocobuckleBurst
DrawChocobuckleBurst:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lhu $a2, 0x18($s0)
    addiu $a0, $s0, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x6
    beq $v0, $zero, .L801B085C
     sll $v0, $v1, 4
    j .L801B0888
     addu $a1, $v0, $v1
.L801B085C:
    slti $v0, $v1, 0xC
    bne $v0, $zero, .L801B0884
     ori $a1, $zero, 0x68
    addiu $v0, $v1, -0xC
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    ori $v0, $zero, 0x68
    subu $a1, $v0, $v1
.L801B0884:
    lh $v1, 0x2($s0)
.L801B0888:
    nop
    bgez $v1, .L801B0898
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x3
.L801B0898:
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    sll $v0, $v0, 16
    lh $v1, 0x1A($s0)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B08BC
     ori $a2, $zero, 0xC
    sll $a1, $a1, 1
.L801B08BC:
    lui $v0, %hi(D_801C7464)
    addiu $v0, $v0, %lo(D_801C7464)
    addiu $a0, $v0, -0x4
    lui $at, %hi(D_801C7466)
    sb $a1, %lo(D_801C7466)($at)
    lui $at, %hi(D_801C7465)
    sb $a1, %lo(D_801C7465)($at)
    sb $a1, 0x0($v0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(confusion_packet_pointer)
    lw $a3, %lo(confusion_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s0)
    lui $at, %hi(confusion_packet_pointer)
    sw $v0, %lo(confusion_packet_pointer)($at)
    slti $v1, $v1, 0x14
    bne $v1, $zero, .L801B0910
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0910:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0A2C
     nop
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s0)
    lhu $v0, 0xE($s0)
    lhu $a0, 0x1C($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s0)
    lhu $v1, 0x1C($s0)
    addu $v0, $v0, $a0
    sh $v0, 0xE($s0)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    subu $v1, $v1, $v0
    lhu $v0, 0x14($s0)
    sh $v1, 0x1C($s0)
    lhu $v1, 0x16($s0)
    lh $a0, 0x6($s0)
    addu $v0, $v0, $v1
    bltz $a0, .L801B0A1C
     sh $v0, 0x14($s0)
    jal func_80042DA8
     nop
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x28
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0xE($s0)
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
    lhu $a0, 0x1C($s0)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    sh $a0, 0x1C($s0)
.L801B0A1C:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0A2C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_conf 801B0A40 StartChocobuckleBurst
# WHAT IT DOES: Lets pictures burst out at the hit.
# HOW: Waits one frame and starts 24, each with a direction, a height, a size and a fall by chance. It stops early when 96 effect tasks are running.
# Entry: nothing; the running task holds the place, the reach and the size. Exit: the pictures run as tasks.
.section .text.StartChocobuckleBurst, "ax", @progbits
.globl StartChocobuckleBurst
StartChocobuckleBurst:
    addiu $sp, $sp, -0x48
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x40($sp)
    sw $s5, 0x3C($sp)
    sw $s4, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    bgtz $v0, .L801B0A90
     addu $v1, $v0, $zero
    j .L801B0CF8
     addiu $v0, $v1, 0x1
.L801B0A90:
    lh $s5, 0x12($s2)
    addu $s3, $zero, $zero
    lui $s4, 0x6666
    ori $s4, $s4, 0x6667
.L801B0AA0:
    lui $v0, %hi(effect_task_count)
    lh $v0, %lo(effect_task_count)($v0)
    nop
    slti $v0, $v0, 0x60
    beq $v0, $zero, .L801B0CE8
     nop
    lui $a0, %hi(DrawChocobuckleBurst)
    addiu $a0, $a0, %lo(DrawChocobuckleBurst)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B0B14
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B0B14:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    sw $v0, 0x10($sp)
    jal func_80042DA8
     sw $zero, 0x14($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0B3C
     addiu $a0, $sp, 0x10
    addiu $v0, $v1, 0xFFF
.L801B0B3C:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    addu $a1, $a0, $zero
    jal func_8003A08C
     sw $v0, 0x18($sp)
    jal func_80042DA8
     nop
    lui $v1, 0x30C3
    ori $v1, $v1, 0xC31
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    lh $a0, 0x10($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    lw $v0, 0x10($sp)
    addiu $s0, $a0, 0xE0
    mult $s0, $v0
    mflo $v1
    sra $v0, $v1, 12
    mult $v0, $s4
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0xC($s1)
    lui $v1, 0xAC76
    ori $v1, $v1, 0x9185
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x3C
    subu $v0, $zero, $v0
    sh $v0, 0xE($s1)
    lw $v0, 0x18($sp)
    nop
    mult $s0, $v0
    mflo $v1
    sra $v0, $v1, 12
    mult $v0, $s4
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x10($s1)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 10
    subu $v0, $v0, $v1
    addiu $s0, $v0, 0xA00
    mult $s5, $s0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x18($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0C94
     addiu $s3, $s3, 0x1
    addiu $v0, $v1, 0x3
.L801B0C94:
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0x1A($s1)
    lui $v1, 0x38E3
    ori $v1, $v1, 0x8E39
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1C
    sh $v0, 0x1C($s1)
    slti $v0, $s3, 0x18
    bne $v0, $zero, .L801B0AA0
     nop
.L801B0CE8:
    lhu $v0, 0x2($s2)
    addiu $v1, $zero, -0x1
    sh $v1, 0x0($s2)
    addiu $v0, $v0, 0x1
.L801B0CF8:
    sh $v0, 0x2($s2)
    lw $ra, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine m_conf 801B0EB4 CountChocobuckleFall
# WHAT IT DOES: Counts how many frames a jump takes until it is down at a height.
# HOW: Goes through the jump frame by frame as the creature does, 99 at most. The fall gets a sixteenth smaller each time.
# Entry: height, speed, how much faster it falls, the height to reach. Exit: the frames.
.section .text.CountChocobuckleFall, "ax", @progbits
.globl CountChocobuckleFall
CountChocobuckleFall:
    addu $a0, $a0, $a1
    addu $a1, $a1, $a2
    addu $v1, $zero, $zero
    addu $a0, $a0, $a1
.L801B0EC4:
    addu $a1, $a1, $a2
    sra $v0, $a2, 4
    subu $a2, $a2, $v0
    slt $v0, $a0, $a3
    bne $v0, $zero, .L801B0EE4
     nop
    bgtz $a1, .L801B0EF8
     nop
.L801B0EE4:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x63
    bne $v0, $zero, .L801B0EC4
     addu $a0, $a0, $a1
    subu $a0, $a0, $a1
.L801B0EF8:
    jr $ra
     addu $v0, $v1, $zero

# @routine m_conf 801B0F00 RunChocobuckle
# WHAT IT DOES: Runs the creature from its coming to its going.
# HOW: It sinks down for 17 frames and jumps towards the target, each jump faster than the last. When one jump is enough to reach the target, the
#      last, high one is worked out to end there. At the hit it gets a spin, whose direction depends on the way it ran and the way it looked at
#      first, and is thrown off in small jumps for 20 frames. The target is hit in the fifth of them. Dust rises whenever it touches the ground.
# Entry: nothing; the running task is the creature. Exit: the creature's place and turn in the battle.
.section .text.RunChocobuckle, "ax", @progbits
.globl RunChocobuckle
RunChocobuckle:
    addiu $sp, $sp, -0x68
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x1C($s1)
    nop
    sltiu $v0, $v1, 0x7
    beq $v0, $zero, .L801B1768
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0000)
    addiu $at, $at, %lo(D_801B0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B0F60:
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
    lhu $v1, 0x14($s1)
    addiu $a0, $s1, 0x4
    sh $v1, 0x10($v0)
    ori $v0, $zero, 0x1
    jal GetSoundPan
     sh $v0, 0x1C($s1)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1A1
    j .L801B1768
     nop
.L801B0FB8:
    lhu $v0, 0x6($s1)
    lhu $a0, 0x1A($s1)
    lh $v1, 0x2($s1)
    addu $v0, $v0, $a0
    slti $v1, $v1, 0x11
    bne $v1, $zero, .L801B1768
     sh $v0, 0x6($s1)
    lui $v1, %hi(chocobuckle_run_speed)
    lw $v1, %lo(chocobuckle_run_speed)($v1)
    lui $v0, %hi(chocobuckle_way)
    lw $v0, %lo(chocobuckle_way)($v0)
    nop
    mult $v1, $v0
    addiu $v0, $zero, -0x12C
    sh $v0, 0xE($s1)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0xC($s1)
    lui $v0, %hi(D_801DF4B4)
    lw $v0, %lo(D_801DF4B4)($v0)
    nop
    mult $v1, $v0
    addiu $a0, $s1, 0x4
    addiu $v1, $v1, 0x14
    ori $v0, $zero, 0x44
    sh $v0, 0x12($s1)
    ori $v0, $zero, 0x2
    lui $at, %hi(chocobuckle_run_speed)
    sw $v1, %lo(chocobuckle_run_speed)($at)
    sh $v0, 0x1C($s1)
    mflo $v0
    sra $v0, $v0, 12
    jal GetSoundPan
     sh $v0, 0x10($s1)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x19F
    j .L801B1768
     nop
.L801B1058:
    lh $v0, 0x6($s1)
    nop
    bgez $v0, .L801B10CC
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
    lhu $a0, 0x12($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s1)
    lhu $v1, 0x12($s1)
    addu $v0, $v0, $a0
    sh $v0, 0xE($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    lh $a0, 0x6($s1)
    subu $v1, $v1, $v0
    blez $a0, .L801B1768
     sh $v1, 0x12($s1)
    j .L801B1768
     sh $zero, 0x6($s1)
.L801B10CC:
    lui $a0, %hi(chocobuckle_target)
    lw $a0, %lo(chocobuckle_target)($a0)
    lui $v0, %hi(confusion_attacker)
    lw $v0, %lo(confusion_attacker)($v0)
    nop
    bne $a0, $v0, .L801B1120
     sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151919)
    addiu $at, $at, %lo(D_80151919)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    lui $a2, %hi(chocobuckle_target_place)
    addiu $a2, $a2, %lo(chocobuckle_target_place)
    jal GetActorBonePosition
     nop
.L801B1120:
    addu $a0, $zero, $zero
    addiu $a1, $zero, -0x17C
    ori $a2, $zero, 0x60
    jal CountChocobuckleFall
     addu $a3, $zero, $zero
    lui $v1, %hi(chocobuckle_run_speed)
    lw $v1, %lo(chocobuckle_run_speed)($v1)
    nop
    sll $v1, $v1, 1
    mult $v0, $v1
    mflo $s0
    mult $s0, $s0
    lui $v0, %hi(chocobuckle_target_place)
    lh $v0, %lo(chocobuckle_target_place)($v0)
    lh $v1, 0x4($s1)
    addiu $a0, $sp, 0x10
    sw $zero, 0x14($sp)
    subu $v0, $v0, $v1
    sw $v0, 0x10($sp)
    lui $v0, %hi(D_801DF49C)
    lh $v0, %lo(D_801DF49C)($v0)
    lh $v1, 0x8($s1)
    addu $a1, $a0, $zero
    subu $v0, $v0, $v1
    mflo $s0
    jal func_8003A08C
     sw $v0, 0x18($sp)
    addu $s2, $v0, $zero
    lui $a1, %hi(chocobuckle_way)
    addiu $a1, $a1, %lo(chocobuckle_way)
    lw $v0, 0x10($sp)
    lw $v1, 0x14($sp)
    lw $a0, 0x18($sp)
    sw $v0, 0x0($a1)
    sw $v1, 0x4($a1)
    sw $a0, 0x8($a1)
    lw $v0, 0x1C($sp)
    nop
    sw $v0, 0xC($a1)
    slt $v0, $s0, $s2
    beq $v0, $zero, .L801B1254
     addiu $a0, $s1, 0x4
    lui $v1, %hi(chocobuckle_run_speed)
    lw $v1, %lo(chocobuckle_run_speed)($v1)
    lw $v0, 0x10($sp)
    nop
    mult $v1, $v0
    addiu $v0, $zero, -0x17C
    sh $v0, 0xE($s1)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0xC($s1)
    lw $v0, 0x18($sp)
    lhu $a1, 0xE($s1)
    mult $v1, $v0
    ori $v0, $zero, 0x60
    sh $v0, 0x12($s1)
    lhu $v0, 0x6($s1)
    addiu $v1, $v1, 0x14
    lui $at, %hi(chocobuckle_run_speed)
    sw $v1, %lo(chocobuckle_run_speed)($at)
    lhu $v1, 0xE($s1)
    lhu $a2, 0x12($s1)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0x6($s1)
    sh $v1, 0xE($s1)
    mflo $v0
    sra $v0, $v0, 12
    jal GetSoundPan
     sh $v0, 0x10($s1)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x99
    j .L801B1768
     nop
.L801B1254:
    addu $a0, $zero, $zero
    addiu $a1, $zero, -0x708
    lui $a3, %hi(D_801DF49A)
    lh $a3, %lo(D_801DF49A)($a3)
    jal CountChocobuckleFall
     ori $a2, $zero, 0xDC
    addu $s0, $v0, $zero
    bne $s0, $zero, .L801B127C
     nop
    ori $s0, $zero, 0x1
.L801B127C:
    jal SquareRoot0
     addu $a0, $s2, $zero
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B1294
     nop
    break 7
.L801B1294:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B12AC
     lui $at, 0x8000
    bne $v0, $at, .L801B12AC
     nop
    break 6
.L801B12AC:
    mflo $v1
    lw $v0, 0x10($sp)
    nop
    mult $v1, $v0
    addiu $a0, $s1, 0x4
    addiu $v0, $zero, -0x708
    sh $v0, 0xE($s1)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0xC($s1)
    lw $v0, 0x18($sp)
    lhu $a1, 0xE($s1)
    mult $v1, $v0
    lhu $v1, 0x6($s1)
    ori $v0, $zero, 0xDC
    sh $v0, 0x12($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lhu $v1, 0xE($s1)
    lhu $a1, 0x12($s1)
    ori $v0, $zero, 0x3
    sh $v0, 0x1C($s1)
    addu $v1, $v1, $a1
    sh $v1, 0xE($s1)
    mflo $v0
    sra $v0, $v0, 12
    jal GetSoundPan
     sh $v0, 0x10($s1)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1A9
    j .L801B1768
     nop
.L801B1334:
    lui $a2, %hi(D_801DF49A)
    addiu $a2, $a2, %lo(D_801DF49A)
    lh $v0, 0x6($s1)
    lh $v1, 0x0($a2)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B1364
     nop
    lh $v0, 0xE($s1)
    nop
    bgez $v0, .L801B13D8
     nop
.L801B1364:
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
    lhu $a0, 0x12($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s1)
    lhu $v1, 0x12($s1)
    addu $v0, $v0, $a0
    sh $v0, 0xE($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    subu $v1, $v1, $v0
    sh $v1, 0x12($s1)
    lh $v0, 0x0($a2)
    lh $v1, 0x6($s1)
    addu $a0, $v0, $zero
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B1768
     nop
    j .L801B1768
     sh $a0, 0x6($s1)
.L801B13D8:
    jal func_80042DA8
     nop
    lui $v1, 0x3E0F
    ori $v1, $v1, 0x83E1
    mult $v0, $v1
    lui $s3, %hi(chocobuckle_way)
    addiu $s3, $s3, %lo(chocobuckle_way)
    lw $a1, 0x0($s3)
    mfhi $a0
    lui $v1, %hi(chocobuckle_creature_forward)
    lw $v1, %lo(chocobuckle_creature_forward)($v1)
    nop
    mult $a1, $v1
    lui $a3, %hi(chocobuckle_spin)
    addiu $a3, $a3, %lo(chocobuckle_spin)
    lw $a1, 0x8($s3)
    mflo $a2
    lui $v1, %hi(D_801C744C)
    lw $v1, %lo(D_801C744C)($v1)
    sra $a0, $a0, 4
    mult $a1, $v1
    sra $v1, $v0, 31
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    lui $v1, %hi(D_801DF4B0)
    lw $v1, %lo(D_801DF4B0)($v1)
    lui $a0, %hi(D_801C7448)
    lw $a0, %lo(D_801C7448)($a0)
    addiu $a1, $v0, 0x84
    addu $v1, $v1, $a0
    addu $a2, $a2, $v1
    mflo $v0
    addu $s2, $a2, $v0
    bgez $s2, .L801B1478
     sh $a1, 0x0($a3)
    subu $v0, $zero, $a1
    sh $v0, 0x0($a3)
.L801B1478:
    jal func_80042DA8
     nop
    jal func_80042DA8
     addu $s0, $v0, $zero
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $s0, $v1
    sra $v1, $s0, 31
    mfhi $a0
    sra $a0, $a0, 2
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $s0, $s0, $v1
    addiu $s0, $s0, 0x30
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x1
    mult $s0, $v0
    lui $s0, 0x6666
    mflo $v0
    lui $at, %hi(D_801DF4A4)
    sh $v0, %lo(D_801DF4A4)($at)
    jal func_80042DA8
     ori $s0, $s0, 0x6667
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    lw $v1, 0x0($s3)
    addiu $s2, $v0, 0xA0
    mult $s2, $v1
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0xC($s1)
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x190
    subu $v0, $zero, $v0
    sh $v0, 0xE($s1)
    lw $v0, 0x8($s3)
    nop
    mult $s2, $v0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x10($s1)
    mult $v0, $s0
    ori $v1, $zero, 0x4
    sh $v1, 0x1C($s1)
    sra $v1, $v0, 31
    sh $zero, 0x1E($s1)
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x46
    sh $v0, 0x12($s1)
    lhu $v0, 0x6($s1)
    lhu $a0, 0xE($s1)
    lhu $v1, 0xE($s1)
    lhu $a1, 0x12($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x6($s1)
    j .L801B1768
     sh $v1, 0xE($s1)
.L801B15E0:
    lh $v0, 0x1E($s1)
    nop
    slti $v0, $v0, 0x14
    beq $v0, $zero, .L801B1660
     ori $v0, $zero, 0x5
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
    addu $v1, $v1, $a1
    sh $v1, 0x8($s1)
    lhu $v1, 0x12($s1)
    lhu $a0, 0x12($s1)
    addu $v0, $v0, $v1
    sh $v0, 0xE($s1)
    sll $v0, $a0, 16
    sra $v0, $v0, 20
    lh $v1, 0x6($s1)
    subu $a0, $a0, $v0
    slti $v1, $v1, -0x9F
    bne $v1, $zero, .L801B1664
     sh $a0, 0x12($s1)
    addiu $v0, $zero, -0xA0
    j .L801B1664
     sh $v0, 0x6($s1)
.L801B1660:
    sh $v0, 0x1C($s1)
.L801B1664:
    lh $v1, 0x1E($s1)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L801B168C
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x2
    lui $a0, %hi(chocobuckle_target)
    lw $a0, %lo(chocobuckle_target)($a0)
    jal ShowTargetHit
     nop
.L801B168C:
    lh $v0, 0x6($s1)
    nop
    slti $v0, $v0, -0xA0
    bne $v0, $zero, .L801B1744
     nop
    jal func_80042DA8
     nop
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
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xFA
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0xE($s1)
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 1
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x32
    sh $v0, 0x12($s1)
    lhu $v0, 0x6($s1)
    lhu $a0, 0xE($s1)
    lhu $v1, 0xE($s1)
    lhu $a1, 0x12($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x6($s1)
    sh $v1, 0xE($s1)
.L801B1744:
    lhu $v0, 0x1E($s1)
    nop
    addiu $v0, $v0, 0x1
    j .L801B1768
     sh $v0, 0x1E($s1)
.L801B1758:
    ori $v0, $zero, 0x6
    sh $v0, 0x1C($s1)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1768:
    lui $a1, %hi(battle_creature_place)
    addiu $a1, $a1, %lo(battle_creature_place)
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    swl $v1, 0x7($a1)
    swr $v1, 0x4($a1)
    lh $v0, 0x1E($s1)
    nop
    slti $v0, $v0, 0x14
    beq $v0, $zero, .L801B17DC
     nop
    lui $v0, %hi(battle_creature_turn_x)
    lhu $v0, %lo(battle_creature_turn_x)($v0)
    lui $a0, %hi(chocobuckle_spin)
    lhu $a0, %lo(chocobuckle_spin)($a0)
    lui $v1, %hi(battle_creature_turn_z)
    lhu $v1, %lo(battle_creature_turn_z)($v1)
    lui $a1, %hi(D_801DF4A4)
    lhu $a1, %lo(D_801DF4A4)($a1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    lui $at, %hi(battle_creature_turn_x)
    sh $v0, %lo(battle_creature_turn_x)($at)
    lui $at, %hi(battle_creature_turn_z)
    sh $v1, %lo(battle_creature_turn_z)($at)
.L801B17DC:
    lh $v0, 0x6($s1)
    nop
    bltz $v0, .L801B183C
     nop
    lui $a0, %hi(StartChocobuckleDust)
    addiu $a0, $a0, %lo(StartChocobuckleDust)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $a2, $v0, $v1
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lhu $v1, 0x18($s1)
    ori $v0, $zero, 0x1555
    sh $v0, 0x12($a2)
    sh $v1, 0x10($a2)
.L801B183C:
    lh $v0, 0x1E($s1)
    nop
    bne $v0, $zero, .L801B189C
     nop
    lui $a0, %hi(StartChocobuckleBurst)
    addiu $a0, $a0, %lo(StartChocobuckleBurst)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $a2, $v0, $v1
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lhu $v1, 0x18($s1)
    ori $v0, $zero, 0xAAA
    sh $v0, 0x12($a2)
    sh $v1, 0x10($a2)
.L801B189C:
    lhu $v0, 0x2($s1)
    lui $v1, %hi(D_801DF49A)
    lhu $v1, %lo(D_801DF49A)($v1)
    addiu $v0, $v0, 0x1
    lui $at, %hi(model_faces_read)
    sh $v1, %lo(model_faces_read)($at)
    sh $v0, 0x2($s1)
    lw $ra, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @table m_conf 801B0000 D_801B0000
.section .rodata.D_801B0000, "a", @progbits
.globl D_801B0000
D_801B0000:
    .word .L801B0F60
    .word .L801B0FB8
    .word .L801B1058
    .word .L801B1334
    .word .L801B15E0
    .word .L801B1758
    .word .L801B1768

# @routine m_conf 801B2350 SetUpChocobuckle
# WHAT IT DOES: Sets Chocobuckle up: the creature above the attacker, the target's place and the way to it.
# HOW: Only the first target counts. When the attacker is the target itself, the way is the one the attacker looks along. The way the creature
#      looks is worked out in any case. The task ends itself.
# Entry: nothing; targets and attacker in the effect's globals. Exit: the creature runs as a task; the target, its place, the way and the first
#      speed.
.section .text.SetUpChocobuckle, "ax", @progbits
.globl SetUpChocobuckle
SetUpChocobuckle:
    addiu $sp, $sp, -0x58
    addu $v1, $zero, $zero
    addu $a0, $zero, $zero
    lui $a2, %hi(confusion_targets)
    lw $a2, %lo(confusion_targets)($a2)
    ori $a1, $zero, 0x1
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sllv $v0, $a1, $v1
.L801B2378:
    and $v0, $v0, $a2
    beq $v0, $zero, .L801B2398
     nop
    addiu $a0, $a0, 0x1
    bne $a0, $a1, .L801B2398
     nop
    lui $at, %hi(chocobuckle_target)
    sw $v1, %lo(chocobuckle_target)($at)
.L801B2398:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B2378
     sllv $v0, $a1, $v1
    lui $a0, %hi(RunChocobuckle)
    addiu $a0, $a0, %lo(RunChocobuckle)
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
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    lui $a0, %hi(confusion_attacker)
    lw $a0, %lo(confusion_attacker)($a0)
    addu $s1, $v0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    lui $a0, %hi(confusion_attacker)
    lw $a0, %lo(confusion_attacker)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151919)
    addiu $at, $at, %lo(D_80151919)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $sp, 0x10
    lui $s0, %hi(chocobuckle_target_place)
    addiu $s0, $s0, %lo(chocobuckle_target_place)
    lhu $v0, 0x12($sp)
    lui $a0, %hi(confusion_attacker)
    lw $a0, %lo(confusion_attacker)($a0)
    addiu $v0, $v0, -0x460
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
    lhu $v1, 0x0($at)
    lui $a0, %hi(chocobuckle_target)
    lw $a0, %lo(chocobuckle_target)($a0)
    ori $v0, $zero, 0x460
    sh $v0, 0x18($s1)
    ori $v0, $zero, 0x2A
    sh $v0, 0x1A($s1)
    ori $v0, $zero, 0x63
    sh $zero, 0x1C($s1)
    sh $v0, 0x1E($s1)
    sh $v1, 0x14($s1)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151919)
    addiu $at, $at, %lo(D_80151919)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s0, $zero
    lui $v0, %hi(D_801DF49A)
    lh $v0, %lo(D_801DF49A)($v0)
    nop
    bltz $v0, .L801B2524
     addiu $v0, $zero, -0x64
    lui $at, %hi(D_801DF49A)
    sh $v0, %lo(D_801DF49A)($at)
.L801B2524:
    lui $v1, %hi(confusion_attacker)
    lw $v1, %lo(confusion_attacker)($v1)
    lui $v0, %hi(chocobuckle_target)
    lw $v0, %lo(chocobuckle_target)($v0)
    nop
    beq $v1, $v0, .L801B258C
     addiu $a0, $sp, 0x18
    lh $v0, 0x0($s0)
    lh $v1, 0x4($s1)
    lui $a0, %hi(chocobuckle_way)
    addiu $a0, $a0, %lo(chocobuckle_way)
    lui $at, %hi(D_801DF4B0)
    sw $zero, %lo(D_801DF4B0)($at)
    subu $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lui $v0, %hi(D_801DF49C)
    lh $v0, %lo(D_801DF49C)($v0)
    lh $v1, 0x8($s1)
    nop
    subu $v0, $v0, $v1
    lui $at, %hi(D_801DF4B4)
    sw $v0, %lo(D_801DF4B4)($at)
    jal func_8003A08C
     addu $a1, $a0, $zero
    j .L801B25C4
     addiu $a0, $sp, 0x18
.L801B258C:
    addiu $s0, $sp, 0x20
    sh $zero, 0x18($sp)
    lhu $v0, 0x14($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x1C($sp)
    jal RotMatrix
     sh $v0, 0x1A($sp)
    lui $a1, %hi(chocobuckle_forward)
    addiu $a1, $a1, %lo(chocobuckle_forward)
    lui $a2, %hi(chocobuckle_way)
    addiu $a2, $a2, %lo(chocobuckle_way)
    jal ApplyMatrixLV
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x18
.L801B25C4:
    addiu $s0, $sp, 0x20
    addu $a1, $s0, $zero
    sh $zero, 0x18($sp)
    lhu $v1, 0x14($s1)
    ori $v0, $zero, 0x5A
    lui $at, %hi(chocobuckle_run_speed)
    sw $v0, %lo(chocobuckle_run_speed)($at)
    sh $zero, 0x1C($sp)
    jal RotMatrix
     sh $v1, 0x1A($sp)
    addu $a0, $s0, $zero
    lui $a1, %hi(chocobuckle_creature_forward)
    addiu $a1, $a1, %lo(chocobuckle_creature_forward)
    jal ApplyMatrixLV
     addu $a2, $a1, $zero
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop
