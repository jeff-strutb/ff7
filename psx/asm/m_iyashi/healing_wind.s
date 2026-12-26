# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_iyashi 801B0028 DrawHealingWindLight
# WHAT IT DOES: Draws the light the caster holds.
# HOW: It shines halfway between two of the caster's body parts and faces the camera. It grows for 10 frames, stays for 30 and shrinks for 10.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawHealingWindLight, "ax", @progbits
.globl DrawHealingWindLight
DrawHealingWindLight:
    addiu $sp, $sp, -0x70
    sw $s3, 0x64($sp)
    lui $s3, %hi(battle_camera_matrix)
    addiu $s3, $s3, %lo(battle_camera_matrix)
    addu $a0, $s3, $zero
    lui $v1, %hi(healing_wind_caster)
    lw $v1, %lo(healing_wind_caster)($v1)
    addiu $a2, $sp, 0x10
    sw $s2, 0x60($sp)
    lui $s2, %hi(actor_part_nodes)
    addiu $s2, $s2, %lo(actor_part_nodes)
    sw $ra, 0x6C($sp)
    sw $s4, 0x68($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a1, $v0, 5
    subu $a1, $a1, $v0
    sll $a1, $a1, 3
    subu $a1, $a1, $v1
    sll $a1, $a1, 2
    addu $a1, $a1, $s2
    addiu $a1, $a1, 0x270
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    jal MakeMatrixRelative
     addu $s4, $v0, $v1
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $s1, %hi(healing_wind_hand_offset)
    addiu $s1, $s1, %lo(healing_wind_hand_offset)
    addu $a0, $s1, $zero
    addiu $a1, $sp, 0x30
    addiu $s0, $sp, 0x50
    jal RotTrans
     addu $a2, $s0, $zero
    addu $a0, $s3, $zero
    lui $v1, %hi(healing_wind_caster)
    lw $v1, %lo(healing_wind_caster)($v1)
    addiu $a2, $sp, 0x10
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a1, $v0, 5
    subu $a1, $a1, $v0
    sll $a1, $a1, 3
    subu $a1, $a1, $v1
    sll $a1, $a1, 2
    addu $a1, $a1, $s2
    jal MakeMatrixRelative
     addiu $a1, $a1, 0x374
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $s1, $zero
    addiu $a1, $sp, 0x40
    jal RotTrans
     addu $a2, $s0, $zero
    lw $v0, 0x30($sp)
    lw $v1, 0x40($sp)
    nop
    addu $v0, $v0, $v1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    sh $v0, 0x8($s4)
    lw $v0, 0x34($sp)
    lw $v1, 0x44($sp)
    nop
    addu $v0, $v0, $v1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    sh $v0, 0xA($s4)
    lw $v0, 0x38($sp)
    lw $v1, 0x48($sp)
    lh $a0, 0x2($s4)
    addu $v0, $v0, $v1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    sh $v0, 0xC($s4)
    slti $v0, $a0, 0xA
    beq $v0, $zero, .L801B01B4
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $a0, 11
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    j .L801B0208
     subu $v0, $v0, $v1
.L801B01B4:
    addiu $a0, $a0, -0xA
    slti $v0, $a0, 0x1E
    bne $v0, $zero, .L801B0208
     ori $v0, $zero, 0x800
    addiu $a0, $a0, -0x1E
    slti $v0, $a0, 0xA
    beq $v0, $zero, .L801B01FC
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $a0, 11
    subu $v1, $zero, $v1
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    j .L801B0208
     addiu $v0, $v0, 0x800
.L801B01FC:
    addiu $v0, $zero, -0x1
    j .L801B0268
     sh $v0, 0x0($s4)
.L801B0208:
    addiu $a0, $s4, 0x8
    sll $a1, $v0, 16
    sra $a1, $a1, 16
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $a0, %hi(healing_wind_light_request)
    addiu $a0, $a0, %lo(healing_wind_light_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(healing_wind_next_packet)
    lw $a3, %lo(healing_wind_next_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(healing_wind_next_packet)
    sw $v0, %lo(healing_wind_next_packet)($at)
    bne $v1, $zero, .L801B0268
     nop
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B0268:
    lw $ra, 0x6C($sp)
    lw $s4, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_iyashi 801B028C DrawHealingWindTwinkle
# WHAT IT DOES: Draws one twinkle.
# HOW: A sprite that faces the camera and stays where it is. It ends after its last picture.
# Entry: nothing; the running task holds the animation, the place and the size. Exit: the packet pointer moves on.
.section .text.DrawHealingWindTwinkle, "ax", @progbits
.globl DrawHealingWindTwinkle
DrawHealingWindTwinkle:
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
    lw $v0, 0x14($s1)
    lui $s0, %hi(healing_wind_twinkle_request)
    addiu $s0, $s0, %lo(healing_wind_twinkle_request)
    sw $v0, 0x0($s0)
    lhu $v0, 0x2($s1)
    addu $a2, $zero, $zero
    lui $at, %hi(D_801B8354)
    sh $v0, %lo(D_801B8354)($at)
    lh $a1, 0x18($s1)
    jal PlaceScaledBillboard
     addiu $a0, $s1, 0x8
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(healing_wind_next_packet)
    lw $a3, %lo(healing_wind_next_packet)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(healing_wind_next_packet)
    sw $v0, %lo(healing_wind_next_packet)($at)
    bne $v1, $zero, .L801B0344
     nop
    lhu $v0, 0x2($s1)
    lw $v1, 0x14($s1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0344
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0344:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_iyashi 801B035C RunHealingWindSpiral
# WHAT IT DOES: Lets twinkles rise or sink round one target, one in each frame.
# HOW: The place goes round the target at the distance of its body and 33 down in each frame. The two kinds of twinkles take turns. After 30 frames
#      the target is healed.
# Entry: nothing; the running task holds the target, the distance and the angle. Exit: the twinkles run as tasks.
.section .text.RunHealingWindSpiral, "ax", @progbits
.globl RunHealingWindSpiral
RunHealingWindSpiral:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x48
    sw $s1, 0x3C($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x40($sp)
    sw $s0, 0x38($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0544
     addu $s0, $v0, $s1
    lui $v1, %hi(D_801B835A)
    addiu $v1, $v1, %lo(D_801B835A)
    addiu $a0, $v1, -0x2
    lhu $v0, 0x10($s0)
    addiu $a1, $sp, 0x10
    jal RotMatrixYXZ
     sh $v0, 0x0($v1)
    addiu $a0, $sp, 0x10
    addiu $a1, $s0, 0x8
    jal ApplyMatrixSV
     addiu $a2, $sp, 0x30
    lh $a0, 0x4($s0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lhu $v1, 0x30($sp)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    addu $v1, $v1, $v0
    sh $v1, 0x30($sp)
    lh $a0, 0x4($s0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lhu $v1, 0x32($sp)
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    addu $v1, $v1, $v0
    sh $v1, 0x32($sp)
    lh $a0, 0x4($s0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lhu $v1, 0x34($sp)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    lui $a0, %hi(DrawHealingWindTwinkle)
    addiu $a0, $a0, %lo(DrawHealingWindTwinkle)
    addu $v1, $v1, $v0
    jal StartEffectTask
     sh $v1, 0x34($sp)
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lwl $v0, 0x33($sp)
    lwr $v0, 0x30($sp)
    lwl $v1, 0x37($sp)
    lwr $v1, 0x34($sp)
    swl $v0, 0xB($a2)
    swr $v0, 0x8($a2)
    swl $v1, 0xF($a2)
    swr $v1, 0xC($a2)
    lhu $v0, 0x2($s0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B04DC
     nop
    lui $v0, %hi(healing_wind_twinkle_odd)
    addiu $v0, $v0, %lo(healing_wind_twinkle_odd)
    j .L801B04E8
     sw $v0, 0x14($a2)
.L801B04DC:
    lui $v0, %hi(healing_wind_twinkle_even)
    addiu $v0, $v0, %lo(healing_wind_twinkle_even)
    sw $v0, 0x14($a2)
.L801B04E8:
    ori $v0, $zero, 0x1000
    sh $v0, 0x18($a2)
    lhu $v0, 0x10($s0)
    lhu $v1, 0x12($s0)
    nop
    addu $v0, $v0, $v1
    lhu $v1, 0xA($s0)
    andi $v0, $v0, 0xFFF
    sh $v0, 0x10($s0)
    lhu $v0, 0x2($s0)
    addiu $v1, $v1, 0x21
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B0544
     sh $v1, 0xA($s0)
    lh $a0, 0x4($s0)
    jal ShowTargetHit
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0544:
    lw $ra, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine m_iyashi 801B055C DrawHealingWindFleck
# WHAT IT DOES: Draws a small sprite of four pictures at the task's place. Nothing is known to reach it.
# HOW: The pictures lie side by side in the texture, 32 dots apart from the middle on. It is drawn a little farther away than it is.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawHealingWindFleck, "ax", @progbits
.globl DrawHealingWindFleck
DrawHealingWindFleck:
    addiu $sp, $sp, -0x20
    ori $a1, $zero, 0x1000
    addiu $a2, $zero, -0x80
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_801B8364)
    addiu $s0, $s0, %lo(D_801B8364)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    addiu $a0, $s1, 0x8
    sll $v0, $v0, 5
    addiu $v0, $v0, -0x80
    jal PlaceScaledBillboard
     sb $v0, 0x0($s0)
    addiu $a0, $s0, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(healing_wind_next_packet)
    lw $a3, %lo(healing_wind_next_packet)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(healing_wind_next_packet)
    sw $v0, %lo(healing_wind_next_packet)($at)
    bne $v1, $zero, .L801B060C
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L801B060C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B060C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_iyashi 801B0624 DrawHealingWindRibbon
# WHAT IT DOES: Draws one ribbon.
# HOW: Half clear faces stand upright between the last places of its trail. It is as long as its age, up to eight places, and gets shorter from
#      age 13 on. The end is widest and darkest; each place on it gets narrower and brighter.
# Entry: the ribbon. Exit: the packet pointer moves on.
.section .text.DrawHealingWindRibbon, "ax", @progbits
.globl DrawHealingWindRibbon
DrawHealingWindRibbon:
    addiu $sp, $sp, -0x70
    sw $s6, 0x68($sp)
    addu $s6, $a0, $zero
    sw $ra, 0x6C($sp)
    sw $s5, 0x64($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    lh $v1, 0x8($s6)
    nop
    slti $v0, $v1, 0x9
    beq $v0, $zero, .L801B0668
     lui $s2, 0x3A00
    j .L801B0684
     addu $s4, $v1, $zero
.L801B0668:
    slti $v0, $v1, 0xD
    bne $v0, $zero, .L801B0684
     ori $s4, $zero, 0x8
    slti $v0, $v1, 0x15
    beq $v0, $zero, .L801B0800
     ori $v0, $zero, 0x14
    subu $s4, $v0, $v1
.L801B0684:
    slti $v0, $s4, 0x2
    bne $v0, $zero, .L801B0800
     nop
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    sll $v0, $s4, 2
    addu $v0, $v0, $s4
    sll $s1, $v0, 2
    lh $v0, 0x2($s6)
    ori $s5, $zero, 0x1
    subu $v0, $v0, $s4
    andi $s3, $v0, 0x7
    slt $v0, $s5, $s4
    beq $v0, $zero, .L801B0800
     sll $v1, $s3, 3
.L801B06D0:
    addu $v1, $s6, $v1
    lhu $v0, 0x1C($v1)
    nop
    sh $v0, 0x30($sp)
    sh $v0, 0x28($sp)
    lhu $v0, 0x1E($v1)
    addiu $a0, $sp, 0x28
    subu $v0, $v0, $s1
    sh $v0, 0x2A($sp)
    lhu $v0, 0x1E($v1)
    addiu $a1, $sp, 0x30
    addu $v0, $v0, $s1
    sh $v0, 0x32($sp)
    addiu $v0, $s3, 0x1
    lhu $v1, 0x20($v1)
    andi $s3, $v0, 0x7
    sh $v1, 0x34($sp)
    sh $v1, 0x2C($sp)
    sll $v1, $s3, 3
    addu $v1, $s6, $v1
    lhu $v0, 0x1C($v1)
    addiu $a2, $sp, 0x38
    sh $v0, 0x40($sp)
    sh $v0, 0x38($sp)
    lhu $v0, 0x1E($v1)
    addiu $s1, $s1, -0x14
    subu $v0, $v0, $s1
    sh $v0, 0x3A($sp)
    lhu $v0, 0x1E($v1)
    lui $s0, %hi(healing_wind_next_packet)
    lw $s0, %lo(healing_wind_next_packet)($s0)
    addu $v0, $v0, $s1
    sh $v0, 0x42($sp)
    lhu $v0, 0x20($v1)
    addiu $a3, $sp, 0x40
    sh $v0, 0x44($sp)
    sh $v0, 0x3C($sp)
    addiu $v0, $s0, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $s0, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s0, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s0, 0x20
    sw $v0, 0x1C($sp)
    addiu $v0, $sp, 0x48
    sw $v0, 0x20($sp)
    addiu $v0, $sp, 0x4C
    jal RotAverage4
     sw $v0, 0x24($sp)
    addu $a0, $v0, $zero
    blez $a0, .L801B07F4
     addiu $s5, $s5, 0x1
    lui $v0, 0x10
    ori $v0, $v0, 0x1010
    sw $s2, 0xC($s0)
    sw $s2, 0x4($s0)
    addu $s2, $s2, $v0
    addu $a1, $s0, $zero
    lui $v0, 0x800
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    sw $v0, 0x0($s0)
    sw $s2, 0x1C($s0)
    sw $s2, 0x14($s0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s0, 0x24
    lui $at, %hi(healing_wind_next_packet)
    sw $v0, %lo(healing_wind_next_packet)($at)
.L801B07F4:
    slt $v0, $s5, $s4
    bne $v0, $zero, .L801B06D0
     sll $v1, $s3, 3
.L801B0800:
    lw $ra, 0x6C($sp)
    lw $s6, 0x68($sp)
    lw $s5, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_iyashi 801B082C MoveHealingWindRibbon
# WHAT IT DOES: Moves one ribbon and draws it.
# HOW: Its way from the caster is turned by its angle and written into the trail. Each frame the angle grows, a quarter of the width and an eighth of
#      the height go. After 20 frames the ribbon is free.
# Entry: the ribbon. Exit: its trail has one more place.
.section .text.MoveHealingWindRibbon, "ax", @progbits
.globl MoveHealingWindRibbon
MoveHealingWindRibbon:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x40
    sw $s0, 0x38($sp)
    addu $s0, $a0, $zero
    bne $v0, $zero, .L801B095C
     sw $ra, 0x3C($sp)
    lui $v1, %hi(D_801B8372)
    addiu $v1, $v1, %lo(D_801B8372)
    addiu $a0, $v1, -0x2
    lhu $v0, 0x4($s0)
    addiu $a1, $sp, 0x10
    jal RotMatrixYXZ
     sh $v0, 0x0($v1)
    addiu $a0, $sp, 0x10
    lh $a2, 0x2($s0)
    addiu $a1, $s0, 0xC
    sll $a2, $a2, 3
    addiu $a2, $a2, 0x1C
    jal ApplyMatrixSV
     addu $a2, $s0, $a2
    lh $v1, 0x2($s0)
    lui $a1, %hi(healing_wind_caster_place)
    lw $a1, %lo(healing_wind_caster_place)($a1)
    sll $v1, $v1, 3
    addu $v1, $s0, $v1
    lhu $v0, 0x1C($v1)
    lhu $a0, 0x0($a1)
    nop
    addu $v0, $v0, $a0
    sh $v0, 0x1C($v1)
    lh $v1, 0x2($s0)
    lhu $a0, 0x2($a1)
    sll $v1, $v1, 3
    addu $v1, $s0, $v1
    lhu $v0, 0x1E($v1)
    nop
    addu $v0, $v0, $a0
    sh $v0, 0x1E($v1)
    lh $v1, 0x2($s0)
    lhu $a0, 0x4($a1)
    sll $v1, $v1, 3
    addu $v1, $s0, $v1
    lhu $v0, 0x20($v1)
    nop
    addu $v0, $v0, $a0
    sh $v0, 0x20($v1)
    lhu $v0, 0x2($s0)
    lhu $v1, 0x4($s0)
    lhu $a0, 0x6($s0)
    lhu $a1, 0xE($s0)
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0x7
    addu $v1, $v1, $a0
    andi $v1, $v1, 0xFFF
    sh $v1, 0x4($s0)
    sll $v1, $a1, 16
    lhu $a0, 0xC($s0)
    sra $v1, $v1, 19
    sh $v0, 0x2($s0)
    sll $v0, $a0, 16
    sra $v0, $v0, 18
    subu $a0, $a0, $v0
    lhu $v0, 0x8($s0)
    subu $a1, $a1, $v1
    sh $a1, 0xE($s0)
    sh $a0, 0xC($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x8($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x14
    bne $v0, $zero, .L801B095C
     nop
    j .L801B0964
     sh $zero, 0x0($s0)
.L801B095C:
    jal DrawHealingWindRibbon
     addu $a0, $s0, $zero
.L801B0964:
    lw $ra, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_iyashi 801B0978 RunHealingWindRibbons
# WHAT IT DOES: Moves and draws all ribbons in use.
# HOW: The task ends when none is left.
# Entry: nothing; the running task. Exit: as said.
.section .text.RunHealingWindRibbons, "ax", @progbits
.globl RunHealingWindRibbons
RunHealingWindRibbons:
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s1, 0x14($sp)
    lui $s1, %hi(healing_wind_ribbons)
    addiu $s1, $s1, %lo(healing_wind_ribbons)
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
.L801B09C0:
    lui $at, %hi(healing_wind_ribbons)
    addiu $at, $at, %lo(healing_wind_ribbons)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B09E8
     addiu $s0, $s0, 0x5C
    jal MoveHealingWindRibbon
     addu $a0, $s1, $zero
    addiu $s3, $s3, 0x1
.L801B09E8:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x64
    bne $v0, $zero, .L801B09C0
     addiu $s1, $s1, 0x5C
    bne $s3, $zero, .L801B0A04
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B0A04:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_iyashi 801B0A28 TakeHealingWindRibbon
# WHAT IT DOES: Takes a free ribbon.
# HOW: Goes through the list from its start.
# Entry: nothing. Exit: the ribbon, or 0 when all are in use.
.section .text.TakeHealingWindRibbon, "ax", @progbits
.globl TakeHealingWindRibbon
TakeHealingWindRibbon:
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    lui $a0, %hi(healing_wind_ribbons)
    addiu $a0, $a0, %lo(healing_wind_ribbons)
    addu $v1, $a0, $zero
.L801B0A3C:
    lh $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L801B0A54
     addu $v0, $a0, $zero
    j .L801B0A6C
     sh $a2, 0x0($v1)
.L801B0A54:
    addiu $a0, $a0, 0x5C
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x64
    bne $v0, $zero, .L801B0A3C
     addiu $v1, $v1, 0x5C
    addu $v0, $zero, $zero
.L801B0A6C:
    jr $ra
     nop

# @routine m_iyashi 801B0A74 RunHealingWind
# WHAT IT DOES: Runs Healing Wind.
# HOW: The sound at once, the light and the ribbons from frame 11 on, a spiral of twinkles for each target in frame 52. For 80 frames every fourth
#      starts a ribbon with an angle by chance; the later it is, the farther and higher it begins. It ends in frame 91.
# Entry: nothing; the running task counts the frames. Exit: the parts run as tasks.
.section .text.RunHealingWind, "ax", @progbits
.globl RunHealingWind
RunHealingWind:
    addiu $sp, $sp, -0x68
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x64($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0CE0
     addu $s4, $v0, $v1
    lh $s3, 0x2($s4)
    nop
    bne $s3, $zero, .L801B0B10
     ori $v0, $zero, 0xB
    lui $v1, %hi(healing_wind_caster)
    lw $v1, %lo(healing_wind_caster)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(D_80151A4C)
    addiu $v0, $v0, %lo(D_80151A4C)
    jal GetSoundPan
     addu $a0, $a0, $v0
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x22
    ori $v0, $zero, 0xB
.L801B0B10:
    bne $s3, $v0, .L801B0B3C
     ori $v0, $zero, 0x34
    lui $a0, %hi(DrawHealingWindLight)
    addiu $a0, $a0, %lo(DrawHealingWindLight)
    jal StartEffectTask
     nop
    lui $a0, %hi(RunHealingWindRibbons)
    addiu $a0, $a0, %lo(RunHealingWindRibbons)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x34
.L801B0B3C:
    bne $s3, $v0, .L801B0BD4
     slti $v0, $s3, 0xB
    addu $s1, $zero, $zero
    addu $s2, $zero, $zero
.L801B0B4C:
    lui $v0, %hi(healing_wind_targets)
    lw $v0, %lo(healing_wind_targets)($v0)
    nop
    srav $v0, $v0, $s1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0BC0
     nop
    lui $a0, %hi(RunHealingWindSpiral)
    addiu $a0, $a0, %lo(RunHealingWindSpiral)
    jal StartEffectTask
     nop
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    sh $s1, 0x4($s0)
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $s2
    lhu $v1, 0x0($at)
    addiu $v0, $zero, -0x3E8
    sh $v0, 0xA($s0)
    sh $zero, 0xC($s0)
    jal func_80042DA8
     sh $v1, 0x8($s0)
    andi $v0, $v0, 0xFFF
    sh $v0, 0x10($s0)
    ori $v0, $zero, 0x200
    sh $v0, 0x12($s0)
.L801B0BC0:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L801B0B4C
     addiu $s2, $s2, 0xB9C
    slti $v0, $s3, 0xB
.L801B0BD4:
    bne $v0, $zero, .L801B0CBC
     addiu $s3, $s3, -0xB
    slti $v0, $s3, 0x50
    beq $v0, $zero, .L801B0CBC
     andi $v0, $s3, 0x3
    bne $v0, $zero, .L801B0CBC
     nop
    jal TakeHealingWindRibbon
     nop
    addu $s2, $v0, $zero
    beq $s2, $zero, .L801B0CBC
     sll $s1, $s3, 1
    addu $s1, $s1, $s3
    sll $s0, $s1, 3
    addu $s0, $s0, $s3
    addiu $s0, $s0, 0x3E8
    sll $s1, $s1, 1
    jal func_80042DA8
     addiu $s1, $s1, 0x1F4
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B0C30
     nop
    break 7
.L801B0C30:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B0C48
     lui $at, 0x8000
    bne $v0, $at, .L801B0C48
     nop
    break 6
.L801B0C48:
    mfhi $v1
    nop
    addu $v1, $v1, $s0
    jal func_80042DA8
     sh $v1, 0xC($s2)
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B0C6C
     nop
    break 7
.L801B0C6C:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B0C84
     lui $at, 0x8000
    bne $v0, $at, .L801B0C84
     nop
    break 6
.L801B0C84:
    mfhi $v1
    sh $zero, 0x10($s2)
    subu $v1, $zero, $v1
    subu $v1, $v1, $s1
    jal func_80042DA8
     sh $v1, 0xE($s2)
    andi $v0, $v0, 0xFFF
    jal func_80042DA8
     sh $v0, 0x4($s2)
    andi $v0, $v0, 0x3F
    addiu $v0, $v0, 0x80
    sh $v0, 0x6($s2)
    sh $zero, 0x2($s2)
    sh $zero, 0x8($s2)
.L801B0CBC:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x5B
    bne $v1, $v0, .L801B0CD0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B0CD0:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B0CE0:
    lw $ra, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_iyashi 801B0D04 SwapHealingWindPackets
# WHAT IT DOES: Gives the effect its packet memory anew in every frame.
# HOW: Two halves take turns, as one is still being drawn while the other is filled. It ends when no other task is left.
# Entry: nothing; the running task holds which half is next. Exit: the packet pointer.
.section .text.SwapHealingWindPackets, "ax", @progbits
.globl SwapHealingWindPackets
SwapHealingWindPackets:
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(healing_wind_packets)
    addiu $a0, $a0, %lo(healing_wind_packets)
    sll $v0, $v0, 5
    addu $a1, $v0, $v1
    lh $v0, 0x2($a1)
    lui $v1, %hi(effect_task_count)
    lh $v1, %lo(effect_task_count)($v1)
    sll $v0, $v0, 16
    addu $v0, $v0, $a0
    slti $v1, $v1, 0x2
    lui $at, %hi(healing_wind_next_packet)
    sw $v0, %lo(healing_wind_next_packet)($at)
    beq $v1, $zero, .L801B0D50
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($a1)
.L801B0D50:
    lhu $v0, 0x2($a1)
    nop
    xori $v0, $v0, 0x1
    jr $ra
     sh $v0, 0x2($a1)

# @routine m_iyashi 801B0D64 StartHealingWind
# WHAT IT DOES: Starts Healing Wind: its textures, its packets, its timetable and its lists.
# HOW: All ribbons are free at first.
# Entry: the targets, one bit for each actor; the caster. Exit: the running tasks, the caster and his place.
.section .text.StartHealingWind, "ax", @progbits
.globl StartHealingWind
StartHealingWind:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    lui $a0, %hi(healing_wind_textures)
    addiu $a0, $a0, %lo(healing_wind_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(SwapHealingWindPackets)
    addiu $a0, $a0, %lo(SwapHealingWindPackets)
    jal StartEffectTask
     nop
    lui $a0, %hi(RunHealingWind)
    addiu $a0, $a0, %lo(RunHealingWind)
    jal StartEffectTask
     nop
    ori $a1, $zero, 0x2394
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $v1, %hi(battleModels)
    addiu $v1, $v1, %lo(battleModels)
    addu $a0, $v0, $v1
    addu $v1, $v1, $v0
    addiu $v1, $v1, 0x168
    lui $at, %hi(healing_wind_targets)
    sw $s1, %lo(healing_wind_targets)($at)
    lui $at, %hi(healing_wind_caster)
    sw $s0, %lo(healing_wind_caster)($at)
    lui $at, %hi(healing_wind_caster_state)
    sw $a0, %lo(healing_wind_caster_state)($at)
    lui $at, %hi(healing_wind_caster_place)
    sw $v1, %lo(healing_wind_caster_place)($at)
.L801B0E08:
    lui $at, %hi(healing_wind_ribbons)
    addiu $at, $at, %lo(healing_wind_ribbons)
    addu $at, $at, $a1
    sh $zero, 0x0($at)
    addiu $a1, $a1, -0x5C
    bgez $a1, .L801B0E08
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
