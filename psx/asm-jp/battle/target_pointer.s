# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800D9FC0 DrawTargetHandSprite
# WHAT IT DOES: Draws the hand at a target into the picture that is shown.
# HOW: One of three pictures: from the left, from the right, or the one that waits. The drawing area is the stage of the
#      shown picture without 8 lines above and below.
# Entry: the drawing list, the place. Exit: two packets at the list's beginning.
.section .text.DrawTargetHandSprite, "ax", @progbits
.globl DrawTargetHandSprite
DrawTargetHandSprite:
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    addiu $sp, $sp, -0x40
    sw $ra, 0x3C($sp)
    sw $s4, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    ori $v1, $zero, 0x4
    lui $at, %hi(D_800F556B)
    addiu $at, $at, %lo(D_800F556B)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    addu $s4, $a0, $zero
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    ori $v1, $zero, 0x64
    lui $at, %hi(D_800F556F)
    addiu $at, $at, %lo(D_800F556F)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    lui $a0, %hi(target_hand_sprites)
    addiu $a0, $a0, %lo(target_hand_sprites)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    lbu $v1, 0x7($v0)
    nop
    ori $v1, $v1, 0x2
    sb $v1, 0x7($v0)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    lbu $v1, 0x7($v0)
    nop
    ori $v1, $v1, 0x1
    sb $v1, 0x7($v0)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    lui $a0, %hi(target_hand_picture)
    lh $a0, %lo(target_hand_picture)($a0)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v1, $v0, 2
    lui $at, %hi(D_800F5570)
    addiu $at, $at, %lo(D_800F5570)
    addu $at, $at, $v1
    sh $a1, 0x0($at)
    lui $at, %hi(D_800F5572)
    addiu $at, $at, %lo(D_800F5572)
    addu $at, $at, $v1
    sh $a2, 0x0($at)
    beq $a0, $zero, .L800DA114
     ori $v0, $zero, 0x2
    bne $a0, $v0, .L800DA10C
     ori $a0, $zero, 0x100
    ori $v0, $zero, 0x28
    lui $at, %hi(D_800F5574)
    addiu $at, $at, %lo(D_800F5574)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    ori $a1, $zero, 0x1E7
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    j .L800DA148
     ori $v1, $zero, 0x10
.L800DA10C:
    j .L800DA11C
     ori $v0, $zero, 0xE0
.L800DA114:
    ori $a0, $zero, 0x100
    ori $v0, $zero, 0xC8
.L800DA11C:
    lui $at, %hi(D_800F5574)
    addiu $at, $at, %lo(D_800F5574)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    ori $a1, $zero, 0x1E1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    ori $v1, $zero, 0x8
.L800DA148:
    lui $at, %hi(D_800F5575)
    addiu $at, $at, %lo(D_800F5575)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    jal GetClut
     lui $s1, 0xFF
    lui $a0, %hi(menu_buffer_side)
    lw $a0, %lo(menu_buffer_side)($a0)
    nop
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_800F5576)
    addiu $at, $at, %lo(D_800F5576)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    ori $s1, $s1, 0xFFFF
    addu $a1, $zero, $zero
    ori $v0, $zero, 0x18
    lui $s2, 0xFF00
    lui $a3, %hi(menu_buffer_side)
    lw $a3, %lo(menu_buffer_side)($a3)
    lui $s3, %hi(target_hand_environments)
    addiu $s3, $s3, %lo(target_hand_environments)
    sll $a2, $a3, 2
    addu $a2, $a2, $a3
    sll $a2, $a2, 2
    lui $at, %hi(D_800F5578)
    addiu $at, $at, %lo(D_800F5578)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    ori $v0, $zero, 0x10
    lui $at, %hi(D_800F557A)
    addiu $at, $at, %lo(D_800F557A)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    lui $v0, %hi(target_hand_sprites)
    addiu $v0, $v0, %lo(target_hand_sprites)
    addu $a2, $a2, $v0
    sll $a0, $a3, 1
    addu $a0, $a0, $a3
    sll $a0, $a0, 3
    subu $a0, $a0, $a3
    sll $a0, $a0, 2
    addu $a0, $a0, $s3
    lw $v1, 0x0($a2)
    lw $v0, 0x0($s4)
    and $v1, $v1, $s2
    and $v0, $v0, $s1
    or $v1, $v1, $v0
    sw $v1, 0x0($a2)
    lw $v0, 0x0($s4)
    and $a2, $a2, $s1
    and $v0, $v0, $s2
    or $v0, $v0, $a2
    lui $a2, %hi(battle_frame_side)
    lw $a2, %lo(battle_frame_side)($a2)
    ori $a3, $zero, 0x140
    sw $v0, 0x0($s4)
    ori $v0, $zero, 0xA6
    sw $v0, 0x10($sp)
    sltiu $a2, $a2, 0x1
    subu $a2, $zero, $a2
    jal SetDefDrawEnv
     andi $a2, $a2, 0xF0
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800F591A)
    addiu $at, $at, %lo(D_800F591A)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_800F5930)
    addiu $at, $at, %lo(D_800F5930)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    addiu $v1, $v1, 0x8
    lui $at, %hi(D_800F591A)
    addiu $at, $at, %lo(D_800F591A)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_800F591E)
    addiu $at, $at, %lo(D_800F591E)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $a0, %hi(menu_buffer_side)
    lw $a0, %lo(menu_buffer_side)($a0)
    addiu $v1, $v1, -0x8
    lui $at, %hi(D_800F591E)
    addiu $at, $at, %lo(D_800F591E)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    ori $v1, $zero, 0x1
    lui $at, %hi(D_800F592F)
    addiu $at, $at, %lo(D_800F592F)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    lui $s0, %hi(target_hand_areas)
    addiu $s0, $s0, %lo(target_hand_areas)
    sll $a0, $v1, 6
    addu $a0, $a0, $s0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    ori $v1, $zero, 0x5F
    lui $at, %hi(D_800F592C)
    addiu $at, $at, %lo(D_800F592C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal SetDrawEnv
     addu $a1, $v0, $s3
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    lw $v0, 0x0($s4)
    sll $v1, $v1, 6
    addu $v1, $v1, $s0
    lw $a0, 0x0($v1)
    and $v0, $v0, $s1
    and $a0, $a0, $s2
    or $a0, $a0, $v0
    sw $a0, 0x0($v1)
    lw $v0, 0x0($s4)
    and $v1, $v1, $s1
    and $v0, $v0, $s2
    or $v0, $v0, $v1
    sw $v0, 0x0($s4)
    lw $ra, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine battle 800DA39C KeepPictureUnderTargetHand
# WHAT IT DOES: Keeps the part of the shown picture that the hand is about to cover.
# HOW: The picture is used as a texture and drawn into a small place below the stage, on black ground. When the hand
#      reaches over the middle, where one texture page ends, two pieces are copied. The upper and the lower picture have a
#      branch each.
# Entry: the drawing list, the place of the hand. Exit: the packets at the list's beginning.
.section .text.KeepPictureUnderTargetHand, "ax", @progbits
.globl KeepPictureUnderTargetHand
KeepPictureUnderTargetHand:
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    addiu $sp, $sp, -0xD0
    sw $fp, 0xC8($sp)
    addu $fp, $a0, $zero
    sw $s7, 0xC4($sp)
    addu $s7, $a1, $zero
    sw $s0, 0xA8($sp)
    addu $s0, $a2, $zero
    sw $s6, 0xC0($sp)
    addu $s6, $s0, $zero
    sw $ra, 0xCC($sp)
    sw $s5, 0xBC($sp)
    sw $s4, 0xB8($sp)
    sw $s3, 0xB4($sp)
    sw $s2, 0xB0($sp)
    sw $s1, 0xAC($sp)
    beq $v0, $zero, .L800DADA0
     sh $s7, 0x18($sp)
    addiu $v0, $s7, -0xE9
    andi $v0, $v0, 0xFFFF
    sltiu $v0, $v0, 0x17
    beq $v0, $zero, .L800DA9E0
     ori $a1, $zero, 0x1
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    lui $s2, 0xFF
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    ori $t2, $zero, 0x4
    lui $at, %hi(D_800F5593)
    addiu $at, $at, %lo(D_800F5593)
    addu $at, $at, $v0
    sb $t2, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    ori $s2, $s2, 0xFFFF
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    ori $t2, $zero, 0x64
    lui $at, %hi(D_800F5597)
    addiu $at, $at, %lo(D_800F5597)
    addu $at, $at, $v0
    sb $t2, 0x0($at)
    lui $v0, %hi(menu_buffer_side)
    lw $v0, %lo(menu_buffer_side)($v0)
    lui $s1, %hi(kept_picture_sprites)
    addiu $s1, $s1, %lo(kept_picture_sprites)
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 4
    jal SetShadeTex
     addu $a0, $a0, $s1
    ori $a1, $zero, 0x2
    ori $a2, $zero, 0x196
    ori $s4, $zero, 0x100
    subu $s4, $s4, $s7
    ori $a3, $zero, 0x18
    ori $s5, $zero, 0x10
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    lui $s3, 0xFF00
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $at, %hi(D_800F559C)
    addiu $at, $at, %lo(D_800F559C)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    lui $t2, %hi(target_hand_environments)
    addiu $t2, $t2, %lo(target_hand_environments)
    lui $at, %hi(D_800F5598)
    addiu $at, $at, %lo(D_800F5598)
    addu $at, $at, $v0
    sh $s4, 0x0($at)
    lui $at, %hi(D_800F559A)
    addiu $at, $at, %lo(D_800F559A)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $at, %hi(D_800F559D)
    addiu $at, $at, %lo(D_800F559D)
    addu $at, $at, $v0
    sb $s6, 0x0($at)
    lui $t1, %hi(menu_buffer_side)
    lw $t1, %lo(menu_buffer_side)($t1)
    addiu $v0, $s7, -0xE8
    sll $t0, $t1, 2
    addu $t0, $t0, $t1
    sll $t0, $t0, 4
    lui $at, %hi(D_800F55A0)
    addiu $at, $at, %lo(D_800F55A0)
    addu $at, $at, $t0
    sh $v0, 0x0($at)
    lui $at, %hi(D_800F55A2)
    addiu $at, $at, %lo(D_800F55A2)
    addu $at, $at, $t0
    sh $s5, 0x0($at)
    addu $t0, $t0, $s1
    sll $a0, $t1, 1
    addu $a0, $a0, $t1
    sll $a0, $a0, 3
    subu $a0, $a0, $t1
    sll $a0, $a0, 2
    addu $a0, $a0, $t2
    lw $v1, 0x0($t0)
    lw $v0, 0x0($fp)
    and $v1, $v1, $s3
    and $v0, $v0, $s2
    or $v1, $v1, $v0
    sw $v1, 0x0($t0)
    lw $v0, 0x0($fp)
    and $t0, $t0, $s2
    and $v0, $v0, $s3
    or $v0, $v0, $t0
    sw $v0, 0x0($fp)
    ori $t2, $zero, 0x10
    jal SetDefDrawEnv
     sw $t2, 0x10($sp)
    ori $a0, $zero, 0x2
    addu $a1, $zero, $zero
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    ori $a2, $zero, 0x100
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5930)
    addiu $at, $at, %lo(D_800F5930)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    ori $t2, $zero, 0x1
    lui $at, %hi(D_800F592F)
    addiu $at, $at, %lo(D_800F592F)
    addu $at, $at, $v0
    sb $t2, 0x0($at)
    jal GetTPage
     addu $a3, $zero, $zero
    lui $s0, %hi(kept_picture_areas)
    addiu $s0, $s0, %lo(kept_picture_areas)
    lui $a1, %hi(menu_buffer_side)
    lw $a1, %lo(menu_buffer_side)($a1)
    lui $t2, %hi(target_hand_environments)
    addiu $t2, $t2, %lo(target_hand_environments)
    sll $a0, $a1, 6
    addu $a0, $a0, $s0
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_800F592C)
    addiu $at, $at, %lo(D_800F592C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal SetDrawEnv
     addu $a1, $v1, $t2
    addiu $s1, $s1, 0x14
    lui $a1, %hi(menu_buffer_side)
    lw $a1, %lo(menu_buffer_side)($a1)
    lw $v0, 0x0($fp)
    sll $a0, $a1, 6
    addu $a0, $a0, $s0
    lw $v1, 0x0($a0)
    and $v0, $v0, $s2
    and $v1, $v1, $s3
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    lw $v0, 0x0($fp)
    and $a0, $a0, $s2
    and $v0, $v0, $s3
    or $v0, $v0, $a0
    sw $v0, 0x0($fp)
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 4
    addu $v0, $v0, $s1
    ori $t2, $zero, 0x4
    sb $t2, 0x3($v0)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $s1
    ori $t2, $zero, 0x64
    sb $t2, 0x7($v0)
    lui $v0, %hi(menu_buffer_side)
    lw $v0, %lo(menu_buffer_side)($v0)
    ori $a1, $zero, 0x1
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 4
    jal SetShadeTex
     addu $a0, $a0, $s1
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lbu $t2, 0x18($sp)
    nop
    lui $at, %hi(D_800F55B0)
    addiu $at, $at, %lo(D_800F55B0)
    addu $at, $at, $v0
    sb $t2, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    lui $at, %hi(D_800F55AC)
    addiu $at, $at, %lo(D_800F55AC)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800F55AE)
    addiu $at, $at, %lo(D_800F55AE)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $at, %hi(D_800F55B1)
    addiu $at, $at, %lo(D_800F55B1)
    addu $at, $at, $v0
    sb $s6, 0x0($at)
    lui $a1, %hi(menu_buffer_side)
    lw $a1, %lo(menu_buffer_side)($a1)
    nop
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 4
    lui $at, %hi(D_800F55B4)
    addiu $at, $at, %lo(D_800F55B4)
    addu $at, $at, $v1
    sh $s4, 0x0($at)
    lui $at, %hi(D_800F55B6)
    addiu $at, $at, %lo(D_800F55B6)
    addu $at, $at, $v1
    sh $s5, 0x0($at)
    addu $v1, $v1, $s1
    lw $a0, 0x0($v1)
    lw $v0, 0x0($fp)
    and $a0, $a0, $s3
    and $v0, $v0, $s2
    or $a0, $a0, $v0
    sw $a0, 0x0($v1)
    lw $v0, 0x0($fp)
    and $v1, $v1, $s2
    and $v0, $v0, $s3
    or $v0, $v0, $v1
    sw $v0, 0x0($fp)
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 5
    ori $v1, $zero, 0x3
    lui $at, %hi(D_800F565B)
    addiu $at, $at, %lo(D_800F565B)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    ori $v1, $zero, 0x60
    lui $at, %hi(D_800F565F)
    addiu $at, $at, %lo(D_800F565F)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    lui $a2, %hi(kept_picture_grounds)
    addiu $a2, $a2, %lo(kept_picture_grounds)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $a2
    sb $zero, 0x4($v0)
    lui $a0, %hi(menu_buffer_side)
    lw $a0, %lo(menu_buffer_side)($a0)
    ori $v1, $zero, 0x18
    sh $zero, 0x8($v0)
    sh $zero, 0xA($v0)
    sh $v1, 0xC($v0)
    sh $s5, 0xE($v0)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 5
    addu $v0, $v0, $a2
    sb $zero, 0x5($v0)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $a2
    sb $zero, 0x6($v0)
    lui $v0, %hi(menu_buffer_side)
    lw $v0, %lo(menu_buffer_side)($v0)
    addu $a0, $fp, $zero
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 5
    jal AddPrim
     addu $a1, $a1, $a2
    ori $a1, $zero, 0x2
    ori $a2, $zero, 0x196
    ori $a3, $zero, 0x18
    lui $v0, %hi(menu_buffer_side)
    lw $v0, %lo(menu_buffer_side)($v0)
    ori $t2, $zero, 0x10
    sw $t2, 0x10($sp)
    lui $t2, %hi(target_hand_environments)
    addiu $t2, $t2, %lo(target_hand_environments)
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal SetDefDrawEnv
     addu $a0, $a0, $t2
    ori $a0, $zero, 0x2
    addu $a1, $zero, $zero
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    addu $a2, $zero, $zero
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5930)
    addiu $at, $at, %lo(D_800F5930)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    ori $t2, $zero, 0x1
    lui $at, %hi(D_800F592F)
    addiu $at, $at, %lo(D_800F592F)
    addu $at, $at, $v0
    sb $t2, 0x0($at)
    jal GetTPage
     addu $a3, $zero, $zero
    lui $s0, %hi(kept_picture_second_areas)
    addiu $s0, $s0, %lo(kept_picture_second_areas)
    lui $a1, %hi(menu_buffer_side)
    lw $a1, %lo(menu_buffer_side)($a1)
    lui $t2, %hi(target_hand_environments)
    addiu $t2, $t2, %lo(target_hand_environments)
    sll $a0, $a1, 6
    addu $a0, $a0, $s0
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_800F592C)
    addiu $at, $at, %lo(D_800F592C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal SetDrawEnv
     addu $a1, $v1, $t2
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    lw $v0, 0x0($fp)
    sll $v1, $v1, 6
    addu $v1, $v1, $s0
    lw $a0, 0x0($v1)
    and $v0, $v0, $s2
    and $a0, $a0, $s3
    or $a0, $a0, $v0
    sw $a0, 0x0($v1)
    lw $v0, 0x0($fp)
    and $v1, $v1, $s2
    j .L800DB7F8
     and $v0, $v0, $s3
.L800DA9E0:
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    lui $a0, %hi(battle_frame_side)
    lw $a0, %lo(battle_frame_side)($a0)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    ori $v1, $zero, 0x4
    sltiu $a0, $a0, 0x1
    lui $at, %hi(D_800F5593)
    addiu $at, $at, %lo(D_800F5593)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    sll $s5, $a0, 8
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    ori $v1, $zero, 0x64
    lui $at, %hi(D_800F5597)
    addiu $at, $at, %lo(D_800F5597)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    lui $v0, %hi(kept_picture_sprites)
    addiu $v0, $v0, %lo(kept_picture_sprites)
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $a0, $a0, 4
    jal SetShadeTex
     addu $a0, $a0, $v0
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lbu $t2, 0x18($sp)
    nop
    lui $at, %hi(D_800F559C)
    addiu $at, $at, %lo(D_800F559C)
    addu $at, $at, $v0
    sb $t2, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    andi $s4, $s7, 0x100
    lui $at, %hi(D_800F5598)
    addiu $at, $at, %lo(D_800F5598)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800F559A)
    addiu $at, $at, %lo(D_800F559A)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $a0, $v0, 4
    sll $v0, $s0, 16
    lui $v1, %hi(battle_frame_side)
    lw $v1, %lo(battle_frame_side)($v1)
    nop
    bne $v1, $zero, .L800DAAE8
     sra $v0, $v0, 16
    addiu $v0, $v0, -0x10
.L800DAAE8:
    lui $s1, 0xFF
    ori $s1, $s1, 0xFFFF
    ori $t0, $zero, 0x18
    ori $a3, $zero, 0x10
    lui $at, %hi(D_800F559D)
    addiu $at, $at, %lo(D_800F559D)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    lui $v0, %hi(kept_picture_sprites)
    addiu $v0, $v0, %lo(kept_picture_sprites)
    lui $a1, %hi(menu_buffer_side)
    lw $a1, %lo(menu_buffer_side)($a1)
    lui $s2, 0xFF00
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 4
    lui $at, %hi(D_800F55A0)
    addiu $at, $at, %lo(D_800F55A0)
    addu $at, $at, $v1
    sh $t0, 0x0($at)
    lui $at, %hi(D_800F55A2)
    addiu $at, $at, %lo(D_800F55A2)
    addu $at, $at, $v1
    sh $a3, 0x0($at)
    addu $v1, $v1, $v0
    lw $a0, 0x0($v1)
    lw $v0, 0x0($fp)
    and $a0, $a0, $s2
    and $v0, $v0, $s1
    or $a0, $a0, $v0
    sw $a0, 0x0($v1)
    lw $v0, 0x0($fp)
    and $v1, $v1, $s1
    and $v0, $v0, $s2
    or $v0, $v0, $v1
    sw $v0, 0x0($fp)
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 5
    ori $v1, $zero, 0x3
    lui $at, %hi(D_800F566B)
    addiu $at, $at, %lo(D_800F566B)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    ori $v1, $zero, 0x60
    lui $at, %hi(D_800F566F)
    addiu $at, $at, %lo(D_800F566F)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    lui $a2, %hi(D_800F5668)
    addiu $a2, $a2, %lo(D_800F5668)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $a2
    sb $zero, 0x4($v0)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    sh $zero, 0x8($v0)
    sh $zero, 0xA($v0)
    sh $t0, 0xC($v0)
    sh $a3, 0xE($v0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $a2
    sb $zero, 0x5($v0)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $a2
    sb $zero, 0x6($v0)
    lui $v0, %hi(menu_buffer_side)
    lw $v0, %lo(menu_buffer_side)($v0)
    addu $a0, $fp, $zero
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 5
    jal AddPrim
     addu $a1, $a1, $a2
    ori $a2, $zero, 0xA6
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    lui $s3, %hi(target_hand_environments)
    addiu $s3, $s3, %lo(target_hand_environments)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(battle_frame_side)
    lw $v1, %lo(battle_frame_side)($v1)
    nop
    beq $v1, $zero, .L800DAC94
     addu $a0, $v0, $s3
    ori $a2, $zero, 0x196
.L800DAC94:
    ori $a1, $zero, 0x2
    ori $a3, $zero, 0x18
    ori $v0, $zero, 0x10
    jal SetDefDrawEnv
     sw $v0, 0x10($sp)
    ori $a0, $zero, 0x2
    addu $a1, $zero, $zero
    sll $a2, $s4, 16
    srl $a2, $a2, 16
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    sll $a3, $s5, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5930)
    addiu $at, $at, %lo(D_800F5930)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    ori $v1, $zero, 0x1
    lui $at, %hi(D_800F592F)
    addiu $at, $at, %lo(D_800F592F)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    jal GetTPage
     srl $a3, $a3, 16
    lui $a1, %hi(menu_buffer_side)
    lw $a1, %lo(menu_buffer_side)($a1)
    lui $s0, %hi(kept_picture_areas)
    addiu $s0, $s0, %lo(kept_picture_areas)
    sll $a0, $a1, 6
    addu $a0, $a0, $s0
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_800F592C)
    addiu $at, $at, %lo(D_800F592C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal SetDrawEnv
     addu $a1, $v1, $s3
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    lw $v0, 0x0($fp)
    sll $v1, $v1, 6
    addu $v1, $v1, $s0
    lw $a0, 0x0($v1)
    and $v0, $v0, $s1
    and $a0, $a0, $s2
    or $a0, $a0, $v0
    sw $a0, 0x0($v1)
    lw $v0, 0x0($fp)
    and $v1, $v1, $s1
    j .L800DB7F8
     and $v0, $v0, $s2
.L800DADA0:
    addiu $v0, $s7, -0xE9
    andi $v0, $v0, 0xFFFF
    sltiu $v0, $v0, 0x17
    beq $v0, $zero, .L800DB3B4
     lui $s2, 0xFF
    ori $a1, $zero, 0x1
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    ori $t2, $zero, 0x4
    lui $at, %hi(D_800F5593)
    addiu $at, $at, %lo(D_800F5593)
    addu $at, $at, $v0
    sb $t2, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    ori $s2, $s2, 0xFFFF
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    ori $t2, $zero, 0x64
    lui $at, %hi(D_800F5597)
    addiu $at, $at, %lo(D_800F5597)
    addu $at, $at, $v0
    sb $t2, 0x0($at)
    lui $v0, %hi(menu_buffer_side)
    lw $v0, %lo(menu_buffer_side)($v0)
    lui $s1, %hi(kept_picture_sprites)
    addiu $s1, $s1, %lo(kept_picture_sprites)
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 4
    jal SetShadeTex
     addu $a0, $a0, $s1
    ori $a1, $zero, 0x2
    ori $a2, $zero, 0xA6
    ori $s4, $zero, 0x100
    subu $s4, $s4, $s7
    addiu $s6, $s6, -0x10
    ori $a3, $zero, 0x18
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    ori $s5, $zero, 0x10
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $at, %hi(D_800F559C)
    addiu $at, $at, %lo(D_800F559C)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    lui $s3, 0xFF00
    lui $at, %hi(D_800F5598)
    addiu $at, $at, %lo(D_800F5598)
    addu $at, $at, $v0
    sh $s4, 0x0($at)
    lui $at, %hi(D_800F559A)
    addiu $at, $at, %lo(D_800F559A)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    sw $s6, 0x70($sp)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lbu $t2, 0x70($sp)
    nop
    lui $at, %hi(D_800F559D)
    addiu $at, $at, %lo(D_800F559D)
    addu $at, $at, $v0
    sb $t2, 0x0($at)
    addiu $v0, $s7, -0xE8
    lui $t1, %hi(menu_buffer_side)
    lw $t1, %lo(menu_buffer_side)($t1)
    lui $t2, %hi(target_hand_environments)
    addiu $t2, $t2, %lo(target_hand_environments)
    sll $t0, $t1, 2
    addu $t0, $t0, $t1
    sll $t0, $t0, 4
    lui $at, %hi(D_800F55A0)
    addiu $at, $at, %lo(D_800F55A0)
    addu $at, $at, $t0
    sh $v0, 0x0($at)
    lui $at, %hi(D_800F55A2)
    addiu $at, $at, %lo(D_800F55A2)
    addu $at, $at, $t0
    sh $s5, 0x0($at)
    addu $t0, $t0, $s1
    sll $a0, $t1, 1
    addu $a0, $a0, $t1
    sll $a0, $a0, 3
    subu $a0, $a0, $t1
    sll $a0, $a0, 2
    addu $a0, $a0, $t2
    lw $v1, 0x0($t0)
    lw $v0, 0x0($fp)
    and $v1, $v1, $s3
    and $v0, $v0, $s2
    or $v1, $v1, $v0
    sw $v1, 0x0($t0)
    lw $v0, 0x0($fp)
    and $t0, $t0, $s2
    and $v0, $v0, $s3
    or $v0, $v0, $t0
    sw $v0, 0x0($fp)
    ori $t2, $zero, 0x10
    jal SetDefDrawEnv
     sw $t2, 0x10($sp)
    ori $a0, $zero, 0x2
    addu $a1, $zero, $zero
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    ori $a2, $zero, 0x100
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5930)
    addiu $at, $at, %lo(D_800F5930)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    ori $t2, $zero, 0x1
    lui $at, %hi(D_800F592F)
    addiu $at, $at, %lo(D_800F592F)
    addu $at, $at, $v0
    sb $t2, 0x0($at)
    jal GetTPage
     ori $a3, $zero, 0x100
    lui $s0, %hi(kept_picture_areas)
    addiu $s0, $s0, %lo(kept_picture_areas)
    lui $a1, %hi(menu_buffer_side)
    lw $a1, %lo(menu_buffer_side)($a1)
    lui $t2, %hi(target_hand_environments)
    addiu $t2, $t2, %lo(target_hand_environments)
    sll $a0, $a1, 6
    addu $a0, $a0, $s0
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_800F592C)
    addiu $at, $at, %lo(D_800F592C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal SetDrawEnv
     addu $a1, $v1, $t2
    addiu $s1, $s1, 0x14
    lui $a1, %hi(menu_buffer_side)
    lw $a1, %lo(menu_buffer_side)($a1)
    lw $v0, 0x0($fp)
    sll $a0, $a1, 6
    addu $a0, $a0, $s0
    lw $v1, 0x0($a0)
    and $v0, $v0, $s2
    and $v1, $v1, $s3
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    lw $v0, 0x0($fp)
    and $a0, $a0, $s2
    and $v0, $v0, $s3
    or $v0, $v0, $a0
    sw $v0, 0x0($fp)
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 4
    addu $v0, $v0, $s1
    ori $t2, $zero, 0x4
    sb $t2, 0x3($v0)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $s1
    ori $t2, $zero, 0x64
    sb $t2, 0x7($v0)
    lui $v0, %hi(menu_buffer_side)
    lw $v0, %lo(menu_buffer_side)($v0)
    ori $a1, $zero, 0x1
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 4
    jal SetShadeTex
     addu $a0, $a0, $s1
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lbu $t2, 0x18($sp)
    nop
    lui $at, %hi(D_800F55B0)
    addiu $at, $at, %lo(D_800F55B0)
    addu $at, $at, $v0
    sb $t2, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    lui $at, %hi(D_800F55AC)
    addiu $at, $at, %lo(D_800F55AC)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800F55AE)
    addiu $at, $at, %lo(D_800F55AE)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lbu $t2, 0x70($sp)
    nop
    lui $at, %hi(D_800F55B1)
    addiu $at, $at, %lo(D_800F55B1)
    addu $at, $at, $v0
    sb $t2, 0x0($at)
    lui $a1, %hi(menu_buffer_side)
    lw $a1, %lo(menu_buffer_side)($a1)
    nop
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 4
    lui $at, %hi(D_800F55B4)
    addiu $at, $at, %lo(D_800F55B4)
    addu $at, $at, $v1
    sh $s4, 0x0($at)
    lui $at, %hi(D_800F55B6)
    addiu $at, $at, %lo(D_800F55B6)
    addu $at, $at, $v1
    sh $s5, 0x0($at)
    addu $v1, $v1, $s1
    lw $a0, 0x0($v1)
    lw $v0, 0x0($fp)
    and $a0, $a0, $s3
    and $v0, $v0, $s2
    or $a0, $a0, $v0
    sw $a0, 0x0($v1)
    lw $v0, 0x0($fp)
    and $v1, $v1, $s2
    and $v0, $v0, $s3
    or $v0, $v0, $v1
    sw $v0, 0x0($fp)
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 5
    ori $v1, $zero, 0x3
    lui $at, %hi(D_800F567B)
    addiu $at, $at, %lo(D_800F567B)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    ori $v1, $zero, 0x60
    lui $at, %hi(D_800F567F)
    addiu $at, $at, %lo(D_800F567F)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    lui $a2, %hi(D_800F5678)
    addiu $a2, $a2, %lo(D_800F5678)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $a2
    sb $zero, 0x4($v0)
    lui $a0, %hi(menu_buffer_side)
    lw $a0, %lo(menu_buffer_side)($a0)
    ori $v1, $zero, 0x18
    sh $zero, 0x8($v0)
    sh $zero, 0xA($v0)
    sh $v1, 0xC($v0)
    sh $s5, 0xE($v0)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 5
    addu $v0, $v0, $a2
    sb $zero, 0x5($v0)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $a2
    sb $zero, 0x6($v0)
    lui $v0, %hi(menu_buffer_side)
    lw $v0, %lo(menu_buffer_side)($v0)
    addu $a0, $fp, $zero
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 5
    jal AddPrim
     addu $a1, $a1, $a2
    ori $a1, $zero, 0x2
    ori $a2, $zero, 0xA6
    ori $a3, $zero, 0x18
    lui $v0, %hi(menu_buffer_side)
    lw $v0, %lo(menu_buffer_side)($v0)
    ori $t2, $zero, 0x10
    sw $t2, 0x10($sp)
    lui $t2, %hi(target_hand_environments)
    addiu $t2, $t2, %lo(target_hand_environments)
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal SetDefDrawEnv
     addu $a0, $a0, $t2
    ori $a0, $zero, 0x2
    addu $a1, $zero, $zero
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    addu $a2, $zero, $zero
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5930)
    addiu $at, $at, %lo(D_800F5930)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    ori $t2, $zero, 0x1
    lui $at, %hi(D_800F592F)
    addiu $at, $at, %lo(D_800F592F)
    addu $at, $at, $v0
    sb $t2, 0x0($at)
    jal GetTPage
     ori $a3, $zero, 0x100
    lui $s0, %hi(kept_picture_second_areas)
    addiu $s0, $s0, %lo(kept_picture_second_areas)
    lui $a1, %hi(menu_buffer_side)
    lw $a1, %lo(menu_buffer_side)($a1)
    lui $t2, %hi(target_hand_environments)
    addiu $t2, $t2, %lo(target_hand_environments)
    sll $a0, $a1, 6
    addu $a0, $a0, $s0
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_800F592C)
    addiu $at, $at, %lo(D_800F592C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal SetDrawEnv
     addu $a1, $v1, $t2
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    lw $v0, 0x0($fp)
    sll $v1, $v1, 6
    addu $v1, $v1, $s0
    lw $a0, 0x0($v1)
    and $v0, $v0, $s2
    and $a0, $a0, $s3
    or $a0, $a0, $v0
    sw $a0, 0x0($v1)
    lw $v0, 0x0($fp)
    and $v1, $v1, $s2
    j .L800DB7F8
     and $v0, $v0, $s3
.L800DB3B4:
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    ori $v1, $zero, 0x4
    lui $at, %hi(D_800F5593)
    addiu $at, $at, %lo(D_800F5593)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    ori $a1, $zero, 0x1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    ori $v1, $zero, 0x64
    lui $at, %hi(D_800F5597)
    addiu $at, $at, %lo(D_800F5597)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v0, %hi(menu_buffer_side)
    lw $v0, %lo(menu_buffer_side)($v0)
    lui $s0, %hi(kept_picture_sprites)
    addiu $s0, $s0, %lo(kept_picture_sprites)
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 4
    jal SetShadeTex
     addu $a0, $a0, $s0
    lui $s3, 0xFF
    ori $s3, $s3, 0xFFFF
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    ori $s2, $zero, 0x18
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lbu $t2, 0x18($sp)
    ori $s1, $zero, 0x10
    lui $at, %hi(D_800F559C)
    addiu $at, $at, %lo(D_800F559C)
    addu $at, $at, $v0
    sb $t2, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    ori $s4, $zero, 0x3
    lui $at, %hi(D_800F5598)
    addiu $at, $at, %lo(D_800F5598)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800F559A)
    addiu $at, $at, %lo(D_800F559A)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addiu $v1, $s6, -0x10
    lui $at, %hi(D_800F559D)
    addiu $at, $at, %lo(D_800F559D)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $a1, %hi(menu_buffer_side)
    lw $a1, %lo(menu_buffer_side)($a1)
    lui $t2, 0xFF00
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 4
    lui $at, %hi(D_800F55A0)
    addiu $at, $at, %lo(D_800F55A0)
    addu $at, $at, $v1
    sh $s2, 0x0($at)
    lui $at, %hi(D_800F55A2)
    addiu $at, $at, %lo(D_800F55A2)
    addu $at, $at, $v1
    sh $s1, 0x0($at)
    addu $v1, $v1, $s0
    lw $a0, 0x0($v1)
    lw $v0, 0x0($fp)
    and $a0, $a0, $t2
    and $v0, $v0, $s3
    or $a0, $a0, $v0
    sw $a0, 0x0($v1)
    lw $v0, 0x0($fp)
    and $v1, $v1, $s3
    and $v0, $v0, $t2
    or $v0, $v0, $v1
    sw $v0, 0x0($fp)
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 5
    lui $at, %hi(D_800F568B)
    addiu $at, $at, %lo(D_800F568B)
    addu $at, $at, $v0
    sb $s4, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    ori $s5, $zero, 0x60
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    lui $at, %hi(D_800F568F)
    addiu $at, $at, %lo(D_800F568F)
    addu $at, $at, $v0
    sb $s5, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    lui $s0, %hi(D_800F5688)
    addiu $s0, $s0, %lo(D_800F5688)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $s0
    sb $zero, 0x4($v0)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    sh $zero, 0x8($v0)
    sh $zero, 0xA($v0)
    sh $s2, 0xC($v0)
    sh $s1, 0xE($v0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $s0
    sb $zero, 0x5($v0)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $s0
    sb $zero, 0x6($v0)
    lui $v0, %hi(menu_buffer_side)
    lw $v0, %lo(menu_buffer_side)($v0)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 5
    jal AddPrim
     addu $a1, $a1, $s0
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    addiu $s0, $s0, 0x10
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $s0
    sb $s4, 0x3($v0)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $s0
    sb $s5, 0x7($v0)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $s0
    sb $zero, 0x4($v0)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    sh $zero, 0x8($v0)
    sh $zero, 0xA($v0)
    sh $s2, 0xC($v0)
    sh $s1, 0xE($v0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $s0
    sb $zero, 0x5($v0)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $s0
    sb $zero, 0x6($v0)
    lui $v0, %hi(menu_buffer_side)
    lw $v0, %lo(menu_buffer_side)($v0)
    addu $a0, $fp, $zero
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 5
    jal AddPrim
     addu $a1, $a1, $s0
    ori $a1, $zero, 0x2
    ori $a2, $zero, 0xA6
    ori $a3, $zero, 0x18
    ori $v0, $zero, 0x10
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    lui $s1, %hi(target_hand_environments)
    addiu $s1, $s1, %lo(target_hand_environments)
    sw $v0, 0x10($sp)
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    jal SetDefDrawEnv
     addu $a0, $a0, $s1
    ori $a0, $zero, 0x2
    addu $a1, $zero, $zero
    andi $a2, $s7, 0x100
    sll $a2, $a2, 16
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    srl $a2, $a2, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5930)
    addiu $at, $at, %lo(D_800F5930)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    ori $v1, $zero, 0x1
    lui $at, %hi(D_800F592F)
    addiu $at, $at, %lo(D_800F592F)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    jal GetTPage
     ori $a3, $zero, 0x100
    lui $a1, %hi(menu_buffer_side)
    lw $a1, %lo(menu_buffer_side)($a1)
    lui $s0, %hi(kept_picture_areas)
    addiu $s0, $s0, %lo(kept_picture_areas)
    sll $a0, $a1, 6
    addu $a0, $a0, $s0
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_800F592C)
    addiu $at, $at, %lo(D_800F592C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal SetDrawEnv
     addu $a1, $v1, $s1
    lui $t2, 0xFF00
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    lw $v0, 0x0($fp)
    sll $v1, $v1, 6
    addu $v1, $v1, $s0
    lw $a0, 0x0($v1)
    and $v0, $v0, $s3
    and $a0, $a0, $t2
    or $a0, $a0, $v0
    sw $a0, 0x0($v1)
    lw $v0, 0x0($fp)
    and $v1, $v1, $s3
    and $v0, $v0, $t2
.L800DB7F8:
    or $v0, $v0, $v1
    sw $v0, 0x0($fp)
    lw $ra, 0xCC($sp)
    lw $fp, 0xC8($sp)
    lw $s7, 0xC4($sp)
    lw $s6, 0xC0($sp)
    lw $s5, 0xBC($sp)
    lw $s4, 0xB8($sp)
    lw $s3, 0xB4($sp)
    lw $s2, 0xB0($sp)
    lw $s1, 0xAC($sp)
    lw $s0, 0xA8($sp)
    addiu $sp, $sp, 0xD0
    jr $ra
     nop

# @routine battle 800DB834 RestorePictureUnderTargetHand
# WHAT IT DOES: Puts back the part of the shown picture that the hand has covered.
# HOW: Draws the kept part at the old place, on black ground.
# Entry: the drawing list, the place where the hand was. Exit: the packets at the list's beginning.
.section .text.RestorePictureUnderTargetHand, "ax", @progbits
.globl RestorePictureUnderTargetHand
RestorePictureUnderTargetHand:
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    addiu $sp, $sp, -0x58
    sw $s1, 0x3C($sp)
    addu $s1, $a0, $zero
    sw $s5, 0x4C($sp)
    addu $s5, $a1, $zero
    sw $s4, 0x48($sp)
    addu $s4, $a2, $zero
    sw $ra, 0x50($sp)
    sw $s3, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s0, 0x38($sp)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    ori $v1, $zero, 0x4
    lui $at, %hi(D_800F5633)
    addiu $at, $at, %lo(D_800F5633)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    ori $a1, $zero, 0x1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    ori $v1, $zero, 0x64
    lui $at, %hi(D_800F5637)
    addiu $at, $at, %lo(D_800F5637)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v0, %hi(menu_buffer_side)
    lw $v0, %lo(menu_buffer_side)($v0)
    lui $s0, %hi(restored_picture_sprites)
    addiu $s0, $s0, %lo(restored_picture_sprites)
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal SetShadeTex
     addu $a0, $a0, $s0
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    ori $v1, $zero, 0x2
    lui $at, %hi(D_800F563C)
    addiu $at, $at, %lo(D_800F563C)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    ori $a0, $zero, 0xA6
    lui $at, %hi(D_800F5638)
    addiu $at, $at, %lo(D_800F5638)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800F563A)
    addiu $at, $at, %lo(D_800F563A)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lui $v1, %hi(battle_frame_side)
    lw $v1, %lo(battle_frame_side)($v1)
    nop
    beq $v1, $zero, .L800DB950
     sll $v0, $v0, 2
    ori $a0, $zero, 0x96
.L800DB950:
    lui $s2, 0xFF
    ori $s2, $s2, 0xFFFF
    ori $t0, $zero, 0x18
    ori $a3, $zero, 0x10
    lui $at, %hi(D_800F563D)
    addiu $at, $at, %lo(D_800F563D)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $a1, %hi(menu_buffer_side)
    lw $a1, %lo(menu_buffer_side)($a1)
    lui $s3, 0xFF00
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_800F5640)
    addiu $at, $at, %lo(D_800F5640)
    addu $at, $at, $v1
    sh $t0, 0x0($at)
    lui $at, %hi(D_800F5642)
    addiu $at, $at, %lo(D_800F5642)
    addu $at, $at, $v1
    sh $a3, 0x0($at)
    addu $v1, $v1, $s0
    lw $a0, 0x0($v1)
    lw $v0, 0x0($s1)
    and $a0, $a0, $s3
    and $v0, $v0, $s2
    or $a0, $a0, $v0
    sw $a0, 0x0($v1)
    lw $v0, 0x0($s1)
    and $v1, $v1, $s2
    and $v0, $v0, $s3
    or $v0, $v0, $v1
    sw $v0, 0x0($s1)
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 5
    ori $v1, $zero, 0x3
    lui $at, %hi(D_800F56AB)
    addiu $at, $at, %lo(D_800F56AB)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    ori $v1, $zero, 0x60
    lui $at, %hi(D_800F56AF)
    addiu $at, $at, %lo(D_800F56AF)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    lui $a2, %hi(D_800F56A8)
    addiu $a2, $a2, %lo(D_800F56A8)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $a2
    sb $zero, 0x4($v0)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    sh $zero, 0x8($v0)
    sh $zero, 0xA($v0)
    sh $t0, 0xC($v0)
    sh $a3, 0xE($v0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $a2
    sb $zero, 0x5($v0)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $a2
    sb $zero, 0x6($v0)
    lui $v0, %hi(menu_buffer_side)
    lw $v0, %lo(menu_buffer_side)($v0)
    addu $a0, $s1, $zero
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 5
    jal AddPrim
     addu $a1, $a1, $a2
    sll $v0, $s4, 16
    sra $a2, $v0, 16
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    lui $s4, %hi(target_hand_environments)
    addiu $s4, $s4, %lo(target_hand_environments)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a0, $v0, $s4
    sll $v0, $s5, 16
    lui $v1, %hi(battle_frame_side)
    lw $v1, %lo(battle_frame_side)($v1)
    nop
    bne $v1, $zero, .L800DBB00
     sra $a1, $v0, 16
    addiu $a2, $a2, 0xF0
.L800DBB00:
    ori $a3, $zero, 0x18
    ori $v0, $zero, 0x10
    jal SetDefDrawEnv
     sw $v0, 0x10($sp)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    ori $a0, $zero, 0x2
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5930)
    addiu $at, $at, %lo(D_800F5930)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    addu $a1, $zero, $zero
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    ori $v1, $zero, 0x1
    lui $at, %hi(D_800F592F)
    addiu $at, $at, %lo(D_800F592F)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $a3, %hi(battle_frame_side)
    lw $a3, %lo(battle_frame_side)($a3)
    addu $a2, $zero, $zero
    sltu $a3, $zero, $a3
    jal GetTPage
     sll $a3, $a3, 8
    lui $a1, %hi(menu_buffer_side)
    lw $a1, %lo(menu_buffer_side)($a1)
    lui $s0, %hi(restored_picture_areas)
    addiu $s0, $s0, %lo(restored_picture_areas)
    sll $a0, $a1, 6
    addu $a0, $a0, $s0
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_800F592C)
    addiu $at, $at, %lo(D_800F592C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal SetDrawEnv
     addu $a1, $v1, $s4
    lui $v1, %hi(menu_buffer_side)
    lw $v1, %lo(menu_buffer_side)($v1)
    lw $v0, 0x0($s1)
    sll $v1, $v1, 6
    addu $v1, $v1, $s0
    lw $a0, 0x0($v1)
    and $v0, $v0, $s2
    and $a0, $a0, $s3
    or $a0, $a0, $v0
    sw $a0, 0x0($v1)
    lw $v0, 0x0($s1)
    and $v1, $v1, $s2
    and $v0, $v0, $s3
    or $v0, $v0, $v1
    sw $v0, 0x0($s1)
    lw $ra, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine battle 800DBC34 PointAtActorLow
# WHAT IT DOES: Points at a unit with the hand.
# HOW: The hand stands on the side that the unit faces. While an effect runs or the target is not allowed, the hand
#      waits in the lower left corner and blinks between two pictures. The list is drawn from its end: first the old
#      place is put back, then the new one is kept, then the hand is drawn. Nothing of that is done outside the stage.
# Entry: the drawing list, the unit. Exit: the place in target_hand_x and target_hand_y.
.section .text.PointAtActorLow, "ax", @progbits
.globl PointAtActorLow
PointAtActorLow:
    addiu $sp, $sp, -0x38
    sw $s3, 0x2C($sp)
    addu $s3, $a0, $zero
    sw $ra, 0x30($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    lui $a2, %hi(D_800A0E48)
    addiu $a2, $a2, %lo(D_800A0E48)
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    lwl $v1, 0x7($a2)
    lwr $v1, 0x4($a2)
    swl $v0, 0x1B($sp)
    swr $v0, 0x18($sp)
    swl $v1, 0x1F($sp)
    swr $v1, 0x1C($sp)
    sll $v0, $a1, 16
    sra $a0, $v0, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CF8)
    addiu $at, $at, %lo(D_80151CF8)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800DBCDC
     sll $v0, $a0, 3
    lui $at, %hi(actorScreenPlaces)
    addiu $at, $at, %lo(actorScreenPlaces)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(target_hand_picture)
    sh $v0, %lo(target_hand_picture)($at)
    j .L800DBCF4
     addiu $s0, $v1, -0x18
.L800DBCDC:
    lui $at, %hi(actorScreenPlaces)
    addiu $at, $at, %lo(actorScreenPlaces)
    addu $at, $at, $v0
    lhu $s0, 0x0($at)
    lui $at, %hi(target_hand_picture)
    sh $zero, %lo(target_hand_picture)($at)
.L800DBCF4:
    addiu $v0, $zero, -0x2
    and $s0, $s0, $v0
    sll $v1, $a1, 16
    sra $v1, $v1, 13
    lui $at, %hi(D_80151AFA)
    addiu $at, $at, %lo(D_80151AFA)
    addu $at, $at, $v1
    lhu $s1, 0x0($at)
    lui $v1, %hi(cinematicEffectActive)
    lbu $v1, %lo(cinematicEffectActive)($v1)
    nop
    bne $v1, $zero, .L800DBD3C
     and $s1, $s1, $v0
    lui $v0, %hi(targetNotAllowed)
    lh $v0, %lo(targetNotAllowed)($v0)
    nop
    beq $v0, $zero, .L800DBD6C
     nop
.L800DBD3C:
    ori $s0, $zero, 0x20
    lui $v0, %hi(battleMenuFrame)
    lw $v0, %lo(battleMenuFrame)($v0)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L800DBD60
     ori $s1, $zero, 0x86
    j .L800DBD64
     ori $v0, $zero, 0x2
.L800DBD60:
    ori $v0, $zero, 0x1
.L800DBD64:
    lui $at, %hi(target_hand_picture)
    sh $v0, %lo(target_hand_picture)($at)
.L800DBD6C:
    lui $v0, %hi(target_hand_drawn)
    lw $v0, %lo(target_hand_drawn)($v0)
    nop
    bne $v0, $zero, .L800DBDFC
     andi $v0, $s0, 0xFFFF
    sltiu $v0, $v0, 0x128
    beq $v0, $zero, .L800DBDC8
     addiu $v0, $s1, -0x10
    sltiu $s2, $v0, 0x96
    beq $s2, $zero, .L800DBDC8
     addu $a0, $s3, $zero
    sll $a1, $s0, 16
    sra $a1, $a1, 16
    sll $a2, $s1, 16
    jal DrawTargetHandSprite
     sra $a2, $a2, 16
    beq $s2, $zero, .L800DBDC8
     addu $a0, $s3, $zero
    sll $a1, $s0, 16
    sra $a1, $a1, 16
    sll $a2, $s1, 16
    jal KeepPictureUnderTargetHand
     sra $a2, $a2, 16
.L800DBDC8:
    sll $v0, $s0, 16
    sra $v0, $v0, 16
    lui $at, %hi(target_hand_x)
    sw $v0, %lo(target_hand_x)($at)
    sll $v0, $s1, 16
    sra $v0, $v0, 16
    lui $at, %hi(target_hand_y)
    sw $v0, %lo(target_hand_y)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(target_hand_drawn)
    sw $v0, %lo(target_hand_drawn)($at)
    j .L800DBEA0
     nop
.L800DBDFC:
    sltiu $v0, $v0, 0x128
    beq $v0, $zero, .L800DBE44
     addiu $v0, $s1, -0x10
    sltiu $s2, $v0, 0x96
    beq $s2, $zero, .L800DBE44
     addu $a0, $s3, $zero
    sll $a1, $s0, 16
    sra $a1, $a1, 16
    sll $a2, $s1, 16
    jal DrawTargetHandSprite
     sra $a2, $a2, 16
    beq $s2, $zero, .L800DBE44
     addu $a0, $s3, $zero
    sll $a1, $s0, 16
    sra $a1, $a1, 16
    sll $a2, $s1, 16
    jal KeepPictureUnderTargetHand
     sra $a2, $a2, 16
.L800DBE44:
    lui $a1, %hi(target_hand_x)
    lw $a1, %lo(target_hand_x)($a1)
    nop
    sltiu $v0, $a1, 0x128
    beq $v0, $zero, .L800DBE84
     sll $v0, $s0, 16
    lui $a2, %hi(target_hand_y)
    lw $a2, %lo(target_hand_y)($a2)
    nop
    addiu $v0, $a2, -0x10
    sltiu $v0, $v0, 0x96
    beq $v0, $zero, .L800DBE84
     sll $v0, $s0, 16
    jal RestorePictureUnderTargetHand
     addu $a0, $s3, $zero
    sll $v0, $s0, 16
.L800DBE84:
    sra $v0, $v0, 16
    lui $at, %hi(target_hand_x)
    sw $v0, %lo(target_hand_x)($at)
    sll $v0, $s1, 16
    sra $v0, $v0, 16
    lui $at, %hi(target_hand_y)
    sw $v0, %lo(target_hand_y)($at)
.L800DBEA0:
    lw $ra, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine battle 800DBEC0 DrawTargetHandLow
# WHAT IT DOES: Points at a unit with the hand.
# HOW: Hands on to the routine before it.
# Entry: the drawing list, the unit. Exit: as there.
.section .text.DrawTargetHandLow, "ax", @progbits
.globl DrawTargetHandLow
DrawTargetHandLow:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $a1, $a1, 16
    jal PointAtActorLow
     sra $a1, $a1, 16
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800DBEE4 DrawBattleTargetPointerLow
# WHAT IT DOES: Draws the hand at the target while one is chosen.
# HOW: When no target is chosen any more and the hand is still to be taken away, only what it covered is put back.
# Entry: the drawing list. Exit: the packets at the list's beginning.
.section .text.DrawBattleTargetPointerLow, "ax", @progbits
.globl DrawBattleTargetPointerLow
DrawBattleTargetPointerLow:
    lui $v0, %hi(battleInputWindow)
    lh $v0, %lo(battleInputWindow)($v0)
    addiu $sp, $sp, -0x18
    bne $v0, $zero, .L800DBF10
     sw $ra, 0x10($sp)
    lui $a1, %hi(pointedActor)
    lbu $a1, %lo(pointedActor)($a1)
    jal DrawTargetHandLow
     nop
    j .L800DBF60
     nop
.L800DBF10:
    lui $v0, %hi(pointerNeedsErase)
    lh $v0, %lo(pointerNeedsErase)($v0)
    nop
    beq $v0, $zero, .L800DBF60
     nop
    lui $a1, %hi(target_hand_x)
    lw $a1, %lo(target_hand_x)($a1)
    nop
    sltiu $v0, $a1, 0x128
    beq $v0, $zero, .L800DBF60
     nop
    lui $a2, %hi(target_hand_y)
    lw $a2, %lo(target_hand_y)($a2)
    nop
    addiu $v0, $a2, -0x10
    sltiu $v0, $v0, 0x96
    beq $v0, $zero, .L800DBF60
     nop
    jal RestorePictureUnderTargetHand
     nop
.L800DBF60:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800DBF98 ClearBattlePointerValue
# WHAT IT DOES: Clears a value of the pointer. Nothing is known to call it.
# HOW: Sets it to 0.
# Entry: nothing. Exit: clearedMenuValueH.
.section .text.ClearBattlePointerValue, "ax", @progbits
.globl ClearBattlePointerValue
ClearBattlePointerValue:
    lui $at, %hi(clearedMenuValueH)
    sh $zero, %lo(clearedMenuValueH)($at)
    jr $ra
     nop
