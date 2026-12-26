# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800A21B4 MoveWorldPlayer
# WHAT IT DOES: Moves the player on the world map from the buttons, and turns the view.
# HOW: Reads the buttons unless the player may not move. The kind of model gives the speed, the arrows the step
#      and the heading, and L1 and R1 turn the view. In the low view and in the air the step is turned with
#      the view first. A flying craft and the submarine also rise and sink, and lean in curves. Other buttons
#      count when they are newly pressed: L2 and R2 change the view, start and select the small map, one dives
#      or comes up, one opens the menu. In the end the shown angle and the middle of the picture follow the
#      wanted ones. On ground 14, the rope bridges, the player is moved even without control.
# Entry: nothing. Exit: nothing.
.section .text.MoveWorldPlayer, "ax", @progbits
.globl MoveWorldPlayer
MoveWorldPlayer:
    addiu $sp, $sp, -0xA0
    sw $ra, 0x98($sp)
    sw $s5, 0x94($sp)
    sw $s4, 0x90($sp)
    sw $s3, 0x8C($sp)
    sw $s2, 0x88($sp)
    sw $s1, 0x84($sp)
    sw $s0, 0x80($sp)
    sw $zero, 0x68($sp)
    jal SelectPlayerEntity
     sw $zero, 0x64($sp)
    jal GetPlayerEntityModel
     nop
    lui $v1, %hi(world_player_can_move)
    lw $v1, %lo(world_player_can_move)($v1)
    nop
    beq $v1, $zero, .L800A3090
     addu $s5, $v0, $zero
    lui $v0, %hi(world_position_text_is_on)
    lw $v0, %lo(world_position_text_is_on)($v0)
    nop
    bgtz $v0, .L800A307C
     nop
    jal IsWorldGroundFound
     nop
    beq $v0, $zero, .L800A307C
     nop
    jal PadReadInOwnOrder
     nop
    lui $v1, %hi(world_view_mode)
    lw $v1, %lo(world_view_mode)($v1)
    nop
    addiu $v1, $v1, -0x2
    sltiu $v1, $v1, 0x2
    bne $v1, $zero, .L800A2268
     addu $s0, $v0, $zero
    lui $v1, %hi(world_map_kind)
    lw $v1, %lo(world_map_kind)($v1)
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800A2268
     andi $v0, $s0, 0xC
    beq $v0, $zero, .L800A226C
     ori $v0, $zero, 0x5
    jal SetWorldViewMode
     ori $a0, $zero, 0x2
.L800A2268:
    ori $v0, $zero, 0x5
.L800A226C:
    bne $s5, $v0, .L800A2284
     andi $v0, $s0, 0x40
    beq $v0, $zero, .L800A2284
     lui $v0, 0xFFFF
    ori $v0, $v0, 0xFFF
    and $s0, $s0, $v0
.L800A2284:
    jal IsPlayerModelInMask
     ori $a0, $zero, 0x2000
    beq $v0, $zero, .L800A22C8
     ori $v0, $zero, 0x2
    lui $v1, %hi(world_view_mode)
    lw $v1, %lo(world_view_mode)($v1)
    nop
    bne $v1, $v0, .L800A22C8
     nop
    lui $v0, %hi(world_map_kind)
    lw $v0, %lo(world_map_kind)($v0)
    nop
    beq $v0, $v1, .L800A22C8
     andi $v0, $s0, 0x20
    beq $v0, $zero, .L800A22C8
     addiu $v0, $zero, -0x4001
    and $s0, $s0, $v0
.L800A22C8:
    jal IsPlayerOnChocobo
     nop
    bne $v0, $zero, .L800A2328
     ori $v0, $zero, 0x5
    beq $s5, $v0, .L800A2328
     slti $v0, $s5, 0x6
    beq $v0, $zero, .L800A22F8
     ori $v0, $zero, 0x3
    beq $s5, $v0, .L800A230C
     nop
    j .L800A2364
     nop
.L800A22F8:
    ori $v0, $zero, 0x6
    beq $s5, $v0, .L800A2344
     nop
    j .L800A2364
     nop
.L800A230C:
    lui $v1, %hi(worldFrameStep)
    lw $v1, %lo(worldFrameStep)($v1)
    nop
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    j .L800A237C
     sll $s1, $v0, 3
.L800A2328:
    lui $v1, %hi(worldFrameStep)
    lw $v1, %lo(worldFrameStep)($v1)
    nop
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    j .L800A237C
     sll $s1, $v0, 2
.L800A2344:
    lui $v0, %hi(worldFrameStep)
    lw $v0, %lo(worldFrameStep)($v0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    j .L800A237C
     subu $s1, $v0, $v1
.L800A2364:
    lui $v1, %hi(worldFrameStep)
    lw $v1, %lo(worldFrameStep)($v1)
    nop
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $s1, $v0, 1
.L800A237C:
    andi $v0, $s0, 0x1
    beq $v0, $zero, .L800A23A0
     andi $v0, $s0, 0x2
    lui $v0, %hi(world_last_buttons)
    lw $v0, %lo(world_last_buttons)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A23C0
     andi $v0, $s0, 0x2
.L800A23A0:
    beq $v0, $zero, .L800A242C
     nop
    lui $v0, %hi(world_last_buttons)
    lw $v0, %lo(world_last_buttons)($v0)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800A242C
     nop
.L800A23C0:
    lui $a0, %hi(world_view_mode)
    lw $a0, %lo(world_view_mode)($a0)
    ori $v0, $zero, 0x3
    beq $a0, $v0, .L800A242C
     nop
    lui $v0, %hi(world_fixed_slope)
    lw $v0, %lo(world_fixed_slope)($v0)
    nop
    bne $v0, $zero, .L800A242C
     nop
    lui $v0, %hi(world_map_kind)
    lw $v0, %lo(world_map_kind)($v0)
    nop
    addiu $v0, $v0, -0x2
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L800A242C
     sltiu $a0, $a0, 0x1
    jal SetWorldViewMode
     sll $a0, $a0, 1
    lui $v0, %hi(world_view_mode)
    lw $v0, %lo(world_view_mode)($v0)
    nop
    bne $v0, $zero, .L800A2424
     ori $v1, $zero, 0xA0
    ori $v1, $zero, 0x78
.L800A2424:
    lui $at, %hi(world_middle_y_target)
    sw $v1, %lo(world_middle_y_target)($at)
.L800A242C:
    jal IsPlayerModelInMask
     ori $a0, $zero, 0x2000
    beq $v0, $zero, .L800A2470
     ori $v0, $zero, 0x2
    lui $v1, %hi(world_view_mode)
    lw $v1, %lo(world_view_mode)($v1)
    nop
    bne $v1, $v0, .L800A2474
     addiu $v0, $zero, -0x1
    lui $v0, %hi(world_map_kind)
    lw $v0, %lo(world_map_kind)($v0)
    nop
    beq $v0, $v1, .L800A2470
     andi $v0, $s0, 0x20
    beq $v0, $zero, .L800A2474
     addiu $v0, $zero, -0x1
    ori $s0, $s0, 0x1000
.L800A2470:
    addiu $v0, $zero, -0x1
.L800A2474:
    lui $at, %hi(world_heading)
    sh $v0, %lo(world_heading)($at)
    andi $v0, $s0, 0x8000
    beq $v0, $zero, .L800A2498
     subu $v0, $zero, $s1
    sw $v0, 0x64($sp)
    addiu $v0, $zero, -0x400
    lui $at, %hi(world_heading)
    sh $v0, %lo(world_heading)($at)
.L800A2498:
    andi $v0, $s0, 0x2000
    beq $v0, $zero, .L800A24B0
     ori $v0, $zero, 0x400
    sw $s1, 0x64($sp)
    lui $at, %hi(world_heading)
    sh $v0, %lo(world_heading)($at)
.L800A24B0:
    andi $v0, $s0, 0x1000
    beq $v0, $zero, .L800A2528
     addiu $v0, $zero, -0x1
    lui $a1, %hi(world_heading)
    lhu $a1, %lo(world_heading)($a1)
    nop
    sll $a0, $a1, 16
    sra $v1, $a0, 16
    bne $v1, $v0, .L800A24F4
     sll $v0, $s1, 1
    subu $v0, $zero, $s1
    sw $v0, 0x68($sp)
    ori $v0, $zero, 0x800
    lui $at, %hi(world_heading)
    sh $v0, %lo(world_heading)($at)
    j .L800A252C
     andi $v0, $s0, 0x4000
.L800A24F4:
    addu $v0, $v0, $s1
    subu $v0, $zero, $v0
    sra $v0, $v0, 2
    sw $v0, 0x68($sp)
    sra $v0, $a0, 17
    lw $v1, 0x64($sp)
    addu $v0, $a1, $v0
    lui $at, %hi(world_heading)
    sh $v0, %lo(world_heading)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sra $v0, $v0, 2
    sw $v0, 0x64($sp)
.L800A2528:
    andi $v0, $s0, 0x4000
.L800A252C:
    beq $v0, $zero, .L800A2594
     addiu $v0, $zero, -0x1
    lui $a1, %hi(world_heading)
    lhu $a1, %lo(world_heading)($a1)
    nop
    sll $a0, $a1, 16
    sra $v1, $a0, 16
    bne $v1, $v0, .L800A2564
     sll $v0, $s1, 1
    sw $s1, 0x68($sp)
    lui $at, %hi(world_heading)
    sh $zero, %lo(world_heading)($at)
    j .L800A2594
     nop
.L800A2564:
    addu $v0, $v0, $s1
    sra $v0, $v0, 2
    sw $v0, 0x68($sp)
    sra $v0, $a0, 17
    lw $v1, 0x64($sp)
    subu $v0, $a1, $v0
    lui $at, %hi(world_heading)
    sh $v0, %lo(world_heading)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sra $v0, $v0, 2
    sw $v0, 0x64($sp)
.L800A2594:
    lui $a1, %hi(world_view_mode)
    lw $a1, %lo(world_view_mode)($a1)
    nop
    addiu $v0, $a1, -0x2
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L800A25C4
     addu $s4, $zero, $zero
    lui $v1, %hi(world_map_kind)
    lw $v1, %lo(world_map_kind)($v1)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800A2D9C
     nop
.L800A25C4:
    ori $a0, $zero, 0x3
    bne $a1, $a0, .L800A25D4
     andi $v0, $s0, 0x80
    sltu $s4, $zero, $v0
.L800A25D4:
    lui $v1, %hi(world_map_kind)
    lw $v1, %lo(world_map_kind)($v1)
    nop
    bne $v1, $a0, .L800A2620
     andi $v0, $s0, 0x20
    addu $a1, $zero, $zero
    beq $v0, $zero, .L800A2608
     andi $a0, $s0, 0xF000
    lui $v0, %hi(world_last_buttons)
    lw $v0, %lo(world_last_buttons)($v0)
    nop
    andi $v0, $v0, 0x20
    sltiu $a1, $v0, 0x1
.L800A2608:
    jal UpdateSnowfield
     nop
    lui $v1, %hi(world_view_angle_target)
    lw $v1, %lo(world_view_angle_target)($v1)
    j .L800A2780
     addu $v0, $v0, $v1
.L800A2620:
    bne $s4, $zero, .L800A2788
     srl $a0, $s0, 2
    ori $v0, $zero, 0x2
    bne $a1, $v0, .L800A2644
     andi $a0, $a0, 0x1
    beq $v1, $a1, .L800A2644
     andi $v0, $s0, 0x4000
    bne $v0, $zero, .L800A2648
     srl $v1, $s0, 13
.L800A2644:
    srl $v1, $s0, 15
.L800A2648:
    andi $v1, $v1, 0x1
    addu $v1, $v1, $a0
    beq $v1, $zero, .L800A26D4
     nop
    lui $v0, %hi(worldFrameStep)
    lw $v0, %lo(worldFrameStep)($v0)
    nop
    sll $v0, $v0, 3
    mult $v0, $v1
    ori $v1, $zero, 0x2
    lui $v0, %hi(world_map_kind)
    lw $v0, %lo(world_map_kind)($v0)
    mflo $a1
    bne $v0, $v1, .L800A268C
     addu $a0, $zero, $zero
    andi $v0, $s0, 0x4
    sltiu $a0, $v0, 0x1
.L800A268C:
    andi $v0, $s0, 0x5000
    beq $v0, $zero, .L800A26B8
     srav $v1, $a1, $a0
    lui $v0, %hi(world_view_angle_target)
    lw $v0, %lo(world_view_angle_target)($v0)
    nop
    subu $v0, $v0, $v1
    lui $at, %hi(world_view_angle_target)
    sw $v0, %lo(world_view_angle_target)($at)
    j .L800A26D8
     srl $a0, $s0, 3
.L800A26B8:
    sll $v0, $a1, 1
    lui $v1, %hi(world_view_angle_target)
    lw $v1, %lo(world_view_angle_target)($v1)
    srav $v0, $v0, $a0
    subu $v1, $v1, $v0
    lui $at, %hi(world_view_angle_target)
    sw $v1, %lo(world_view_angle_target)($at)
.L800A26D4:
    srl $a0, $s0, 3
.L800A26D8:
    lui $v1, %hi(world_view_mode)
    lw $v1, %lo(world_view_mode)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800A2708
     andi $a0, $a0, 0x1
    lui $v0, %hi(world_map_kind)
    lw $v0, %lo(world_map_kind)($v0)
    nop
    beq $v0, $v1, .L800A2708
     andi $v0, $s0, 0x4000
    bne $v0, $zero, .L800A270C
     srl $v1, $s0, 15
.L800A2708:
    srl $v1, $s0, 13
.L800A270C:
    andi $v1, $v1, 0x1
    addu $v1, $v1, $a0
    beq $v1, $zero, .L800A2788
     nop
    lui $v0, %hi(worldFrameStep)
    lw $v0, %lo(worldFrameStep)($v0)
    nop
    sll $v0, $v0, 3
    mult $v0, $v1
    ori $v1, $zero, 0x2
    lui $v0, %hi(world_map_kind)
    lw $v0, %lo(world_map_kind)($v0)
    mflo $a1
    bne $v0, $v1, .L800A2750
     addu $a0, $zero, $zero
    andi $v0, $s0, 0x8
    sltiu $a0, $v0, 0x1
.L800A2750:
    andi $v0, $s0, 0x5000
    beq $v0, $zero, .L800A276C
     srav $v0, $a1, $a0
    lui $v1, %hi(world_view_angle_target)
    lw $v1, %lo(world_view_angle_target)($v1)
    j .L800A2780
     addu $v0, $v0, $v1
.L800A276C:
    sll $v0, $a1, 1
    lui $v1, %hi(world_view_angle_target)
    lw $v1, %lo(world_view_angle_target)($v1)
    srav $v0, $v0, $a0
    addu $v0, $v0, $v1
.L800A2780:
    lui $at, %hi(world_view_angle_target)
    sw $v0, %lo(world_view_angle_target)($at)
.L800A2788:
    lui $v1, %hi(world_view_angle_target)
    lw $v1, %lo(world_view_angle_target)($v1)
    nop
    bgez $v1, .L800A27A4
     slti $v0, $v1, 0x1000
    j .L800A27B0
     addiu $v0, $v1, 0x1000
.L800A27A4:
    bne $v0, $zero, .L800A27BC
     andi $v0, $s0, 0x8000
    addiu $v0, $v1, -0x1000
.L800A27B0:
    lui $at, %hi(world_view_angle_target)
    sw $v0, %lo(world_view_angle_target)($at)
    andi $v0, $s0, 0x8000
.L800A27BC:
    beq $v0, $zero, .L800A27CC
     addu $s3, $zero, $zero
    j .L800A27DC
     ori $s3, $zero, 0x80
.L800A27CC:
    andi $v0, $s0, 0x2000
    beq $v0, $zero, .L800A27DC
     nop
    addiu $s3, $zero, -0x80
.L800A27DC:
    lui $v1, %hi(world_view_mode)
    lw $v1, %lo(world_view_mode)($v1)
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800A2804
     ori $v0, $zero, 0x2
    lui $v1, %hi(world_map_kind)
    lw $v1, %lo(world_map_kind)($v1)
    nop
    bne $v1, $v0, .L800A2908
     addiu $v0, $zero, -0x1
.L800A2804:
    beq $s4, $zero, .L800A281C
     andi $v0, $s0, 0xF000
    bne $v0, $zero, .L800A282C
     addu $a0, $s1, $zero
    j .L800A282C
     addu $a0, $zero, $zero
.L800A281C:
    andi $v0, $s0, 0x20
    bne $v0, $zero, .L800A282C
     addu $a0, $s1, $zero
    addu $a0, $zero, $zero
.L800A282C:
    lui $v1, %hi(world_map_kind)
    lw $v1, %lo(world_map_kind)($v1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800A285C
     addu $v1, $a0, $zero
    lui $v1, %hi(world_craft_speed)
    lh $v1, %lo(world_craft_speed)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    addu $v0, $v0, $a0
    srl $v1, $v0, 2
.L800A285C:
    lui $at, %hi(world_craft_speed)
    sh $v1, %lo(world_craft_speed)($at)
    beq $s4, $zero, .L800A28E0
     andi $v0, $s0, 0x8000
    beq $v0, $zero, .L800A2884
     sll $v0, $v1, 16
    sra $v0, $v0, 16
    subu $v0, $zero, $v0
    j .L800A28A0
     sw $v0, 0x64($sp)
.L800A2884:
    andi $v0, $s0, 0x2000
    beq $v0, $zero, .L800A289C
     sll $v0, $v1, 16
    sra $v0, $v0, 16
    j .L800A28A0
     sw $v0, 0x64($sp)
.L800A289C:
    sw $zero, 0x64($sp)
.L800A28A0:
    andi $v0, $s0, 0x1000
    beq $v0, $zero, .L800A28BC
     nop
    lui $v0, %hi(world_craft_speed)
    lh $v0, %lo(world_craft_speed)($v0)
    j .L800A28F0
     subu $v0, $zero, $v0
.L800A28BC:
    andi $v0, $s0, 0x4000
    beq $v0, $zero, .L800A28D8
     nop
    lui $v0, %hi(world_craft_speed)
    lh $v0, %lo(world_craft_speed)($v0)
    j .L800A28F4
     sw $v0, 0x68($sp)
.L800A28D8:
    j .L800A28F4
     sw $zero, 0x68($sp)
.L800A28E0:
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    subu $v0, $zero, $v0
    sw $zero, 0x64($sp)
.L800A28F0:
    sw $v0, 0x68($sp)
.L800A28F4:
    andi $v0, $s0, 0x20
    bne $v0, $zero, .L800A2938
     nop
    j .L800A2938
     addu $s3, $zero, $zero
.L800A2908:
    lui $v1, %hi(world_heading)
    lh $v1, %lo(world_heading)($v1)
    nop
    beq $v1, $v0, .L800A2938
     addu $a1, $v1, $zero
    lui $a0, %hi(world_view_angle_target)
    lhu $a0, %lo(world_view_angle_target)($a0)
    nop
    subu $a0, $a1, $a0
    sll $a0, $a0, 16
    jal TurnActiveEntity
     sra $a0, $a0, 16
.L800A2938:
    addiu $a0, $sp, 0x38
    lhu $v1, 0x64($sp)
    lhu $a2, 0x68($sp)
    lui $v0, %hi(world_view_angle_target)
    lhu $v0, %lo(world_view_angle_target)($v0)
    addiu $a1, $sp, 0x10
    sh $zero, 0x32($sp)
    sh $zero, 0x3C($sp)
    sh $zero, 0x38($sp)
    subu $v0, $zero, $v0
    sh $v1, 0x30($sp)
    sh $a2, 0x34($sp)
    jal RotMatrix
     sh $v0, 0x3A($sp)
    addiu $a0, $sp, 0x10
    addiu $s1, $sp, 0x50
    addu $a1, $s1, $zero
    sw $zero, 0x58($sp)
    sw $zero, 0x54($sp)
    jal TransMatrix
     sw $zero, 0x50($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addiu $a0, $sp, 0x30
    addiu $a1, $sp, 0x40
    jal RotTrans
     addiu $a2, $sp, 0x60
    lw $v1, 0x48($sp)
    lw $v0, 0x40($sp)
    sw $v1, 0x68($sp)
    lui $v1, %hi(world_view_mode)
    lw $v1, %lo(world_view_mode)($v1)
    sw $v0, 0x64($sp)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800A2AB4
     addu $s2, $zero, $zero
    bne $s4, $zero, .L800A2AB4
     nop
    jal GetPlayerEntityPosition
     addu $a0, $s1, $zero
    andi $v0, $s0, 0x1000
    beq $v0, $zero, .L800A2A28
     nop
    lw $v0, 0x54($sp)
    nop
    slti $v0, $v0, 0x1F5
    bne $v0, $zero, .L800A2A28
     nop
    lui $v0, %hi(world_is_high)
    lw $v0, %lo(world_is_high)($v0)
    nop
    beq $v0, $zero, .L800A2A28
     nop
    jal GetPlayerTerrain
     nop
    ori $v1, $zero, 0x1B
    bne $v0, $v1, .L800A2A44
     nop
.L800A2A28:
    lw $a2, 0x54($sp)
    lui $a1, %hi(world_highest_place)
    lw $a1, %lo(world_highest_place)($a1)
    nop
    slt $v0, $a1, $a2
    beq $v0, $zero, .L800A2A74
     andi $v0, $s0, 0x4000
.L800A2A44:
    lui $v0, %hi(worldFrameStep)
    lw $v0, %lo(worldFrameStep)($v0)
    ori $s2, $zero, 0xA
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    addu $a0, $a0, $v0
    sll $a0, $a0, 1
    jal RaiseActiveEntity
     subu $a0, $zero, $a0
    j .L800A2AB4
     nop
.L800A2A74:
    beq $v0, $zero, .L800A2AB4
     nop
    lui $v0, %hi(worldFrameStep)
    lw $v0, %lo(worldFrameStep)($v0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $a0, $v1, 1
    subu $v0, $a1, $a0
    slt $v0, $a2, $v0
    beq $v0, $zero, .L800A2AB4
     nop
    jal RaiseActiveEntity
     addiu $s2, $zero, -0xA
.L800A2AB4:
    lui $v1, %hi(world_map_kind)
    lw $v1, %lo(world_map_kind)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800A2B60
     nop
    jal GetPlayerEntityPosition
     addiu $a0, $sp, 0x50
    andi $v0, $s0, 0x1000
    beq $v0, $zero, .L800A2B28
     andi $v0, $s0, 0x4000
    lw $v0, 0x54($sp)
    nop
    slti $v0, $v0, -0x1387
    bne $v0, $zero, .L800A2B28
     andi $v0, $s0, 0x4000
    lui $v0, %hi(world_is_high)
    lw $v0, %lo(world_is_high)($v0)
    nop
    beq $v0, $zero, .L800A2B28
     andi $v0, $s0, 0x4000
    lui $v0, %hi(worldFrameStep)
    lw $v0, %lo(worldFrameStep)($v0)
    ori $s2, $zero, 0xA
    sll $a0, $v0, 4
    subu $a0, $a0, $v0
    sll $a0, $a0, 1
    jal RaiseActiveEntity
     subu $a0, $zero, $a0
    andi $v0, $s0, 0x4000
.L800A2B28:
    beq $v0, $zero, .L800A2B60
     nop
    lw $v0, 0x54($sp)
    nop
    slti $v0, $v0, -0xBB8
    beq $v0, $zero, .L800A2B60
     nop
    lui $v0, %hi(worldFrameStep)
    lw $v0, %lo(worldFrameStep)($v0)
    addiu $s2, $zero, -0xA
    sll $a0, $v0, 4
    subu $a0, $a0, $v0
    jal RaiseActiveEntity
     sll $a0, $a0, 1
.L800A2B60:
    lui $v1, %hi(world_view_mode)
    lw $v1, %lo(world_view_mode)($v1)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800A2C68
     nop
    jal IsActiveEntityMoving
     addu $s1, $zero, $zero
    beq $v0, $zero, .L800A2BA8
     nop
    lui $v0, %hi(world_lean)
    lw $v0, %lo(world_lean)($v0)
    nop
    bgez $v0, .L800A2B9C
     nop
    subu $v0, $zero, $v0
.L800A2B9C:
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L800A2BB0
     nop
.L800A2BA8:
    beq $s3, $zero, .L800A2BB4
     nop
.L800A2BB0:
    ori $s1, $zero, 0x1
.L800A2BB4:
    lui $v1, %hi(worldFrameStep)
    lw $v1, %lo(worldFrameStep)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A2BD4
     sll $a0, $s1, 1
    ori $v0, $a0, 0x1
    j .L800A2BD8
     addiu $a1, $v0, 0x3
.L800A2BD4:
    addiu $a1, $a0, 0x3
.L800A2BD8:
    ori $a0, $zero, 0x1
    sllv $v0, $a0, $a1
    lui $v1, %hi(world_lean)
    lw $v1, %lo(world_lean)($v1)
    addiu $v0, $v0, -0x1
    mult $v0, $v1
    lui $v1, %hi(world_climb)
    lw $v1, %lo(world_climb)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    addu $v0, $v0, $s2
    sra $v0, $v0, 2
    addiu $v1, $a1, -0x1
    sllv $a0, $a0, $v1
    lui $at, %hi(world_climb)
    sw $v0, %lo(world_climb)($at)
    mflo $v0
    addu $v0, $v0, $s3
    addu $v0, $v0, $a0
    lui $a0, %hi(world_climb)
    lhu $a0, %lo(world_climb)($a0)
    srav $v0, $v0, $a1
    lui $at, %hi(world_lean)
    sw $v0, %lo(world_lean)($at)
    lui $a2, %hi(world_lean)
    lhu $a2, %lo(world_lean)($a2)
    addiu $a0, $a0, 0x4
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $a1, $a2, 18
    sra $a1, $a1, 16
    subu $a2, $zero, $a2
    sll $a2, $a2, 17
    jal SetPlayerEntityTilt
     sra $a2, $a2, 16
.L800A2C68:
    bne $s3, $zero, .L800A2C9C
     nop
    lui $v0, %hi(world_lean)
    lw $v0, %lo(world_lean)($v0)
    nop
    bgez $v0, .L800A2C88
     nop
    subu $v0, $zero, $v0
.L800A2C88:
    slti $v0, $v0, 0x5
    beq $v0, $zero, .L800A2C9C
     nop
    lui $at, %hi(world_lean)
    sw $zero, %lo(world_lean)($at)
.L800A2C9C:
    lui $v1, %hi(world_map_kind)
    lw $v1, %lo(world_map_kind)($v1)
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800A2DCC
     addiu $v0, $zero, -0x1
    lui $v1, %hi(world_heading)
    lh $v1, %lo(world_heading)($v1)
    nop
    beq $v1, $v0, .L800A2D34
     addu $a0, $v1, $zero
    addiu $v0, $a0, 0x800
    lui $at, %hi(world_heading)
    sh $v0, %lo(world_heading)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x801
    bne $v0, $zero, .L800A2CF4
     andi $v0, $s0, 0x4000
    addiu $v0, $a0, -0x800
    lui $at, %hi(world_heading)
    sh $v0, %lo(world_heading)($at)
    andi $v0, $s0, 0x4000
.L800A2CF4:
    bne $v0, $zero, .L800A2D18
     ori $v1, $zero, 0x800
    lui $v0, %hi(world_heading)
    lhu $v0, %lo(world_heading)($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    lui $at, %hi(world_heading)
    sh $v0, %lo(world_heading)($at)
.L800A2D18:
    lui $v0, %hi(world_heading)
    lh $v0, %lo(world_heading)($v0)
    nop
    lui $at, %hi(world_walk_angle)
    sw $v0, %lo(world_walk_angle)($at)
    j .L800A2D4C
     nop
.L800A2D34:
    lui $v0, %hi(world_walk_angle)
    lhu $v0, %lo(world_walk_angle)($v0)
    nop
    lui $at, %hi(world_heading)
    sh $v0, %lo(world_heading)($at)
    ori $v1, $zero, 0x800
.L800A2D4C:
    lui $v0, %hi(world_view_angle_target)
    lw $v0, %lo(world_view_angle_target)($v0)
    lui $a0, %hi(world_view_mode)
    lw $a0, %lo(world_view_mode)($a0)
    subu $v1, $v1, $v0
    ori $v0, $zero, 0x2
    bne $a0, $v0, .L800A2D90
     nop
    lui $v0, %hi(world_map_kind)
    lw $v0, %lo(world_map_kind)($v0)
    nop
    beq $v0, $a0, .L800A2D90
     nop
    lui $v0, %hi(world_heading)
    lh $v0, %lo(world_heading)($v0)
    nop
    addu $v1, $v1, $v0
.L800A2D90:
    sll $a0, $v1, 16
    j .L800A2DC4
     sra $a0, $a0, 16
.L800A2D9C:
    lui $v0, %hi(world_lean)
    lw $v0, %lo(world_lean)($v0)
    lui $a0, %hi(world_heading)
    lh $a0, %lo(world_heading)($a0)
    sra $v0, $v0, 1
    lui $at, %hi(world_lean)
    sw $v0, %lo(world_lean)($at)
    addiu $v0, $zero, -0x1
    beq $a0, $v0, .L800A2DD0
     ori $v0, $zero, 0x6
.L800A2DC4:
    jal TurnActiveEntity
     nop
.L800A2DCC:
    ori $v0, $zero, 0x6
.L800A2DD0:
    bne $s5, $v0, .L800A2E24
     andi $v0, $s0, 0xF000
    beq $v0, $zero, .L800A2E00
     nop
    lui $v0, %hi(world_last_buttons)
    lw $v0, %lo(world_last_buttons)($v0)
    nop
    andi $v0, $v0, 0xF000
    bne $v0, $zero, .L800A2E24
     ori $a0, $zero, 0x8
    j .L800A2E1C
     ori $a1, $zero, 0x20
.L800A2E00:
    lui $v0, %hi(world_last_buttons)
    lw $v0, %lo(world_last_buttons)($v0)
    nop
    andi $v0, $v0, 0xF000
    beq $v0, $zero, .L800A2E24
     ori $a0, $zero, 0x8
    addu $a1, $zero, $zero
.L800A2E1C:
    jal SlideWorldVehiclePitch
     nop
.L800A2E24:
    jal IsPlayerModelInMask
     ori $a0, $zero, 0x2000
    beq $v0, $zero, .L800A2EA8
     andi $v0, $s0, 0x40
    beq $v0, $zero, .L800A2EAC
     andi $v0, $s0, 0x800
    lui $v0, %hi(world_last_buttons)
    lw $v0, %lo(world_last_buttons)($v0)
    nop
    andi $v0, $v0, 0x40
    bne $v0, $zero, .L800A2EAC
     andi $v0, $s0, 0x800
    lui $v1, %hi(world_map_kind)
    lw $v1, %lo(world_map_kind)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800A2E8C
     nop
    jal GetPlayerTerrain
     nop
    ori $v1, $zero, 0x3
    bne $v0, $v1, .L800A2E8C
     nop
    jal StartSubmarineRise
     nop
    j .L800A2EAC
     andi $v0, $s0, 0x800
.L800A2E8C:
    jal GetPlayerTerrain
     nop
    ori $v1, $zero, 0x3
    bne $v0, $v1, .L800A2EAC
     andi $v0, $s0, 0x800
    jal StartSubmarineDive
     nop
.L800A2EA8:
    andi $v0, $s0, 0x800
.L800A2EAC:
    beq $v0, $zero, .L800A2ECC
     andi $v0, $s0, 0x100
    lui $v0, %hi(world_last_buttons)
    lw $v0, %lo(world_last_buttons)($v0)
    nop
    andi $v0, $v0, 0x800
    beq $v0, $zero, .L800A2EEC
     andi $v0, $s0, 0x100
.L800A2ECC:
    beq $v0, $zero, .L800A2F64
     andi $v0, $s0, 0x10
    lui $v0, %hi(world_last_buttons)
    lw $v0, %lo(world_last_buttons)($v0)
    nop
    andi $v0, $v0, 0x100
    bne $v0, $zero, .L800A2F64
     andi $v0, $s0, 0x10
.L800A2EEC:
    lui $v0, %hi(world_map_kind)
    lw $v0, %lo(world_map_kind)($v0)
    nop
    bne $v0, $zero, .L800A2F44
     nop
    jal GetWorldRadarMode
     nop
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $v0, $v0, 0x1
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    sll $v0, $v0, 16
    j .L800A2F58
     sra $a0, $v0, 16
.L800A2F44:
    jal GetWorldRadarMode
     nop
    sll $v0, $v0, 16
    sltiu $v0, $v0, 0x1
    sll $a0, $v0, 1
.L800A2F58:
    jal SetWorldRadarMode
     nop
    andi $v0, $s0, 0x10
.L800A2F64:
    beq $v0, $zero, .L800A2FFC
     andi $v0, $s0, 0xA00C
    lui $v0, %hi(world_last_buttons)
    lw $v0, %lo(world_last_buttons)($v0)
    nop
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L800A2FFC
     andi $v0, $s0, 0xA00C
    lui $v1, %hi(world_progress)
    lw $v1, %lo(world_progress)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A2FFC
     andi $v0, $s0, 0xA00C
    ori $v0, $zero, 0x3
    bne $s5, $v0, .L800A2FB4
     nop
    jal CallWorldSystemScript
     ori $a0, $zero, 0x6
    j .L800A2FFC
     andi $v0, $s0, 0xA00C
.L800A2FB4:
    jal IsPlayerModelInMask
     ori $a0, $zero, 0x47
    beq $v0, $zero, .L800A2FFC
     andi $v0, $s0, 0xA00C
    jal GetPlayerTerrain
     nop
    ori $v1, $zero, 0xE
    beq $v0, $v1, .L800A2FF8
     ori $a0, $zero, 0x10
    jal StartWorldFadeOut
     ori $a1, $zero, 0x1
    addu $a0, $zero, $zero
    jal SetWorldPlayerControl
     ori $a1, $zero, 0x1
    ori $v0, $zero, 0x2
    lui $at, %hi(world_progress)
    sw $v0, %lo(world_progress)($at)
.L800A2FF8:
    andi $v0, $s0, 0xA00C
.L800A2FFC:
    beq $v0, $zero, .L800A300C
     nop
    jal GetWorldRandom
     nop
.L800A300C:
    lui $at, %hi(world_last_buttons)
    sw $s0, %lo(world_last_buttons)($at)
    jal GetPlayerTerrain
     nop
    ori $v1, $zero, 0xE
    bne $v0, $v1, .L800A3038
     ori $v0, $zero, 0x5
    addiu $a0, $sp, 0x64
    jal AddRopeBridgePush
     addiu $a1, $sp, 0x68
    ori $v0, $zero, 0x5
.L800A3038:
    bne $s5, $v0, .L800A3064
     nop
    lw $v0, 0x64($sp)
    lw $v1, 0x68($sp)
    nop
    or $v0, $v0, $v1
    beq $v0, $zero, .L800A305C
     addiu $a0, $zero, -0x1ED
    ori $a0, $zero, 0x1ED
.L800A305C:
    jal SetWorldVehicleSound
     nop
.L800A3064:
    lw $a0, 0x64($sp)
    lw $a1, 0x68($sp)
    jal MoveActiveEntity
     nop
    jal StopActiveEntityAtOthers
     nop
.L800A307C:
    lui $v0, %hi(world_player_can_move)
    lw $v0, %lo(world_player_can_move)($v0)
    nop
    bne $v0, $zero, .L800A30C4
     nop
.L800A3090:
    jal GetPlayerTerrain
     nop
    ori $v1, $zero, 0xE
    bne $v0, $v1, .L800A30C4
     addiu $a0, $sp, 0x64
    jal AddRopeBridgePush
     addiu $a1, $sp, 0x68
    lw $a0, 0x64($sp)
    lw $a1, 0x68($sp)
    jal MoveActiveEntity
     nop
    jal StopActiveEntityAtOthers
     nop
.L800A30C4:
    lui $v1, %hi(world_view_mode)
    lw $v1, %lo(world_view_mode)($v1)
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800A3100
     nop
    lui $v0, %hi(world_middle_y)
    lw $v0, %lo(world_middle_y)($v0)
    lui $a0, %hi(world_middle_y_target)
    lw $a0, %lo(world_middle_y_target)($a0)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    sra $v1, $v1, 2
    lui $at, %hi(world_middle_y)
    sw $v1, %lo(world_middle_y)($at)
.L800A3100:
    lui $a0, %hi(world_view_angle_target)
    lw $a0, %lo(world_view_angle_target)($a0)
    lui $v1, %hi(world_view_angle)
    lw $v1, %lo(world_view_angle)($v1)
    addiu $v0, $a0, -0x800
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800A3130
     addiu $v0, $v1, 0x1000
    addiu $v0, $a0, 0x800
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A3138
     addiu $v0, $v1, -0x1000
.L800A3130:
    lui $at, %hi(world_view_angle)
    sw $v0, %lo(world_view_angle)($at)
.L800A3138:
    lui $v1, %hi(worldFrameStep)
    lw $v1, %lo(worldFrameStep)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A3170
     nop
    lui $v0, %hi(world_view_angle)
    lw $v0, %lo(world_view_angle)($v0)
    lui $a0, %hi(world_view_angle_target)
    lw $a0, %lo(world_view_angle_target)($a0)
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    addu $v1, $v1, $a0
    j .L800A3190
     sra $v1, $v1, 5
.L800A3170:
    lui $v0, %hi(world_view_angle)
    lw $v0, %lo(world_view_angle)($v0)
    lui $a0, %hi(world_view_angle_target)
    lw $a0, %lo(world_view_angle_target)($a0)
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    addu $v1, $v1, $a0
    sra $v1, $v1, 4
.L800A3190:
    lui $at, %hi(world_view_angle)
    sw $v1, %lo(world_view_angle)($at)
    lw $ra, 0x98($sp)
    lw $s5, 0x94($sp)
    lw $s4, 0x90($sp)
    lw $s3, 0x8C($sp)
    lw $s2, 0x88($sp)
    lw $s1, 0x84($sp)
    lw $s0, 0x80($sp)
    addiu $sp, $sp, 0xA0
    jr $ra
     nop

# @routine world 800A31C0 SetWorldWalkAngle
# WHAT IT DOES: Keeps an angle of the player's model as the heading last walked, as the view sees it.
# HOW: Takes the view's turn into account and half a circle off.
# Entry: the angle. Exit: nothing.
.section .text.SetWorldWalkAngle, "ax", @progbits
.globl SetWorldWalkAngle
SetWorldWalkAngle:
    sll $a0, $a0, 16
    lui $v0, %hi(world_view_angle_target)
    lw $v0, %lo(world_view_angle_target)($v0)
    sra $a0, $a0, 16
    addiu $v0, $v0, -0x800
    addu $a0, $a0, $v0
    lui $at, %hi(world_walk_angle)
    sw $a0, %lo(world_walk_angle)($at)
    jr $ra
     nop
