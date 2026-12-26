# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tifa 801B5C74 CarryMeteodriveTargetTask
# WHAT IT DOES: Carries the target of Meteodrive in Tifa's hands and turns it over.
# HOW: Frame 0 keeps the target's place and finds the actors that stand at it. Frame 1 measures the angle from upright to the line between
#      the target's ground and the part it is held by; the axis is turned round when Tifa stands on the other side. A fourteenth of the angle
#      is added in each frame up to 14. The target then turns round the axis, and the part it is held by goes to the hands. All who stand
#      with it follow. At frame 47 everything goes back.
# Entry: nothing; the running task counts the frames and has the target in valueC. Exit: nothing.
.section .text.CarryMeteodriveTargetTask, "ax", @progbits
.globl CarryMeteodriveTargetTask
CarryMeteodriveTargetTask:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0xC0
    sw $ra, 0xBC($sp)
    sw $s4, 0xB8($sp)
    sw $s3, 0xB4($sp)
    sw $s2, 0xB0($sp)
    sw $s1, 0xAC($sp)
    bne $v0, $zero, .L801B6914
     sw $s0, 0xA8($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    bne $v1, $zero, .L801B5F14
     ori $v0, $zero, 0x1
    lui $a2, %hi(target_own_place)
    addiu $a2, $a2, %lo(target_own_place)
    lh $a0, 0x14($s1)
    lui $a1, %hi(D_80151E48)
    addiu $a1, $a1, %lo(D_80151E48)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x3($a2)
    swr $v1, 0x0($a2)
    swl $a0, 0x7($a2)
    swr $a0, 0x4($a2)
    lh $a0, 0x14($s1)
    addiu $a1, $a1, -0x8
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lui $a3, %hi(target_own_turn)
    addiu $a3, $a3, %lo(target_own_turn)
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x3($a3)
    swr $v1, 0x0($a3)
    swl $a0, 0x7($a3)
    swr $a0, 0x4($a3)
    lh $v1, 0x14($s1)
    lh $a1, 0x14($s1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $a0
    lbu $a1, 0x0($at)
    lui $at, %hi(D_80151CF8)
    addiu $at, $at, %lo(D_80151CF8)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    addu $s0, $zero, $zero
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lh $a0, 0x14($s1)
    lui $a3, %hi(follower_actors)
    addiu $a3, $a3, %lo(follower_actors)
    lui $at, %hi(target_own_display_flags)
    sb $a1, %lo(target_own_display_flags)($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    addu $a0, $zero, $zero
    ori $v1, $v1, 0x11
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $at, %hi(follower_count)
    sw $zero, %lo(follower_count)($at)
.L801B5E3C:
    lh $v0, 0x14($s1)
    nop
    beq $s0, $v0, .L801B5EFC
     nop
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    lh $v0, 0x0($a2)
    nop
    bne $v1, $v0, .L801B5EFC
     nop
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    lh $v0, 0x4($a2)
    nop
    bne $v1, $v0, .L801B5EFC
     nop
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(follower_display_flags)
    addiu $at, $at, %lo(follower_display_flags)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    ori $v0, $v0, 0x11
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    lui $v1, %hi(follower_count)
    lw $v1, %lo(follower_count)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $a3
    addiu $v1, $v1, 0x1
    sw $s0, 0x0($v0)
    lui $at, %hi(follower_count)
    sw $v1, %lo(follower_count)($at)
.L801B5EFC:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B5E3C
     addiu $a0, $a0, 0xB9C
    j .L801B6904
     nop
.L801B5F14:
    bne $v1, $v0, .L801B6228
     addiu $v0, $zero, -0x64
    addiu $a1, $sp, 0x10
    lui $s0, %hi(tifa_fist)
    addiu $s0, $s0, %lo(tifa_fist)
    addu $a2, $s0, $zero
    lui $v1, %hi(tifa_actor)
    lw $v1, %lo(tifa_actor)($v1)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $v0, 0x14($sp)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(D_801524D4)
    addiu $v0, $v0, %lo(D_801524D4)
    jal GetTifaBonePoint
     addu $a0, $a0, $v0
    ori $a1, $zero, 0x1C
    lui $a0, %hi(tifa_actor)
    lw $a0, %lo(tifa_actor)($a0)
    jal GetActorBonePosition
     addiu $a2, $sp, 0x10
    lh $v0, 0x10($sp)
    lh $v1, 0x0($s0)
    nop
    subu $v0, $v0, $v1
    bgez $v0, .L801B5F9C
     addu $a1, $v1, $zero
    addiu $v0, $v0, 0x3
.L801B5F9C:
    sra $v0, $v0, 2
    lh $v1, 0x12($sp)
    lui $a0, %hi(D_801F5362)
    lh $a0, %lo(D_801F5362)($a0)
    addu $v0, $a1, $v0
    sh $v0, 0x0($s0)
    subu $v0, $v1, $a0
    bgez $v0, .L801B5FC4
     addu $a1, $a0, $zero
    addiu $v0, $v0, 0x3
.L801B5FC4:
    sra $v0, $v0, 2
    lh $v1, 0x14($sp)
    lui $a0, %hi(D_801F5364)
    lh $a0, %lo(D_801F5364)($a0)
    addu $v0, $a1, $v0
    lui $at, %hi(D_801F5362)
    sh $v0, %lo(D_801F5362)($at)
    subu $v0, $v1, $a0
    bgez $v0, .L801B5FF0
     nop
    addiu $v0, $v0, 0x3
.L801B5FF0:
    sra $v0, $v0, 2
    addu $v0, $a0, $v0
    lui $at, %hi(D_801F5364)
    sh $v0, %lo(D_801F5364)($at)
    lh $a0, 0x14($s1)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D15)
    addiu $at, $at, %lo(D_80151D15)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    lui $a2, %hi(target_top)
    addiu $a2, $a2, %lo(target_top)
    jal GetActorBonePosition
     ori $s3, $zero, 0x1000
    lui $s2, %hi(meteodrive_upright)
    addiu $s2, $s2, %lo(meteodrive_upright)
    lui $a2, %hi(meteodrive_way_to_grip)
    addiu $a2, $a2, %lo(meteodrive_way_to_grip)
    sw $zero, 0x0($s2)
    lui $at, %hi(D_801F3CFC)
    sw $s3, %lo(D_801F3CFC)($at)
    lui $at, %hi(D_801F3D00)
    sw $zero, %lo(D_801F3D00)($at)
    sw $zero, 0x0($a2)
    lui $v1, %hi(D_801F534A)
    lh $v1, %lo(D_801F534A)($v1)
    lui $a0, %hi(D_801F5336)
    lh $a0, %lo(D_801F5336)($a0)
    lui $v0, %hi(D_801F534C)
    lh $v0, %lo(D_801F534C)($v0)
    lui $a1, %hi(D_801F5338)
    lh $a1, %lo(D_801F5338)($a1)
    subu $v1, $v1, $a0
    subu $v0, $v0, $a1
    sw $v1, 0x4($a2)
    bne $v0, $zero, .L801B60A8
     sw $v0, 0x8($a2)
    addiu $v0, $zero, -0x1
    sw $v0, 0x8($a2)
.L801B60A8:
    addu $a0, $a2, $zero
    lui $s0, %hi(meteodrive_direction_to_grip)
    addiu $s0, $s0, %lo(meteodrive_direction_to_grip)
    jal func_80039EC4
     addu $a1, $s0, $zero
    addu $a0, $s0, $zero
    addu $a1, $s2, $zero
    lui $s2, %hi(meteodrive_axis)
    addiu $s2, $s2, %lo(meteodrive_axis)
    jal AngleBetweenVectors
     addu $a2, $s2, $zero
    addu $s0, $v0, $zero
    lui $a0, %hi(tifa_actor)
    lw $a0, %lo(tifa_actor)($a0)
    lui $a1, %hi(target_own_place)
    lh $a1, %lo(target_own_place)($a1)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    lui $a0, %hi(meteodrive_way_to_tifa)
    addiu $a0, $a0, %lo(meteodrive_way_to_tifa)
    subu $v0, $v0, $a1
    sw $v0, 0x0($a0)
    lui $at, %hi(D_80151E4A)
    addiu $at, $at, %lo(D_80151E4A)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    lui $at, %hi(D_801F3D0C)
    sw $v0, %lo(D_801F3D0C)($at)
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    lui $v1, %hi(D_801F5338)
    lh $v1, %lo(D_801F5338)($v1)
    lui $a1, %hi(meteodrive_direction_to_tifa)
    addiu $a1, $a1, %lo(meteodrive_direction_to_tifa)
    subu $v0, $v0, $v1
    lui $at, %hi(D_801F3D10)
    sw $v0, %lo(D_801F3D10)($at)
    jal func_80039EC4
     nop
    lui $v1, %hi(D_801F3D0C)
    lw $v1, %lo(D_801F3D0C)($v1)
    lui $v0, %hi(D_801F3D2C)
    lw $v0, %lo(D_801F3D2C)($v0)
    nop
    mult $v1, $v0
    lui $v1, %hi(D_801F3D10)
    lw $v1, %lo(D_801F3D10)($v1)
    mflo $a0
    lui $v0, %hi(D_801F3D30)
    lw $v0, %lo(D_801F3D30)($v0)
    nop
    mult $v1, $v0
    mflo $v0
    addu $t0, $a0, $v0
    bgtz $t0, .L801B61FC
     ori $v1, $zero, 0x1
    lw $v0, 0x0($s2)
    lui $at, %hi(D_801F536E)
    sh $v1, %lo(D_801F536E)($at)
    subu $v0, $zero, $v0
    sw $v0, 0x0($s2)
    lui $v0, %hi(D_801F537C)
    lw $v0, %lo(D_801F537C)($v0)
    lui $v1, %hi(D_801F5380)
    lw $v1, %lo(D_801F5380)($v1)
    subu $v0, $zero, $v0
    subu $v1, $zero, $v1
    lui $at, %hi(D_801F537C)
    sw $v0, %lo(D_801F537C)($at)
    lui $at, %hi(D_801F5380)
    sw $v1, %lo(D_801F5380)($at)
    j .L801B6204
     subu $s0, $s3, $s0
.L801B61FC:
    lui $at, %hi(D_801F536E)
    sh $zero, %lo(D_801F536E)($at)
.L801B6204:
    lui $v0, 0x9249
    ori $v0, $v0, 0x2493
    mult $s0, $v0
    sra $v1, $s0, 31
    mfhi $v0
    addu $v0, $v0, $s0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0xC($s1)
.L801B6228:
    addiu $a1, $sp, 0x10
    lui $s0, %hi(tifa_fist)
    addiu $s0, $s0, %lo(tifa_fist)
    addu $a2, $s0, $zero
    lui $s2, %hi(target_top)
    addiu $s2, $s2, %lo(target_top)
    lui $s4, %hi(actor_part_nodes)
    addiu $s4, $s4, %lo(actor_part_nodes)
    lh $a0, 0x14($s1)
    lui $a3, %hi(tifa_actor)
    lw $a3, %lo(tifa_actor)($a3)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    sll $v0, $a3, 1
    addu $v0, $v0, $a3
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $a3
    sll $a0, $a0, 2
    addu $a0, $a0, $s4
    lhu $v0, 0x0($s2)
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    lui $at, %hi(model_faces_read)
    sh $v0, %lo(model_faces_read)($at)
    addiu $v0, $zero, -0x64
    sh $v0, 0x14($sp)
    lui $at, %hi(model_faces_drawn)
    sh $v1, %lo(model_faces_drawn)($at)
    jal GetTifaBonePoint
     addiu $a0, $a0, 0x680
    ori $a1, $zero, 0x1C
    lui $a0, %hi(tifa_actor)
    lw $a0, %lo(tifa_actor)($a0)
    jal GetActorBonePosition
     addiu $a2, $sp, 0x10
    lh $v0, 0x10($sp)
    lh $v1, 0x0($s0)
    nop
    subu $v0, $v0, $v1
    bgez $v0, .L801B62FC
     addu $a1, $v1, $zero
    addiu $v0, $v0, 0x3
.L801B62FC:
    sra $v0, $v0, 2
    lh $v1, 0x12($sp)
    lui $a0, %hi(D_801F5362)
    lh $a0, %lo(D_801F5362)($a0)
    addu $a2, $a1, $v0
    sh $a2, 0x0($s0)
    subu $v0, $v1, $a0
    bgez $v0, .L801B6324
     addu $a1, $a0, $zero
    addiu $v0, $v0, 0x3
.L801B6324:
    sra $v0, $v0, 2
    lh $v1, 0x14($sp)
    lui $a0, %hi(D_801F5364)
    lh $a0, %lo(D_801F5364)($a0)
    addu $a1, $a1, $v0
    lui $at, %hi(D_801F5362)
    sh $a1, %lo(D_801F5362)($at)
    subu $v1, $v1, $a0
    bgez $v1, .L801B6350
     nop
    addiu $v1, $v1, 0x3
.L801B6350:
    sra $v1, $v1, 2
    addu $v1, $a0, $v1
    lui $at, %hi(D_801F5364)
    sh $v1, %lo(D_801F5364)($at)
    lhu $v0, 0x0($s2)
    lui $s3, %hi(target_step)
    addiu $s3, $s3, %lo(target_step)
    subu $v0, $a2, $v0
    sh $v0, 0x0($s3)
    lhu $v0, 0x2($s2)
    lhu $a0, 0x4($s2)
    subu $v0, $a1, $v0
    subu $v1, $v1, $a0
    sh $v0, 0x2($s3)
    sh $v1, 0x4($s3)
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xF
    beq $v0, $zero, .L801B63F0
     addiu $s0, $sp, 0x28
    lh $a0, 0x14($s1)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_stands)
    addiu $at, $at, %lo(actor_stands)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lhu $a0, 0xC($s1)
    nop
    addu $v1, $v1, $a0
    lui $at, %hi(actor_stands)
    addiu $at, $at, %lo(actor_stands)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
.L801B63F0:
    lh $a0, 0x14($s1)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_stands)
    addiu $at, $at, %lo(actor_stands)
    addu $at, $at, $v0
    lh $a0, 0x0($at)
    lui $a2, %hi(meteodrive_axis)
    addiu $a2, $a2, %lo(meteodrive_axis)
    jal BuildAxisAngleMatrix
     addu $a1, $s0, $zero
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    lui $s0, %hi(target_own_place)
    addiu $s0, $s0, %lo(target_own_place)
    addiu $a2, $sp, 0x18
    lhu $v0, 0x0($s2)
    lhu $v1, 0x0($s0)
    lui $a3, %hi(D_801F5336)
    lhu $a3, %lo(D_801F5336)($a3)
    lui $t0, %hi(D_801F5338)
    lhu $t0, %lo(D_801F5338)($t0)
    subu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lhu $v0, 0x2($s2)
    lhu $v1, 0x4($s2)
    subu $v0, $v0, $a3
    subu $v1, $v1, $t0
    sh $v0, 0x12($sp)
    jal ApplyMatrixSV
     sh $v1, 0x14($sp)
    lhu $v0, 0x0($s0)
    lhu $v1, 0x10($sp)
    lhu $a0, 0x0($s3)
    addu $v0, $v0, $v1
    lhu $v1, 0x18($sp)
    lhu $a1, 0x14($sp)
    subu $v0, $v0, $v1
    addu $v0, $v0, $a0
    sh $v0, 0x20($sp)
    lui $v0, %hi(D_801F5336)
    lhu $v0, %lo(D_801F5336)($v0)
    lhu $v1, 0x12($sp)
    lhu $a0, 0x1A($sp)
    addu $v0, $v0, $v1
    subu $v0, $v0, $a0
    lhu $a0, 0x2($s3)
    lui $v1, %hi(D_801F5338)
    lhu $v1, %lo(D_801F5338)($v1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x22($sp)
    lhu $v0, 0x1C($sp)
    lhu $a0, 0x4($s3)
    subu $v1, $v1, $v0
    addu $v1, $v1, $a0
    sh $v1, 0x24($sp)
    lh $a0, 0x14($s1)
    addiu $a3, $s4, -0xC
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    lwl $v1, 0x23($sp)
    lwr $v1, 0x20($sp)
    lwl $a0, 0x27($sp)
    lwr $a0, 0x24($sp)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lui $v0, %hi(follower_count)
    lw $v0, %lo(follower_count)($v0)
    nop
    blez $v0, .L801B6644
     addu $s0, $zero, $zero
    addu $t2, $a3, $zero
    addiu $t1, $s4, -0x14
    lui $t0, %hi(follower_actors)
    addiu $t0, $t0, %lo(follower_actors)
.L801B6558:
    addiu $s0, $s0, 0x1
    lw $v1, 0x0($t0)
    lh $a1, 0x14($s1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $a0, $a0, $t2
    addu $v0, $v0, $t2
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a1, 0x7($v0)
    lwr $a1, 0x4($v0)
    swl $v1, 0x3($a0)
    swr $v1, 0x0($a0)
    swl $a1, 0x7($a0)
    swr $a1, 0x4($a0)
    lw $v1, 0x0($t0)
    lh $a1, 0x14($s1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $a0, $a0, $t1
    addu $v0, $v0, $t1
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a1, 0x7($v0)
    lwr $a1, 0x4($v0)
    swl $v1, 0x3($a0)
    swr $v1, 0x0($a0)
    swl $a1, 0x7($a0)
    swr $a1, 0x4($a0)
    lui $v0, %hi(follower_count)
    lw $v0, %lo(follower_count)($v0)
    nop
    slt $v0, $s0, $v0
    bne $v0, $zero, .L801B6558
     addiu $t0, $t0, 0x4
.L801B6644:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x2F
    bne $v0, $zero, .L801B6904
     nop
    lui $a3, %hi(D_80151E48)
    addiu $a3, $a3, %lo(D_80151E48)
    lui $t2, %hi(target_own_place)
    addiu $t2, $t2, %lo(target_own_place)
    lh $a0, 0x14($s1)
    addiu $t1, $a3, -0x8
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    lwl $v1, 0x3($t2)
    lwr $v1, 0x0($t2)
    lwl $a0, 0x7($t2)
    lwr $a0, 0x4($t2)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lh $a0, 0x14($s1)
    lui $t0, %hi(target_own_turn)
    addiu $t0, $t0, %lo(target_own_turn)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $t1
    lwl $v1, 0x3($t0)
    lwr $v1, 0x0($t0)
    lwl $a0, 0x7($t0)
    lwr $a0, 0x4($t0)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lui $v0, %hi(target_own_display_flags)
    lbu $v0, %lo(target_own_display_flags)($v0)
    nop
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L801B6760
     nop
    lh $a0, 0x14($s1)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    andi $v1, $v1, 0xEF
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
.L801B6760:
    lui $v0, %hi(target_own_display_flags)
    lbu $v0, %lo(target_own_display_flags)($v0)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B67C4
     addu $s0, $zero, $zero
    lh $a0, 0x14($s1)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    andi $v1, $v1, 0xFE
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
.L801B67C4:
    lui $v1, %hi(follower_count)
    lw $v1, %lo(follower_count)($v1)
    addiu $v0, $zero, -0x1
    blez $v1, .L801B6904
     sh $v0, 0x0($s1)
    addu $t5, $a3, $zero
    addu $t4, $t2, $zero
    addu $t3, $t1, $zero
    addu $t2, $t0, $zero
    lui $t1, %hi(follower_actors)
    addiu $t1, $t1, %lo(follower_actors)
.L801B67F0:
    lw $t0, 0x0($t1)
    nop
    sll $v1, $t0, 1
    addu $v1, $v1, $t0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $t0
    sll $a3, $v0, 2
    addu $v0, $a3, $t5
    lwl $v1, 0x3($t4)
    lwr $v1, 0x0($t4)
    lwl $a0, 0x7($t4)
    lwr $a0, 0x4($t4)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    addu $v0, $a3, $t3
    lwl $v1, 0x3($t2)
    lwr $v1, 0x0($t2)
    lwl $a0, 0x7($t2)
    lwr $a0, 0x4($t2)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lui $at, %hi(follower_display_flags)
    addiu $at, $at, %lo(follower_display_flags)
    addu $at, $at, $t0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L801B68A4
     nop
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $a3
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0xEF
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $a3
    sb $v0, 0x0($at)
.L801B68A4:
    lui $at, %hi(follower_display_flags)
    addiu $at, $at, %lo(follower_display_flags)
    addu $at, $at, $t0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B68EC
     addiu $t1, $t1, 0x4
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $a3
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0xFE
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $a3
    sb $v0, 0x0($at)
.L801B68EC:
    lui $v0, %hi(follower_count)
    lw $v0, %lo(follower_count)($v0)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $v0
    bne $v0, $zero, .L801B67F0
     nop
.L801B6904:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B6914:
    lw $ra, 0xBC($sp)
    lw $s4, 0xB8($sp)
    lw $s3, 0xB4($sp)
    lw $s2, 0xB0($sp)
    lw $s1, 0xAC($sp)
    lw $s0, 0xA8($sp)
    addiu $sp, $sp, 0xC0
    jr $ra
     nop

# @routine m_tifa 801B6938 DirectMeteodriveTask
# WHAT IT DOES: The timetable of Meteodrive.
# HOW: The routine that carries the target starts at frame 0. The blow falls at 42: a wave goes over the ground, and at 42 and 43 six
#      splashes each show round the target, as wide as its body. The target is hit at 43 and the camera shakes until 46. The task ends at
#      frame 47.
# Entry: nothing; the running task counts the frames and has the target in valueC. Exit: nothing.
.section .text.DirectMeteodriveTask, "ax", @progbits
.globl DirectMeteodriveTask
DirectMeteodriveTask:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x30
    sw $ra, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B6D08
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s4, $v0, $s1
    lh $v0, 0x2($s4)
    nop
    bne $v0, $zero, .L801B69B0
     nop
    lui $a0, %hi(CarryMeteodriveTargetTask)
    addiu $a0, $a0, %lo(CarryMeteodriveTargetTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x14($s4)
    addu $s0, $v0, $s1
    sh $v1, 0x14($s0)
.L801B69B0:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x24
    bne $v1, $v0, .L801B69E8
     ori $v0, $zero, 0x2A
    lui $a0, %hi(tifa_fist)
    addiu $a0, $a0, %lo(tifa_fist)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0xE7
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x2A
.L801B69E8:
    bne $v1, $v0, .L801B6AB8
     nop
    lh $a0, 0x14($s4)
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
    lh $v0, 0x0($at)
    lui $a0, %hi(GroundWaveEvenTask)
    addiu $a0, $a0, %lo(GroundWaveEvenTask)
    jal StartEffectTask
     addiu $s3, $v0, 0x140
    lui $a0, 0x91A2
    ori $a0, $a0, 0xB3C5
    sll $v1, $s3, 12
    mult $v1, $a0
    sll $v0, $v0, 5
    addu $s0, $v0, $s1
    lui $a0, %hi(tifa_fist)
    addiu $a0, $a0, %lo(tifa_fist)
    lwl $v0, 0x3($a0)
    lwr $v0, 0x0($a0)
    lwl $a1, 0x7($a0)
    lwr $a1, 0x4($a0)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $a1, 0xB($s0)
    swr $a1, 0x8($s0)
    ori $v0, $zero, 0xA
    sh $v0, 0x18($s0)
    ori $v0, $zero, 0x6
    sh $zero, 0x6($s0)
    sh $v0, 0x1A($s0)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 11
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0xE($s0)
    jal GetSoundPan
     sh $v0, 0xC($s0)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x14
.L801B6AB8:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, -0x2A
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L801B6C68
     nop
    lh $a0, 0x14($s4)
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
    lh $v0, 0x0($at)
    nop
    addiu $s1, $v0, 0x140
    sra $s5, $s1, 1
    slti $v0, $s5, 0x140
    beq $v0, $zero, .L801B6B20
     sll $s2, $s1, 1
    ori $s5, $zero, 0x140
.L801B6B20:
    addu $s3, $zero, $zero
    lui $s6, %hi(tifa_fist)
    addiu $s6, $s6, %lo(tifa_fist)
.L801B6B2C:
    lui $a0, %hi(SplashPictureTask)
    addiu $a0, $a0, %lo(SplashPictureTask)
    jal StartEffectTask
     addiu $s3, $s3, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s0, $v0, $v1
    div $zero, $v0, $s2
    bne $s2, $zero, .L801B6B60
     nop
    break 7
.L801B6B60:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B6B78
     lui $at, 0x8000
    bne $v0, $at, .L801B6B78
     nop
    break 6
.L801B6B78:
    mfhi $v1
    lhu $v0, 0x0($s6)
    nop
    addu $v0, $v0, $v1
    subu $v0, $v0, $s1
    jal func_80042BE0
     sh $v0, 0x4($s0)
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B6BA4
     nop
    break 7
.L801B6BA4:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B6BBC
     lui $at, 0x8000
    bne $v0, $at, .L801B6BBC
     nop
    break 6
.L801B6BBC:
    mfhi $v1
    nop
    subu $v1, $zero, $v1
    jal func_80042BE0
     sh $v1, 0x6($s0)
    div $zero, $v0, $s2
    bne $s2, $zero, .L801B6BE0
     nop
    break 7
.L801B6BE0:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B6BF8
     lui $at, 0x8000
    bne $v0, $at, .L801B6BF8
     nop
    break 6
.L801B6BF8:
    mfhi $v1
    lhu $v0, 0x4($s6)
    nop
    addu $v0, $v0, $v1
    subu $v0, $v0, $s1
    jal func_80042BE0
     sh $v0, 0x8($s0)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x800
    sll $v0, $v0, 4
    mult $s5, $v0
    sh $zero, 0x18($s0)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0xC($s0)
    slti $v0, $s3, 0x6
    bne $v0, $zero, .L801B6B2C
     nop
.L801B6C68:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x22
    bne $v1, $v0, .L801B6C90
     nop
    lui $a0, %hi(tifa_actor)
    lw $a0, %lo(tifa_actor)($a0)
    jal StartFootDust
     nop
    jal StartTifaFootDust
     ori $a0, $zero, 0x1
.L801B6C90:
    lhu $v1, 0x2($s4)
    nop
    addiu $v0, $v1, -0x2B
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L801B6CBC
     andi $v1, $v1, 0x1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    lui $at, %hi(cameraShakeY)
    sh $v0, %lo(cameraShakeY)($at)
.L801B6CBC:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x2B
    bne $v1, $v0, .L801B6CD8
     nop
    lh $a0, 0x14($s4)
    jal ShowTargetHit
     nop
.L801B6CD8:
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x2F
    bne $v0, $zero, .L801B6CF8
     addiu $v0, $zero, -0x1
    lui $at, %hi(cameraShakeY)
    sh $zero, %lo(cameraShakeY)($at)
    sh $v0, 0x0($s4)
.L801B6CF8:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B6D08:
    lw $ra, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
