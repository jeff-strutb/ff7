# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_thundg1 801B002C DrawBolt3OneBolt
# WHAT IT DOES: Draws the stroke of lightning.
# HOW: A sprite that faces the camera. It has its full width at once and fades in eight frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawBolt3OneBolt, "ax", @progbits
.globl DrawBolt3OneBolt
DrawBolt3OneBolt:
    addiu $sp, $sp, -0x30
    sw $ra, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    lui $a2, %hi(D_801B0000)
    addiu $a2, $a2, %lo(D_801B0000)
    lw $v1, 0x0($a2)
    lw $a0, 0x4($a2)
    lw $a1, 0x8($a2)
    sw $v1, 0x10($sp)
    sw $a0, 0x14($sp)
    sw $a1, 0x18($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    bgez $v1, .L801B0094
     ori $v0, $zero, 0x100
    lui $at, %hi(bolt_3_stroke_matrix)
    sh $v0, %lo(bolt_3_stroke_matrix)($at)
    j .L801B00F0
     addiu $a0, $s1, 0x8
.L801B0094:
    bgtz $v1, .L801B00B0
     addiu $v1, $v1, -0x1
    ori $v0, $zero, 0x2500
    lui $at, %hi(bolt_3_stroke_matrix)
    sh $v0, %lo(bolt_3_stroke_matrix)($at)
    j .L801B00F0
     addiu $a0, $s1, 0x8
.L801B00B0:
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B00E0
     sll $v0, $v1, 4
    addiu $v1, $zero, -0x80
    subu $v1, $v1, $v0
    ori $v0, $zero, 0x2500
    lui $at, %hi(bolt_3_stroke_matrix)
    sh $v0, %lo(bolt_3_stroke_matrix)($at)
    sb $v1, 0x16($sp)
    sb $v1, 0x15($sp)
    j .L801B00EC
     sb $v1, 0x14($sp)
.L801B00E0:
    addiu $v0, $zero, -0x1
    j .L801B015C
     sh $v0, 0x0($s1)
.L801B00EC:
    addiu $a0, $s1, 0x8
.L801B00F0:
    lui $s0, %hi(bolt_3_stroke_matrix)
    addiu $s0, $s0, %lo(bolt_3_stroke_matrix)
    lh $a1, 0x18($s1)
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
    lui $a3, %hi(bolt_3_packet_pointer)
    lw $a3, %lo(bolt_3_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(bolt_3_packet_pointer)
    sw $v0, %lo(bolt_3_packet_pointer)($at)
    bne $v1, $zero, .L801B015C
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B015C:
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_thundg1 801B0174 DrawBolt3OneStone
# WHAT IT DOES: Draws one stone with its shadow and moves it on.
# HOW: It falls, turning. When it touches the ground it jumps up again with a quarter of its speed, and the rest of its movement is halved. From then
#      on it fades and ends after eight frames.
# Entry: nothing; the running task is the stone. Exit: the packet pointer moves on.
.section .text.DrawBolt3OneStone, "ax", @progbits
.globl DrawBolt3OneStone
DrawBolt3OneStone:
    addiu $sp, $sp, -0x60
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x0($s1)
    nop
    bgtz $v0, .L801B01C8
     ori $v0, $zero, 0x88
    ori $v0, $zero, 0x80
    lui $at, %hi(D_801D3C08)
    sw $v0, %lo(D_801D3C08)($at)
    lui $at, %hi(D_801D3C0E)
    sh $zero, %lo(D_801D3C0E)($at)
    j .L801B01E4
     nop
.L801B01C8:
    lui $at, %hi(D_801D3C08)
    sw $v0, %lo(D_801D3C08)($at)
    lh $v0, 0x2($s1)
    nop
    sll $v0, $v0, 9
    lui $at, %hi(D_801D3C0E)
    sh $v0, %lo(D_801D3C0E)($at)
.L801B01E4:
    lbu $v0, 0x14($s1)
    nop
    sll $v0, $v0, 4
    sh $v0, 0x40($sp)
    lbu $v0, 0x15($s1)
    addiu $a0, $sp, 0x40
    sll $v0, $v0, 4
    sh $v0, 0x42($sp)
    lbu $v0, 0x16($s1)
    addiu $a1, $sp, 0x10
    sll $v0, $v0, 4
    jal RotMatrixYXZ
     sh $v0, 0x44($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addiu $a0, $sp, 0x10
    sw $v0, 0x2C($sp)
    lh $v0, 0x1C($s1)
    addiu $a1, $sp, 0x30
    sw $v0, 0x38($sp)
    sw $v0, 0x34($sp)
    jal ScaleMatrix
     sw $v0, 0x30($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(bolt_3_stone_request)
    addiu $a0, $a0, %lo(bolt_3_stone_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(bolt_3_packet_pointer)
    lw $a3, %lo(bolt_3_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s0, $zero
    lui $v1, %hi(D_801D3C38)
    addiu $v1, $v1, %lo(D_801D3C38)
    lh $a2, 0x4($s1)
    addiu $a1, $v1, -0x14
    lui $at, %hi(D_801D3C3C)
    sw $zero, %lo(D_801D3C3C)($at)
    lui $at, %hi(bolt_3_packet_pointer)
    sw $v0, %lo(bolt_3_packet_pointer)($at)
    sw $a2, 0x0($v1)
    lh $v1, 0x8($s1)
    nop
    lui $at, %hi(D_801D3C40)
    sw $v1, %lo(D_801D3C40)($at)
    jal CompMatrix
     addiu $a2, $sp, 0x10
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $v1, %hi(D_801D3C1E)
    addiu $v1, $v1, %lo(D_801D3C1E)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0x1
    lui $a3, %hi(bolt_3_packet_pointer)
    lw $a3, %lo(bolt_3_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(D_801D3C0E)
    lhu $v0, %lo(D_801D3C0E)($v0)
    addiu $a1, $a1, 0x4078
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(bolt_3_packet_pointer)
    sw $v0, %lo(bolt_3_packet_pointer)($at)
    bne $v1, $zero, .L801B0478
     nop
    lh $v0, 0x0($s1)
    nop
    blez $v0, .L801B038C
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L801B038C
     nop
    addiu $v0, $zero, -0x1
    j .L801B0478
     sh $v0, 0x0($s1)
.L801B038C:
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
    lh $v1, 0x6($s1)
    addiu $v0, $v0, 0x1E
    sh $v0, 0xE($s1)
    blez $v1, .L801B0448
     addu $v0, $v1, $zero
    lh $v1, 0xE($s1)
    subu $v0, $zero, $v0
    sh $v0, 0x6($s1)
    subu $v0, $zero, $v1
    bgez $v0, .L801B03F0
     nop
    addiu $v0, $v0, 0x3
.L801B03F0:
    lhu $a0, 0x0($s1)
    sra $v0, $v0, 2
    sh $v0, 0xE($s1)
    lhu $v0, 0xC($s1)
    lhu $v1, 0x10($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    sll $v1, $v1, 16
    sh $v0, 0xC($s1)
    lbu $v0, 0x18($s1)
    sra $v1, $v1, 17
    sh $v1, 0x10($s1)
    lbu $v1, 0x1A($s1)
    addiu $a0, $a0, 0x1
    sh $a0, 0x0($s1)
    srl $v0, $v0, 1
    sb $v0, 0x18($s1)
    lbu $v0, 0x19($s1)
    srl $v1, $v1, 1
    sb $v1, 0x1A($s1)
    srl $v0, $v0, 1
    sb $v0, 0x19($s1)
.L801B0448:
    lbu $v0, 0x14($s1)
    lbu $v1, 0x18($s1)
    lbu $a0, 0x19($s1)
    lbu $a1, 0x1A($s1)
    addu $v0, $v0, $v1
    sb $v0, 0x14($s1)
    lbu $v0, 0x15($s1)
    lbu $v1, 0x16($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sb $v0, 0x15($s1)
    sb $v1, 0x16($s1)
.L801B0478:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_thundg1 801B0490 DrawBolt3OneSpark
# WHAT IT DOES: Draws one spark until its animation ends.
# HOW: Its frame counts in steps of 1/256; a whole picture is added in each frame.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawBolt3OneSpark, "ax", @progbits
.globl DrawBolt3OneSpark
DrawBolt3OneSpark:
    addiu $sp, $sp, -0x20
    ori $a1, $zero, 0x2000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_801D3C4C)
    addiu $s0, $s0, %lo(D_801D3C4C)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    addiu $a0, $s1, 0x8
    sll $v0, $v0, 16
    sra $v0, $v0, 24
    jal PlaceScaledBillboard
     sh $v0, 0x0($s0)
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(bolt_3_packet_pointer)
    lw $a3, %lo(bolt_3_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(bolt_3_packet_pointer)
    sw $v0, %lo(bolt_3_packet_pointer)($at)
    bne $v1, $zero, .L801B0544
     nop
    lhu $v0, 0x2($s1)
    lui $v1, %hi(D_801D16FC)
    lw $v1, %lo(D_801D16FC)($v1)
    addiu $v0, $v0, 0x100
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 24
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0544
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0544:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_thundg1 801B055C DrawBolt3OneDome
# WHAT IT DOES: Draws the dome of light over the target.
# HOW: A model that grows all the time to almost 2.5 times its size. Its texture changes in 16 steps: one bit moves it sideways, two bits down, and
#      the last takes the next texture page. It stays for 15 frames and fades in eight more.
# Entry: nothing; the running task holds the place and the turn. Exit: the packet pointer moves on.
.section .text.DrawBolt3OneDome, "ax", @progbits
.globl DrawBolt3OneDome
DrawBolt3OneDome:
    addiu $sp, $sp, -0x50
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lhu $v1, 0x2($s0)
    lui $a1, 0xB216
    andi $v1, $v1, 0xF
    sll $a0, $v1, 16
    andi $v1, $v1, 0x1
    sll $v1, $v1, 7
    srl $v0, $a0, 3
    andi $v0, $v0, 0xC000
    or $v1, $v1, $v0
    sra $a0, $a0, 19
    ori $a0, $a0, 0x20
    lui $at, %hi(D_801D3C58)
    sh $v1, %lo(D_801D3C58)($at)
    lui $at, %hi(D_801D3C5C)
    sh $a0, %lo(D_801D3C5C)($at)
    lh $v0, 0x2($s0)
    ori $a1, $a1, 0x42C9
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 11
    mult $v1, $a1
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sw $v0, 0x38($sp)
    sw $v0, 0x34($sp)
    sw $v0, 0x30($sp)
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L801B0618
     ori $v0, $zero, 0x80
    lui $at, %hi(D_801D3C5A)
    sh $v0, %lo(D_801D3C5A)($at)
    j .L801B065C
     addiu $a0, $s0, 0x10
.L801B0618:
    addiu $v1, $v1, -0xF
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B0650
     sll $v0, $v1, 7
    subu $v0, $zero, $v0
    bgez $v0, .L801B0638
     addiu $a0, $s0, 0x10
    addiu $v0, $v0, 0x7
.L801B0638:
    sra $v0, $v0, 3
    addiu $v0, $v0, 0x80
    lui $at, %hi(D_801D3C5A)
    sh $v0, %lo(D_801D3C5A)($at)
    j .L801B065C
     nop
.L801B0650:
    addiu $v0, $zero, -0x1
    j .L801B0710
     sh $v0, 0x0($s0)
.L801B065C:
    jal RotMatrixYXZ
     addiu $a1, $sp, 0x10
    lh $v0, 0x8($s0)
    nop
    sw $v0, 0x24($sp)
    lh $v0, 0xA($s0)
    addiu $a0, $sp, 0x10
    sw $v0, 0x28($sp)
    lh $v0, 0xC($s0)
    addiu $a1, $sp, 0x30
    jal ScaleMatrix
     sw $v0, 0x2C($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addiu $a1, $sp, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(bolt_3_dome_request)
    addiu $a0, $a0, %lo(bolt_3_dome_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(bolt_3_packet_pointer)
    lw $a3, %lo(bolt_3_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(bolt_3_packet_pointer)
    sw $v0, %lo(bolt_3_packet_pointer)($at)
    bne $v1, $zero, .L801B0710
     nop
    lhu $a0, 0x10($s0)
    lhu $a1, 0x12($s0)
    lhu $v0, 0x2($s0)
    lhu $v1, 0x14($s0)
    addiu $v0, $v0, 0x1
    sh $a0, 0x10($s0)
    sh $a1, 0x12($s0)
    sh $v1, 0x14($s0)
    sh $v0, 0x2($s0)
.L801B0710:
    lw $ra, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_thundg1 801B0724 DrawBolt3OneRing
# WHAT IT DOES: Draws the ring of light on the ground.
# HOW: A model that lies flat and grows from nothing to almost six times its size. It stays for eight frames and fades in eight more.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawBolt3OneRing, "ax", @progbits
.globl DrawBolt3OneRing
DrawBolt3OneRing:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s0, 0x30($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B076C
     ori $v0, $zero, 0x80
    lui $at, %hi(D_801D3C6A)
    sh $v0, %lo(D_801D3C6A)($at)
    j .L801B07B0
     nop
.L801B076C:
    addiu $v1, $v1, -0x8
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B07A4
     sll $v0, $v1, 7
    subu $v0, $zero, $v0
    bgez $v0, .L801B078C
     nop
    addiu $v0, $v0, 0x7
.L801B078C:
    sra $v0, $v0, 3
    addiu $v0, $v0, 0x80
    lui $at, %hi(D_801D3C6A)
    sh $v0, %lo(D_801D3C6A)($at)
    j .L801B07B0
     nop
.L801B07A4:
    addiu $v0, $zero, -0x1
    j .L801B087C
     sh $v0, 0x0($s0)
.L801B07B0:
    lh $v1, 0x2($s0)
    lui $a1, %hi(bolt_3_ring_matrix)
    addiu $a1, $a1, %lo(bolt_3_ring_matrix)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 9
    addu $v1, $v0, $zero
    subu $v0, $zero, $v0
    lui $at, %hi(D_801D3C7E)
    sh $v1, %lo(D_801D3C7E)($at)
    sh $v1, 0x0($a1)
    lui $at, %hi(D_801D3C7A)
    sh $v0, %lo(D_801D3C7A)($at)
    lh $v0, 0x8($s0)
    nop
    lui $at, %hi(D_801D3C84)
    sw $v0, %lo(D_801D3C84)($at)
    lh $v0, 0xA($s0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $at, %hi(D_801D3C88)
    sw $v0, %lo(D_801D3C88)($at)
    lh $v0, 0xC($s0)
    nop
    lui $at, %hi(D_801D3C8C)
    sw $v0, %lo(D_801D3C8C)($at)
    jal CompMatrix
     addiu $a2, $sp, 0x10
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(bolt_3_ring_request)
    addiu $a0, $a0, %lo(bolt_3_ring_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(bolt_3_packet_pointer)
    lw $a3, %lo(bolt_3_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(bolt_3_packet_pointer)
    sw $v0, %lo(bolt_3_packet_pointer)($at)
    bne $v1, $zero, .L801B087C
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B087C:
    lw $ra, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_thundg1 801B0890 RunBolt3One
# WHAT IT DOES: Runs Bolt 3 on one target frame by frame.
# HOW: Frame 0 makes the stage dark. The stroke starts in frame 4 on the ground under the target; ages count from there. At age 2 ten stones, the
#      dome and the ring start, at age 4 the battle is told of the hit. For 16 frames three puffs of dust come up to 800 away, and for 15 frames one
#      spark up to 1000 from the middle. At age 30 the stage gets its light back and the task ends.
# Entry: nothing; the running task holds the target and its middle. Exit: the tasks it starts.
.section .text.RunBolt3One, "ax", @progbits
.globl RunBolt3One
RunBolt3One:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x38
    sw $s0, 0x18($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0DE4
     addu $s3, $v0, $s0
    lh $v0, 0x2($s3)
    nop
    bne $v0, $zero, .L801B0914
     addiu $s5, $v0, -0x4
    ori $a0, $zero, 0x800
    jal FadeStageBrightness
     ori $a1, $zero, 0x4
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lh $v0, 0x2($s3)
    nop
    addiu $s5, $v0, -0x4
.L801B0914:
    bne $s5, $zero, .L801B0990
     ori $v0, $zero, 0x4
    lui $a0, %hi(DrawBolt3OneBolt)
    addiu $a0, $a0, %lo(DrawBolt3OneBolt)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x8($s3)
    addu $s1, $v0, $s0
    sh $zero, 0xA($s1)
    sh $v1, 0x8($s1)
    lhu $v0, 0xC($s3)
    nop
    sh $v0, 0xC($s1)
    lh $a0, 0x4($s3)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    subu $v0, $zero, $v0
    sh $v0, 0x18($s1)
    ori $v0, $zero, 0x4
.L801B0990:
    bne $s5, $v0, .L801B09A8
     ori $v0, $zero, 0x2
    lh $a0, 0x4($s3)
    jal ShowTargetHit
     nop
    ori $v0, $zero, 0x2
.L801B09A8:
    bne $s5, $v0, .L801B0B80
     sltiu $v0, $s5, 0x10
    addu $s2, $zero, $zero
    lui $s4, 0x51EB
    ori $s4, $s4, 0x851F
    lui $s1, 0x6666
    ori $s1, $s1, 0x6667
.L801B09C4:
    lui $a0, %hi(DrawBolt3OneStone)
    addiu $a0, $a0, %lo(DrawBolt3OneStone)
    jal StartEffectTask
     addiu $s2, $s2, 0x1
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    lhu $v1, 0x8($s3)
    addu $s0, $s0, $v0
    sh $zero, 0x6($s0)
    sh $v1, 0x4($s0)
    lhu $v0, 0xC($s3)
    jal func_80042BE0
     sh $v0, 0x8($s0)
    mult $v0, $s4
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x64
    jal func_80042BE0
     sh $v0, 0xC($s0)
    mult $v0, $s4
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xC8
    subu $v0, $zero, $v0
    jal func_80042BE0
     sh $v0, 0xE($s0)
    mult $v0, $s4
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x64
    jal func_80042BE0
     sh $v0, 0x10($s0)
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x14
    jal func_80042BE0
     sb $v0, 0x18($s0)
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xA
    jal func_80042BE0
     sb $v0, 0x19($s0)
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 2
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x5
    jal func_80042BE0
     sb $v0, 0x1A($s0)
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    sra $a0, $v0, 31
    sh $zero, 0x0($s0)
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 12
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 9
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x200
    sh $v0, 0x1C($s0)
    slti $v0, $s2, 0xA
    bne $v0, $zero, .L801B09C4
     sltiu $v0, $s5, 0x10
.L801B0B80:
    beq $v0, $zero, .L801B0C38
     addiu $v0, $s5, -0x1
    addu $s2, $zero, $zero
    lui $s0, 0x51EB
    ori $s0, $s0, 0x851F
.L801B0B94:
    jal func_80042BE0
     addiu $s2, $s2, 0x1
    mult $v0, $s0
    lhu $a1, 0x8($s3)
    sra $v1, $v0, 31
    sh $zero, 0x12($sp)
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0x320
    jal func_80042BE0
     sh $a1, 0x10($sp)
    mult $v0, $s0
    addiu $a0, $sp, 0x10
    ori $a1, $zero, 0x3000
    sra $v1, $v0, 31
    mfhi $a2
    sra $a2, $a2, 9
    subu $a2, $a2, $v1
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v1, $v1, 3
    addu $v1, $v1, $a2
    sll $v1, $v1, 6
    lhu $a2, 0xC($s3)
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    addiu $a2, $a2, -0x320
    sh $a2, 0x14($sp)
    jal StartDustPuff
     ori $a2, $zero, 0x3000
    slti $v0, $s2, 0x3
    bne $v0, $zero, .L801B0B94
     addiu $v0, $s5, -0x1
.L801B0C38:
    sltiu $v0, $v0, 0xF
    beq $v0, $zero, .L801B0D38
     ori $v0, $zero, 0x2
    addu $s2, $zero, $zero
    lui $s0, 0x1062
    ori $s0, $s0, 0x4DD3
.L801B0C50:
    lui $a0, %hi(DrawBolt3OneSpark)
    addiu $a0, $a0, %lo(DrawBolt3OneSpark)
    jal StartEffectTask
     addiu $s2, $s2, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s1, $v0, $v1
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    lhu $a0, 0x8($s3)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x3E8
    jal func_80042BE0
     sh $a0, 0x8($s1)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    lhu $a0, 0xA($s3)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x3E8
    jal func_80042BE0
     sh $a0, 0xA($s1)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    lhu $a0, 0xC($s3)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x3E8
    blez $s2, .L801B0C50
     sh $a0, 0xC($s1)
    ori $v0, $zero, 0x2
.L801B0D38:
    bne $s5, $v0, .L801B0DBC
     ori $v0, $zero, 0x1E
    lui $a0, %hi(DrawBolt3OneDome)
    addiu $a0, $a0, %lo(DrawBolt3OneDome)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    addu $s1, $v0, $s0
    lwl $v0, 0xB($s3)
    lwr $v0, 0x8($s3)
    lwl $v1, 0xF($s3)
    lwr $v1, 0xC($s3)
    swl $v0, 0xB($s1)
    swr $v0, 0x8($s1)
    swl $v1, 0xF($s1)
    swr $v1, 0xC($s1)
    lui $a0, %hi(DrawBolt3OneRing)
    addiu $a0, $a0, %lo(DrawBolt3OneRing)
    sh $zero, 0x14($s1)
    sh $zero, 0x12($s1)
    jal StartEffectTask
     sh $zero, 0x10($s1)
    sll $v0, $v0, 5
    lhu $v1, 0x8($s3)
    addu $s1, $v0, $s0
    sh $zero, 0xA($s1)
    sh $v1, 0x8($s1)
    lhu $v0, 0xC($s3)
    nop
    sh $v0, 0xC($s1)
    ori $v0, $zero, 0x1E
.L801B0DBC:
    bne $s5, $v0, .L801B0DD4
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x4
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0DD4:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B0DE4:
    lw $ra, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_thundg1 801B0E98 Bolt3OnePacketBufferTask
# WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
# HOW: A task that changes between two buffers, as the other one is still being drawn. It ends itself when fewer than two effects' tasks are left.
# Entry: nothing; the running task has the buffer's number in frame. Exit: the packet pointer.
.section .text.Bolt3OnePacketBufferTask, "ax", @progbits
.globl Bolt3OnePacketBufferTask
Bolt3OnePacketBufferTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $a1, $v0, $v1
    lh $v1, 0x2($a1)
    lui $a0, %hi(bolt_3_packet_buffers)
    addiu $a0, $a0, %lo(bolt_3_packet_buffers)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 13
    lui $v1, %hi(effect_task_count)
    lh $v1, %lo(effect_task_count)($v1)
    addu $v0, $v0, $a0
    lui $at, %hi(bolt_3_packet_pointer)
    sw $v0, %lo(bolt_3_packet_pointer)($at)
    slti $v1, $v1, 0x2
    beq $v1, $zero, .L801B0EEC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($a1)
.L801B0EEC:
    lhu $v0, 0x2($a1)
    nop
    xori $v0, $v0, 0x1
    jr $ra
     sh $v0, 0x2($a1)

# @routine m_thundg1 801B0F00 StartBolt3OneTasks
# WHAT IT DOES: Starts the spell Bolt 3 on one target.
# HOW: Loads the textures, starts the task that changes the packet buffers, has the battle start the spell at its targets in the same frame, and
#      plays the sound in the middle.
# Entry: the targets as bits, the number of the action. Exit: nothing.
.section .text.StartBolt3OneTasks, "ax", @progbits
.globl StartBolt3OneTasks
StartBolt3OneTasks:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(bolt_3_textures)
    addiu $a0, $a0, %lo(bolt_3_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(Bolt3OnePacketBufferTask)
    addiu $a0, $a0, %lo(Bolt3OnePacketBufferTask)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartBolt3OneOnTarget)
    addiu $a3, $a3, %lo(StartBolt3OneOnTarget)
    jal ForEachTarget
     addu $a2, $zero, $zero
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x40
    jal PlayEffectSound
     ori $a2, $zero, 0x46
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
