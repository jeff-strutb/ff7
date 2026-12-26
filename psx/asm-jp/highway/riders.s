# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine highway 800A7050 StartHighwayActors
# WHAT IT DOES: sets up the six riders for the start of the chase.
# HOW: clears all of them, then makes the player, the truck and the boss. Enemies come after 120 frames.
# Entry: nothing. Exit: riders.
.section .text.StartHighwayActors, "ax", @progbits
.globl StartHighwayActors
StartHighwayActors:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x78
    lui $at, %hi(enemy_wait)
    sb $v0, %lo(enemy_wait)($at)
    ori $v0, $zero, 0x8E
    lui $at, %hi(burst_first_models)
    sw $v0, %lo(burst_first_models)($at)
    ori $v0, $zero, 0x95
    lui $at, %hi(player_smoke_first_model)
    sw $v0, %lo(player_smoke_first_model)($at)
    ori $v0, $zero, 0x94
    lui $at, %hi(enemy_burst_model)
    sw $v0, %lo(enemy_burst_model)($at)
    ori $v0, $zero, 0xB1
    sw $ra, 0x10($sp)
    lui $at, %hi(enemies_come)
    sb $zero, %lo(enemies_come)($at)
    lui $at, %hi(boss_fire_model)
    sw $v0, %lo(boss_fire_model)($at)
    jal ClearHighwayActor
     addu $a0, $zero, $zero
    jal ClearHighwayActor
     ori $a0, $zero, 0x1
    jal ClearHighwayActor
     ori $a0, $zero, 0x2
    jal ClearHighwayActor
     ori $a0, $zero, 0x3
    jal ClearHighwayActor
     ori $a0, $zero, 0x4
    jal ClearHighwayActor
     ori $a0, $zero, 0x5
    jal MakeHighwayActors
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine highway 800A70E4 RunHighwayActors
# WHAT IT DOES: does a frame's work on the riders.
# HOW: new enemies, moves, blows, limits of the road, animation and drawing, one routine after another.
# Entry: place = the chase's place on the road, frame = the frame that is being made. Exit: the riders.
.section .text.RunHighwayActors, "ax", @progbits
.globl RunHighwayActors
RunHighwayActors:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(riders_frame)
    sw $a1, %lo(riders_frame)($at)
    lui $at, %hi(riders_place)
    sw $a0, %lo(riders_place)($at)
    jal SpawnHighwayEnemies
     nop
    jal MoveHighwayActors
     nop
    jal PoseHighwayActors
     nop
    jal LimitHighwayActors
     nop
    jal DrawHighwayActors
     nop
    jal DrawHighwayBursts
     nop
    jal DrawRiderModels
     nop
    jal CollideHighwayActors
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine highway 800A714C ClearHighwayActor
# WHAT IT DOES: clears a rider.
# HOW: place, angles and state to 0; it is absent. The compiler also puts it into the two routines below that use it.
# Entry: number = the rider. Exit: the rider.
.section .text.ClearHighwayActor, "ax", @progbits
.globl ClearHighwayActor
ClearHighwayActor:
    ori $a1, $zero, 0x4F
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 7
    lui $v1, %hi(D_800B4F8C)
    addiu $v1, $v1, %lo(D_800B4F8C)
    addu $a0, $v0, $v1
    addiu $v1, $a0, 0x13C
    lui $at, %hi(riders)
    addiu $at, $at, %lo(riders)
    addu $at, $at, $v0
    sw $zero, 0x0($at)
    lui $at, %hi(D_800B4F50)
    addiu $at, $at, %lo(D_800B4F50)
    addu $at, $at, $v0
    sw $zero, 0x0($at)
    lui $at, %hi(D_800B4F54)
    addiu $at, $at, %lo(D_800B4F54)
    addu $at, $at, $v0
    sw $zero, 0x0($at)
    lui $at, %hi(D_800B4F5C)
    addiu $at, $at, %lo(D_800B4F5C)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800B4F5E)
    addiu $at, $at, %lo(D_800B4F5E)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800B4F60)
    addiu $at, $at, %lo(D_800B4F60)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
.L800A71CC:
    sw $zero, 0x0($v1)
    addiu $a1, $a1, -0x1
    bgez $a1, .L800A71CC
     addiu $v1, $v1, -0x4
    ori $v0, $zero, 0x5
    jr $ra
     sw $v0, 0x0($a0)

# @routine highway 800A71E8 MakeHighwayActors
# WHAT IT DOES: makes the player on his motorcycle, the truck he guards and the boss, who is still absent.
# HOW: for each one its limits on the road, its size, its power and its objects: an empty one that carries the others.
#      In the arcade the truck has other motions.
# Entry: chase_in_arcade = the kind of chase. Exit: riders 0, 1 and 5.
.section .text.MakeHighwayActors, "ax", @progbits
.globl MakeHighwayActors
MakeHighwayActors:
    addiu $sp, $sp, -0x38
    ori $v1, $zero, 0x4F
    lui $t3, %hi(D_800B4F8C)
    addiu $t3, $t3, %lo(D_800B4F8C)
    addiu $v0, $t3, 0x13C
    sw $ra, 0x34($sp)
    sw $s0, 0x30($sp)
    lui $at, %hi(riders)
    sw $zero, %lo(riders)($at)
    lui $at, %hi(D_800B4F50)
    sw $zero, %lo(D_800B4F50)($at)
    lui $at, %hi(D_800B4F54)
    sw $zero, %lo(D_800B4F54)($at)
    lui $at, %hi(D_800B4F5C)
    sh $zero, %lo(D_800B4F5C)($at)
    lui $at, %hi(D_800B4F5E)
    sh $zero, %lo(D_800B4F5E)($at)
    lui $at, %hi(D_800B4F60)
    sh $zero, %lo(D_800B4F60)($at)
.L800A7234:
    sw $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L800A7234
     addiu $v0, $v0, -0x4
    lui $s0, %hi(D_800B4F8C)
    addiu $s0, $s0, %lo(D_800B4F8C)
    lui $t2, 0x3
    ori $t2, $t2, 0xE800
    lui $t1, 0xD
    ori $t1, $t1, 0xAC00
    lui $t0, 0x1
    ori $t0, $t0, 0xF400
    ori $a0, $zero, 0x61
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    ori $v0, $zero, 0x5
    sw $v0, 0x0($t3)
    ori $v0, $zero, 0x4
    sw $zero, 0x0($s0)
    lui $at, %hi(D_800B4FA0)
    sw $v0, %lo(D_800B4FA0)($at)
    ori $v0, $zero, 0x2
    ori $v1, $zero, 0x1
    lui $at, %hi(D_800B4F9C)
    sw $v0, %lo(D_800B4F9C)($at)
    ori $v0, $zero, 0x46
    lui $at, %hi(D_800B4FD8)
    sw $v0, %lo(D_800B4FD8)($at)
    lui $at, %hi(D_800B4FDC)
    sw $v0, %lo(D_800B4FDC)($at)
    lui $at, %hi(D_800B4FE0)
    sw $v0, %lo(D_800B4FE0)($at)
    ori $v0, $zero, 0x14
    lui $at, %hi(D_800B4FEC)
    sw $v0, %lo(D_800B4FEC)($at)
    ori $v0, $zero, 0x64
    lui $at, %hi(D_800B4FF0)
    sw $v0, %lo(D_800B4FF0)($at)
    ori $v0, $zero, 0x24
    lui $at, %hi(D_800B4FF4)
    sw $v0, %lo(D_800B4FF4)($at)
    lui $at, %hi(D_800B4FF8)
    sw $v0, %lo(D_800B4FF8)($at)
    ori $v0, $zero, 0x30
    lui $at, %hi(D_800B5008)
    sw $v0, %lo(D_800B5008)($at)
    lui $at, %hi(D_800B500C)
    sw $v0, %lo(D_800B500C)($at)
    lui $v0, %hi(chase_root_object)
    addiu $v0, $v0, %lo(chase_root_object)
    lui $at, %hi(D_800B4F90)
    sw $zero, %lo(D_800B4F90)($at)
    lui $at, %hi(D_800B4F94)
    sw $v1, %lo(D_800B4F94)($at)
    lui $at, %hi(D_800B4F98)
    sw $zero, %lo(D_800B4F98)($at)
    lui $at, %hi(D_800B4FA4)
    sw $zero, %lo(D_800B4FA4)($at)
    lui $at, %hi(D_800B4FAC)
    sw $t2, %lo(D_800B4FAC)($at)
    lui $at, %hi(D_800B4FB8)
    sw $t1, %lo(D_800B4FB8)($at)
    lui $at, %hi(D_800B4FC4)
    sw $t0, %lo(D_800B4FC4)($at)
    lui $at, %hi(D_800B4FD4)
    sw $zero, %lo(D_800B4FD4)($at)
    lui $at, %hi(D_800B502C)
    sw $v1, %lo(D_800B502C)($at)
    sw $v0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $zero, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $zero, 0x24($sp)
    jal MakeChaseObject
     sw $zero, 0x28($sp)
    ori $a0, $zero, 0x9B
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    lui $at, %hi(D_800B4F64)
    sw $v0, %lo(D_800B4F64)($at)
    sw $v0, 0x10($sp)
    addiu $v0, $zero, -0xA
    sw $v0, 0x18($sp)
    ori $v0, $zero, 0x55
    sw $zero, 0x14($sp)
    sw $v0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $zero, 0x24($sp)
    jal MakeChaseObject
     sw $zero, 0x28($sp)
    ori $a0, $zero, 0x95
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $v1, %hi(D_800B4F64)
    lw $v1, %lo(D_800B4F64)($v1)
    ori $a3, $zero, 0x1
    lui $at, %hi(D_800B4F68)
    sw $v0, %lo(D_800B4F68)($at)
    addiu $v0, $zero, -0x50
    sw $v0, 0x14($sp)
    addiu $v0, $zero, -0x28
    sw $zero, 0x18($sp)
    sw $v0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    jal MakeChaseObject
     sw $v1, 0x10($sp)
    ori $a0, $zero, 0x61
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $v1, %hi(D_800B4F64)
    lw $v1, %lo(D_800B4F64)($v1)
    ori $a3, $zero, 0x1
    lui $at, %hi(D_800B4F6C)
    sw $v0, %lo(D_800B4F6C)($at)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $zero, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    jal MakeChaseObject
     sw $v1, 0x10($sp)
    addiu $a1, $s0, 0x180
    ori $a0, $zero, 0x4F
    addiu $v1, $s0, 0x2BC
    lui $at, %hi(D_800B4F70)
    sw $v0, %lo(D_800B4F70)($at)
    lui $at, %hi(D_800B50CC)
    sw $zero, %lo(D_800B50CC)($at)
    lui $at, %hi(D_800B50D0)
    sw $zero, %lo(D_800B50D0)($at)
    lui $at, %hi(D_800B50D4)
    sw $zero, %lo(D_800B50D4)($at)
    lui $at, %hi(D_800B50DC)
    sh $zero, %lo(D_800B50DC)($at)
    lui $at, %hi(D_800B50DE)
    sh $zero, %lo(D_800B50DE)($at)
    lui $at, %hi(D_800B50E0)
    sh $zero, %lo(D_800B50E0)($at)
.L800A7474:
    sw $zero, 0x0($v1)
    addiu $a0, $a0, -0x1
    bgez $a0, .L800A7474
     addiu $v1, $v1, -0x4
    lui $s0, %hi(D_800B510C)
    addiu $s0, $s0, %lo(D_800B510C)
    ori $v0, $zero, 0x5
    sw $v0, 0x0($a1)
    sw $zero, 0x0($s0)
    lui $v1, %hi(chase_in_arcade)
    lbu $v1, %lo(chase_in_arcade)($v1)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800B5110)
    sw $v0, %lo(D_800B5110)($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(D_800B5120)
    sw $v0, %lo(D_800B5120)($at)
    lui $at, %hi(D_800B511C)
    sw $v0, %lo(D_800B511C)($at)
    bne $v1, $zero, .L800A74D8
     ori $v0, $zero, 0x2
    lui $at, %hi(D_800B5114)
    sw $v0, %lo(D_800B5114)($at)
    j .L800A74E8
     ori $v0, $zero, 0xD
.L800A74D8:
    ori $v0, $zero, 0x11
    lui $at, %hi(D_800B5114)
    sw $v0, %lo(D_800B5114)($at)
    ori $v0, $zero, 0x13
.L800A74E8:
    lui $at, %hi(D_800B5118)
    sw $v0, %lo(D_800B5118)($at)
    lui $v0, 0x9
    ori $v0, $v0, 0xC400
    lui $v1, 0x5
    ori $v1, $v1, 0xDC00
    ori $a0, $zero, 0x61
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    sw $v0, 0x20($s0)
    sw $v0, 0x2C($s0)
    ori $v0, $zero, 0x46
    sw $v1, 0x38($s0)
    ori $v1, $zero, 0x4B
    sw $v0, 0x4C($s0)
    ori $v0, $zero, 0x1
    sw $v0, 0xA0($s0)
    ori $v0, $zero, 0x800
    sw $v0, 0x78($s0)
    ori $v0, $zero, 0x1F4
    sw $v0, 0x7C($s0)
    addiu $v0, $zero, -0x1E
    sw $v0, 0x60($s0)
    ori $v0, $zero, 0x64
    sw $v0, 0x64($s0)
    lui $v0, %hi(chase_root_object)
    addiu $v0, $v0, %lo(chase_root_object)
    sw $zero, 0x18($s0)
    sw $zero, 0x48($s0)
    sw $v1, 0x50($s0)
    sw $v1, 0x68($s0)
    sw $v1, 0x6C($s0)
    sw $v0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $zero, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $zero, 0x24($sp)
    jal MakeChaseObject
     sw $zero, 0x28($sp)
    ori $a0, $zero, 0x99
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    lui $s0, %hi(D_800B50E4)
    addiu $s0, $s0, %lo(D_800B50E4)
    sw $v0, 0x0($s0)
    sw $v0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $zero, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $zero, 0x24($sp)
    jal MakeChaseObject
     sw $zero, 0x28($sp)
    ori $a0, $zero, 0x9A
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    lui $at, %hi(D_800B50E8)
    sw $v0, %lo(D_800B50E8)($at)
    ori $v0, $zero, 0x3
    sw $zero, 0x14($sp)
    sw $v0, 0x18($sp)
    lw $v1, 0x0($s0)
    addiu $v0, $zero, -0x6
    sw $v0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    jal MakeChaseObject
     sw $v1, 0x10($sp)
    addiu $t3, $s0, 0x628
    ori $v1, $zero, 0x4F
    addiu $s0, $s0, 0x764
    lui $at, %hi(D_800B50EC)
    sw $v0, %lo(D_800B50EC)($at)
    lui $at, %hi(D_800B56CC)
    sw $zero, %lo(D_800B56CC)($at)
    lui $at, %hi(D_800B56D0)
    sw $zero, %lo(D_800B56D0)($at)
    lui $at, %hi(D_800B56D4)
    sw $zero, %lo(D_800B56D4)($at)
    lui $at, %hi(D_800B56DC)
    sh $zero, %lo(D_800B56DC)($at)
    lui $at, %hi(D_800B56DE)
    sh $zero, %lo(D_800B56DE)($at)
    lui $at, %hi(D_800B56E0)
    sh $zero, %lo(D_800B56E0)($at)
.L800A7650:
    sw $zero, 0x0($s0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L800A7650
     addiu $s0, $s0, -0x4
    lui $t0, 0x3
    ori $t0, $t0, 0xE800
    lui $t2, 0x5
    ori $t2, $t2, 0xDC00
    lui $t1, 0x1
    ori $t1, $t1, 0xF400
    ori $a0, $zero, 0x61
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    ori $v0, $zero, 0x5
    sw $v0, 0x0($t3)
    lui $at, %hi(D_800B570C)
    sw $v0, %lo(D_800B570C)($at)
    ori $v0, $zero, 0xA
    lui $at, %hi(D_800B5710)
    sw $v0, %lo(D_800B5710)($at)
    ori $v0, $zero, 0x2
    ori $v1, $zero, 0x1
    lui $at, %hi(D_800B5720)
    sw $v0, %lo(D_800B5720)($at)
    ori $v0, $zero, 0xC
    lui $at, %hi(D_800B5714)
    sw $v0, %lo(D_800B5714)($at)
    ori $v0, $zero, 0x13
    lui $at, %hi(D_800B5718)
    sw $v0, %lo(D_800B5718)($at)
    addiu $v0, $zero, -0x1B58
    lui $at, %hi(D_800B572C)
    sw $v0, %lo(D_800B572C)($at)
    ori $v0, $zero, 0x46
    lui $at, %hi(D_800B5758)
    sw $v0, %lo(D_800B5758)($at)
    lui $at, %hi(D_800B575C)
    sw $v0, %lo(D_800B575C)($at)
    addiu $v0, $zero, -0x50
    lui $at, %hi(D_800B576C)
    sw $v0, %lo(D_800B576C)($at)
    ori $v0, $zero, 0x4B
    lui $at, %hi(D_800B5770)
    sw $v0, %lo(D_800B5770)($at)
    ori $v0, $zero, 0x84
    lui $at, %hi(D_800B5774)
    sw $v0, %lo(D_800B5774)($at)
    ori $v0, $zero, 0xF0
    lui $at, %hi(D_800B5778)
    sw $v0, %lo(D_800B5778)($at)
    ori $v0, $zero, 0x100
    lui $at, %hi(D_800B5784)
    sw $v0, %lo(D_800B5784)($at)
    ori $v0, $zero, 0x1000
    lui $at, %hi(D_800B578C)
    sw $v0, %lo(D_800B578C)($at)
    ori $v0, $zero, 0xFA
    lui $at, %hi(D_800B5788)
    sw $v0, %lo(D_800B5788)($at)
    ori $v0, $zero, 0x1E
    lui $at, %hi(D_800B5790)
    sw $v0, %lo(D_800B5790)($at)
    ori $v0, $zero, 0x270F
    lui $at, %hi(D_800B5794)
    sw $v0, %lo(D_800B5794)($at)
    lui $at, %hi(D_800B5798)
    sw $v0, %lo(D_800B5798)($at)
    lui $v0, %hi(chase_root_object)
    addiu $v0, $v0, %lo(chase_root_object)
    lui $at, %hi(D_800B571C)
    sw $v1, %lo(D_800B571C)($at)
    lui $at, %hi(D_800B5724)
    sw $t0, %lo(D_800B5724)($at)
    lui $at, %hi(D_800B5738)
    sw $t2, %lo(D_800B5738)($at)
    lui $at, %hi(D_800B5744)
    sw $t1, %lo(D_800B5744)($at)
    lui $at, %hi(D_800B5754)
    sw $zero, %lo(D_800B5754)($at)
    lui $at, %hi(D_800B57AC)
    sw $v1, %lo(D_800B57AC)($at)
    sw $v0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $zero, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $zero, 0x24($sp)
    jal MakeChaseObject
     sw $zero, 0x28($sp)
    ori $a0, $zero, 0x61
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    lui $at, %hi(D_800B56E4)
    sw $v0, %lo(D_800B56E4)($at)
    sw $v0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $zero, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $zero, 0x24($sp)
    jal MakeChaseObject
     sw $zero, 0x28($sp)
    lui $at, %hi(D_800B56E8)
    sw $v0, %lo(D_800B56E8)($at)
    lw $ra, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine highway 800A780C MakeHighwayEnemy
# WHAT IT DOES: makes an enemy on a motorcycle.
# HOW: limits, size and power are the same for all three; they start far behind, on the left, in the middle or on the
#      right.
# Entry: number = the rider, 2 to 4. Exit: the rider, still absent; enemies_come is one more.
.section .text.MakeHighwayEnemy, "ax", @progbits
.globl MakeHighwayEnemy
MakeHighwayEnemy:
    addiu $sp, $sp, -0x48
    sw $s3, 0x3C($sp)
    addu $s3, $a0, $zero
    lui $t0, 0xB
    ori $t0, $t0, 0xB800
    lui $v1, 0x1
    ori $v1, $v1, 0xF400
    ori $a0, $zero, 0x61
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    sw $s0, 0x30($sp)
    sll $s0, $s3, 1
    addu $s0, $s0, $s3
    sll $s0, $s0, 7
    lui $v0, %hi(D_800B4F8C)
    addiu $v0, $v0, %lo(D_800B4F8C)
    sw $s2, 0x38($sp)
    addu $s2, $s0, $v0
    sw $s4, 0x40($sp)
    ori $s4, $zero, 0x2
    sw $s1, 0x34($sp)
    ori $s1, $zero, 0x3
    sw $ra, 0x44($sp)
    sw $v1, 0x38($s2)
    lui $v1, %hi(enemies_come)
    lbu $v1, %lo(enemies_come)($v1)
    ori $v0, $zero, 0x46
    sw $v0, 0x4C($s2)
    sw $v0, 0x50($s2)
    ori $v0, $zero, 0x1
    sw $t0, 0x2C($s2)
    ori $t0, $zero, 0x14
    sw $v0, 0xA0($s2)
    ori $v0, $zero, 0x64
    sw $v0, 0x64($s2)
    ori $v0, $zero, 0x24
    sw $v0, 0x68($s2)
    sw $v0, 0x6C($s2)
    ori $v0, $zero, 0x400
    sw $v0, 0x78($s2)
    sw $v0, 0x80($s2)
    ori $v0, $zero, 0x1C2
    sw $v0, 0x7C($s2)
    ori $v0, $zero, 0x5
    sw $s4, 0x4($s2)
    sw $s1, 0x14($s2)
    sw $s4, 0x10($s2)
    sw $zero, 0x48($s2)
    sw $t0, 0x60($s2)
    sw $t0, 0x84($s2)
    addiu $v1, $v1, 0x1
    lui $at, %hi(enemies_come)
    sb $v1, %lo(enemies_come)($at)
    sw $v0, 0x0($s2)
    lui $v0, %hi(chase_root_object)
    addiu $v0, $v0, %lo(chase_root_object)
    sw $v0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $zero, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $zero, 0x24($sp)
    jal MakeChaseObject
     sw $zero, 0x28($sp)
    ori $a0, $zero, 0x9B
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    lui $at, %hi(D_800B4F64)
    addiu $at, $at, %lo(D_800B4F64)
    addu $at, $at, $s0
    sw $v0, 0x0($at)
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x78
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $v0, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $zero, 0x24($sp)
    jal MakeChaseObject
     sw $zero, 0x28($sp)
    ori $a0, $zero, 0x94
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(D_800B4F64)
    addiu $at, $at, %lo(D_800B4F64)
    addu $at, $at, $s0
    lw $v1, 0x0($at)
    ori $a3, $zero, 0x1
    lui $at, %hi(D_800B4F68)
    addiu $at, $at, %lo(D_800B4F68)
    addu $at, $at, $s0
    sw $v0, 0x0($at)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $zero, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    jal MakeChaseObject
     sw $v1, 0x10($sp)
    lui $at, %hi(D_800B4F6C)
    addiu $at, $at, %lo(D_800B4F6C)
    addu $at, $at, $s0
    sw $v0, 0x0($at)
    beq $s3, $s1, .L800A7A00
     slti $v0, $s3, 0x4
    beq $v0, $zero, .L800A79D4
     nop
    beq $s3, $s4, .L800A79E8
     lui $v1, 0xFFFF
    j .L800A7A24
     nop
.L800A79D4:
    ori $v0, $zero, 0x4
    beq $s3, $v0, .L800A7A14
     lui $v1, 0xFFF4
    j .L800A7A24
     nop
.L800A79E8:
    ori $v1, $v1, 0x3800
    lui $v0, 0xFFF4
    ori $v0, $v0, 0x4800
    sw $v1, 0x18($s2)
    j .L800A7A24
     sw $v0, 0x20($s2)
.L800A7A00:
    lui $v0, 0xFFF4
    ori $v0, $v0, 0x4800
    sw $zero, 0x18($s2)
    j .L800A7A24
     sw $v0, 0x20($s2)
.L800A7A14:
    ori $v1, $v1, 0x4800
    ori $v0, $zero, 0xC800
    sw $v0, 0x18($s2)
    sw $v1, 0x20($s2)
.L800A7A24:
    lw $ra, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine highway 800A7A48 DoNothingForRiders
# WHAT IT DOES: nothing. Nothing is known to call it.
# HOW: it is empty.
# Entry: nothing. Exit: nothing.
.section .text.DoNothingForRiders, "ax", @progbits
.globl DoNothingForRiders
DoNothingForRiders:
    jr $ra
     nop

# @routine highway 800A7A50 LimitHighwayActors
# WHAT IT DOES: keeps all riders on the road.
# HOW: the player and the truck always, the others if they are there.
# Entry: nothing. Exit: the riders' places.
.section .text.LimitHighwayActors, "ax", @progbits
.globl LimitHighwayActors
LimitHighwayActors:
    addiu $sp, $sp, -0x18
    addu $a0, $zero, $zero
    sw $ra, 0x14($sp)
    jal LimitHighwayActor
     sw $s0, 0x10($sp)
    jal LimitHighwayActor
     ori $a0, $zero, 0x1
    lui $v0, %hi(D_800B528C)
    lw $v0, %lo(D_800B528C)($v0)
    ori $s0, $zero, 0x5
    beq $v0, $s0, .L800A7A88
     nop
    jal LimitHighwayActor
     ori $a0, $zero, 0x2
.L800A7A88:
    lui $v0, %hi(D_800B540C)
    lw $v0, %lo(D_800B540C)($v0)
    nop
    beq $v0, $s0, .L800A7AA4
     nop
    jal LimitHighwayActor
     ori $a0, $zero, 0x3
.L800A7AA4:
    lui $v0, %hi(D_800B558C)
    lw $v0, %lo(D_800B558C)($v0)
    nop
    beq $v0, $s0, .L800A7AC0
     nop
    jal LimitHighwayActor
     ori $a0, $zero, 0x4
.L800A7AC0:
    lui $v0, %hi(D_800B570C)
    lw $v0, %lo(D_800B570C)($v0)
    nop
    beq $v0, $s0, .L800A7ADC
     nop
    jal LimitHighwayActor
     ori $a0, $zero, 0x5
.L800A7ADC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine highway 800A7AF0 LimitHighwayActor
# WHAT IT DOES: keeps a rider between the walls, and the player also between his furthest places ahead and behind.
# HOW: the limit is half the width of the road where the rider is, less 0x60; the boss needs 0x78 more.
# Entry: number = the rider. Exit: its place.
.section .text.LimitHighwayActor, "ax", @progbits
.globl LimitHighwayActor
LimitHighwayActor:
    addu $a3, $a0, $zero
    lui $a1, 0x6666
    ori $a1, $a1, 0x6667
    sll $v0, $a3, 1
    addu $v0, $v0, $a3
    sll $v0, $v0, 7
    lui $v1, %hi(D_800B4F8C)
    addiu $v1, $v1, %lo(D_800B4F8C)
    addu $a2, $v0, $v1
    lw $v0, 0x20($a2)
    lui $v1, %hi(chase_place)
    lw $v1, %lo(chase_place)($v1)
    sra $v0, $v0, 8
    addu $v0, $v0, $v1
    sra $a0, $v0, 8
    mult $a0, $a1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v1, $a0, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800BE59C)
    addiu $at, $at, %lo(D_800BE59C)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    addiu $v0, $v0, -0x60
    sll $v1, $v0, 8
    ori $v0, $zero, 0x5
    beq $a3, $v0, .L800A7BB8
     addiu $sp, $sp, -0x20
    lw $v0, 0x18($a2)
    nop
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800A7BAC
     nop
    sw $v1, 0x18($a2)
.L800A7BAC:
    lw $v0, 0x18($a2)
    j .L800A7BD8
     subu $v1, $zero, $v1
.L800A7BB8:
    lw $v0, 0x18($a2)
    addiu $a0, $v1, -0x7800
    slt $v0, $a0, $v0
    beq $v0, $zero, .L800A7BD0
     subu $v1, $zero, $v1
    sw $a0, 0x18($a2)
.L800A7BD0:
    lw $v0, 0x18($a2)
    addiu $v1, $v1, 0x7800
.L800A7BD8:
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A7BE8
     nop
    sw $v1, 0x18($a2)
.L800A7BE8:
    bne $a3, $zero, .L800A7C28
     nop
    lw $v0, 0x20($a2)
    lw $v1, 0x2C($a2)
    nop
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800A7C0C
     nop
    sw $v1, 0x20($a2)
.L800A7C0C:
    lw $v0, 0x20($a2)
    lw $v1, 0x38($a2)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A7C28
     nop
    sw $v1, 0x20($a2)
.L800A7C28:
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine highway 800A7C34 SpawnHighwayEnemies
# WHAT IT DOES: lets new enemies come.
# HOW: after the first wait each absent one has a chance of 1 in 60 in every frame.
# Entry: enemies_stopped = no more come, enemy_wait = the wait. Exit: riders 2 to 4, the wait is one less.
.section .text.SpawnHighwayEnemies, "ax", @progbits
.globl SpawnHighwayEnemies
SpawnHighwayEnemies:
    lui $v0, %hi(enemies_stopped)
    lbu $v0, %lo(enemies_stopped)($v0)
    addiu $sp, $sp, -0x18
    bne $v0, $zero, .L800A7D64
     sw $ra, 0x10($sp)
    lui $v0, %hi(enemy_wait)
    lbu $v0, %lo(enemy_wait)($v0)
    nop
    bne $v0, $zero, .L800A7D78
     nop
    jal func_80042BE0
     nop
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    bne $v0, $a0, .L800A7CB4
     ori $v0, $zero, 0x5
    lui $v1, %hi(D_800B528C)
    lw $v1, %lo(D_800B528C)($v1)
    nop
    bne $v1, $v0, .L800A7CB4
     nop
    jal StartHighwayEnemy
     ori $a0, $zero, 0x2
.L800A7CB4:
    jal func_80042BE0
     nop
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    bne $v0, $a0, .L800A7D0C
     ori $v0, $zero, 0x5
    lui $v1, %hi(D_800B540C)
    lw $v1, %lo(D_800B540C)($v1)
    nop
    bne $v1, $v0, .L800A7D0C
     nop
    jal StartHighwayEnemy
     ori $a0, $zero, 0x3
.L800A7D0C:
    jal func_80042BE0
     nop
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    bne $v0, $a0, .L800A7D64
     ori $v0, $zero, 0x5
    lui $v1, %hi(D_800B558C)
    lw $v1, %lo(D_800B558C)($v1)
    nop
    bne $v1, $v0, .L800A7D64
     nop
    jal StartHighwayEnemy
     ori $a0, $zero, 0x4
.L800A7D64:
    lui $v0, %hi(enemy_wait)
    lbu $v0, %lo(enemy_wait)($v0)
    nop
    beq $v0, $zero, .L800A7D90
     nop
.L800A7D78:
    lui $v0, %hi(enemy_wait)
    lbu $v0, %lo(enemy_wait)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(enemy_wait)
    sb $v0, %lo(enemy_wait)($at)
.L800A7D90:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine highway 800A7DA0 StartHighwayEnemy
# WHAT IT DOES: lets an enemy come, one of three sorts by chance.
# HOW: the sorts differ in strength, 5, 60 or 30, and in their motions.
# Entry: number = the rider, 2 to 4. Exit: it rides.
.section .text.StartHighwayEnemy, "ax", @progbits
.globl StartHighwayEnemy
StartHighwayEnemy:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    ori $a0, $zero, 0x4F
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $v0, $v0, 7
    lui $v1, %hi(D_800B4F8C)
    addiu $v1, $v1, %lo(D_800B4F8C)
    addu $a1, $v0, $v1
    addiu $v1, $a1, 0x13C
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    lui $at, %hi(riders)
    addiu $at, $at, %lo(riders)
    addu $at, $at, $v0
    sw $zero, 0x0($at)
    lui $at, %hi(D_800B4F50)
    addiu $at, $at, %lo(D_800B4F50)
    addu $at, $at, $v0
    sw $zero, 0x0($at)
    lui $at, %hi(D_800B4F54)
    addiu $at, $at, %lo(D_800B4F54)
    addu $at, $at, $v0
    sw $zero, 0x0($at)
    lui $at, %hi(D_800B4F5C)
    addiu $at, $at, %lo(D_800B4F5C)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800B4F5E)
    addiu $at, $at, %lo(D_800B4F5E)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800B4F60)
    addiu $at, $at, %lo(D_800B4F60)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
.L800A7E38:
    sw $zero, 0x0($v1)
    addiu $a0, $a0, -0x1
    bgez $a0, .L800A7E38
     addiu $v1, $v1, -0x4
    ori $s2, $zero, 0x5
    sw $s2, 0x0($a1)
    jal MakeHighwayEnemy
     addu $a0, $s1, $zero
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $v0, $v0, 7
    lui $v1, %hi(D_800B4F8C)
    addiu $v1, $v1, %lo(D_800B4F8C)
    jal func_80042BE0
     addu $s0, $v0, $v1
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    subu $a0, $v1, $a0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $a0, $v0, $v1
    ori $v0, $zero, 0x1
    beq $a0, $v0, .L800A7EDC
     slti $v0, $a0, 0x2
    beq $v0, $zero, .L800A7EBC
     nop
    beq $a0, $zero, .L800A7ED0
     addiu $a1, $s1, 0x1
    j .L800A7EF4
     ori $v0, $zero, 0x28
.L800A7EBC:
    ori $v0, $zero, 0x2
    beq $a0, $v0, .L800A7EE8
     addiu $a1, $s1, 0xC
    j .L800A7EF0
     addiu $a1, $s1, 0x1
.L800A7ED0:
    sw $s2, 0x88($s0)
    j .L800A7EFC
     sw $s2, 0x8C($s0)
.L800A7EDC:
    addiu $a1, $s1, 0x7
    j .L800A7EF4
     ori $v0, $zero, 0x3C
.L800A7EE8:
    j .L800A7EF4
     ori $v0, $zero, 0x1E
.L800A7EF0:
    ori $v0, $zero, 0x28
.L800A7EF4:
    sw $v0, 0x88($s0)
    sw $v0, 0x8C($s0)
.L800A7EFC:
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $v0, $v0, 7
    lui $v1, %hi(D_800B4F8C)
    addiu $v1, $v1, %lo(D_800B4F8C)
    addu $s0, $v0, $v1
    addiu $v0, $s1, 0x4
    sw $v0, 0xC($s0)
    addiu $v0, $a0, 0xA
    sw $zero, 0x0($s0)
    sw $a1, 0x8($s0)
    sw $v0, 0x90($s0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine highway 800A7F48 RemoveHighwayActor
# WHAT IT DOES: takes a rider away. Nothing is known to call it.
# HOW: frees its two motions and gives its objects back.
# Entry: number = the rider. Exit: it is absent.
.section .text.RemoveHighwayActor, "ax", @progbits
.globl RemoveHighwayActor
RemoveHighwayActor:
    addiu $sp, $sp, -0x28
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $a0, $v0, 7
    lui $a1, %hi(D_800B4F8C)
    addiu $a1, $a1, %lo(D_800B4F8C)
    sw $s2, 0x20($sp)
    addu $s2, $a0, $a1
    sw $ra, 0x24($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    lw $v1, 0x8($s2)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    lui $v1, %hi(motions)
    lw $v1, %lo(motions)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $zero, 0x0($v0)
    lw $v1, 0xC($s2)
    addu $s1, $zero, $zero
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    lui $v1, %hi(motions)
    lw $v1, %lo(motions)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $zero, 0x0($v0)
    lw $v1, 0x14($s2)
    ori $v0, $zero, 0x5
    blez $v1, .L800A7FF4
     sw $v0, 0x0($s2)
    addiu $v0, $a1, -0x28
    addu $s0, $a0, $v0
.L800A7FD4:
    lw $a0, 0x0($s0)
    jal RemoveChaseObject
     addiu $s0, $s0, 0x4
    lw $v0, 0x14($s2)
    addiu $s1, $s1, 0x1
    slt $v0, $s1, $v0
    bne $v0, $zero, .L800A7FD4
     nop
.L800A7FF4:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine highway 800A8010 MoveHighwayActors
# WHAT IT DOES: moves all riders that are there.
# HOW: player, truck and boss by one routine, the enemies by another.
# Entry: nothing. Exit: the riders' places.
.section .text.MoveHighwayActors, "ax", @progbits
.globl MoveHighwayActors
MoveHighwayActors:
    lui $v0, %hi(D_800B4F8C)
    lw $v0, %lo(D_800B4F8C)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    ori $s0, $zero, 0x5
    beq $v0, $s0, .L800A8034
     sw $ra, 0x14($sp)
    jal MoveHighwayActor
     addu $a0, $zero, $zero
.L800A8034:
    lui $v0, %hi(D_800B510C)
    lw $v0, %lo(D_800B510C)($v0)
    nop
    beq $v0, $s0, .L800A8050
     nop
    jal MoveHighwayActor
     ori $a0, $zero, 0x1
.L800A8050:
    lui $v0, %hi(D_800B570C)
    lw $v0, %lo(D_800B570C)($v0)
    nop
    beq $v0, $s0, .L800A806C
     nop
    jal MoveHighwayActor
     ori $a0, $zero, 0x5
.L800A806C:
    lui $v0, %hi(D_800B528C)
    lw $v0, %lo(D_800B528C)($v0)
    nop
    beq $v0, $s0, .L800A8088
     nop
    jal MoveHighwayEnemy
     ori $a0, $zero, 0x2
.L800A8088:
    lui $v0, %hi(D_800B540C)
    lw $v0, %lo(D_800B540C)($v0)
    nop
    beq $v0, $s0, .L800A80A4
     nop
    jal MoveHighwayEnemy
     ori $a0, $zero, 0x3
.L800A80A4:
    lui $v0, %hi(D_800B558C)
    lw $v0, %lo(D_800B558C)($v0)
    nop
    beq $v0, $s0, .L800A80C0
     nop
    jal MoveHighwayEnemy
     ori $a0, $zero, 0x4
.L800A80C0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine highway 800A80D4 MoveHighwayActor
# WHAT IT DOES: moves the player, the truck or the boss.
# HOW: speeds lose a fifth in every frame. The player's speed grows in the pad's direction, and he leans into it; his
#      swing starts here. When he leaves the chase he is led to the middle. The truck and the boss are pushed for some
#      frames in a direction that chance gives, the boss at times towards the truck, and always back when they come to
#      their limits. A truck that was hit has no power. A rider on a path, after a blow, follows it from where it began;
#      the player's path costs him one of the two parts of his motorcycle's picture, and the truck then stops for 49
#      frames.
# Entry: number = the rider, 0, 1 or 5. Exit: its state.
.section .text.MoveHighwayActor, "ax", @progbits
.globl MoveHighwayActor
MoveHighwayActor:
    addiu $sp, $sp, -0x40
    sw $s2, 0x38($sp)
    addu $s2, $a0, $zero
    sll $v0, $s2, 1
    addu $v0, $v0, $s2
    sll $v0, $v0, 7
    lui $v1, %hi(D_800B4F8C)
    addiu $v1, $v1, %lo(D_800B4F8C)
    sw $s0, 0x30($sp)
    addu $s0, $v0, $v1
    sw $ra, 0x3C($sp)
    sw $s1, 0x34($sp)
    lw $v1, 0x4($s0)
    ori $a0, $zero, 0x1
    beq $v1, $a0, .L800A8530
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800A812C
     nop
    beq $v1, $zero, .L800A8140
     nop
    j .L800A8AC0
     nop
.L800A812C:
    ori $v0, $zero, 0xA
    beq $v1, $v0, .L800A8774
     nop
    j .L800A8AC0
     nop
.L800A8140:
    lw $v0, 0xCC($s0)
    nop
    bne $v0, $zero, .L800A83F4
     addiu $a2, $sp, 0x10
    lw $v0, 0x104($s0)
    nop
    bne $v0, $zero, .L800A8190
     nop
    lui $v0, %hi(player_swing)
    lw $v0, %lo(player_swing)($v0)
    nop
    bne $v0, $a0, .L800A8178
     ori $v0, $zero, 0x1D
    sw $v0, 0x104($s0)
.L800A8178:
    lui $v1, %hi(player_swing)
    lw $v1, %lo(player_swing)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800A8190
     addiu $v0, $zero, -0x1D
    sw $v0, 0x104($s0)
.L800A8190:
    lui $v1, %hi(chase_pad_direction)
    lw $v1, %lo(chase_pad_direction)($v1)
    ori $a3, $zero, 0x1
    bne $v1, $a3, .L800A81A8
     ori $v0, $zero, 0x2
    ori $s1, $zero, 0xA00
.L800A81A8:
    bne $v1, $v0, .L800A81B4
     ori $v0, $zero, 0x3
    ori $s1, $zero, 0xC00
.L800A81B4:
    bne $v1, $v0, .L800A81C0
     ori $a2, $zero, 0x4
    ori $s1, $zero, 0xE00
.L800A81C0:
    bne $v1, $a2, .L800A81CC
     ori $a1, $zero, 0x6
    ori $s1, $zero, 0x800
.L800A81CC:
    bne $v1, $a1, .L800A81D8
     ori $v0, $zero, 0x7
    addu $s1, $zero, $zero
.L800A81D8:
    bne $v1, $v0, .L800A81E4
     ori $v0, $zero, 0x8
    ori $s1, $zero, 0x600
.L800A81E4:
    bne $v1, $v0, .L800A81F0
     ori $v0, $zero, 0x9
    ori $s1, $zero, 0x400
.L800A81F0:
    bne $v1, $v0, .L800A81FC
     nop
    ori $s1, $zero, 0x200
.L800A81FC:
    lw $a0, 0x0($s0)
    nop
    bne $a0, $a1, .L800A8250
     ori $v0, $zero, 0xB400
    lw $v1, 0x18($s0)
    lui $at, %hi(player_out_of_control)
    sw $a3, %lo(player_out_of_control)($at)
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A8230
     nop
    lui $at, %hi(chase_pad_direction)
    sw $a2, %lo(chase_pad_direction)($at)
    ori $s1, $zero, 0x800
.L800A8230:
    lw $v1, 0x18($s0)
    ori $v0, $zero, 0xA4FF
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A8250
     nop
    lui $at, %hi(chase_pad_direction)
    sw $a0, %lo(chase_pad_direction)($at)
    addu $s1, $zero, $zero
.L800A8250:
    lui $v0, %hi(chase_pad_direction)
    lw $v0, %lo(chase_pad_direction)($v0)
    nop
    beq $v0, $zero, .L800A82D0
     lui $a1, 0x6666
    jal rcos
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $a1, $v1, 4
    addu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    lw $v0, 0xA4($s0)
    sra $v1, $v1, 12
    addu $v1, $v1, $v0
    jal rsin
     sw $v1, 0xA4($s0)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $a0, $v1, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    lw $v0, 0xAC($s0)
    sra $v1, $v1, 11
    addu $v1, $v1, $v0
    sw $v1, 0xAC($s0)
    lui $a1, 0x6666
.L800A82D0:
    lw $v1, 0xA4($s0)
    ori $a1, $a1, 0x6667
    sll $v1, $v1, 3
    mult $v1, $a1
    lw $a0, 0xAC($s0)
    mfhi $v0
    sll $a0, $a0, 3
    mult $a0, $a1
    sra $v1, $v1, 31
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sw $v0, 0xA4($s0)
    lw $v0, 0x18($s0)
    lw $v1, 0xA4($s0)
    sra $a0, $a0, 31
    addu $v0, $v0, $v1
    sw $v0, 0x18($s0)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $a0
    sw $v0, 0xAC($s0)
    lw $v0, 0x20($s0)
    lw $v1, 0xAC($s0)
    lui $a0, %hi(chase_pad_direction)
    lw $a0, %lo(chase_pad_direction)($a0)
    addu $v0, $v0, $v1
    bne $a0, $zero, .L800A8394
     sw $v0, 0x20($s0)
    lw $v1, 0x10C($s0)
    nop
    slti $v0, $v1, 0x400
    bne $v0, $zero, .L800A8368
     slti $v0, $v1, -0x3FF
    addiu $v0, $v1, -0xC00
    sw $v0, 0x10C($s0)
    lw $v1, 0x10C($s0)
    nop
    slti $v0, $v1, -0x3FF
.L800A8368:
    beq $v0, $zero, .L800A8374
     addiu $v0, $v1, 0xC00
    sw $v0, 0x10C($s0)
.L800A8374:
    lw $v0, 0x10C($s0)
    nop
    addiu $v0, $v0, 0x3FF
    sltiu $v0, $v0, 0x7FF
    beq $v0, $zero, .L800A8AC0
     nop
    j .L800A8AC0
     sw $zero, 0x10C($s0)
.L800A8394:
    jal rcos
     addu $a0, $s1, $zero
    lw $v1, 0x10C($s0)
    sra $v0, $v0, 1
    addu $v0, $v0, $v1
    sw $v0, 0x10C($s0)
    slti $v0, $v0, 0x4401
    bne $v0, $zero, .L800A83BC
     ori $v0, $zero, 0x4400
    sw $v0, 0x10C($s0)
.L800A83BC:
    lw $v0, 0x10C($s0)
    nop
    slti $v0, $v0, -0x4400
    beq $v0, $zero, .L800A83D4
     addiu $v0, $zero, -0x4400
    sw $v0, 0x10C($s0)
.L800A83D4:
    lw $v0, 0x10C($s0)
    nop
    sra $v0, $v0, 9
    bgez $v0, .L800A83EC
     nop
    subu $v0, $zero, $v0
.L800A83EC:
    j .L800A8AC0
     sw $v0, 0xC8($s0)
.L800A83F4:
    lw $a0, 0xD8($s0)
    lw $a1, 0xD0($s0)
    jal HighwayPathPoint
     ori $a3, $zero, 0x1
    addiu $a2, $sp, 0x20
    ori $a3, $zero, 0x1
    lui $a0, 0x8
    lw $v0, 0xD8($s0)
    lw $a1, 0xD0($s0)
    jal HighwayPathPoint
     addu $a0, $v0, $a0
    lw $v0, 0x44($s0)
    lw $v1, 0x10($sp)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A844C
     nop
    lw $v0, 0x7C($s0)
    lw $v1, 0x110($s0)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    sw $v0, 0x110($s0)
.L800A844C:
    lw $v1, 0x44($s0)
    lw $v0, 0x10($sp)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A8478
     nop
    lw $v0, 0x7C($s0)
    lw $v1, 0x110($s0)
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    sw $v1, 0x110($s0)
.L800A8478:
    lw $v0, 0x110($s0)
    nop
    slti $v0, $v0, 0x201
    bne $v0, $zero, .L800A8490
     ori $v0, $zero, 0x200
    sw $v0, 0x110($s0)
.L800A8490:
    lw $v0, 0x110($s0)
    nop
    slti $v0, $v0, -0x200
    beq $v0, $zero, .L800A84AC
     lui $a0, 0x1
    addiu $v0, $zero, -0x200
    sw $v0, 0x110($s0)
.L800A84AC:
    lw $v0, 0x10($sp)
    lw $v1, 0x3C($s0)
    sll $v0, $v0, 7
    addu $v0, $v0, $v1
    sw $v0, 0x18($s0)
    lw $v0, 0x18($sp)
    lw $v1, 0x40($s0)
    sll $v0, $v0, 7
    addu $v0, $v0, $v1
    sw $v0, 0x20($s0)
    lw $a1, 0x10($sp)
    lw $v0, 0xD8($s0)
    lw $v1, 0xD4($s0)
    addu $v0, $v0, $a0
    slt $v1, $v1, $v0
    sw $v0, 0xD8($s0)
    beq $v1, $zero, .L800A8AC0
     sw $a1, 0x44($s0)
    ori $v0, $zero, 0x49
    sw $zero, 0xCC($s0)
    sw $zero, 0x0($s0)
    lui $at, %hi(D_800B5094)
    sw $v0, %lo(D_800B5094)($at)
    lui $v0, %hi(D_800B4F9C)
    lw $v0, %lo(D_800B4F9C)($v0)
    ori $v1, $zero, 0x31
    lui $at, %hi(D_800B5208)
    sw $v1, %lo(D_800B5208)($at)
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_800B4F9C)
    sw $v0, %lo(D_800B4F9C)($at)
    j .L800A8AC0
     nop
.L800A8530:
    lw $v0, 0xCC($s0)
    nop
    bne $v0, $zero, .L800A870C
     nop
    lw $v0, 0xFC($s0)
    nop
    beq $v0, $zero, .L800A8554
     nop
    sw $zero, 0x7C($s0)
.L800A8554:
    lw $v1, 0x20($s0)
    lw $v0, 0x2C($s0)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A8574
     ori $v0, $zero, 0xC00
    sw $a0, 0xF4($s0)
    sw $v0, 0xF8($s0)
.L800A8574:
    lw $v0, 0x20($s0)
    lw $v1, 0x38($s0)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A8594
     ori $v0, $zero, 0x400
    sw $a0, 0xF4($s0)
    sw $v0, 0xF8($s0)
.L800A8594:
    lw $v0, 0xF4($s0)
    nop
    bne $v0, $zero, .L800A863C
     addiu $v0, $v0, -0x1
    jal func_80042BE0
     nop
    addu $a0, $v0, $zero
    bgez $a0, .L800A85C0
     sra $v0, $v0, 12
    addiu $v0, $a0, 0xFFF
    sra $v0, $v0, 12
.L800A85C0:
    sll $v0, $v0, 12
    lw $v1, 0x78($s0)
    subu $v0, $a0, $v0
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A8AC0
     ori $v0, $zero, 0xA
    jal func_80042BE0
     sw $v0, 0xF4($s0)
    addu $a2, $v0, $zero
    bgez $a2, .L800A85F0
     addu $a3, $a2, $zero
    addiu $a3, $a2, 0xFFF
.L800A85F0:
    lui $v0, 0x6666
    lw $a0, 0xA4($s0)
    ori $v0, $v0, 0x6667
    sll $a0, $a0, 3
    mult $a0, $v0
    lw $a1, 0xAC($s0)
    mfhi $v1
    sll $a1, $a1, 3
    mult $a1, $v0
    sra $a0, $a0, 31
    sra $v0, $a3, 12
    sll $v0, $v0, 12
    subu $v0, $a2, $v0
    sra $v1, $v1, 2
    subu $v1, $v1, $a0
    sra $a1, $a1, 31
    sw $v0, 0xF8($s0)
    j .L800A86F8
     sw $v1, 0xA4($s0)
.L800A863C:
    lw $a0, 0xF8($s0)
    jal rcos
     sw $v0, 0xF4($s0)
    lw $v1, 0x7C($s0)
    nop
    mult $v0, $v1
    lw $a0, 0xF8($s0)
    lw $v1, 0xA4($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    jal rsin
     sw $v0, 0xA4($s0)
    lw $v1, 0x7C($s0)
    nop
    mult $v0, $v1
    lui $a3, 0x6666
    lw $a2, 0xA4($s0)
    mflo $v0
    ori $a3, $a3, 0x6667
    sll $a2, $a2, 3
    mult $a2, $a3
    lw $v1, 0xAC($s0)
    sra $v0, $v0, 11
    addu $v0, $v0, $v1
    sw $v0, 0xAC($s0)
    lw $v0, 0x18($s0)
    lw $v1, 0xA4($s0)
    lw $a1, 0xAC($s0)
    addu $v0, $v0, $v1
    sll $a1, $a1, 3
    sw $v0, 0x18($s0)
    mfhi $a0
    lw $v0, 0x20($s0)
    lw $v1, 0xAC($s0)
    mult $a1, $a3
    addu $v0, $v0, $v1
    sw $v0, 0x20($s0)
    lw $v0, 0x18($s0)
    lw $v1, 0x20($s0)
    sra $a2, $a2, 31
    sw $v0, 0x3C($s0)
    sw $v1, 0x40($s0)
    sra $a0, $a0, 2
    subu $a0, $a0, $a2
    sra $a1, $a1, 31
    sw $a0, 0xA4($s0)
.L800A86F8:
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $a1
    j .L800A8AC0
     sw $v0, 0xAC($s0)
.L800A870C:
    bne $v0, $a0, .L800A8AC0
     addiu $a2, $sp, 0x10
    lw $a0, 0xD8($s0)
    lw $a1, 0xD0($s0)
    jal HighwayPathPoint
     ori $a3, $zero, 0x1
    lw $v0, 0x10($sp)
    lw $v1, 0x3C($s0)
    lw $a0, 0xD8($s0)
    lw $a1, 0x40($s0)
    sll $v0, $v0, 7
    addu $v0, $v0, $v1
    sw $v0, 0x18($s0)
    lui $v0, 0x1
    addu $a0, $a0, $v0
    lw $v1, 0x18($sp)
    lw $v0, 0xD4($s0)
    sw $a0, 0xD8($s0)
    sll $v1, $v1, 7
    addu $v1, $v1, $a1
    slt $v0, $v0, $a0
    beq $v0, $zero, .L800A8AC0
     sw $v1, 0x20($s0)
    ori $v0, $zero, 0x2
    j .L800A8AC0
     sw $v0, 0xCC($s0)
.L800A8774:
    lw $v0, 0xCC($s0)
    nop
    bne $v0, $zero, .L800A8A08
     nop
    jal func_80042BE0
     nop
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
    bne $v0, $a0, .L800A87E8
     nop
    lw $v0, 0x10C($s0)
    nop
    bne $v0, $zero, .L800A87E4
     ori $v0, $zero, 0x3
    ori $a0, $zero, 0x12D
    ori $a1, $zero, 0x2
    jal PlayHighwaySound
     addu $a2, $zero, $zero
    ori $v0, $zero, 0x3
.L800A87E4:
    sw $v0, 0x10C($s0)
.L800A87E8:
    lw $v1, 0x20($s0)
    lw $v0, 0x2C($s0)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A880C
     ori $v0, $zero, 0x1
    sw $v0, 0xF8($s0)
    ori $v0, $zero, 0xC00
    sw $v0, 0xFC($s0)
.L800A880C:
    lw $v0, 0x20($s0)
    lw $v1, 0x38($s0)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A8830
     ori $v0, $zero, 0x1
    sw $v0, 0xF8($s0)
    ori $v0, $zero, 0x400
    sw $v0, 0xFC($s0)
.L800A8830:
    lw $v0, 0xF8($s0)
    nop
    bne $v0, $zero, .L800A8938
     addiu $v0, $v0, -0x1
    jal func_80042BE0
     nop
    addu $a0, $v0, $zero
    bgez $a0, .L800A885C
     sra $v0, $v0, 12
    addiu $v0, $a0, 0xFFF
    sra $v0, $v0, 12
.L800A885C:
    sll $v0, $v0, 12
    lw $v1, 0x78($s0)
    subu $v0, $a0, $v0
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A8990
     lui $a1, 0x6666
    jal func_80042BE0
     nop
    addu $a0, $v0, $zero
    bgez $a0, .L800A8890
     sra $v0, $v0, 12
    addiu $v0, $a0, 0xFFF
    sra $v0, $v0, 12
.L800A8890:
    sll $v0, $v0, 12
    lw $v1, 0x80($s0)
    subu $v0, $a0, $v0
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A88CC
     sll $a0, $s2, 1
    addu $a0, $a0, $s2
    sll $a0, $a0, 7
    lui $a1, %hi(riders)
    addiu $a1, $a1, %lo(riders)
    addu $a0, $a0, $a1
    jal AngleToHighwayActor
     addiu $a1, $a1, 0x180
    j .L800A88F0
     nop
.L800A88CC:
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L800A88E8
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L800A88E8:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
.L800A88F0:
    jal func_80042BE0
     sw $v0, 0xFC($s0)
    lw $v1, 0x84($s0)
    nop
    addiu $v1, $v1, 0x1
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A8914
     nop
    break 7
.L800A8914:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A892C
     lui $at, 0x8000
    bne $v0, $at, .L800A892C
     nop
    break 6
.L800A892C:
    mfhi $v1
    j .L800A898C
     sw $v1, 0xF8($s0)
.L800A8938:
    lw $a0, 0xFC($s0)
    jal rcos
     sw $v0, 0xF8($s0)
    lw $v1, 0x7C($s0)
    nop
    mult $v0, $v1
    lw $a0, 0xFC($s0)
    lw $v1, 0xA4($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    jal rsin
     sw $v0, 0xA4($s0)
    lw $v1, 0x7C($s0)
    nop
    mult $v0, $v1
    lw $v1, 0xAC($s0)
    mflo $v0
    sra $v0, $v0, 11
    addu $v0, $v0, $v1
    sw $v0, 0xAC($s0)
.L800A898C:
    lui $a1, 0x6666
.L800A8990:
    lw $v1, 0xA4($s0)
    ori $a1, $a1, 0x6667
    sll $v1, $v1, 3
    mult $v1, $a1
    lw $a0, 0xAC($s0)
    mfhi $v0
    sll $a0, $a0, 3
    mult $a0, $a1
    sra $v1, $v1, 31
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    lw $v1, 0x20($s0)
    sra $a0, $a0, 31
    sw $v0, 0xA4($s0)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $a0
    sw $v0, 0xAC($s0)
    lw $v0, 0x18($s0)
    lw $a0, 0xA4($s0)
    lw $a1, 0xAC($s0)
    addu $v0, $v0, $a0
    sw $v0, 0x18($s0)
    lw $v0, 0x18($s0)
    addu $v1, $v1, $a1
    sw $v1, 0x20($s0)
    lw $v1, 0x20($s0)
    sw $v0, 0x3C($s0)
    j .L800A8AC0
     sw $v1, 0x40($s0)
.L800A8A08:
    bne $v0, $a0, .L800A8A6C
     addiu $a2, $sp, 0x10
    lw $a0, 0xD8($s0)
    lw $a1, 0xD0($s0)
    jal HighwayPathPoint
     ori $a3, $zero, 0x1
    lw $v0, 0x10($sp)
    lw $v1, 0x3C($s0)
    lw $a0, 0xD8($s0)
    lw $a1, 0x40($s0)
    sll $v0, $v0, 7
    addu $v0, $v0, $v1
    sw $v0, 0x18($s0)
    lui $v0, 0x1
    addu $a0, $a0, $v0
    lw $v1, 0x18($sp)
    lw $v0, 0xD4($s0)
    sw $a0, 0xD8($s0)
    sll $v1, $v1, 7
    addu $v1, $v1, $a1
    slt $v0, $v0, $a0
    beq $v0, $zero, .L800A8A6C
     sw $v1, 0x20($s0)
    ori $v0, $zero, 0x2
    sw $v0, 0xCC($s0)
.L800A8A6C:
    lw $v0, 0x12C($s0)
    nop
    beq $v0, $zero, .L800A8AC0
     lui $v0, 0x2E8B
    lw $a0, 0x12C($s0)
    ori $v0, $v0, 0xA2E9
    sra $a1, $a0, 2
    mult $a1, $v0
    sw $zero, 0xC0($s0)
    ori $v0, $zero, 0x1
    sra $a0, $a0, 31
    sw $v0, 0xBC($s0)
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $a0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    subu $a1, $a1, $v0
    sw $a1, 0xC4($s0)
.L800A8AC0:
    lw $ra, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop
