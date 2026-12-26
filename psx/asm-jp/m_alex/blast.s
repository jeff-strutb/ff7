# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_alex 801B5084 RunAlexanderFlash
# WHAT IT DOES: Draws the flash of the blast for five frames.
# HOW: One flat model that is turned to the camera and grows, drawn before everything else. The part that would fade it out has a
#      length of 0 frames: its test never holds, and behind it stands a division by zero.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.RunAlexanderFlash, "ax", @progbits
.globl RunAlexanderFlash
RunAlexanderFlash:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B50CC
     addiu $v1, $v1, -0x5
    lui $at, %hi(D_801EE006)
    sh $zero, %lo(D_801EE006)($at)
    j .L801B5124
     lui $v0, 0x6666
.L801B50CC:
    bgez $v1, .L801B511C
     addiu $v0, $zero, -0x1
    sll $v0, $v1, 12
    addu $v1, $zero, $zero
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B50EC
     nop
    break 7
.L801B50EC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B5104
     lui $at, 0x8000
    bne $v0, $at, .L801B5104
     nop
    break 6
.L801B5104:
    mflo $v1
    nop
    lui $at, %hi(D_801EE006)
    sh $v1, %lo(D_801EE006)($at)
    j .L801B5124
     lui $v0, 0x6666
.L801B511C:
    j .L801B51D8
     sh $v0, 0x0($s0)
.L801B5124:
    lh $v1, 0x2($s0)
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    addiu $a0, $s0, 0x4
    addu $a2, $zero, $zero
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v1, $v0, $v1
    sll $a1, $v1, 1
    addu $a1, $a1, $v1
    sll $a1, $a1, 3
    subu $a1, $a1, $v1
    sll $a1, $a1, 2
    subu $a1, $a1, $v1
    sll $a1, $a1, 8
    sra $a1, $a1, 12
    addiu $a1, $a1, 0x500
    sll $a1, $a1, 16
    jal SetAlexanderSpriteMatrix
     sra $a1, $a1, 16
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(blast_flash_request)
    addiu $a0, $a0, %lo(blast_flash_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4084
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B51D8
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B51D8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_alex 801B51EC RunAlexanderBeam
# WHAT IT DOES: Draws one spoke of light.
# HOW: Grows to its full length in five frames and fades out in five more.
# Entry: nothing; the running task holds its place, its turn (step) and its length (valueD). Exit: the packet pointer moves
#        on.
.section .text.RunAlexanderBeam, "ax", @progbits
.globl RunAlexanderBeam
RunAlexanderBeam:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $a1, %hi(blast_spoke_work)
    lw $a1, %lo(blast_spoke_work)($a1)
    ori $v0, $zero, 0x1000
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v1, $v1, 5
    sw $v0, 0x34($a1)
    sw $v0, 0x30($a1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $v1, $v0
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B5278
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    lh $a0, 0x18($s0)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    mult $a0, $v0
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x2C($a1)
    lui $at, %hi(D_801EE0AA)
    sh $zero, %lo(D_801EE0AA)($at)
    j .L801B52C8
     nop
.L801B5278:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B52BC
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    lh $v0, 0x18($s0)
    sra $v1, $v1, 31
    sw $v0, 0x2C($a1)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    lui $at, %hi(D_801EE0AA)
    sh $v0, %lo(D_801EE0AA)($at)
    j .L801B52C8
     nop
.L801B52BC:
    addiu $v0, $zero, -0x1
    j .L801B539C
     sh $v0, 0x0($s0)
.L801B52C8:
    lui $a1, %hi(blast_spoke_work)
    lw $a1, %lo(blast_spoke_work)($a1)
    jal RotMatrixYXZ
     addiu $a0, $s0, 0xC
    lui $a0, %hi(blast_spoke_work)
    lw $a0, %lo(blast_spoke_work)($a0)
    lh $v0, 0x4($s0)
    nop
    sw $v0, 0x14($a0)
    lh $v0, 0x6($s0)
    nop
    sw $v0, 0x18($a0)
    lh $v0, 0x8($s0)
    addiu $a1, $a0, 0x2C
    jal ScaleMatrix
     sw $v0, 0x1C($a0)
    lui $a1, %hi(blast_spoke_work)
    lw $a1, %lo(blast_spoke_work)($a1)
    lui $a0, %hi(summon_view)
    addiu $a0, $a0, %lo(summon_view)
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(blast_spoke_work)
    lw $a0, %lo(blast_spoke_work)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(blast_spoke_work)
    lw $a0, %lo(blast_spoke_work)($a0)
    jal SetTransMatrix
     nop
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(blast_spoke_request)
    addiu $a0, $a0, %lo(blast_spoke_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B539C
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B539C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_alex 801B53B0 StartAlexanderBeams
# WHAT IT DOES: Starts the spokes of light: three in each of three frames.
# HOW: The three are spread over most of a circle with a random part each; they stand on a circle of 1000 and point outwards and up.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.StartAlexanderBeams, "ax", @progbits
.globl StartAlexanderBeams
StartAlexanderBeams:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B5560
     addu $s4, $v0, $v1
    addu $s3, $zero, $zero
    addu $s2, $zero, $zero
.L801B53F8:
    lui $a0, %hi(RunAlexanderBeam)
    addiu $a0, $a0, %lo(RunAlexanderBeam)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s0, $v0, $v1
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $s2, $v1
    mfhi $a1
    lui $v1, 0x1B71
    ori $v1, $v1, 0xA285
    mult $v0, $v1
    sra $v1, $s2, 31
    subu $a1, $a1, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x100
    addu $s1, $a1, $v0
    jal rsin
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 9
    sh $v1, 0x4($s0)
    jal rcos
     sh $zero, 0x6($s0)
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    sra $v1, $v1, 12
    addiu $v1, $v1, 0x1388
    jal func_80042BE0
     sh $v1, 0x8($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B54E4
     sra $v0, $v0, 8
    addiu $v0, $v1, 0xFF
    sra $v0, $v0, 8
.L801B54E4:
    sll $v0, $v0, 8
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x200
    subu $v0, $zero, $v0
    sh $v0, 0xC($s0)
    sh $s1, 0xE($s0)
    jal func_80042BE0
     sh $zero, 0x10($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B5514
     addiu $s2, $s2, 0xE00
    addiu $v0, $v1, 0xFFF
.L801B5514:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x1000
    sh $v0, 0x18($s0)
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x3
    bne $v0, $zero, .L801B53F8
     nop
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L801B5560
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B5560:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_alex 801B5584 RunAlexanderBlast
# WHAT IT DOES: Draws the dome of the blast.
# HOW: Its width is fixed. Its height grows for 25 frames, partly evenly and partly along a sine taken four times over, so
#      it shoots up at first. From frame 15 on it fades out.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.RunAlexanderBlast, "ax", @progbits
.globl RunAlexanderBlast
RunAlexanderBlast:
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
    addu $s2, $v0, $v1
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L801B55D4
     addiu $v1, $v1, -0xF
    lui $at, %hi(D_801EE0BE)
    sh $zero, %lo(D_801EE0BE)($at)
    j .L801B5614
     lui $v0, 0x51EB
.L801B55D4:
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B55EC
     lui $v0, 0x6666
    addiu $v0, $zero, -0x1
    j .L801B5754
     sh $v0, 0x0($s2)
.L801B55EC:
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    lui $at, %hi(D_801EE0BE)
    sh $v0, %lo(D_801EE0BE)($at)
    lui $v0, 0x51EB
.L801B5614:
    lh $v1, 0x2($s2)
    ori $v0, $v0, 0x851F
    sll $v1, $v1, 12
    mult $v1, $v0
    addu $s0, $zero, $zero
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $s1, $v0, $v1
    addu $a0, $s1, $zero
.L801B563C:
    bgez $a0, .L801B5648
     addu $v0, $a0, $zero
    addiu $v0, $a0, 0x3
.L801B5648:
    jal rsin
     sra $a0, $v0, 2
    addu $a0, $v0, $zero
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x4
    bne $v0, $zero, .L801B563C
     sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 9
    sra $v1, $v1, 12
    sll $v0, $s1, 2
    addu $v0, $v0, $s1
    sll $v0, $v0, 9
    sra $v0, $v0, 12
    addu $s1, $v1, $v0
    lui $a0, %hi(summon_view)
    addiu $a0, $a0, %lo(summon_view)
    lui $a1, %hi(blast_dome_matrix)
    addiu $a1, $a1, %lo(blast_dome_matrix)
    ori $v0, $zero, 0x2500
    lui $at, %hi(D_801EE0D4)
    sh $v0, %lo(D_801EE0D4)($at)
    sh $v0, 0x0($a1)
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    lui $a2, %hi(blast_dome_work)
    lw $a2, %lo(blast_dome_work)($a2)
    srl $v0, $v0, 4
    lui $at, %hi(D_801EE0CC)
    sh $v0, %lo(D_801EE0CC)($at)
    jal CompMatrix
     nop
    lui $a0, %hi(blast_dome_work)
    lw $a0, %lo(blast_dome_work)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(blast_dome_work)
    lw $a0, %lo(blast_dome_work)($a0)
    jal SetTransMatrix
     nop
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(blast_dome_request)
    addiu $a0, $a0, %lo(blast_dome_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B5754
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B5754:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_alex 801B5770 RunAlexanderExplosionPicture
# WHAT IT DOES: Shows the last animated sprite, over twelve frames.
# HOW: Each frame is an animation of its own from a table. It is drawn before everything else.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.RunAlexanderExplosionPicture, "ax", @progbits
.globl RunAlexanderExplosionPicture
RunAlexanderExplosionPicture:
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
    lh $s2, 0x2($s1)
    nop
    slti $v0, $s2, 0xC
    bne $v0, $zero, .L801B57B8
     addiu $v0, $zero, -0x1
    j .L801B5834
     sh $v0, 0x0($s1)
.L801B57B8:
    lui $s0, %hi(blast_sprite_matrix)
    addiu $s0, $s0, %lo(blast_sprite_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(blast_sprite_request)
    addiu $a0, $a0, %lo(blast_sprite_request)
    sll $v0, $s2, 2
    addu $a2, $zero, $zero
    lui $at, %hi(blast_sprite_frames)
    addiu $at, $at, %lo(blast_sprite_frames)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x4084
    jal DrawEffectSpriteFrame
     sw $v0, 0x0($a0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B5834
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B5834:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_alex 801B5A90 DrawAlexanderDarkTriangles
# WHAT IT DOES: Draws the hundred cracks in the ground for 41 frames.
# HOW: Each is a black triangle at the farthest depth.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawAlexanderDarkTriangles, "ax", @progbits
.globl DrawAlexanderDarkTriangles
DrawAlexanderDarkTriangles:
    addiu $sp, $sp, -0x48
    sw $s0, 0x20($sp)
    lui $s0, %hi(summon_view)
    addiu $s0, $s0, %lo(summon_view)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addu $a0, $s0, $zero
    sw $s5, 0x34($sp)
    addu $s5, $zero, $zero
    sw $s7, 0x3C($sp)
    lui $s7, %hi(ground_cracks)
    addiu $s7, $s7, %lo(ground_cracks)
    sw $s4, 0x30($sp)
    addiu $s4, $s7, 0x10
    sw $s3, 0x2C($sp)
    addu $s3, $s7, $zero
    sw $s2, 0x28($sp)
    addu $s2, $zero, $zero
    sw $s1, 0x24($sp)
    lui $s1, %hi(battle_packet_pointer)
    lw $s1, %lo(battle_packet_pointer)($s1)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x40($sp)
    sw $s6, 0x38($sp)
    sll $v0, $v0, 5
    jal SetRotMatrix
     addu $s6, $v0, $v1
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $s0, $s1, 0x10
.L801B5B0C:
    addu $a0, $s3, $zero
    addiu $a1, $s7, 0x8
    addu $a1, $s2, $a1
    addiu $v0, $s1, 0xC
    addu $a2, $s4, $zero
    lui $v1, %hi(ground_crack_work)
    lw $v1, %lo(ground_crack_work)($v1)
    addiu $a3, $s1, 0x8
    sw $v0, 0x10($sp)
    sw $s0, 0x14($sp)
    sw $v1, 0x18($sp)
    addiu $v1, $v1, 0x4
    jal RotTransPers3
     sw $v1, 0x1C($sp)
    lui $v0, %hi(ground_crack_work)
    lw $v0, %lo(ground_crack_work)($v0)
    nop
    lw $v0, 0x4($v0)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B5B90
     addiu $s4, $s4, 0x18
    addu $a1, $s1, $zero
    lui $v0, 0x400
    sw $v0, 0x0($s1)
    lui $v0, 0x2000
    sw $v0, -0xC($s0)
    addiu $s0, $s0, 0x14
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addiu $s1, $s1, 0x14
    jal AddPrim
     addiu $a0, $a0, 0x406C
.L801B5B90:
    addiu $s3, $s3, 0x18
    addiu $s5, $s5, 0x1
    slti $v0, $s5, 0x64
    bne $v0, $zero, .L801B5B0C
     addiu $s2, $s2, 0x18
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $at, %hi(battle_packet_pointer)
    sw $s1, %lo(battle_packet_pointer)($at)
    bne $v0, $zero, .L801B5BE4
     nop
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s6)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x29
    bne $v0, $zero, .L801B5BE4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s6)
.L801B5BE4:
    lw $ra, 0x40($sp)
    lw $s7, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop
