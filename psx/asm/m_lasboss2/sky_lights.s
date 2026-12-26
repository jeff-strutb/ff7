# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_lasboss2 801B013C DrawSuperNovaBackdrop
# WHAT IT DOES: A task that draws one of the two pictures in the background.
# HOW: Its light comes up over 16 frames and stays until frame 190.
# Entry: nothing; the running task has the place, which picture, and the light. Exit: nothing.
.section .text.DrawSuperNovaBackdrop, "ax", @progbits
.globl DrawSuperNovaBackdrop
DrawSuperNovaBackdrop:
    addiu $sp, $sp, -0x18
    lui $a1, %hi(super_nova_backdrop_turn)
    addiu $a1, $a1, %lo(super_nova_backdrop_turn)
    ori $a2, $zero, 0x1000
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal SetSuperNovaPictureMatrix
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801CD5D0)
    addiu $v1, $v1, %lo(D_801CD5D0)
    addiu $a0, $v1, -0x4
    lbu $v0, 0x1A($s0)
    ori $a2, $zero, 0xC
    sll $v0, $v0, 3
    lui $at, %hi(D_801CD5D2)
    sb $v0, %lo(D_801CD5D2)($at)
    lui $at, %hi(D_801CD5D1)
    sb $v0, %lo(D_801CD5D1)($at)
    sb $v0, 0x0($v1)
    lh $v0, 0x14($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(super_nova_next_packet)
    lw $a3, %lo(super_nova_next_packet)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(super_nova_backdrop_animations)
    addiu $at, $at, %lo(super_nova_backdrop_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x4($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(super_nova_next_packet)
    sw $v0, %lo(super_nova_next_packet)($at)
    bne $v1, $zero, .L801B0234
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L801B0210
     ori $v1, $zero, 0xBE
    lhu $v0, 0x1A($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x1A($s0)
.L801B0210:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0234
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0234:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_lasboss2 801B0248 DrawSuperNovaFirstShell
# WHAT IT DOES: A task that draws a shell that grows quickly and fades out.
# HOW: 15 frames; it goes to black.
# Entry: nothing; the running task has the place. Exit: nothing.
.section .text.DrawSuperNovaFirstShell, "ax", @progbits
.globl DrawSuperNovaFirstShell
DrawSuperNovaFirstShell:
    addiu $sp, $sp, -0x18
    lui $a1, %hi(super_nova_first_shell_turn)
    addiu $a1, $a1, %lo(super_nova_first_shell_turn)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    addiu $a0, $s0, 0x4
    sll $a2, $v0, 5
    subu $a2, $a2, $v0
    sll $a2, $a2, 2
    addu $a2, $a2, $v0
    sll $a2, $a2, 19
    jal SetSuperNovaPictureMatrix
     sra $a2, $a2, 16
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $t0, %hi(D_801CD5FA)
    addiu $t0, $t0, %lo(D_801CD5FA)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v1, 0x2($s0)
    lui $a3, %hi(super_nova_next_packet)
    lw $a3, %lo(super_nova_next_packet)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    jal DrawEffectModel
     sh $v0, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(super_nova_next_packet)
    sw $v0, %lo(super_nova_next_packet)($at)
    bne $v1, $zero, .L801B0324
     ori $v1, $zero, 0xF
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0324
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0324:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_lasboss2 801B0338 DrawSuperNovaPulseShell
# WHAT IT DOES: A task that draws a shell that grows and shrinks once.
# HOW: Half a sine over 60 frames, a quarter of the model's size at most.
# Entry: nothing; the running task has the place. Exit: nothing.
.section .text.DrawSuperNovaPulseShell, "ax", @progbits
.globl DrawSuperNovaPulseShell
DrawSuperNovaPulseShell:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    sll $a0, $v0, 4
    addu $a0, $a0, $v0
    jal rsin
     sll $a0, $a0, 1
    addiu $a0, $s0, 0x4
    lui $a1, %hi(super_nova_pulse_shell_turn)
    addiu $a1, $a1, %lo(super_nova_pulse_shell_turn)
    sll $v0, $v0, 14
    jal SetSuperNovaPictureMatrix
     sra $a2, $v0, 16
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(super_nova_pulse_shell_request)
    addiu $a0, $a0, %lo(super_nova_pulse_shell_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(super_nova_next_packet)
    lw $a3, %lo(super_nova_next_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(super_nova_next_packet)
    sw $v0, %lo(super_nova_next_packet)($at)
    bne $v1, $zero, .L801B03FC
     ori $v1, $zero, 0x3C
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B03FC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B03FC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_lasboss2 801B0410 DrawSuperNovaShrinkingLight
# WHAT IT DOES: A task that draws a light that shrinks away.
# HOW: 15 frames, from half its size.
# Entry: nothing; the running task has the place and which of two pictures. Exit: nothing.
.section .text.DrawSuperNovaShrinkingLight, "ax", @progbits
.globl DrawSuperNovaShrinkingLight
DrawSuperNovaShrinkingLight:
    addiu $sp, $sp, -0x18
    lui $a1, %hi(super_nova_shrinking_light_turn)
    addiu $a1, $a1, %lo(super_nova_shrinking_light_turn)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    ori $a2, $zero, 0x800
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    addiu $a0, $s0, 0x4
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $a2, $a2, $v0
    sll $a2, $a2, 16
    jal SetSuperNovaPictureMatrix
     sra $a2, $a2, 16
    lui $a0, %hi(super_nova_shrinking_light_request)
    addiu $a0, $a0, %lo(super_nova_shrinking_light_request)
    ori $a2, $zero, 0xC
    lh $v0, 0x14($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(super_nova_next_packet)
    lw $a3, %lo(super_nova_next_packet)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(super_nova_shrinking_light_animations)
    addiu $at, $at, %lo(super_nova_shrinking_light_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, 0x0($a0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(super_nova_next_packet)
    sw $v0, %lo(super_nova_next_packet)($at)
    bne $v1, $zero, .L801B04E0
     ori $v1, $zero, 0xF
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B04E0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B04E0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_lasboss2 801B04F4 DrawSuperNovaSmallShell
# WHAT IT DOES: A task that draws a small shell that grows and then fades out.
# HOW: Eight frames for each.
# Entry: nothing; the running task has the place, the size and how far it has faded. Exit: nothing.
.section .text.DrawSuperNovaSmallShell, "ax", @progbits
.globl DrawSuperNovaSmallShell
DrawSuperNovaSmallShell:
    addiu $sp, $sp, -0x18
    lui $a1, %hi(super_nova_small_shell_turn)
    addiu $a1, $a1, %lo(super_nova_small_shell_turn)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a2, 0x18($s0)
    jal SetSuperNovaPictureMatrix
     addiu $a0, $s0, 0x4
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801CD646)
    addiu $v1, $v1, %lo(D_801CD646)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v0, 0x1A($s0)
    lui $a3, %hi(super_nova_next_packet)
    lw $a3, %lo(super_nova_next_packet)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 9
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(super_nova_next_packet)
    sw $v0, %lo(super_nova_next_packet)($at)
    bne $v1, $zero, .L801B05E8
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L801B05B4
     nop
    lhu $v0, 0x18($s0)
    lh $v1, 0x2($s0)
    addiu $v0, $v0, 0x80
    slti $v1, $v1, 0x8
    bne $v1, $zero, .L801B05C4
     sh $v0, 0x18($s0)
.L801B05B4:
    lhu $v0, 0x1A($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x1A($s0)
.L801B05C4:
    lhu $v0, 0x2($s0)
    ori $v1, $zero, 0x10
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B05E8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B05E8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_lasboss2 801B05FC DrawSuperNovaStayingShell
# WHAT IT DOES: A task that draws a shell that grows and stays for a while.
# HOW: It grows for eight frames and ends after 30.
# Entry: nothing; the running task has the place and the size. Exit: nothing.
.section .text.DrawSuperNovaStayingShell, "ax", @progbits
.globl DrawSuperNovaStayingShell
DrawSuperNovaStayingShell:
    addiu $sp, $sp, -0x18
    lui $a1, %hi(super_nova_staying_shell_turn)
    addiu $a1, $a1, %lo(super_nova_staying_shell_turn)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a2, 0x18($s0)
    jal SetSuperNovaPictureMatrix
     addiu $a0, $s0, 0x4
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(super_nova_staying_shell_request)
    addiu $a0, $a0, %lo(super_nova_staying_shell_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(super_nova_next_packet)
    lw $a3, %lo(super_nova_next_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(super_nova_next_packet)
    sw $v0, %lo(super_nova_next_packet)($at)
    bne $v1, $zero, .L801B06C8
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L801B06A4
     ori $v1, $zero, 0x1E
    lhu $v0, 0x18($s0)
    nop
    addiu $v0, $v0, 0x100
    sh $v0, 0x18($s0)
.L801B06A4:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B06C8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B06C8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_lasboss2 801B06DC DrawSuperNovaWhiteShell
# WHAT IT DOES: A task that draws the last shell, which turns the whole picture white.
# HOW: It grows for 16 frames, stays for 16 and shrinks for 32. The light added to the picture goes with its size.
# Entry: nothing; the running task has the place and the size. Exit: nothing.
.section .text.DrawSuperNovaWhiteShell, "ax", @progbits
.globl DrawSuperNovaWhiteShell
DrawSuperNovaWhiteShell:
    addiu $sp, $sp, -0x18
    lui $a1, %hi(super_nova_white_shell_turn)
    addiu $a1, $a1, %lo(super_nova_white_shell_turn)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a2, 0x18($s0)
    jal SetSuperNovaPictureMatrix
     addiu $a0, $s0, 0x4
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(super_nova_white_shell_request)
    addiu $a0, $a0, %lo(super_nova_white_shell_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(super_nova_next_packet)
    lw $a3, %lo(super_nova_next_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $a0, 0x7E07
    lhu $a1, 0x18($s0)
    ori $a0, $a0, 0xE07F
    sll $a1, $a1, 16
    sra $v1, $a1, 16
    mult $v1, $a0
    lui $at, %hi(super_nova_next_packet)
    sw $v0, %lo(super_nova_next_packet)($at)
    sra $a1, $a1, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $a1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addu $a1, $a0, $zero
    jal AddScreenColour
     addu $a2, $a0, $zero
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0810
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L801B07C8
     nop
    lhu $v0, 0x18($s0)
    nop
    addiu $v0, $v0, 0x400
    sh $v0, 0x18($s0)
.L801B07C8:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x20
    bne $v0, $zero, .L801B07EC
     ori $v1, $zero, 0x40
    lhu $v0, 0x18($s0)
    nop
    addiu $v0, $v0, -0x200
    sh $v0, 0x18($s0)
.L801B07EC:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0810
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0810:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_lasboss2 801B0824 DrawSuperNovaTurningLight
# WHAT IT DOES: A task that draws a light that turns slowly.
# HOW: Its light comes up over 16 frames and stays until frame 160.
# Entry: nothing; the running task has the place, how fast it turns, and the light. Exit: nothing.
.section .text.DrawSuperNovaTurningLight, "ax", @progbits
.globl DrawSuperNovaTurningLight
DrawSuperNovaTurningLight:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lhu $v1, 0x2($s0)
    lhu $v0, 0x14($s0)
    nop
    mult $v1, $v0
    lui $a3, %hi(D_801CD68C)
    addiu $a3, $a3, %lo(D_801CD68C)
    addiu $a1, $a3, -0x4
    ori $a2, $zero, 0x2000
    addiu $a0, $s0, 0x4
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 8
    mflo $v0
    addu $v0, $v0, $v1
    jal SetSuperNovaPictureMatrix
     sh $v0, 0x0($a3)
    lui $v1, %hi(D_801CD680)
    addiu $v1, $v1, %lo(D_801CD680)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lh $v0, 0x1A($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(super_nova_next_packet)
    lw $a3, %lo(super_nova_next_packet)($a3)
    sll $v0, $v0, 2
    addiu $a1, $a1, 0x70
    lui $at, %hi(D_801CD682)
    sb $v0, %lo(D_801CD682)($at)
    lui $at, %hi(D_801CD681)
    sb $v0, %lo(D_801CD681)($at)
    jal DrawEffectSpriteFrame
     sb $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(super_nova_next_packet)
    sw $v0, %lo(super_nova_next_packet)($at)
    bne $v1, $zero, .L801B0934
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L801B0910
     ori $v1, $zero, 0xA0
    lhu $v0, 0x1A($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x1A($s0)
.L801B0910:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0934
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0934:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_lasboss2 801B0948 DrawSuperNovaStillGlow
# WHAT IT DOES: A task that draws a still light for 120 frames.
# HOW: Twice its size. From frame 88 on it gets darker.
# Entry: nothing; the running task has the place and the light. Exit: nothing.
.section .text.DrawSuperNovaStillGlow, "ax", @progbits
.globl DrawSuperNovaStillGlow
DrawSuperNovaStillGlow:
    addiu $sp, $sp, -0x18
    lui $a1, %hi(super_nova_still_glow_turn)
    addiu $a1, $a1, %lo(super_nova_still_glow_turn)
    ori $a2, $zero, 0x2000
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal SetSuperNovaPictureMatrix
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801CD694)
    addiu $v1, $v1, %lo(D_801CD694)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lbu $v0, 0x1A($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(super_nova_next_packet)
    lw $a3, %lo(super_nova_next_packet)($a3)
    addiu $a1, $a1, 0x70
    lui $at, %hi(D_801CD696)
    sb $v0, %lo(D_801CD696)($at)
    lui $at, %hi(D_801CD695)
    sb $v0, %lo(D_801CD695)($at)
    jal DrawEffectSpriteFrame
     sb $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(super_nova_next_packet)
    sw $v0, %lo(super_nova_next_packet)($at)
    bne $v1, $zero, .L801B0A20
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x58
    bne $v0, $zero, .L801B09FC
     ori $v1, $zero, 0x78
    lhu $v0, 0x1A($s0)
    nop
    addiu $v0, $v0, -0x2
    sh $v0, 0x1A($s0)
.L801B09FC:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0A20
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0A20:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_lasboss2 801B0A34 DrawSuperNovaTurningGlow
# WHAT IT DOES: A task that draws a light that turns slowly for 120 frames.
# HOW: Three times its size. From frame 88 on it gets darker.
# Entry: nothing; the running task has the place and the light. Exit: nothing.
.section .text.DrawSuperNovaTurningGlow, "ax", @progbits
.globl DrawSuperNovaTurningGlow
DrawSuperNovaTurningGlow:
    addiu $sp, $sp, -0x18
    lui $a3, %hi(D_801CD6B4)
    addiu $a3, $a3, %lo(D_801CD6B4)
    addiu $a1, $a3, -0x4
    ori $a2, $zero, 0x3000
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    addiu $a0, $s0, 0x4
    subu $v1, $zero, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    jal SetSuperNovaPictureMatrix
     sh $v0, 0x0($a3)
    lui $v1, %hi(D_801CD6A8)
    addiu $v1, $v1, %lo(D_801CD6A8)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lbu $v0, 0x1A($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(super_nova_next_packet)
    lw $a3, %lo(super_nova_next_packet)($a3)
    addiu $a1, $a1, 0x70
    lui $at, %hi(D_801CD6AA)
    sb $v0, %lo(D_801CD6AA)($at)
    lui $at, %hi(D_801CD6A9)
    sb $v0, %lo(D_801CD6A9)($at)
    jal DrawEffectSpriteFrame
     sb $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(super_nova_next_packet)
    sw $v0, %lo(super_nova_next_packet)($at)
    bne $v1, $zero, .L801B0B28
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x58
    bne $v0, $zero, .L801B0B04
     ori $v1, $zero, 0x78
    lhu $v0, 0x1A($s0)
    nop
    addiu $v0, $v0, -0x2
    sh $v0, 0x1A($s0)
.L801B0B04:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0B28
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0B28:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_lasboss2 801B0B3C DrawSuperNovaBrightGlow
# WHAT IT DOES: A task that draws a still and brighter light for 120 frames.
# HOW: One and a half times its size. From frame 88 on it gets darker, twice as fast as the other two.
# Entry: nothing; the running task has the place and the light. Exit: nothing.
.section .text.DrawSuperNovaBrightGlow, "ax", @progbits
.globl DrawSuperNovaBrightGlow
DrawSuperNovaBrightGlow:
    addiu $sp, $sp, -0x18
    lui $a1, %hi(super_nova_bright_glow_turn)
    addiu $a1, $a1, %lo(super_nova_bright_glow_turn)
    ori $a2, $zero, 0x1800
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal SetSuperNovaPictureMatrix
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801CD6BC)
    addiu $v1, $v1, %lo(D_801CD6BC)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lbu $v0, 0x1A($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(super_nova_next_packet)
    lw $a3, %lo(super_nova_next_packet)($a3)
    addiu $a1, $a1, 0x70
    lui $at, %hi(D_801CD6BE)
    sb $v0, %lo(D_801CD6BE)($at)
    lui $at, %hi(D_801CD6BD)
    sb $v0, %lo(D_801CD6BD)($at)
    jal DrawEffectSpriteFrame
     sb $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(super_nova_next_packet)
    sw $v0, %lo(super_nova_next_packet)($at)
    bne $v1, $zero, .L801B0C14
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x58
    bne $v0, $zero, .L801B0BF0
     ori $v1, $zero, 0x78
    lhu $v0, 0x1A($s0)
    nop
    addiu $v0, $v0, -0x4
    sh $v0, 0x1A($s0)
.L801B0BF0:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0C14
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0C14:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
