# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_catastro 801B1D7C DrawCatastropheMuzzleFlash
# WHAT IT DOES: Draws the flash before the gun as the beam begins.
# HOW: It grows for three frames, then fades for five. It is drawn behind all else.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawCatastropheMuzzleFlash, "ax", @progbits
.globl DrawCatastropheMuzzleFlash
DrawCatastropheMuzzleFlash:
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
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L801B1DD8
     lui $v0, 0x5555
    ori $v0, $v0, 0x5556
    sll $v1, $v1, 13
    mult $v1, $v0
    lui $at, %hi(D_801C85DE)
    sh $zero, %lo(D_801C85DE)($at)
    sra $v1, $v1, 31
    mfhi $v0
    j .L801B1E20
     subu $a1, $v0, $v1
.L801B1DD8:
    addiu $v1, $v1, -0x3
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B1E14
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    lui $at, %hi(D_801C85DE)
    sh $v0, %lo(D_801C85DE)($at)
    j .L801B1E20
     ori $a1, $zero, 0x2000
.L801B1E14:
    addiu $v0, $zero, -0x1
    j .L801B1E80
     sh $v0, 0x0($s0)
.L801B1E20:
    addiu $a0, $s0, 0x4
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $a0, %hi(muzzle_flash_request)
    addiu $a0, $a0, %lo(muzzle_flash_request)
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
    bne $v1, $zero, .L801B1E80
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B1E80:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_catastro 801B2BA4 DrawCatastropheExplosion
# WHAT IT DOES: Draws one explosion at the end of the beam.
# HOW: Shows one picture of its sprite in each frame, and ends with the last one.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawCatastropheExplosion, "ax", @progbits
.globl DrawCatastropheExplosion
DrawCatastropheExplosion:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x5000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801C865C)
    addiu $v1, $v1, %lo(D_801C865C)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B2C50
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801C6A1C)
    lbu $v1, %lo(D_801C6A1C)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B2C50
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B2C50:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_catastro 801B2C64 DrawCatastropheFlame
# WHAT IT DOES: Draws one flame that rises from the ground.
# HOW: Shows one picture of its sprite in each frame, and ends with the last one. A flame behind the camera is not drawn. For the others
#      the way of mixing colours is set at the flame's depth.
# Entry: nothing; the running task holds place, step and size. Exit: the packet pointer moves on.
.section .text.DrawCatastropheFlame, "ax", @progbits
.globl DrawCatastropheFlame
DrawCatastropheFlame:
    addiu $sp, $sp, -0x20
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x14($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lhu $v1, 0x2($s0)
    lui $s1, %hi(D_801C8668)
    addiu $s1, $s1, %lo(D_801C8668)
    sh $v1, 0x0($s1)
    lw $a0, 0x1C($v0)
    nop
    blez $a0, .L801B2D00
     sra $a0, $a0, 4
    ori $a1, $zero, 0x20
    sll $a0, $a0, 2
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal ChangeTexturePage
     addu $a0, $a0, $v0
    addiu $a0, $s1, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B2D00:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2D5C
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801C68F4)
    lbu $v1, %lo(D_801C68F4)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B2D48
     addiu $v0, $zero, -0x1
    j .L801B2D5C
     sh $v0, 0x0($s0)
.L801B2D48:
    lhu $v0, 0x6($s0)
    lhu $v1, 0xE($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x6($s0)
.L801B2D5C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_catastro 801B3CF0 DrawCatastropheSmoke
# WHAT IT DOES: Draws and moves one puff of the smoke that trails the gun.
# HOW: Shows one picture of its sprite in each frame. Its step gets smaller in every frame, and a little of it always goes up. It ends
#      after as many frames as the flame's sprite has, not its own.
# Entry: nothing; the running task holds place, step and size. Exit: the program's own packet pointer moves on.
.section .text.DrawCatastropheSmoke, "ax", @progbits
.globl DrawCatastropheSmoke
DrawCatastropheSmoke:
    addiu $sp, $sp, -0x18
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x14($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801C86FC)
    addiu $v1, $v1, %lo(D_801C86FC)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(catastrophe_packet)
    lw $a3, %lo(catastrophe_packet)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(catastrophe_packet)
    sw $v0, %lo(catastrophe_packet)($at)
    bne $v1, $zero, .L801B3E10
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801C68F4)
    lbu $v1, %lo(D_801C68F4)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B3DA0
     addiu $v0, $zero, -0x1
    j .L801B3E10
     sh $v0, 0x0($s0)
.L801B3DA0:
    lhu $v0, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s0)
    lhu $v0, 0x8($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0x10($s0)
    lh $a0, 0xC($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    lh $v1, 0xE($s0)
    sra $v0, $v0, 3
    sh $v0, 0xC($s0)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    lh $v1, 0x10($s0)
    addiu $v0, $v0, -0xA
    sh $v0, 0xE($s0)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sh $v0, 0x10($s0)
.L801B3E10:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_catastro 801B3E24 StartCatastropheSmoke
# WHAT IT DOES: Starts the smoke that trails the gun while Barret jumps.
# HOW: Four puffs in each of 35 frames. From the second frame on they are spread between the gun and the last puff of the frame before.
#      Each gets a random speed along the ground, a random direction and a random size.
# Entry: nothing; the running task holds the frame. Exit: the last puff's place is kept.
.section .text.StartCatastropheSmoke, "ax", @progbits
.globl StartCatastropheSmoke
StartCatastropheSmoke:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B409C
     addu $s4, $v0, $v1
    addu $s3, $zero, $zero
    lui $s6, %hi(catastrophe_muzzle)
    addiu $s6, $s6, %lo(catastrophe_muzzle)
    lui $s5, %hi(smoke_last_place)
    addiu $s5, $s5, %lo(smoke_last_place)
.L801B3E80:
    lui $a0, %hi(DrawCatastropheSmoke)
    addiu $a0, $a0, %lo(DrawCatastropheSmoke)
    jal StartEffectTask
     nop
    lui $a2, %hi(smoke_work_place)
    lw $a2, %lo(smoke_work_place)($a2)
    lhu $v1, 0x0($s6)
    nop
    sh $v1, 0x0($a2)
    lhu $v1, 0x2($s6)
    nop
    sh $v1, 0x2($a2)
    lhu $v1, 0x4($s6)
    sll $v0, $v0, 5
    sh $v1, 0x4($a2)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lh $a0, 0x2($s4)
    nop
    beq $a0, $zero, .L801B3F68
     addu $s2, $v0, $v1
    sll $a1, $s3, 12
    bgez $a1, .L801B3EE4
     ori $a0, $zero, 0x1000
    addiu $a1, $a1, 0x3
.L801B3EE4:
    lh $v0, 0x0($s5)
    sra $a1, $a1, 2
    mult $v0, $a1
    mflo $v1
    lh $v0, 0x0($a2)
    subu $a0, $a0, $a1
    mult $v0, $a0
    mflo $v0
    addu $v1, $v1, $v0
    sra $v1, $v1, 12
    sh $v1, 0x0($a2)
    lh $v0, 0x2($s5)
    nop
    mult $v0, $a1
    mflo $v1
    lh $v0, 0x2($a2)
    nop
    mult $v0, $a0
    mflo $v0
    addu $v1, $v1, $v0
    sra $v1, $v1, 12
    sh $v1, 0x2($a2)
    lh $v0, 0x4($s5)
    nop
    mult $v0, $a1
    mflo $v1
    lh $v0, 0x4($a2)
    nop
    mult $v0, $a0
    mflo $v0
    addu $v1, $v1, $v0
    sra $v1, $v1, 12
    sh $v1, 0x4($a2)
.L801B3F68:
    lui $v1, %hi(smoke_work_place)
    lw $v1, %lo(smoke_work_place)($v1)
    nop
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x4($s2)
    lhu $v0, 0x2($v1)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x4($v1)
    jal func_80042BE0
     sh $v0, 0x8($s2)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    addu $s0, $v0, $zero
    mult $s0, $v1
    sra $v0, $s0, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $s0, $s0, $v0
    jal func_80042BE0
     addiu $s0, $s0, 0x32
    andi $s1, $v0, 0xFFF
    jal rsin
     addu $a0, $s1, $zero
    mult $s0, $v0
    addu $a0, $s1, $zero
    sh $zero, 0xE($s2)
    mflo $v0
    sra $v0, $v0, 12
    jal rcos
     sh $v0, 0xC($s2)
    mult $s0, $v0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042BE0
     sh $v0, 0x10($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B4024
     addiu $s3, $s3, 0x1
    addiu $v0, $v1, 0x7FF
.L801B4024:
    sra $v0, $v0, 11
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x800
    sh $v0, 0x14($s2)
    slti $v0, $s3, 0x4
    bne $v0, $zero, .L801B3E80
     nop
    lhu $v0, 0x4($s2)
    nop
    lui $at, %hi(smoke_last_place)
    sh $v0, %lo(smoke_last_place)($at)
    lhu $v0, 0x6($s2)
    nop
    lui $at, %hi(D_801C8702)
    sh $v0, %lo(D_801C8702)($at)
    lhu $v0, 0x8($s2)
    nop
    lui $at, %hi(D_801C8704)
    sh $v0, %lo(D_801C8704)($at)
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x23
    bne $v0, $zero, .L801B409C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B409C:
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

# @routine m_catastro 801B40C8 StartCatastropheDust
# WHAT IT DOES: Starts the dust as Barret leaves the ground and as he comes back.
# HOW: Two puffs in each of four frames, at random places round him and of random size.
# Entry: nothing; the running task holds the frame. Exit: nothing.
.section .text.StartCatastropheDust, "ax", @progbits
.globl StartCatastropheDust
StartCatastropheDust:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B428C
     addu $s2, $v0, $v1
    addu $s0, $zero, $zero
    lui $s1, 0x1062
    ori $s1, $s1, 0x4DD3
.L801B410C:
    jal func_80042BE0
     nop
    lui $a0, %hi(catastrophe_actor)
    lw $a0, %lo(catastrophe_actor)($a0)
    mult $v0, $s1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $a1, $v1, 5
    subu $a1, $a1, $v1
    sll $a1, $a1, 3
    subu $a1, $a1, $a0
    sll $a1, $a1, 2
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $a1
    lhu $a2, 0x0($at)
    sra $v1, $v0, 31
    addiu $a2, $a2, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    lui $v1, %hi(dust_work_place)
    lw $v1, %lo(dust_work_place)($v1)
    addu $a2, $a2, $v0
    sh $a2, 0x0($v1)
    lui $at, %hi(D_80151E4A)
    addiu $at, $at, %lo(D_80151E4A)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x64
    jal func_80042BE0
     sh $v0, 0x2($v1)
    lui $a1, %hi(catastrophe_actor)
    lw $a1, %lo(catastrophe_actor)($a1)
    mult $v0, $s1
    sll $a0, $a1, 1
    addu $a0, $a0, $a1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $v1
    lhu $a1, 0x0($at)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    lui $v1, %hi(dust_work_place)
    lw $v1, %lo(dust_work_place)($v1)
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($v1)
    bgez $v0, .L801B422C
     addu $a1, $v0, $zero
    addiu $a1, $v0, 0x7FF
.L801B422C:
    addiu $s0, $s0, 0x1
    sra $a1, $a1, 11
    sll $a1, $a1, 11
    subu $a1, $v0, $a1
    addiu $a1, $a1, 0x1000
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    lui $a0, %hi(dust_work_place)
    lw $a0, %lo(dust_work_place)($a0)
    jal StartDustPuff
     addu $a2, $a1, $zero
    slti $v0, $s0, 0x2
    bne $v0, $zero, .L801B410C
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L801B428C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B428C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
