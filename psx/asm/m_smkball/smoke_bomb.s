# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_smkball 801B0020 DrawSmokePuff
# WHAT IT DOES: Draws one puff of smoke.
# HOW: The place is one on the screen, not in the battle. It is taken four times as large and put four times as far away as the screen is, so that
#      the puff comes out at that very place. It is drawn before all else, thus behind the battle. While the battle is paused it stands still.
# Entry: nothing; the running task is the puff. Exit: the packet pointer moves on.
.section .text.DrawSmokePuff, "ax", @progbits
.globl DrawSmokePuff
DrawSmokePuff:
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
    lh $v0, 0x4($s1)
    lui $s0, %hi(D_801B6720)
    addiu $s0, $s0, %lo(D_801B6720)
    sll $v0, $v0, 2
    sw $v0, 0x0($s0)
    lh $v0, 0x6($s1)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(D_801B6724)
    sw $v0, %lo(D_801B6724)($at)
    jal ReadGeomScreen
     addiu $s0, $s0, -0x14
    sll $v0, $v0, 2
    lui $at, %hi(D_801B6728)
    sw $v0, %lo(D_801B6728)($at)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(D_801B6734)
    addiu $v0, $v0, %lo(D_801B6734)
    addiu $a0, $v0, -0x8
    addu $a2, $zero, $zero
    lhu $v1, 0x2($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(smoke_packet_pointer)
    lw $a3, %lo(smoke_packet_pointer)($a3)
    addiu $a1, $a1, 0x4084
    jal DrawEffectSpriteFrame
     sh $v1, 0x0($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(smoke_packet_pointer)
    sw $v0, %lo(smoke_packet_pointer)($at)
    bne $v1, $zero, .L801B010C
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801B6354)
    lbu $v1, %lo(D_801B6354)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B010C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B010C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_smkball 801B0124 RunSmokeBomb
# WHAT IT DOES: Makes the puffs of the smoke bomb.
# HOW: Seven in each of 30 frames, all over the width of the screen and from 120 above its middle to 45 below it.
# Entry: nothing; the running task counts the frames. Exit: new puff tasks.
.section .text.RunSmokeBomb, "ax", @progbits
.globl RunSmokeBomb
RunSmokeBomb:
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
    bne $a0, $zero, .L801B0234
     addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x1E
    beq $v0, $zero, .L801B021C
     addu $s1, $zero, $zero
.L801B0170:
    lui $a0, %hi(DrawSmokePuff)
    addiu $a0, $a0, %lo(DrawSmokePuff)
    jal StartEffectTask
     addiu $s1, $s1, 0x1
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $s0, $v0
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xA0
    jal func_80042DA8
     sh $v0, 0x4($s0)
    lui $v1, 0x3159
    ori $v1, $v1, 0x721F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a1, $v1, 5
    addu $v1, $v1, $a1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x78
    sh $v0, 0x6($s0)
    slti $v0, $s1, 0x7
    beq $v0, $zero, .L801B0224
     nop
    j .L801B0170
     nop
.L801B021C:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0224:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0234:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_smkball 801B02B0 StartSmokeBombTask
# WHAT IT DOES: Starts the smoke bomb.
# HOW: Loads the textures, starts the task of the packet buffers and the one that makes the puffs, and plays the sound in the middle.
# Entry: nothing. Exit: the tasks run.
.section .text.StartSmokeBombTask, "ax", @progbits
.globl StartSmokeBombTask
StartSmokeBombTask:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a0, %hi(smoke_bomb_textures)
    addiu $a0, $a0, %lo(smoke_bomb_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(SmokeBombPacketBufferTask)
    addiu $a0, $a0, %lo(SmokeBombPacketBufferTask)
    jal StartEffectTask
     nop
    lui $a0, %hi(RunSmokeBomb)
    addiu $a0, $a0, %lo(RunSmokeBomb)
    jal StartEffectTask
     nop
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x40
    jal PlayEffectSound
     ori $a2, $zero, 0x261
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
