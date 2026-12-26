# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800D7368 DrawCartridgeCase
# WHAT IT DOES: The task of a cartridge that flies out of a gun.
# HOW: Draws it and moves it, with 30 a frame for its weight. When it hits the ground it jumps up again with a quarter
#      of its speed and some chance, and raises a puff of dust.
# Entry: nothing. Exit: nothing; the task ends when it hits the ground for the second time.
.section .text.DrawCartridgeCase, "ax", @progbits
.globl DrawCartridgeCase
DrawCartridgeCase:
    addiu $sp, $sp, -0x40
    addiu $a0, $sp, 0x30
    lui $v1, %hi(currentDrawTask)
    lh $v1, %lo(currentDrawTask)($v1)
    lui $v0, %hi(drawTasks)
    addiu $v0, $v0, %lo(drawTasks)
    sw $ra, 0x3C($sp)
    sw $s0, 0x38($sp)
    sh $zero, 0x34($sp)
    sh $zero, 0x30($sp)
    sll $v1, $v1, 5
    addu $s0, $v1, $v0
    lhu $v0, 0x18($s0)
    addiu $a1, $sp, 0x10
    jal RotMatrixYXZ
     sh $v0, 0x32($sp)
    lh $v0, 0x8($s0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x24($sp)
    lh $v0, 0xA($s0)
    addiu $a1, $sp, 0x10
    sw $v0, 0x28($sp)
    lh $v0, 0xC($s0)
    addu $a2, $a1, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(cartridge_request)
    addiu $a0, $a0, %lo(cartridge_request)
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
    bne $v1, $zero, .L800D7508
     nop
    lhu $v0, 0x8($s0)
    lhu $v1, 0x10($s0)
    lhu $a0, 0x12($s0)
    lhu $a1, 0x14($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    lhu $v0, 0xA($s0)
    lhu $v1, 0xC($s0)
    addu $v0, $v0, $a0
    sh $v0, 0xA($s0)
    lhu $v0, 0x12($s0)
    addu $v1, $v1, $a1
    sh $v1, 0xC($s0)
    lh $v1, 0xA($s0)
    addiu $v0, $v0, 0x1E
    bltz $v1, .L800D7508
     sh $v0, 0x12($s0)
    jal func_80042BE0
     nop
    andi $v0, $v0, 0x1F
    lh $v1, 0x12($s0)
    lh $a0, 0xA($s0)
    subu $v1, $zero, $v1
    sra $v1, $v1, 2
    subu $v1, $v1, $v0
    subu $a0, $zero, $a0
    sra $a0, $a0, 2
    sh $v1, 0x12($s0)
    jal func_80042BE0
     sh $a0, 0xA($s0)
    lhu $v1, 0x10($s0)
    andi $v0, $v0, 0x1F
    sll $v1, $v1, 16
    sra $v1, $v1, 18
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x10
    jal func_80042BE0
     sh $v1, 0x10($s0)
    lhu $v1, 0x14($s0)
    andi $v0, $v0, 0x1F
    sll $v1, $v1, 16
    sra $v1, $v1, 18
    addu $v1, $v1, $v0
    lhu $v0, 0x0($s0)
    addiu $v1, $v1, -0x10
    sh $v1, 0x14($s0)
    ori $v1, $zero, 0x2
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L800D74FC
     addiu $a0, $s0, 0x8
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L800D74FC:
    ori $a1, $zero, 0x200
    jal StartDustPuff
     ori $a2, $zero, 0x400
.L800D7508:
    lw $ra, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine battle 800D751C DrawGunLight
# WHAT IT DOES: The task of the light that a gun throws on the ground, for one frame.
# HOW: A square on the ground, turned by chance, drawn with light added to what is there. State 1 makes it dim.
# Entry: nothing. Exit: nothing; the task ends at once.
.section .text.DrawGunLight, "ax", @progbits
.globl DrawGunLight
DrawGunLight:
    addiu $sp, $sp, -0x60
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    jal func_80042BE0
     addu $s1, $v0, $v1
    lui $v1, %hi(D_800F1EDE)
    addiu $v1, $v1, %lo(D_800F1EDE)
    addiu $a0, $v1, -0x2
    lui $s0, %hi(gun_light_matrix)
    addiu $s0, $s0, %lo(gun_light_matrix)
    addu $a1, $s0, $zero
    andi $v0, $v0, 0x3FF
    jal RotMatrixYXZ
     sh $v0, 0x0($v1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x8($s1)
    addu $a1, $s0, $zero
    lui $at, %hi(D_800F1ED0)
    sw $v0, %lo(D_800F1ED0)($at)
    lh $v0, 0xC($s1)
    nop
    lui $at, %hi(D_800F1ED8)
    sw $v0, %lo(D_800F1ED8)($at)
    jal CompMatrix
     addiu $a2, $sp, 0x28
    jal SetRotMatrix
     addiu $a0, $sp, 0x28
    jal SetTransMatrix
     addiu $a0, $sp, 0x28
    lui $a0, %hi(gun_light_corner_0)
    addiu $a0, $a0, %lo(gun_light_corner_0)
    lui $a1, %hi(gun_light_corner_1)
    addiu $a1, $a1, %lo(gun_light_corner_1)
    lui $a2, %hi(gun_light_corner_2)
    addiu $a2, $a2, %lo(gun_light_corner_2)
    addiu $v0, $sp, 0x48
    sw $v0, 0x20($sp)
    addiu $v0, $sp, 0x4C
    lui $s0, %hi(battle_packet_pointer)
    lw $s0, %lo(battle_packet_pointer)($s0)
    lui $a3, %hi(gun_light_corner_3)
    addiu $a3, $a3, %lo(gun_light_corner_3)
    sw $v0, 0x24($sp)
    addiu $v0, $s0, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $s0, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s0, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s0, 0x20
    jal RotAverage4
     sw $v0, 0x1C($sp)
    addu $a0, $v0, $zero
    blez $a0, .L800D7698
     lui $v0, 0x900
    sw $v0, 0x0($s0)
    lh $v0, 0x0($s1)
    nop
    bne $v0, $zero, .L800D7630
     lui $v0, 0x2E80
    j .L800D7638
     ori $v0, $v0, 0x8080
.L800D7630:
    lui $v0, 0x2E20
    ori $v0, $v0, 0x2020
.L800D7638:
    sw $v0, 0x4($s0)
    addu $a1, $s0, $zero
    ori $v0, $zero, 0x78C7
    sh $v0, 0xE($s0)
    ori $v0, $zero, 0x3A
    sh $v0, 0x16($s0)
    addiu $v0, $zero, -0x4000
    sh $v0, 0xC($s0)
    addiu $v0, $zero, -0x3FC1
    sh $v0, 0x14($s0)
    addiu $v0, $zero, -0x100
    sh $v0, 0x1C($s0)
    addiu $v0, $zero, -0xC1
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    sh $v0, 0x24($s0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s0, 0x28
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L800D7698:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine battle 800D76B8 StartDimGunLight
# WHAT IT DOES: Throws the dim light of a gun on the ground at a place. Nothing is known to call it.
# HOW: Starts the task of the light with state 1.
# Entry: the place. Exit: nothing.
.section .text.StartDimGunLight, "ax", @progbits
.globl StartDimGunLight
StartDimGunLight:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(DrawGunLight)
    addiu $a0, $a0, %lo(DrawGunLight)
    sw $ra, 0x14($sp)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    addu $v0, $v0, $v1
    lwl $v1, 0x3($s0)
    lwr $v1, 0x0($s0)
    lwl $a0, 0x7($s0)
    lwr $a0, 0x4($s0)
    swl $v1, 0xB($v0)
    swr $v1, 0x8($v0)
    swl $a0, 0xF($v0)
    swr $a0, 0xC($v0)
    ori $v1, $zero, 0x1
    sh $v1, 0x0($v0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800D7724 DrawGunFire
# WHAT IT DOES: The task of the fire at the muzzle of a gun.
# HOW: Draws it at the end of the gun, along the part of the unit that holds it, and starts the light on the ground: the
#      muzzle's place on the screen is turned back into a place in the battle.
# Entry: nothing. Exit: nothing; the task ends after one frame.
.section .text.DrawGunFire, "ax", @progbits
.globl DrawGunFire
DrawGunFire:
    addiu $sp, $sp, -0x40
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L800D7770
     addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    beq $v0, $zero, .L800D7770
     addiu $v0, $zero, -0x1
    j .L800D7870
     sh $v0, 0x0($s1)
.L800D7770:
    lui $v1, %hi(D_800F1F00)
    addiu $v1, $v1, %lo(D_800F1F00)
    lh $v0, 0x1A($s1)
    addiu $a1, $v1, -0x1C
    subu $v0, $zero, $v0
    sw $v0, 0x0($v1)
    lw $a0, 0x1C($s1)
    jal CompMatrix
     addiu $a2, $sp, 0x10
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(gun_fire_request)
    addiu $a0, $a0, %lo(gun_fire_request)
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
    bne $v1, $zero, .L800D7870
     nop
    lui $a0, %hi(DrawGunLight)
    addiu $a0, $a0, %lo(DrawGunLight)
    jal StartDrawTask
     nop
    sll $s0, $v0, 5
    lui $a1, %hi(drawTasks)
    addiu $a1, $a1, %lo(drawTasks)
    lui $a0, %hi(D_800FAA4C)
    addiu $a0, $a0, %lo(D_800FAA4C)
    lhu $v0, 0x24($sp)
    lhu $v1, 0x0($a0)
    addu $s0, $s0, $a1
    subu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    lhu $v0, 0x28($sp)
    lui $v1, %hi(D_800FAA50)
    lhu $v1, %lo(D_800FAA50)($v1)
    addiu $a0, $a0, -0x14
    subu $v0, $v0, $v1
    sh $v0, 0xA($s0)
    lhu $v0, 0x2C($sp)
    lui $v1, %hi(D_800FAA54)
    lhu $v1, %lo(D_800FAA54)($v1)
    addiu $a1, $sp, 0x10
    subu $v0, $v0, $v1
    jal TransposeMatrix
     sh $v0, 0xC($s0)
    addiu $a0, $sp, 0x10
    addiu $a1, $s0, 0x8
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    sh $zero, 0x0($s0)
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L800D7870:
    lw $ra, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine battle 800D7888 RunMachineGun
# WHAT IT DOES: The task of a machine gun that fires.
# HOW: After its delay it fires in every second frame. Each shot starts the fire at the muzzle and, unless the count of
#      frames forbids it, a cartridge that flies to the side of the unit, with a puff of dust.
# Entry: nothing. Exit: nothing; the task ends when its frames are over.
.section .text.RunMachineGun, "ax", @progbits
.globl RunMachineGun
RunMachineGun:
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x48
    sw $s0, 0x38($sp)
    lui $s0, %hi(drawTasks)
    addiu $s0, $s0, %lo(drawTasks)
    sw $ra, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L800D7A6C
     addu $s1, $v0, $s0
    lh $v1, 0x2($s1)
    lh $a0, 0x8($s1)
    nop
    slt $v0, $v1, $a0
    bne $v0, $zero, .L800D7A5C
     subu $v1, $v1, $a0
    lhu $v0, 0xA($s1)
    nop
    andi $v0, $v0, 0xFF7F
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800D7A54
     andi $v0, $v1, 0x1
    bne $v0, $zero, .L800D7A5C
     nop
    lui $a0, %hi(DrawGunFire)
    addiu $a0, $a0, %lo(DrawGunFire)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x6($s1)
    addu $s2, $v0, $s0
    sh $v1, 0x6($s2)
    lhu $v0, 0x4($s1)
    nop
    sh $v0, 0x4($s2)
    lw $v0, 0x1C($s1)
    nop
    sw $v0, 0x1C($s2)
    lhu $v0, 0x1A($s1)
    nop
    sh $v0, 0x1A($s2)
    lhu $v0, 0xA($s1)
    nop
    andi $v0, $v0, 0x80
    bne $v0, $zero, .L800D7A5C
     nop
    lui $a0, %hi(DrawCartridgeCase)
    addiu $a0, $a0, %lo(DrawCartridgeCase)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    addu $s2, $v0, $s0
    addiu $s0, $s2, 0x8
    lw $a0, 0x1C($s1)
    jal ViewMatrixToWorldPos
     addu $a1, $s0, $zero
    jal func_80042BE0
     nop
    andi $v0, $v0, 0xF
    addiu $v1, $zero, -0x3C
    subu $v1, $v1, $v0
    jal func_80042BE0
     sh $v1, 0x30($sp)
    andi $v0, $v0, 0x1F
    addiu $v0, $v0, -0x96
    jal func_80042BE0
     sh $v0, 0x32($sp)
    andi $v0, $v0, 0xF
    addiu $v0, $v0, 0x14
    sh $v0, 0x34($sp)
    lh $v1, 0x6($s1)
    addiu $a1, $sp, 0x10
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(actor_stands)
    addiu $v0, $v0, %lo(actor_stands)
    jal RotMatrixYXZ
     addu $a0, $a0, $v0
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x30
    jal ApplyMatrixSV
     addiu $a2, $s2, 0x10
    lhu $v0, 0x6($s1)
    addu $a0, $s0, $zero
    sh $zero, 0x0($s2)
    sh $v0, 0x6($s2)
    lh $a2, 0x6($s1)
    ori $a1, $zero, 0x400
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    ori $a2, $zero, 0x800
    jal StartDustPuff
     sh $v0, 0x18($s2)
    j .L800D7A5C
     nop
.L800D7A54:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L800D7A5C:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L800D7A6C:
    lw $ra, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine battle 800D7A88 StartMachineGun
# WHAT IT DOES: Lets a unit fire a machine gun.
# HOW: Starts the task of the gun and hands it its values.
# Entry: the target, the unit, the part of the unit that holds the gun, the length of the gun, the frames to wait, the
#        frames to fire (with 0x80 added, no cartridges fly). Exit: nothing.
.section .text.StartMachineGun, "ax", @progbits
.globl StartMachineGun
StartMachineGun:
    addiu $sp, $sp, -0x30
    sw $s0, 0x10($sp)
    lw $s0, 0x40($sp)
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a1, $zero
    sw $s4, 0x20($sp)
    addu $s4, $a2, $zero
    sw $s5, 0x24($sp)
    sw $s1, 0x14($sp)
    lw $s1, 0x44($sp)
    lui $a0, %hi(RunMachineGun)
    addiu $a0, $a0, %lo(RunMachineGun)
    sw $ra, 0x28($sp)
    jal StartDrawTask
     addu $s5, $a3, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    addu $v0, $v0, $v1
    sh $s2, 0x4($v0)
    sh $s3, 0x6($v0)
    sw $s4, 0x1C($v0)
    sh $s5, 0x1A($v0)
    sh $s0, 0x8($v0)
    sh $s1, 0xA($v0)
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine battle 800D7B1C StartFirstMachineGun
# WHAT IT DOES: Lets a unit fire its first gun.
# HOW: The part that holds it and its length come from the unit's own values.
# Entry: the target, the unit, the frames to wait, the frames to fire. Exit: nothing.
.section .text.StartFirstMachineGun, "ax", @progbits
.globl StartFirstMachineGun
StartFirstMachineGun:
    addiu $sp, $sp, -0x20
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $v0, %hi(actor_part_nodes)
    addiu $v0, $v0, %lo(actor_part_nodes)
    sw $ra, 0x18($sp)
    lui $at, %hi(D_80151D11)
    addiu $at, $at, %lo(D_80151D11)
    addu $at, $at, $v1
    lbu $t0, 0x0($at)
    lui $at, %hi(D_80151CFA)
    addiu $at, $at, %lo(D_80151CFA)
    addu $at, $at, $v1
    lh $t1, 0x0($at)
    addu $v1, $v1, $v0
    sw $a2, 0x10($sp)
    sw $a3, 0x14($sp)
    sll $a2, $t0, 1
    addu $a2, $a2, $t0
    sll $a2, $a2, 2
    addu $a2, $a2, $t0
    sll $a2, $a2, 2
    addu $a2, $v1, $a2
    jal StartMachineGun
     addu $a3, $t1, $zero
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800D7BA4 StartSecondMachineGun
# WHAT IT DOES: Lets a unit fire its second gun. Nothing is known to call it.
# HOW: As the first one, with the values next to those.
# Entry: the target, the unit, the frames to wait, the frames to fire. Exit: nothing.
.section .text.StartSecondMachineGun, "ax", @progbits
.globl StartSecondMachineGun
StartSecondMachineGun:
    addiu $sp, $sp, -0x20
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $v0, %hi(actor_part_nodes)
    addiu $v0, $v0, %lo(actor_part_nodes)
    sw $ra, 0x18($sp)
    lui $at, %hi(D_80151D12)
    addiu $at, $at, %lo(D_80151D12)
    addu $at, $at, $v1
    lbu $t0, 0x0($at)
    lui $at, %hi(D_80151CFC)
    addiu $at, $at, %lo(D_80151CFC)
    addu $at, $at, $v1
    lh $t1, 0x0($at)
    addu $v1, $v1, $v0
    sw $a2, 0x10($sp)
    sw $a3, 0x14($sp)
    sll $a2, $t0, 1
    addu $a2, $a2, $t0
    sll $a2, $a2, 2
    addu $a2, $a2, $t0
    sll $a2, $a2, 2
    addu $a2, $v1, $a2
    jal StartMachineGun
     addu $a3, $t1, $zero
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800D7C2C StartBothMachineGuns
# WHAT IT DOES: Lets a unit fire both its guns. Nothing is known to call it.
# HOW: Starts one gun after the other in the same frame.
# Entry: the target, the unit, the frames to wait, the frames to fire. Exit: nothing.
.section .text.StartBothMachineGuns, "ax", @progbits
.globl StartBothMachineGuns
StartBothMachineGuns:
    addiu $sp, $sp, -0x38
    sw $s3, 0x24($sp)
    addu $s3, $a0, $zero
    sw $s2, 0x20($sp)
    addu $s2, $a1, $zero
    sw $s4, 0x28($sp)
    addu $s4, $a2, $zero
    sw $s5, 0x2C($sp)
    addu $s5, $a3, $zero
    sll $v0, $s2, 1
    addu $v0, $v0, $s2
    sw $s0, 0x18($sp)
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $s2
    sll $s0, $s0, 2
    sw $s1, 0x1C($sp)
    lui $s1, %hi(actor_part_nodes)
    addiu $s1, $s1, %lo(actor_part_nodes)
    sw $ra, 0x30($sp)
    lui $at, %hi(D_80151D11)
    addiu $at, $at, %lo(D_80151D11)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    lui $at, %hi(D_80151CFA)
    addiu $at, $at, %lo(D_80151CFA)
    addu $at, $at, $s0
    lh $a3, 0x0($at)
    addu $s1, $s0, $s1
    sw $s4, 0x10($sp)
    sw $s5, 0x14($sp)
    sll $a2, $v0, 1
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    jal StartMachineGun
     addu $a2, $s1, $a2
    addu $a0, $s3, $zero
    lui $at, %hi(D_80151D12)
    addiu $at, $at, %lo(D_80151D12)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    lui $at, %hi(D_80151CFC)
    addiu $at, $at, %lo(D_80151CFC)
    addu $at, $at, $s0
    lh $a3, 0x0($at)
    addu $a1, $s2, $zero
    sw $s4, 0x10($sp)
    sw $s5, 0x14($sp)
    sll $a2, $v0, 1
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    jal StartMachineGun
     addu $a2, $s1, $a2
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
