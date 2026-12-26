# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_choco0 801B11BC RunChocoboMogRunSmoke
# WHAT IT DOES: Draws and moves one puff of the smoke behind the running chocobo.
# HOW: Shows one picture in each of sixteen frames. The puff's step to the side loses an eighth in every frame.
# Entry: nothing; the running task holds place, step and size. Exit: the packet pointer moves on.
.section .text.RunChocoboMogRunSmoke, "ax", @progbits
.globl RunChocoboMogRunSmoke
RunChocoboMogRunSmoke:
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
    jal SetChocoboMogSpriteMatrix
     addiu $a0, $s0, 0x4
    lui $a0, %hi(chocobo_run_smoke_request)
    addiu $a0, $a0, %lo(chocobo_run_smoke_request)
    ori $a2, $zero, 0xC
    lh $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(chocobo_smoke_pictures)
    addu $at, $at, $v0
    lw $v0, %lo(chocobo_smoke_pictures)($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, 0x0($a0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B12C8
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B1270
     addiu $v0, $zero, -0x1
    j .L801B12C8
     sh $v0, 0x0($s0)
.L801B1270:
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
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    lh $v1, 0x10($s0)
    sra $v0, $v0, 3
    sh $v0, 0xC($s0)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sra $v0, $v0, 3
    sh $v0, 0x10($s0)
.L801B12C8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_choco0 801B12DC StartChocoboMogRunSmoke
# WHAT IT DOES: Starts the smoke behind the running chocobo.
# HOW: Three puffs in each of sixty frames, at the chocobo's place, with a random speed, a random direction that has no part to the
#      targets, and a random size.
# Entry: nothing; the running task holds the frame. Exit: nothing.
.section .text.StartChocoboMogRunSmoke, "ax", @progbits
.globl StartChocoboMogRunSmoke
StartChocoboMogRunSmoke:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B1480
     addu $s5, $v0, $v1
    addu $s3, $zero, $zero
    lui $s4, %hi(chocobo_mog_place)
    addiu $s4, $s4, %lo(chocobo_mog_place)
.L801B132C:
    lui $a0, %hi(RunChocoboMogRunSmoke)
    addiu $a0, $a0, %lo(RunChocoboMogRunSmoke)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x0($s4)
    addu $s2, $v0, $v1
    sh $a0, 0x4($s2)
    lhu $v0, 0x2($s4)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x4($s4)
    jal func_80042DA8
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
    jal func_80042DA8
     addiu $s0, $s0, 0x64
    andi $s1, $v0, 0x7FF
    jal rcos
     addu $a0, $s1, $zero
    mult $v0, $s0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0xC($s2)
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    addu $a0, $s1, $zero
    sra $a1, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 4
    subu $v1, $v1, $a1
    sll $a1, $v1, 4
    subu $a1, $a1, $v1
    sll $a1, $a1, 1
    subu $v0, $v0, $a1
    addiu $v0, $v0, 0x14
    subu $v0, $zero, $v0
    jal rsin
     sh $v0, 0xE($s2)
    subu $v0, $zero, $v0
    mult $v0, $s0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x10($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1438
     addiu $s3, $s3, 0x1
    addiu $v0, $v1, 0x7FF
.L801B1438:
    sra $v0, $v0, 11
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x1000
    sh $v0, 0x14($s2)
    slti $v0, $s3, 0x3
    bne $v0, $zero, .L801B132C
     nop
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3C
    bne $v0, $zero, .L801B1480
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B1480:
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

# @routine m_choco0 801B14A8 RunChocoboMogCrashPicture
# WHAT IT DOES: Shows the picture that beats on the screen while the chocobo crashes.
# HOW: Over seven frames the picture grows from its size to twice as large and shrinks back. It is drawn behind all
#      else, for twenty frames.
# Entry: nothing; the running task holds the frame. Exit: the packet pointer moves on.
.section .text.RunChocoboMogCrashPicture, "ax", @progbits
.globl RunChocoboMogCrashPicture
RunChocoboMogCrashPicture:
    addiu $sp, $sp, -0x20
    lui $a1, 0x9249
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v1, 0x2($s1)
    ori $a1, $a1, 0x2493
    sll $v1, $v1, 16
    sra $a0, $v1, 16
    mult $a0, $a1
    sra $v1, $v1, 31
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    subu $a0, $a0, $v1
    sll $a0, $a0, 16
    sra $v1, $a0, 16
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L801B153C
     lui $v0, 0x5555
    ori $v0, $v0, 0x5556
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    j .L801B155C
     addiu $v0, $v0, 0x1000
.L801B153C:
    addiu $v1, $v1, -0x3
    sll $v0, $v1, 12
    subu $v0, $zero, $v0
    bgez $v0, .L801B1554
     nop
    addiu $v0, $v0, 0x3
.L801B1554:
    sra $v0, $v0, 2
    addiu $v0, $v0, 0x2000
.L801B155C:
    lui $at, %hi(D_801E58DC)
    sh $v0, %lo(D_801E58DC)($at)
    lui $at, %hi(chocobo_crash_picture_matrix)
    sh $v0, %lo(chocobo_crash_picture_matrix)($at)
    jal ReadGeomScreen
     nop
    lui $v1, %hi(D_801E58F0)
    addiu $v1, $v1, %lo(D_801E58F0)
    addiu $s0, $v1, -0x1C
    addu $a0, $s0, $zero
    sll $v0, $v0, 3
    jal SetRotMatrix
     sw $v0, 0x0($v1)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(chocobo_crash_picture_request)
    addiu $a0, $a0, %lo(chocobo_crash_picture_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x4084
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B15FC
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x14
    bne $v0, $zero, .L801B15FC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B15FC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_choco0 801B18BC RunChocoboMogCrashSmoke
# WHAT IT DOES: Draws and moves one puff of the smoke of the crash.
# HOW: Shows one picture in each of sixteen frames. The puff only rises.
# Entry: nothing; the running task holds place, step and size. Exit: the packet pointer moves on.
.section .text.RunChocoboMogCrashSmoke, "ax", @progbits
.globl RunChocoboMogCrashSmoke
RunChocoboMogCrashSmoke:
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
    jal SetChocoboMogSpriteMatrix
     addiu $a0, $s0, 0x4
    lui $a0, %hi(chocobo_crash_smoke_request)
    addiu $a0, $a0, %lo(chocobo_crash_smoke_request)
    ori $a2, $zero, 0xC
    lh $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(chocobo_smoke_pictures)
    addu $at, $at, $v0
    lw $v0, %lo(chocobo_smoke_pictures)($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, 0x0($a0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B1984
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B1970
     addiu $v0, $zero, -0x1
    j .L801B1984
     sh $v0, 0x0($s0)
.L801B1970:
    lhu $v0, 0x6($s0)
    lhu $v1, 0xE($s0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s0)
.L801B1984:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_choco0 801B1998 StartChocoboMogCrashSmoke
# WHAT IT DOES: Starts the smoke of the crash.
# HOW: Three puffs in each of fifty frames, at random places on the ground before the middle of the targets' side, with a random speed
#      up and a random size.
# Entry: nothing; the running task holds the frame. Exit: nothing.
.section .text.StartChocoboMogCrashSmoke, "ax", @progbits
.globl StartChocoboMogCrashSmoke
StartChocoboMogCrashSmoke:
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
    bne $a0, $zero, .L801B1B24
     addu $s2, $v0, $v1
    addu $s1, $zero, $zero
.L801B19D4:
    lui $a0, %hi(RunChocoboMogCrashSmoke)
    addiu $a0, $a0, %lo(RunChocoboMogCrashSmoke)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $v0, $v1
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    sra $v1, $v0, 31
    sh $zero, 0x6($s0)
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x7D0
    jal func_80042DA8
     sh $v0, 0x4($s0)
    lui $v1, 0x576
    ori $v1, $v1, 0x19F1
    mult $v0, $v1
    sra $v1, $v0, 31
    sh $zero, 0xC($s0)
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xBB8
    jal func_80042DA8
     sh $v0, 0x8($s0)
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    sra $a0, $v0, 31
    sh $zero, 0x10($s0)
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 1
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x14
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0xE($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1ADC
     addiu $s1, $s1, 0x1
    addiu $v0, $v1, 0x1FFF
.L801B1ADC:
    sra $v0, $v0, 13
    sll $v0, $v0, 13
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x1000
    sh $v0, 0x14($s0)
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801B19D4
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x32
    bne $v0, $zero, .L801B1B24
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1B24:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
