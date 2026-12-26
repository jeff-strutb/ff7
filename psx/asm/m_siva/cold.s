# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_siva 801B274C SetShivaSnowForces
# WHAT IT DOES: Sets the list of forces that pushes the snow from now on.
# HOW: Keeps its address.
# Entry: the list. Exit: nothing.
.section .text.SetShivaSnowForces, "ax", @progbits
.globl SetShivaSnowForces
SetShivaSnowForces:
    lui $at, %hi(shiva_snow_forces)
    sw $a0, %lo(shiva_snow_forces)($at)
    jr $ra
     nop

# @routine m_siva 801B275C DrawShivaSnowflake
# WHAT IT DOES: Draws a flake of snow as a sprite.
# HOW: It always faces the viewer.
# Entry: the place. Exit: the battle's packet pointer.
.section .text.DrawShivaSnowflake, "ax", @progbits
.globl DrawShivaSnowflake
DrawShivaSnowflake:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x1000
    sw $ra, 0x10($sp)
    jal PlaceShivaBillboard
     addu $a2, $zero, $zero
    lui $a0, %hi(shiva_flake_request)
    addiu $a0, $a0, %lo(shiva_flake_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_siva 801B27AC DrawShivaSnowDot
# WHAT IT DOES: Draws a flake of snow as a dot of two by two pixels, half clear.
# HOW: It gets brighter as its 20 frames run out.
# Entry: the place, where it was before, how many frames it has left. Exit: the battle's packet pointer.
.section .text.DrawShivaSnowDot, "ax", @progbits
.globl DrawShivaSnowDot
DrawShivaSnowDot:
    addiu $sp, $sp, -0x30
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s3, 0x24($sp)
    addu $s3, $a2, $zero
    sw $s0, 0x18($sp)
    lui $s0, %hi(shiva_view_matrix)
    addiu $s0, $s0, %lo(shiva_view_matrix)
    sw $s2, 0x20($sp)
    lui $s2, %hi(battle_packet_pointer)
    lw $s2, %lo(battle_packet_pointer)($s2)
    sw $ra, 0x28($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s1, $zero
    addiu $a2, $sp, 0x10
    addiu $a3, $sp, 0x14
    jal RotTransPers
     addiu $a1, $s2, 0x8
    addu $a0, $v0, $zero
    lw $v0, 0x14($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B2880
     ori $v0, $zero, 0x14
    subu $v0, $v0, $s3
    sll $v0, $v0, 3
    addiu $a2, $v0, 0x14
    sll $v0, $a2, 8
    or $v0, $a2, $v0
    sll $v1, $a2, 16
    or $a2, $v0, $v1
    lui $v1, 0x2
    ori $v1, $v1, 0x2
    addu $a1, $s2, $zero
    lui $v0, 0x300
    sw $v0, 0x0($s2)
    lui $v0, 0x6200
    or $v0, $a2, $v0
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    sw $v0, 0x4($s2)
    sw $v1, 0xC($s2)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s2, 0x10
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B2880:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_siva 801B28A0 MakeShivaSnowTask
# WHAT IT DOES: Makes it snow while Shiva comes and gathers the cold.
# HOW: One flake falls from above in each of 165 frames, and in the last 60 of them five dots more appear all round. The task ends when no
#      flake is left.
# Entry: the running task. Exit: nothing.
.section .text.MakeShivaSnowTask, "ax", @progbits
.globl MakeShivaSnowTask
MakeShivaSnowTask:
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
    bne $a0, $zero, .L801B2AEC
     addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0xA5
    beq $v0, $zero, .L801B29B4
     nop
    addu $s0, $zero, $zero
    lui $s1, 0x576
    ori $s1, $s1, 0x19F1
.L801B28F8:
    jal func_80042DA8
     addiu $s0, $s0, 0x1
    mult $v0, $s1
    lui $a1, %hi(shiva_flake_place_work)
    lw $a1, %lo(shiva_flake_place_work)($a1)
    addiu $v1, $zero, -0x1388
    sh $v1, 0x2($a1)
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xBB8
    jal func_80042DA8
     sh $v0, 0x0($a1)
    mult $v0, $s1
    lui $a1, %hi(shiva_flake_start_step)
    addiu $a1, $a1, %lo(shiva_flake_start_step)
    ori $a2, $zero, 0x64
    sra $v1, $v0, 31
    lui $a0, %hi(shiva_flake_place_work)
    lw $a0, %lo(shiva_flake_place_work)($a0)
    mfhi $a3
    sra $a3, $a3, 7
    subu $a3, $a3, $v1
    sll $v1, $a3, 1
    addu $v1, $v1, $a3
    sll $v1, $v1, 4
    subu $v1, $v1, $a3
    sll $v1, $v1, 3
    subu $v1, $v1, $a3
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xBB8
    jal AddShivaSnowflake
     sh $v0, 0x4($a0)
    lui $v1, %hi(DrawShivaSnowflake)
    addiu $v1, $v1, %lo(DrawShivaSnowflake)
    blez $s0, .L801B28F8
     sw $v1, 0x14($v0)
.L801B29B4:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x69
    sltiu $v0, $v0, 0x3C
    beq $v0, $zero, .L801B2ADC
     nop
    addu $s0, $zero, $zero
    lui $s1, 0x68DB
    ori $s1, $s1, 0x8BAD
.L801B29D8:
    jal func_80042DA8
     addiu $s0, $s0, 0x1
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 12
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    lui $v1, %hi(shiva_flake_place_work)
    lw $v1, %lo(shiva_flake_place_work)($v1)
    addiu $v0, $v0, -0x1388
    jal func_80042DA8
     sh $v0, 0x0($v1)
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 12
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    lui $v1, %hi(shiva_flake_place_work)
    lw $v1, %lo(shiva_flake_place_work)($v1)
    addiu $v0, $v0, -0x1B58
    jal func_80042DA8
     sh $v0, 0x2($v1)
    mult $v0, $s1
    lui $a1, %hi(shiva_flake_start_step)
    addiu $a1, $a1, %lo(shiva_flake_start_step)
    ori $a2, $zero, 0x14
    sra $v1, $v0, 31
    lui $a0, %hi(shiva_flake_place_work)
    lw $a0, %lo(shiva_flake_place_work)($a0)
    mfhi $a3
    sra $a3, $a3, 12
    subu $a3, $a3, $v1
    sll $v1, $a3, 2
    addu $v1, $v1, $a3
    sll $v1, $v1, 3
    subu $v1, $v1, $a3
    sll $v1, $v1, 4
    addu $v1, $v1, $a3
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x1388
    jal AddShivaSnowflake
     sh $v0, 0x4($a0)
    lui $v1, %hi(DrawShivaSnowDot)
    addiu $v1, $v1, %lo(DrawShivaSnowDot)
    sw $v1, 0x14($v0)
    slti $v0, $s0, 0x5
    bne $v0, $zero, .L801B29D8
     nop
.L801B2ADC:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B2AEC:
    jal DrawShivaSnow
     nop
    bne $v0, $zero, .L801B2B00
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B2B00:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_siva 801B2B1C DrawShivaSpotlightTask
# WHAT IT DOES: Draws the light behind Shiva.
# HOW: It comes in 30 frames, stays for 50 and goes in 20. It is drawn before all else.
# Entry: the running task: the place. Exit: nothing.
.section .text.DrawShivaSpotlightTask, "ax", @progbits
.globl DrawShivaSpotlightTask
DrawShivaSpotlightTask:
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
    slti $v0, $v1, 0x1E
    beq $v0, $zero, .L801B2B8C
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v1, $v0, $v1
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
    lui $at, %hi(D_801F02BA)
    sh $v0, %lo(D_801F02BA)($at)
    j .L801B2BF0
     addiu $a0, $s0, 0x4
.L801B2B8C:
    addiu $v1, $v1, -0x1E
    slti $v0, $v1, 0x32
    beq $v0, $zero, .L801B2BAC
     addiu $v1, $v1, -0x32
    lui $at, %hi(D_801F02BA)
    sh $zero, %lo(D_801F02BA)($at)
    j .L801B2BF0
     addiu $a0, $s0, 0x4
.L801B2BAC:
    slti $v0, $v1, 0x14
    beq $v0, $zero, .L801B2BE4
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v1, $v0, $v1
    lui $at, %hi(D_801F02BA)
    sh $v1, %lo(D_801F02BA)($at)
    j .L801B2BF0
     addiu $a0, $s0, 0x4
.L801B2BE4:
    addiu $v0, $zero, -0x1
    j .L801B2C58
     sh $v0, 0x0($s0)
.L801B2BF0:
    ori $a1, $zero, 0x3000
    jal PlaceShivaBillboard
     ori $a2, $zero, 0x1F4
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(shiva_spotlight_request)
    addiu $a0, $a0, %lo(shiva_spotlight_request)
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
    bne $v1, $zero, .L801B2C58
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B2C58:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_siva 801B2C6C DrawShivaColdBallTask
# WHAT IT DOES: Draws the ball of cold in Shiva's hand.
# HOW: It grows slowly for 50 frames, then bursts softly to many times its size in 15 frames while it fades.
# Entry: the running task. Exit: nothing.
.section .text.DrawShivaColdBallTask, "ax", @progbits
.globl DrawShivaColdBallTask
DrawShivaColdBallTask:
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
    slti $v0, $v1, 0x32
    beq $v0, $zero, .L801B2CE8
     lui $v0, 0x51EB
    ori $v0, $v0, 0x851F
    sll $v1, $v1, 12
    mult $v1, $v0
    lui $at, %hi(D_801F02CA)
    sh $zero, %lo(D_801F02CA)($at)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 4
    subu $a0, $v0, $v1
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 7
    sra $v0, $v0, 12
    j .L801B2D58
     addiu $v0, $v0, 0x80
.L801B2CE8:
    addiu $v1, $v1, -0x32
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L801B2D4C
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $a0, $v0, $v1
    lui $at, %hi(D_801F02CA)
    sh $a0, %lo(D_801F02CA)($at)
    jal EaseShivaProgress
     ori $a1, $zero, 0x3C0
    addu $a0, $v0, $zero
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 10
    sra $v0, $v0, 12
    j .L801B2D58
     addiu $v0, $v0, 0xC00
.L801B2D4C:
    addiu $v0, $zero, -0x1
    j .L801B2DCC
     sh $v0, 0x0($s0)
.L801B2D58:
    lui $a0, %hi(shiva_hand_place)
    addiu $a0, $a0, %lo(shiva_hand_place)
    sll $a1, $v0, 16
    sra $a1, $a1, 16
    jal PlaceShivaBillboard
     addiu $a2, $zero, -0x1F4
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(shiva_cold_ball_request)
    addiu $a0, $a0, %lo(shiva_cold_ball_request)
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
    bne $v1, $zero, .L801B2DCC
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B2DCC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_siva 801B2DE0 DrawShivaColdShellTask
# WHAT IT DOES: Draws a shell of cold that closes in on Shiva's hand.
# HOW: It shrinks to nothing in 10 frames and comes out of the dark in the first 8.
# Entry: the running task: in step the shell's turn. Exit: nothing.
.section .text.DrawShivaColdShellTask, "ax", @progbits
.globl DrawShivaColdShellTask
DrawShivaColdShellTask:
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
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B2E40
     sll $v0, $v1, 12
    bgez $v0, .L801B2E28
     sra $v1, $v0, 3
    addiu $v0, $v0, 0x7
    sra $v1, $v0, 3
.L801B2E28:
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
    lui $at, %hi(D_801F02DA)
    sh $v0, %lo(D_801F02DA)($at)
    j .L801B2E68
     nop
.L801B2E40:
    addiu $v1, $v1, -0x8
    slti $v0, $v1, 0x2
    beq $v0, $zero, .L801B2E60
     addiu $v0, $zero, -0x1
    lui $at, %hi(D_801F02DA)
    sh $zero, %lo(D_801F02DA)($at)
    j .L801B2E68
     nop
.L801B2E60:
    j .L801B2F98
     sh $v0, 0x0($s0)
.L801B2E68:
    lui $a1, %hi(shiva_cold_shell_work)
    lw $a1, %lo(shiva_cold_shell_work)($a1)
    addiu $a0, $s0, 0xC
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x10
    lui $a1, %hi(shiva_cold_shell_work)
    lw $a1, %lo(shiva_cold_shell_work)($a1)
    lui $v0, %hi(shiva_hand_place)
    lh $v0, %lo(shiva_hand_place)($v0)
    nop
    sw $v0, 0x24($a1)
    lui $v0, %hi(D_801F139A)
    lh $v0, %lo(D_801F139A)($v0)
    nop
    sw $v0, 0x28($a1)
    lui $v0, %hi(D_801F139C)
    lh $v0, %lo(D_801F139C)($v0)
    lui $a0, 0x6666
    sw $v0, 0x2C($a1)
    lh $v1, 0x2($s0)
    ori $a0, $a0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $a0
    addiu $a0, $a1, 0x10
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v1, $v0, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x3000
    sw $v0, 0x8($a1)
    sw $v0, 0x4($a1)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
    lui $a1, %hi(shiva_cold_shell_work)
    lw $a1, %lo(shiva_cold_shell_work)($a1)
    lui $a0, %hi(shiva_view_matrix)
    addiu $a0, $a0, %lo(shiva_view_matrix)
    addiu $a1, $a1, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(shiva_cold_shell_work)
    lw $a0, %lo(shiva_cold_shell_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(shiva_cold_shell_work)
    lw $a0, %lo(shiva_cold_shell_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(shiva_cold_shell_request)
    addiu $a0, $a0, %lo(shiva_cold_shell_request)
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
    bne $v1, $zero, .L801B2F98
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B2F98:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_siva 801B2FAC GatherShivaColdTask
# WHAT IT DOES: Gathers the cold in Shiva's hand.
# HOW: Starts the ball, and in every fourth of 40 frames a shell with a turn of its own.
# Entry: the running task. Exit: nothing.
.section .text.GatherShivaColdTask, "ax", @progbits
.globl GatherShivaColdTask
GatherShivaColdTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B30C0
     addu $s1, $v0, $s2
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B3020
     nop
    lui $a0, %hi(DrawShivaColdBallTask)
    addiu $a0, $a0, %lo(DrawShivaColdBallTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s2
    addiu $v0, $zero, -0xBB8
    sh $v0, 0x6($s0)
    ori $v0, $zero, 0x3E8
    sh $zero, 0x4($s0)
    sh $v0, 0x8($s0)
.L801B3020:
    lhu $v0, 0x2($s1)
    nop
    andi $v0, $v0, 0x3
    bne $v0, $zero, .L801B3098
     nop
    lui $a0, %hi(DrawShivaColdShellTask)
    addiu $a0, $a0, %lo(DrawShivaColdShellTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(shiva_hand_place)
    lhu $v1, %lo(shiva_hand_place)($v1)
    addu $s0, $v0, $s2
    sh $v1, 0x4($s0)
    lui $v0, %hi(D_801F139A)
    lhu $v0, %lo(D_801F139A)($v0)
    nop
    sh $v0, 0x6($s0)
    lui $v0, %hi(D_801F139C)
    lhu $v0, %lo(D_801F139C)($v0)
    jal func_80042DA8
     sh $v0, 0x8($s0)
    andi $v0, $v0, 0xFFF
    jal func_80042DA8
     sh $v0, 0xC($s0)
    andi $v0, $v0, 0xFFF
    jal func_80042DA8
     sh $v0, 0xE($s0)
    andi $v0, $v0, 0xFFF
    sh $v0, 0x10($s0)
.L801B3098:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x28
    bne $v0, $zero, .L801B30C0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B30C0:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
