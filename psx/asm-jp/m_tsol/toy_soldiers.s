# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tsol 801B007C DrawToySoldierFlashes
# WHAT IT DOES: Draws the flashes of the soldiers' guns.
# HOW: Every soldier fires once. In each of the first three frames a waiting gun goes off with a chance of one half, after that in any case. Its
#      flash is one of six pictures, drawn for two frames at the soldier's place in the row. The task ends after five frames.
# Entry: nothing; the matrix of the soldiers is in a global. Exit: the packet pointer moves on.
.section .text.DrawToySoldierFlashes, "ax", @progbits
.globl DrawToySoldierFlashes
DrawToySoldierFlashes:
    addiu $sp, $sp, -0x50
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, %hi(toy_soldiers_matrix)
    addiu $a1, $a1, %lo(toy_soldiers_matrix)
    lui $a2, %hi(toy_soldiers_view_matrix)
    addiu $a2, $a2, %lo(toy_soldiers_view_matrix)
    sw $s1, 0x34($sp)
    addu $s1, $zero, $zero
    sw $s5, 0x44($sp)
    lui $s5, %hi(D_801B5B50)
    addiu $s5, $s5, %lo(D_801B5B50)
    sw $s3, 0x3C($sp)
    lui $s3, %hi(D_801B5BA0)
    addiu $s3, $s3, %lo(D_801B5BA0)
    sw $s4, 0x40($sp)
    addiu $s4, $s3, -0x14
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x48($sp)
    sw $s2, 0x38($sp)
    sw $s0, 0x30($sp)
    sll $v1, $v1, 5
    jal CompMatrix
     addu $s2, $v1, $v0
.L801B00E8:
    lui $v0, %hi(toy_soldiers_gun_states)
    addiu $v0, $v0, %lo(toy_soldiers_gun_states)
    sll $a3, $s1, 2
    addu $s0, $a3, $v0
    lw $v1, 0x0($s0)
    nop
    beq $v1, $zero, .L801B0238
     ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B0184
     addu $a1, $s4, $zero
    jal func_80042BE0
     nop
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    bne $v0, $v1, .L801B0144
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L801B0238
     nop
.L801B0144:
    jal func_80042BE0
     addiu $s1, $s1, 0x1
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1
    sll $v0, $v0, 5
    j .L801B023C
     sw $v0, 0x0($s0)
.L801B0184:
    lui $a0, %hi(toy_soldiers_view_matrix)
    addiu $a0, $a0, %lo(toy_soldiers_view_matrix)
    lbu $v0, 0x0($s0)
    addiu $a2, $sp, 0x10
    andi $v0, $v0, 0xF0
    sb $v0, 0x0($s5)
    lui $at, %hi(toy_soldiers_gun_places)
    addiu $at, $at, %lo(toy_soldiers_gun_places)
    addu $at, $at, $a3
    lw $v1, 0x0($at)
    addiu $v0, $zero, -0x32
    sw $v0, 0x4($s3)
    addiu $v0, $zero, -0x6E
    sw $v0, 0x8($s3)
    jal CompMatrix
     sw $v1, 0x0($s3)
    jal SetRotMatrix
     addu $a0, $s4, $zero
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addiu $a0, $s5, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(toy_soldiers_packet_pointer)
    lw $a3, %lo(toy_soldiers_packet_pointer)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(toy_soldiers_packet_pointer)
    sw $v0, %lo(toy_soldiers_packet_pointer)($at)
    bne $v1, $zero, .L801B021C
     nop
    lw $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s0)
.L801B021C:
    lw $v0, 0x0($s0)
    nop
    andi $v0, $v0, 0xF
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801B0238
     nop
    sw $zero, 0x0($s0)
.L801B0238:
    addiu $s1, $s1, 0x1
.L801B023C:
    slti $v0, $s1, 0x6
    bne $v0, $zero, .L801B00E8
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L801B0260
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0260:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0284
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0284:
    lw $ra, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_tsol 801B02AC RunToySoldiers
# WHAT IT DOES: Runs Toy Soldiers once their place is found.
# HOW: Frame 4 puts the soldiers on the stage. From frame 26 to 38 they march, with three steps to hear. Frame 58 starts the flashes and the
#      shots, frame 60 tells the battle of the hit on each target and shows a mark there, frame 70 takes the soldiers away. The task ends in
#      frame 75.
# Entry: nothing; the running task holds the soldiers' place with their angle in place.pad, and the step. Exit: the soldiers' place is
#        changed, and with it the matrix for the flashes.
.section .text.RunToySoldiers, "ax", @progbits
.globl RunToySoldiers
RunToySoldiers:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B04D0
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L801B0328
     nop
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
    lhu $v1, 0xA($s1)
    nop
    sh $v1, 0x10($v0)
.L801B0328:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x1A
    sltiu $v0, $v0, 0xD
    beq $v0, $zero, .L801B039C
     nop
    lui $a0, %hi(battle_creature_place)
    addiu $a0, $a0, %lo(battle_creature_place)
    lhu $v0, 0x0($a0)
    lhu $v1, 0xC($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_80154120)
    lhu $v1, %lo(D_80154120)($v1)
    lhu $a0, 0x10($s1)
    sra $v0, $v0, 16
    lui $at, %hi(D_801CDBE0)
    sw $v0, %lo(D_801CDBE0)($at)
    lui $at, %hi(D_801CDBE4)
    sw $zero, %lo(D_801CDBE4)($at)
    addu $v1, $v1, $a0
    lui $at, %hi(D_80154120)
    sh $v1, %lo(D_80154120)($at)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $at, %hi(D_801CDBE8)
    sw $v1, %lo(D_801CDBE8)($at)
.L801B039C:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x1C
    beq $v1, $v0, .L801B03BC
     ori $v0, $zero, 0x21
    beq $v1, $v0, .L801B03BC
     ori $v0, $zero, 0x26
    bne $v1, $v0, .L801B03E4
     ori $v0, $zero, 0x3A
.L801B03BC:
    lui $a0, %hi(battle_creature_place)
    addiu $a0, $a0, %lo(battle_creature_place)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0xCC
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x3A
.L801B03E4:
    bne $v1, $v0, .L801B041C
     nop
    lui $a0, %hi(DrawToySoldierFlashes)
    addiu $a0, $a0, %lo(DrawToySoldierFlashes)
    jal StartEffectTask
     nop
    lui $a0, %hi(battle_creature_place)
    addiu $a0, $a0, %lo(battle_creature_place)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1C6
.L801B041C:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x46
    bne $v1, $v0, .L801B043C
     ori $v0, $zero, 0x3C
    jal NewEffectMessage
     ori $a0, $zero, 0x2
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x3C
.L801B043C:
    bne $v1, $v0, .L801B04A8
     nop
    addu $s0, $zero, $zero
    ori $s2, $zero, 0x1
.L801B044C:
    lui $v1, %hi(toy_soldiers_targets)
    lw $v1, %lo(toy_soldiers_targets)($v1)
    sllv $v0, $s2, $s0
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B0498
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
    jal func_80042BE0
     nop
    addu $a0, $s0, $zero
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    sll $v0, $v0, 8
    jal StartHitMark
     ori $a1, $v0, 0x29
.L801B0498:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B044C
     nop
.L801B04A8:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x4B
    bne $v0, $zero, .L801B04C0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B04C0:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B04D0:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_tsol 801B04EC PlaceToySoldiers
# WHAT IT DOES: Finds the place where the toy soldiers appear and the way they march.
# HOW: A task that ends at once. They stand on the ground beside the attacker, 330 from its middle on the line to the middle of the targets,
#      face along that line and march 45 a frame.
# Entry: nothing; the targets and the attacker are in globals. Exit: the task that runs the soldiers; the turn and size of the flashes.
.section .text.PlaceToySoldiers, "ax", @progbits
.globl PlaceToySoldiers
PlaceToySoldiers:
    addiu $sp, $sp, -0x40
    lui $a0, %hi(toy_soldiers_attacker)
    lw $a0, %lo(toy_soldiers_attacker)($a0)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $s2, 0x30($sp)
    lui $s2, %hi(toy_soldiers_attacker_middle)
    addiu $s2, $s2, %lo(toy_soldiers_attacker_middle)
    sw $ra, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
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
     addu $a2, $s2, $zero
    lui $s0, %hi(toy_soldiers_target_middle)
    addiu $s0, $s0, %lo(toy_soldiers_target_middle)
    lui $a0, %hi(toy_soldiers_targets)
    lw $a0, %lo(toy_soldiers_targets)($a0)
    jal GetTargetsCentre
     addu $a1, $s0, $zero
    lh $v1, 0x0($s2)
    lh $a0, 0x0($s0)
    lui $v0, %hi(D_801CDBC8)
    lh $v0, %lo(D_801CDBC8)($v0)
    lui $a1, %hi(D_801CDBC0)
    lh $a1, %lo(D_801CDBC0)($a1)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    lui $a0, %hi(RunToySoldiers)
    addiu $a0, $a0, %lo(RunToySoldiers)
    ori $s3, $zero, 0x800
    jal StartEffectTask
     subu $s1, $s3, $v0
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $s0, $v0, 5
    addu $s0, $s0, $v1
    lwl $v0, 0x3($s2)
    lwr $v0, 0x0($s2)
    lwl $v1, 0x7($s2)
    lwr $v1, 0x4($s2)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal rsin
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 5
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    lhu $v0, 0x4($s0)
    sra $v1, $v1, 12
    sh $zero, 0x6($s0)
    subu $v0, $v0, $v1
    jal rcos
     sh $v0, 0x4($s0)
    addu $a0, $s1, $zero
    subu $s3, $s3, $s1
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 5
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    lhu $v0, 0x8($s0)
    sra $v1, $v1, 12
    sh $s3, 0xA($s0)
    addu $v0, $v0, $v1
    jal rsin
     sh $v0, 0x8($s0)
    addu $a0, $s1, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    subu $v0, $zero, $v0
    jal rcos
     sh $v0, 0xC($s0)
    addiu $a0, $sp, 0x10
    lui $s1, %hi(toy_soldiers_matrix)
    addiu $s1, $s1, %lo(toy_soldiers_matrix)
    addu $a1, $s1, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    sh $v0, 0x10($s0)
    sh $zero, 0x10($sp)
    sh $s3, 0x12($sp)
    jal RotMatrix
     sh $zero, 0x14($sp)
    addu $a0, $s1, $zero
    addiu $a1, $sp, 0x18
    ori $v0, $zero, 0x4000
    sw $v0, 0x20($sp)
    sw $v0, 0x1C($sp)
    jal ScaleMatrix
     sw $v0, 0x18($sp)
    lw $ra, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop
