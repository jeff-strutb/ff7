# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine highway 800AB674 SetUpChaseCamera
# WHAT IT DOES: sets up the camera for the start of the chase.
# HOW: kind 1, which follows the player.
# Entry: nothing. Exit: chase_camera_kind and the places the camera is worked out from.
.section .text.SetUpChaseCamera, "ax", @progbits
.globl SetUpChaseCamera
SetUpChaseCamera:
    lui $v1, %hi(path_file_counts)
    lw $v1, %lo(path_file_counts)($v1)
    lui $a0, %hi(path_file_starts)
    lw $a0, %lo(path_file_starts)($a0)
    ori $v0, $zero, 0x1
    lui $at, %hi(chase_camera_kind)
    sb $v0, %lo(chase_camera_kind)($at)
    addiu $v0, $zero, -0x7D0
    lui $at, %hi(D_800B41E0)
    sw $v0, %lo(D_800B41E0)($at)
    addiu $v0, $zero, -0x1F4
    lui $at, %hi(chase_eye)
    sw $zero, %lo(chase_eye)($at)
    lui $at, %hi(D_800B41DC)
    sw $zero, %lo(D_800B41DC)($at)
    lui $at, %hi(chase_look_at)
    sw $zero, %lo(chase_look_at)($at)
    lui $at, %hi(D_800B41EC)
    sw $zero, %lo(D_800B41EC)($at)
    lui $at, %hi(D_800B41F0)
    sw $zero, %lo(D_800B41F0)($at)
    lui $at, %hi(fixed_camera_target)
    sw $zero, %lo(fixed_camera_target)($at)
    lui $at, %hi(D_800B41FC)
    sw $zero, %lo(D_800B41FC)($at)
    lui $at, %hi(D_800B4200)
    sw $zero, %lo(D_800B4200)($at)
    lui $at, %hi(fixed_camera_eye)
    sw $zero, %lo(fixed_camera_eye)($at)
    lui $at, %hi(D_800B420C)
    sw $zero, %lo(D_800B420C)($at)
    lui $at, %hi(D_800B4210)
    sw $v0, %lo(D_800B4210)($at)
    lui $at, %hi(camera_lift)
    sw $zero, %lo(camera_lift)($at)
    lui $at, %hi(waiting_camera_place)
    sw $zero, %lo(waiting_camera_place)($at)
    lui $at, %hi(waiting_camera_offset)
    sh $zero, %lo(waiting_camera_offset)($at)
    lui $at, %hi(D_800BE2FA)
    sh $zero, %lo(D_800BE2FA)($at)
    lui $at, %hi(D_800BE2FC)
    sh $zero, %lo(D_800BE2FC)($at)
    lui $at, %hi(chase_path_counts)
    sw $v1, %lo(chase_path_counts)($at)
    lui $at, %hi(chase_path_starts)
    sw $a0, %lo(chase_path_starts)($at)
    jr $ra
     nop

# @routine highway 800AB738 AimHighwayCamera
# WHAT IT DOES: works out the camera for the frame, and how loud the riders are and from which side they are heard.
# HOW: the player's engine is on sound channels 1, 2 and 4, the nearest enemy's on 3: up to 90 less loud by its distance
#      from the camera, and to the side by its direction. The camera goes up when a rider comes near to it, or when the
#      player is far ahead. Kind 1 follows the player, half as far to the side as he is; kind 4 does the same but moves
#      along a path; kind 5 waits at a place of the road; kind 0 rides at a fixed distance. All look at the player. The
#      walls on one side are drawn earlier when the camera stands behind them. The view's matrices are the turn to the
#      target and then the roll of the road.
# Entry: place = the chase's place on the road. Exit: the matrices of chase_camera, chase_camera_pos, camera_heading the direction
#      of the view, nearest_enemy the nearest enemy, the volumes motorcycle_volume, nearest_enemy_volume and motorcycle_volume_copy.
.section .text.AimHighwayCamera, "ax", @progbits
.globl AimHighwayCamera
AimHighwayCamera:
    addiu $sp, $sp, -0x1A8
    sw $s5, 0x19C($sp)
    addu $s5, $a0, $zero
    lui $a0, %hi(D_800B4F64)
    lw $a0, %lo(D_800B4F64)($a0)
    sw $s1, 0x18C($sp)
    lui $s1, %hi(chase_eye)
    addiu $s1, $s1, %lo(chase_eye)
    sw $ra, 0x1A4($sp)
    sw $s6, 0x1A0($sp)
    sw $s4, 0x198($sp)
    sw $s3, 0x194($sp)
    sw $s2, 0x190($sp)
    sw $s0, 0x188($sp)
    lw $v1, 0x0($s1)
    lw $v0, 0x18($a0)
    nop
    subu $v0, $v0, $v1
    mult $v0, $v0
    sw $v0, 0x98($sp)
    lw $v0, 0x1C($a0)
    lui $v1, %hi(D_800B41DC)
    lw $v1, %lo(D_800B41DC)($v1)
    mflo $a1
    subu $v0, $v0, $v1
    mult $v0, $v0
    lui $v1, %hi(D_800B41E0)
    lw $v1, %lo(D_800B41E0)($v1)
    sw $v0, 0x9C($sp)
    lw $v0, 0x20($a0)
    mflo $a0
    subu $v0, $v0, $v1
    mult $v0, $v0
    sw $v0, 0xA0($sp)
    addu $a1, $a1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    addiu $a0, $sp, 0x98
    addiu $a1, $sp, 0xF8
    sw $v0, 0x158($sp)
    sra $v0, $v0, 5
    jal func_80039EC4
     sw $v0, 0x170($sp)
    lw $a0, 0x100($sp)
    lw $a1, 0xF8($sp)
    jal ratan2
     nop
    lui $v1, %hi(camera_heading)
    lw $v1, %lo(camera_heading)($v1)
    nop
    addiu $v1, $v1, 0x400
    subu $s0, $v1, $v0
    slti $v0, $s0, 0x801
    bne $v0, $zero, .L800AB820
     slti $v0, $s0, -0x800
    addiu $s0, $s0, -0x1000
    slti $v0, $s0, -0x800
.L800AB820:
    beq $v0, $zero, .L800AB82C
     nop
    addiu $s0, $s0, 0x1000
.L800AB82C:
    sra $s0, $s0, 2
    addiu $s0, $s0, 0x40
    slti $v0, $s0, 0x80
    bne $v0, $zero, .L800AB844
     nop
    ori $s0, $zero, 0x7F
.L800AB844:
    bgez $s0, .L800AB850
     nop
    addu $s0, $zero, $zero
.L800AB850:
    lw $v0, 0x170($sp)
    nop
    slti $v0, $v0, 0x5B
    bne $v0, $zero, .L800AB868
     ori $v0, $zero, 0x5A
    sw $v0, 0x170($sp)
.L800AB868:
    lw $v0, 0x170($sp)
    nop
    bgez $v0, .L800AB87C
     addu $a0, $s0, $zero
    sw $zero, 0x170($sp)
.L800AB87C:
    ori $a1, $zero, 0x2
    ori $s2, $zero, 0x1
    addu $s4, $s1, $zero
    ori $s6, $zero, 0x5
    addiu $s1, $sp, 0x14
    lw $v1, 0x170($sp)
    ori $v0, $zero, 0x7F
    subu $v0, $v0, $v1
    lui $at, %hi(motorcycle_volume)
    sw $v0, %lo(motorcycle_volume)($at)
    lui $at, %hi(motorcycle_volume_copy)
    sw $v0, %lo(motorcycle_volume_copy)($at)
    jal SetHighwaySoundSide
     ori $s3, $zero, 0x180
    addu $a0, $s0, $zero
    jal SetHighwaySoundSide
     ori $a1, $zero, 0x4
    lui $a0, %hi(motorcycle_volume)
    lw $a0, %lo(motorcycle_volume)($a0)
    jal SetHighwaySoundVolume
     ori $a1, $zero, 0x1
    lui $a0, %hi(motorcycle_volume)
    lw $a0, %lo(motorcycle_volume)($a0)
    jal SetHighwaySoundVolume
     ori $a1, $zero, 0x4
    lui $v0, 0x7FFF
    lw $v1, 0x158($sp)
    ori $v0, $v0, 0xFFFF
    lui $at, %hi(nearest_enemy_distance)
    sw $v0, %lo(nearest_enemy_distance)($at)
    lui $at, %hi(nearest_enemy)
    sw $zero, %lo(nearest_enemy)($at)
    lui $at, %hi(nearest_rider_distance)
    sw $v1, %lo(nearest_rider_distance)($at)
.L800AB904:
    sll $a1, $s2, 4
    addiu $a0, $sp, 0x98
    lui $at, %hi(D_800B4F64)
    addiu $at, $at, %lo(D_800B4F64)
    addu $at, $at, $s3
    lw $a2, 0x0($at)
    lw $v1, 0x0($s4)
    lw $v0, 0x18($a2)
    addu $a0, $a0, $a1
    subu $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lw $v0, 0x0($a0)
    nop
    mult $v0, $v0
    lw $v1, 0x4($s4)
    lw $v0, 0x1C($a2)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x4($a0)
    mflo $a1
    lw $v0, 0x4($a0)
    nop
    mult $v0, $v0
    lw $v1, 0x8($s4)
    lw $v0, 0x20($a2)
    mflo $a2
    subu $v0, $v0, $v1
    mult $v0, $v0
    sw $v0, 0x8($a0)
    addu $a1, $a1, $a2
    lui $v0, %hi(D_800B4F8C)
    addiu $v0, $v0, %lo(D_800B4F8C)
    addu $s0, $s3, $v0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    sw $v0, 0x148($s1)
    lw $a0, 0x148($s1)
    lui $v1, %hi(nearest_rider_distance)
    lw $v1, %lo(nearest_rider_distance)($v1)
    sra $v0, $v0, 5
    slt $v1, $a0, $v1
    beq $v1, $zero, .L800AB9D4
     sw $v0, 0x160($s1)
    blez $s2, .L800AB9D4
     nop
    lw $v0, 0x0($s0)
    nop
    beq $v0, $s6, .L800AB9D4
     nop
    lui $at, %hi(nearest_rider_distance)
    sw $a0, %lo(nearest_rider_distance)($at)
.L800AB9D4:
    lw $v0, 0x148($s1)
    lui $v1, %hi(nearest_enemy_distance)
    lw $v1, %lo(nearest_enemy_distance)($v1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800ABA20
     addiu $s3, $s3, 0x180
    slti $v0, $s2, 0x2
    bne $v0, $zero, .L800ABA20
     nop
    lw $v0, 0x0($s0)
    nop
    beq $v0, $s6, .L800ABA20
     nop
    lw $v0, 0x148($s1)
    lui $at, %hi(nearest_enemy)
    sw $s2, %lo(nearest_enemy)($at)
    lui $at, %hi(nearest_enemy_distance)
    sw $v0, %lo(nearest_enemy_distance)($at)
.L800ABA20:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x6
    bne $v0, $zero, .L800AB904
     addiu $s1, $s1, 0x4
    lui $a1, %hi(nearest_enemy)
    lw $a1, %lo(nearest_enemy)($a1)
    nop
    beq $a1, $zero, .L800ABB68
     addiu $a0, $sp, 0x98
    sll $a1, $a1, 4
    addu $a0, $a0, $a1
    addiu $s0, $sp, 0xF8
    jal func_80039EC4
     addu $a1, $s0, $a1
    lui $v0, %hi(nearest_enemy)
    lw $v0, %lo(nearest_enemy)($v0)
    nop
    sll $v0, $v0, 4
    addu $s0, $s0, $v0
    lw $a0, 0x8($s0)
    lw $a1, 0x0($s0)
    jal ratan2
     nop
    lui $v1, %hi(camera_heading)
    lw $v1, %lo(camera_heading)($v1)
    nop
    addiu $v1, $v1, 0x400
    subu $s0, $v1, $v0
    slti $v0, $s0, 0x801
    bne $v0, $zero, .L800ABAA4
     slti $v0, $s0, -0x800
    addiu $s0, $s0, -0x1000
    slti $v0, $s0, -0x800
.L800ABAA4:
    beq $v0, $zero, .L800ABAB0
     nop
    addiu $s0, $s0, 0x1000
.L800ABAB0:
    sra $s0, $s0, 2
    addiu $s0, $s0, 0x40
    slti $v0, $s0, 0x80
    bne $v0, $zero, .L800ABAC8
     nop
    ori $s0, $zero, 0x7F
.L800ABAC8:
    bgez $s0, .L800ABAD4
     addiu $a2, $sp, 0x10
    addu $s0, $zero, $zero
.L800ABAD4:
    lui $v0, %hi(nearest_enemy)
    lw $v0, %lo(nearest_enemy)($v0)
    nop
    sll $v0, $v0, 2
    addu $v1, $v0, $a2
    lw $v0, 0x160($v1)
    nop
    slti $v0, $v0, 0x5B
    bne $v0, $zero, .L800ABB00
     ori $v0, $zero, 0x5A
    sw $v0, 0x160($v1)
.L800ABB00:
    lui $v0, %hi(nearest_enemy)
    lw $v0, %lo(nearest_enemy)($v0)
    nop
    sll $v0, $v0, 2
    addu $v1, $v0, $a2
    lw $v0, 0x160($v1)
    nop
    bgez $v0, .L800ABB28
     addu $a0, $s0, $zero
    sw $zero, 0x160($v1)
.L800ABB28:
    lui $v0, %hi(nearest_enemy)
    lw $v0, %lo(nearest_enemy)($v0)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    lw $v1, 0x160($v0)
    ori $v0, $zero, 0x7F
    subu $v0, $v0, $v1
    lui $at, %hi(nearest_enemy_volume)
    sw $v0, %lo(nearest_enemy_volume)($at)
    jal SetHighwaySoundSide
     ori $a1, $zero, 0x3
    lui $a0, %hi(nearest_enemy_volume)
    lw $a0, %lo(nearest_enemy_volume)($a0)
    j .L800ABB6C
     nop
.L800ABB68:
    addu $a0, $zero, $zero
.L800ABB6C:
    jal SetHighwaySoundVolume
     ori $a1, $zero, 0x3
    lui $v1, %hi(nearest_rider_distance)
    lw $v1, %lo(nearest_rider_distance)($v1)
    lui $at, %hi(camera_lift)
    sw $zero, %lo(camera_lift)($at)
    slti $v0, $v1, 0x320
    beq $v0, $zero, .L800ABBA0
     ori $v0, $zero, 0x320
    subu $v0, $v0, $v1
    sra $v0, $v0, 2
    lui $at, %hi(camera_lift)
    sw $v0, %lo(camera_lift)($at)
.L800ABBA0:
    lui $v0, 0xFFFA
    lui $t1, %hi(D_800B4FAC)
    lw $t1, %lo(D_800B4FAC)($t1)
    ori $v0, $v0, 0xA8D0
    addu $v0, $t1, $v0
    sra $s1, $v0, 11
    bgez $s1, .L800ABBC4
     nop
    addu $s1, $zero, $zero
.L800ABBC4:
    lui $v0, %hi(camera_lift)
    lw $v0, %lo(camera_lift)($v0)
    nop
    slt $v0, $v0, $s1
    beq $v0, $zero, .L800ABBE4
     ori $s2, $zero, 0x1
    lui $at, %hi(camera_lift)
    sw $s1, %lo(camera_lift)($at)
.L800ABBE4:
    lui $v1, %hi(chase_camera_kind)
    lbu $v1, %lo(chase_camera_kind)($v1)
    nop
    beq $v1, $s2, .L800ABC2C
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800ABC10
     nop
    beq $v1, $zero, .L800ABFD4
     addiu $a3, $sp, 0x70
    j .L800AC0C4
     nop
.L800ABC10:
    ori $v0, $zero, 0x4
    beq $v1, $v0, .L800ABD1C
     ori $v0, $zero, 0x5
    beq $v1, $v0, .L800ABF08
     addiu $a3, $sp, 0x70
    j .L800AC0C4
     nop
.L800ABC2C:
    lui $v0, 0x5555
    ori $v0, $v0, 0x5556
    sra $t0, $t1, 9
    sll $a0, $t0, 16
    sra $a0, $a0, 16
    addu $a0, $s5, $a0
    lui $a1, %hi(D_800B4FA4)
    lw $a1, %lo(D_800B4FA4)($a1)
    lui $a2, %hi(chase_eye)
    addiu $a2, $a2, %lo(chase_eye)
    sra $v1, $a1, 9
    subu $v1, $zero, $v1
    sll $v1, $v1, 2
    mult $v1, $v0
    addiu $a3, $sp, 0x70
    sh $t0, 0x7C($sp)
    ori $v0, $zero, 0x55
    sh $v0, 0x7A($sp)
    ori $v0, $zero, 0x78
    sh $v0, 0x82($sp)
    sra $v0, $t1, 8
    sra $a1, $a1, 8
    sra $v1, $v1, 31
    sh $v0, 0x84($sp)
    sh $a1, 0x80($sp)
    mfhi $v0
    subu $v0, $v0, $v1
    sll $a1, $v0, 16
    sra $a1, $a1, 16
    jal FindRoadPlaceAndTurn
     sh $v0, 0x78($sp)
    lui $a2, %hi(chase_look_at)
    addiu $a2, $a2, %lo(chase_look_at)
    lh $a0, 0x84($sp)
    lh $a1, 0x80($sp)
    jal FindRoadPlace
     addu $a0, $s5, $a0
    lh $a0, 0x7A($sp)
    ori $v0, $zero, 0x96
    lui $at, %hi(left_wall_order)
    sw $v0, %lo(left_wall_order)($at)
    lui $at, %hi(right_wall_order)
    sw $v0, %lo(right_wall_order)($at)
    lui $v0, %hi(D_800B41DC)
    lw $v0, %lo(D_800B41DC)($v0)
    lh $a1, 0x82($sp)
    lui $v1, %hi(D_800B41EC)
    lw $v1, %lo(D_800B41EC)($v1)
    lui $at, %hi(rider_order_shift)
    sw $zero, %lo(rider_order_shift)($at)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    lui $at, %hi(D_800B41DC)
    sw $v0, %lo(D_800B41DC)($at)
    sll $v0, $s1, 1
    addu $v0, $v0, $v1
    lui $at, %hi(D_800B41EC)
    sw $v0, %lo(D_800B41EC)($at)
    j .L800AC0C4
     nop
.L800ABD1C:
    lui $s0, %hi(camera_path_point)
    addiu $s0, $s0, %lo(camera_path_point)
    addu $a2, $s0, $zero
    lui $a0, %hi(camera_path_place)
    lw $a0, %lo(camera_path_place)($a0)
    lui $a1, %hi(camera_path)
    lw $a1, %lo(camera_path)($a1)
    jal HighwayPathPoint
     ori $a3, $zero, 0x1
    lui $a0, 0x5555
    ori $a0, $a0, 0x5556
    lui $a2, %hi(chase_eye)
    addiu $a2, $a2, %lo(chase_eye)
    addiu $a3, $sp, 0x70
    lui $t0, %hi(D_800B4FA4)
    lw $t0, %lo(D_800B4FA4)($t0)
    lui $a1, %hi(D_800B4FAC)
    lw $a1, %lo(D_800B4FAC)($a1)
    ori $v0, $zero, 0x55
    sh $v0, 0x7A($sp)
    ori $v0, $zero, 0x78
    sh $v0, 0x82($sp)
    sra $v1, $t0, 9
    subu $v1, $zero, $v1
    sll $v1, $v1, 2
    sra $v0, $a1, 9
    sra $t0, $t0, 8
    mult $v1, $a0
    sra $a1, $a1, 8
    lui $a0, %hi(D_800BE548)
    lhu $a0, %lo(D_800BE548)($a0)
    sra $v1, $v1, 31
    sh $t0, 0x80($sp)
    sh $a1, 0x84($sp)
    addu $v0, $v0, $a0
    sll $a0, $v0, 16
    sra $a0, $a0, 16
    addu $a0, $s5, $a0
    sh $v0, 0x7C($sp)
    lhu $a1, 0x0($s0)
    mfhi $v0
    subu $v0, $v0, $v1
    addu $v0, $v0, $a1
    sll $a1, $v0, 16
    sra $a1, $a1, 16
    jal FindRoadPlaceAndTurn
     sh $v0, 0x78($sp)
    lui $a2, %hi(chase_look_at)
    addiu $a2, $a2, %lo(chase_look_at)
    lh $a0, 0x84($sp)
    lh $a1, 0x80($sp)
    jal FindRoadPlace
     addu $a0, $s5, $a0
    lh $v1, 0x7A($sp)
    lui $a0, %hi(D_800B41DC)
    lw $a0, %lo(D_800B41DC)($a0)
    ori $v0, $zero, 0xC8
    lui $at, %hi(left_wall_order)
    sw $v0, %lo(left_wall_order)($at)
    lui $at, %hi(right_wall_order)
    sw $v0, %lo(right_wall_order)($at)
    lui $v0, %hi(D_800BE544)
    lw $v0, %lo(D_800BE544)($v0)
    lh $a1, 0x82($sp)
    subu $a0, $a0, $v1
    subu $a2, $a0, $v0
    lui $v1, %hi(D_800B41EC)
    lw $v1, %lo(D_800B41EC)($v1)
    sll $v0, $s1, 1
    lui $at, %hi(D_800B41DC)
    sw $a0, %lo(D_800B41DC)($at)
    lui $at, %hi(D_800B41DC)
    sw $a2, %lo(D_800B41DC)($at)
    lw $s0, 0x0($s0)
    subu $v1, $v1, $a1
    addu $v0, $v0, $v1
    lui $at, %hi(D_800B41EC)
    sw $v0, %lo(D_800B41EC)($at)
    slti $v0, $s0, 0x15F
    bne $v0, $zero, .L800ABE70
     slti $v0, $s0, -0x15E
    ori $v0, $zero, 0x28
    lui $at, %hi(right_wall_order)
    sw $v0, %lo(right_wall_order)($at)
    slti $v0, $s0, -0x15E
.L800ABE70:
    beq $v0, $zero, .L800ABE80
     ori $v0, $zero, 0x28
    lui $at, %hi(left_wall_order)
    sw $v0, %lo(left_wall_order)($at)
.L800ABE80:
    lui $v0, %hi(camera_path_place)
    lw $v0, %lo(camera_path_place)($v0)
    lui $a0, %hi(camera_path_step)
    lw $a0, %lo(camera_path_step)($a0)
    lui $v1, %hi(camera_path_end)
    lw $v1, %lo(camera_path_end)($v1)
    addu $v0, $v0, $a0
    sltu $v1, $v1, $v0
    lui $at, %hi(camera_path_place)
    sw $v0, %lo(camera_path_place)($at)
    beq $v1, $zero, .L800ABEB8
     ori $v0, $zero, 0x1
    lui $at, %hi(chase_camera_kind)
    sb $v0, %lo(chase_camera_kind)($at)
.L800ABEB8:
    lui $v0, %hi(chase_in_arcade)
    lbu $v0, %lo(chase_in_arcade)($v0)
    nop
    bne $v0, $s2, .L800AC0C4
     slti $v0, $a2, -0xB53
    bne $v0, $zero, .L800ABEF8
     ori $v0, $zero, 0x2
    lui $v1, %hi(chase_message)
    lbu $v1, %lo(chase_message)($v1)
    nop
    bne $v1, $v0, .L800ABEF8
     ori $v0, $zero, 0x12C
    lui $at, %hi(rider_order_shift)
    sw $v0, %lo(rider_order_shift)($at)
    j .L800AC0C4
     nop
.L800ABEF8:
    lui $at, %hi(rider_order_shift)
    sw $zero, %lo(rider_order_shift)($at)
    j .L800AC0C4
     nop
.L800ABF08:
    lui $a2, %hi(chase_eye)
    addiu $a2, $a2, %lo(chase_eye)
    lui $s0, %hi(fixed_camera_eye)
    addiu $s0, $s0, %lo(fixed_camera_eye)
    lui $v0, %hi(waiting_camera_offset)
    lh $v0, %lo(waiting_camera_offset)($v0)
    lw $a1, 0x0($s0)
    lui $a0, %hi(waiting_camera_place)
    lw $a0, %lo(waiting_camera_place)($a0)
    jal FindRoadPlaceAndTurn
     addu $a1, $v0, $a1
    lui $a2, %hi(chase_look_at)
    addiu $a2, $a2, %lo(chase_look_at)
    lui $a0, %hi(D_800B4FAC)
    lw $a0, %lo(D_800B4FAC)($a0)
    lui $a1, %hi(D_800B4FA4)
    lw $a1, %lo(D_800B4FA4)($a1)
    sra $a0, $a0, 8
    addu $a0, $s5, $a0
    jal FindRoadPlace
     sra $a1, $a1, 8
    lui $v1, %hi(D_800BE2FA)
    lh $v1, %lo(D_800BE2FA)($v1)
    ori $v0, $zero, 0xC8
    lui $at, %hi(left_wall_order)
    sw $v0, %lo(left_wall_order)($at)
    lui $at, %hi(right_wall_order)
    sw $v0, %lo(right_wall_order)($at)
    lui $v0, %hi(D_800B41DC)
    lw $v0, %lo(D_800B41DC)($v0)
    lw $s0, 0x0($s0)
    lui $a0, %hi(D_800B420C)
    lw $a0, %lo(D_800B420C)($a0)
    lui $a1, %hi(D_800B4210)
    lw $a1, %lo(D_800B4210)($a1)
    subu $v0, $v0, $v1
    lui $at, %hi(D_800B41DC)
    sw $v0, %lo(D_800B41DC)($at)
    slti $v0, $s0, 0x15F
    lui $at, %hi(camera_path_point)
    sw $s0, %lo(camera_path_point)($at)
    lui $at, %hi(D_800BE544)
    sw $a0, %lo(D_800BE544)($at)
    lui $at, %hi(D_800BE548)
    sw $a1, %lo(D_800BE548)($at)
    bne $v0, $zero, .L800ABFCC
     ori $v0, $zero, 0x28
    lui $at, %hi(right_wall_order)
    sw $v0, %lo(right_wall_order)($at)
.L800ABFCC:
    j .L800AC0B4
     slti $v0, $s0, -0x15E
.L800ABFD4:
    lui $a2, %hi(chase_eye)
    addiu $a2, $a2, %lo(chase_eye)
    lui $s0, %hi(D_800B4210)
    addiu $s0, $s0, %lo(D_800B4210)
    lw $a0, 0x0($s0)
    lui $a1, %hi(fixed_camera_eye)
    lw $a1, %lo(fixed_camera_eye)($a1)
    jal FindRoadPlaceAndTurn
     addu $a0, $s5, $a0
    lui $a2, %hi(chase_look_at)
    addiu $a2, $a2, %lo(chase_look_at)
    lui $a1, %hi(fixed_camera_target)
    lw $a1, %lo(fixed_camera_target)($a1)
    lui $v0, %hi(D_800B4200)
    lw $v0, %lo(D_800B4200)($v0)
    lui $a0, %hi(D_800B4FAC)
    lw $a0, %lo(D_800B4FAC)($a0)
    addu $v0, $s5, $v0
    sra $a0, $a0, 8
    jal FindRoadPlace
     addu $a0, $v0, $a0
    lui $v1, %hi(D_800B41EC)
    lw $v1, %lo(D_800B41EC)($v1)
    lui $a0, %hi(D_800B41FC)
    lw $a0, %lo(D_800B41FC)($a0)
    lui $a1, %hi(fixed_camera_eye)
    lw $a1, %lo(fixed_camera_eye)($a1)
    ori $v0, $zero, 0xC8
    lui $at, %hi(left_wall_order)
    sw $v0, %lo(left_wall_order)($at)
    lui $at, %hi(right_wall_order)
    sw $v0, %lo(right_wall_order)($at)
    lui $v0, %hi(D_800B41DC)
    lw $v0, %lo(D_800B41DC)($v0)
    addu $v1, $v1, $a0
    lui $at, %hi(D_800B41EC)
    sw $v1, %lo(D_800B41EC)($at)
    lui $v1, %hi(D_800B420C)
    lw $v1, %lo(D_800B420C)($v1)
    lw $a0, 0x0($s0)
    lui $at, %hi(camera_path_point)
    sw $a1, %lo(camera_path_point)($at)
    addu $v0, $v0, $v1
    lui $at, %hi(D_800B41DC)
    sw $v0, %lo(D_800B41DC)($at)
    slti $v0, $a1, 0x15F
    lui $at, %hi(D_800BE544)
    sw $v1, %lo(D_800BE544)($at)
    lui $at, %hi(D_800BE548)
    sw $a0, %lo(D_800BE548)($at)
    bne $v0, $zero, .L800AC0B4
     slti $v0, $a1, -0x15E
    ori $v0, $zero, 0x28
    lui $at, %hi(right_wall_order)
    sw $v0, %lo(right_wall_order)($at)
    slti $v0, $a1, -0x15E
.L800AC0B4:
    beq $v0, $zero, .L800AC0C4
     ori $v0, $zero, 0x28
    lui $at, %hi(left_wall_order)
    sw $v0, %lo(left_wall_order)($at)
.L800AC0C4:
    lui $t2, %hi(chase_look_at)
    lw $t2, %lo(chase_look_at)($t2)
    lui $a0, %hi(chase_eye)
    lw $a0, %lo(chase_eye)($a0)
    nop
    subu $a0, $t2, $a0
    mult $a0, $a0
    lui $v1, %hi(D_800B41DC)
    lw $v1, %lo(D_800B41DC)($v1)
    lui $a1, %hi(camera_lift)
    lw $a1, %lo(camera_lift)($a1)
    lui $a2, %hi(D_800B41EC)
    lw $a2, %lo(D_800B41EC)($a2)
    mflo $a3
    subu $v1, $v1, $a1
    subu $v1, $a2, $v1
    mult $v1, $v1
    lui $t0, %hi(D_800B41F0)
    lw $t0, %lo(D_800B41F0)($t0)
    lui $v0, %hi(D_800B41E0)
    lw $v0, %lo(D_800B41E0)($v0)
    mflo $t1
    subu $v0, $t0, $v0
    mult $v0, $v0
    sra $a1, $a1, 1
    subu $a2, $a2, $a1
    sw $a0, 0x38($sp)
    sw $v1, 0x3C($sp)
    sw $v0, 0x40($sp)
    lui $at, %hi(chase_camera_pos)
    sw $t2, %lo(chase_camera_pos)($at)
    lui $at, %hi(D_800B41CC)
    sw $a2, %lo(D_800B41CC)($at)
    lui $at, %hi(D_800B41D0)
    sw $t0, %lo(D_800B41D0)($at)
    addu $a3, $a3, $t1
    mflo $a0
    jal SquareRoot0
     addu $a0, $a3, $a0
    slti $v0, $v0, 0x1001
    bne $v0, $zero, .L800AC1BC
     nop
    addiu $a0, $sp, 0x38
    jal func_80039EC4
     addiu $a1, $sp, 0x48
    lw $v0, 0x48($sp)
    nop
    mult $v0, $v0
    mflo $v1
    lw $v0, 0x50($sp)
    nop
    mult $v0, $v0
    mflo $a0
    jal SquareRoot0
     addu $a0, $v1, $a0
    lw $a0, 0x4C($sp)
    jal ratan2
     addu $a1, $v0, $zero
    lw $a0, 0x50($sp)
    lw $a1, 0x48($sp)
    j .L800AC1F8
     nop
.L800AC1BC:
    lw $v0, 0x38($sp)
    nop
    mult $v0, $v0
    mflo $v1
    lw $v0, 0x40($sp)
    nop
    mult $v0, $v0
    mflo $a0
    jal SquareRoot0
     addu $a0, $v1, $a0
    lw $a0, 0x3C($sp)
    jal ratan2
     addu $a1, $v0, $zero
    lw $a0, 0x40($sp)
    lw $a1, 0x38($sp)
.L800AC1F8:
    jal ratan2
     sh $v0, 0x68($sp)
    addiu $v0, $v0, -0x400
    sh $v0, 0x6A($sp)
    sh $zero, 0x6C($sp)
    lui $v1, %hi(chase_camera)
    lw $v1, %lo(chase_camera)($v1)
    lw $v0, 0x38($sp)
    nop
    sw $v0, 0x34($v1)
    lw $v0, 0x3C($sp)
    nop
    sw $v0, 0x38($v1)
    lw $v0, 0x40($sp)
    addiu $a0, $v1, 0xA0
    sw $v0, 0x3C($v1)
    lhu $v0, 0x74($sp)
    nop
    subu $v0, $zero, $v0
    sh $v0, 0xA4($v1)
    sll $v0, $v0, 16
    sltu $v0, $zero, $v0
    lui $at, %hi(chase_camera_way)
    sb $v0, %lo(chase_camera_way)($at)
    jal RotMatrix
     addiu $a1, $v1, 0x60
    lui $a1, %hi(chase_camera)
    lw $a1, %lo(chase_camera)($a1)
    addiu $a0, $sp, 0x68
    jal RotMatrix
     addiu $a1, $a1, 0x40
    lui $a2, %hi(chase_camera)
    lw $a2, %lo(chase_camera)($a2)
    nop
    addiu $a0, $a2, 0x40
    jal CompMatrix
     addiu $a1, $a2, 0x20
    lui $a2, %hi(chase_camera)
    lw $a2, %lo(chase_camera)($a2)
    nop
    addiu $a0, $a2, 0x40
    addiu $a1, $a2, 0x20
    jal CompMatrix
     addiu $a2, $a2, 0x80
    lui $a1, %hi(chase_camera)
    lw $a1, %lo(chase_camera)($a1)
    nop
    addiu $a0, $a1, 0x60
    jal CompMatrix
     addu $a2, $a1, $zero
    lh $v0, 0x6A($sp)
    nop
    lui $at, %hi(camera_heading)
    sw $v0, %lo(camera_heading)($at)
    lw $ra, 0x1A4($sp)
    lw $s6, 0x1A0($sp)
    lw $s5, 0x19C($sp)
    lw $s4, 0x198($sp)
    lw $s3, 0x194($sp)
    lw $s2, 0x190($sp)
    lw $s1, 0x18C($sp)
    lw $s0, 0x188($sp)
    addiu $sp, $sp, 0x1A8
    jr $ra
     nop

# @routine highway 800AC2FC DoNothingInChase
# WHAT IT DOES: nothing. Nothing is known to call it.
# HOW: it is empty.
# Entry: nothing. Exit: nothing.
.section .text.DoNothingInChase, "ax", @progbits
.globl DoNothingInChase
DoNothingInChase:
    jr $ra
     nop

# @routine highway 800AC304 StartHighwayCameraPath
# WHAT IT DOES: sends the camera along a path of the path file.
# HOW: the path begins at 0 and ends with its last point.
# Entry: path = the path's number, kind = the camera's kind, always 4, speed = the way in a frame, 0x10000 a point.
# Exit: the camera's kind and path.
.section .text.StartHighwayCameraPath, "ax", @progbits
.globl StartHighwayCameraPath
StartHighwayCameraPath:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a2, $zero
    sw $ra, 0x14($sp)
    lui $at, %hi(chase_camera_kind)
    sb $a1, %lo(chase_camera_kind)($at)
    jal FindHighwayPath
     andi $a0, $a0, 0xFF
    lui $v1, %hi(found_path)
    lw $v1, %lo(found_path)($v1)
    lui $v0, %hi(found_path_points)
    lw $v0, %lo(found_path_points)($v0)
    lui $at, %hi(camera_path_place)
    sw $zero, %lo(camera_path_place)($at)
    lui $at, %hi(camera_path_step)
    sw $s0, %lo(camera_path_step)($at)
    addiu $v0, $v0, -0x1
    sll $v0, $v0, 16
    addiu $v0, $v0, -0x1
    lui $at, %hi(camera_path)
    sw $v1, %lo(camera_path)($at)
    lui $at, %hi(camera_path_end)
    sw $v0, %lo(camera_path_end)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine highway 800AC374 FindHighwayPath
# WHAT IT DOES: finds a path in the path file.
# HOW: one table gives how many points each has, one where it begins.
# Entry: path = its number. Exit: found_path_points the number of points, found_path the first of them.
.section .text.FindHighwayPath, "ax", @progbits
.globl FindHighwayPath
FindHighwayPath:
    andi $a0, $a0, 0xFF
    sll $a0, $a0, 2
    lui $v0, %hi(path_file_counts)
    lw $v0, %lo(path_file_counts)($v0)
    lui $v1, %hi(path_file_starts)
    lw $v1, %lo(path_file_starts)($v1)
    addu $v0, $a0, $v0
    addu $a0, $a0, $v1
    lw $a1, 0x0($v0)
    lw $v0, 0x0($a0)
    lui $v1, %hi(path_file_points)
    lw $v1, %lo(path_file_points)($v1)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(found_path_points)
    sw $a1, %lo(found_path_points)($at)
    lui $at, %hi(found_path)
    sw $v0, %lo(found_path)($at)
    jr $ra
     nop

# @routine highway 800AC3C4 HighwayPathPoint
# WHAT IT DOES: works out where on a path something stands.
# HOW: the upper half of the place is the point of the path, the lower half the way to the next one. The sides are the
#      other way round in the file.
# Entry: place, path, smooth = 1: height and way ahead keep their signs, else they change too; all callers give 1.
# Exit: out = side, height and way ahead.
.section .text.HighwayPathPoint, "ax", @progbits
.globl HighwayPathPoint
HighwayPathPoint:
    srl $v0, $a0, 16
    sll $v0, $v0, 3
    addu $t4, $v0, $a1
    lhu $v0, 0x0($t4)
    addiu $sp, $sp, -0x20
    sh $v0, 0x0($sp)
    lhu $a1, 0x2($t4)
    andi $a0, $a0, 0xFFFF
    sh $a1, 0x2($sp)
    lhu $t1, 0x4($t4)
    sll $v0, $v0, 16
    sh $t1, 0x4($sp)
    lhu $v1, 0x8($t4)
    sra $v0, $v0, 16
    sll $t0, $v1, 16
    sra $t0, $t0, 16
    subu $t0, $t0, $v0
    mult $a0, $t0
    sll $a1, $a1, 16
    sh $v1, 0x8($sp)
    lhu $v0, 0xA($t4)
    sra $a1, $a1, 16
    sll $v1, $v0, 16
    mflo $t3
    sra $v1, $v1, 16
    subu $v1, $v1, $a1
    mult $a0, $v1
    sll $t1, $t1, 16
    sh $v0, 0xA($sp)
    lhu $t2, 0xC($t4)
    sra $t1, $t1, 16
    sll $v0, $t2, 16
    mflo $a1
    sra $v0, $v0, 16
    subu $v0, $v0, $t1
    mult $a0, $v0
    andi $a3, $a3, 0xFF
    sw $t0, 0x10($sp)
    sw $v1, 0x14($sp)
    sh $t2, 0xC($sp)
    sw $v0, 0x18($sp)
    sw $t3, 0x10($sp)
    sra $t3, $t3, 16
    sw $t3, 0x10($sp)
    sw $a1, 0x14($sp)
    sra $a1, $a1, 16
    sw $a1, 0x14($sp)
    mflo $v0
    sw $v0, 0x18($sp)
    sra $v0, $v0, 16
    bne $a3, $zero, .L800AC4D0
     sw $v0, 0x18($sp)
    lh $v0, 0x0($t4)
    nop
    subu $v0, $zero, $v0
    subu $v0, $v0, $t3
    sw $v0, 0x0($a2)
    lh $v0, 0x2($t4)
    lw $v1, 0x14($sp)
    subu $v0, $zero, $v0
    subu $v0, $v0, $v1
    sw $v0, 0x4($a2)
    lh $v0, 0x4($t4)
    lw $v1, 0x18($sp)
    subu $v0, $zero, $v0
    j .L800AC508
     subu $v0, $v0, $v1
.L800AC4D0:
    lh $v0, 0x0($t4)
    nop
    subu $v0, $zero, $v0
    subu $v0, $v0, $t3
    sw $v0, 0x0($a2)
    lh $v0, 0x2($t4)
    lw $v1, 0x14($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x4($a2)
    lh $v0, 0x4($t4)
    lw $v1, 0x18($sp)
    nop
    addu $v0, $v0, $v1
.L800AC508:
    sw $v0, 0x8($a2)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
