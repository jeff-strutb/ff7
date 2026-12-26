# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kujata 801B3DE4 RunKjataSpark
# WHAT IT DOES: Shows one spark where a bolt strikes, picture by picture.
# HOW: The picture faces the camera, has the size the task was given and is drawn 1000 nearer than its place. One
#      picture is shown for each frame; while the battle is paused it stays the same.
# Entry: nothing. Exit: the task ends after the last picture.
.section .text.RunKjataSpark, "ax", @progbits
.globl RunKjataSpark
RunKjataSpark:
    addiu $sp, $sp, -0x18
    addiu $a2, $zero, -0x3E8
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x14($s0)
    jal PlaceKjataBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801F00A0)
    addiu $v1, $v1, %lo(D_801F00A0)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x2($s0)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    ori $v0, $v0, 0x8000
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B3E94
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801DDC58)
    lbu $v1, %lo(D_801DDC58)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B3E94
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B3E94:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_kujata 801B3EA8 DrawKjataLightning
# WHAT IT DOES: Draws all pieces of the lightning.
# HOW: Works out where each piece ends and draws a quad from the end of the one it hangs on. A piece that has struck
#      throws a spark in every third frame.
# Entry: nothing. Exit: the packet pointer moves on.
.section .text.DrawKjataLightning, "ax", @progbits
.globl DrawKjataLightning
DrawKjataLightning:
    addiu $sp, $sp, -0x508
    sw $s0, 0x4E0($sp)
    lui $s0, %hi(summon_view)
    addiu $s0, $s0, %lo(summon_view)
    sw $s2, 0x4E8($sp)
    lui $s2, %hi(battle_packet_pointer)
    lw $s2, %lo(battle_packet_pointer)($s2)
    addu $a0, $s0, $zero
    sw $ra, 0x500($sp)
    sw $s7, 0x4FC($sp)
    sw $s6, 0x4F8($sp)
    sw $s5, 0x4F4($sp)
    sw $s4, 0x4F0($sp)
    sw $s3, 0x4EC($sp)
    jal SetRotMatrix
     sw $s1, 0x4E4($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s6, %hi(lightning_pieces)
    addiu $s6, $s6, %lo(lightning_pieces)
    lui $v0, %hi(lightning_piece_count)
    lw $v0, %lo(lightning_piece_count)($v0)
    nop
    blez $v0, .L801B4280
     addu $s5, $zero, $zero
    addiu $s3, $sp, 0x28
    addu $s7, $s3, $zero
    addiu $s1, $s6, 0x3
    addiu $s4, $s2, 0x24
.L801B3F1C:
    lh $a0, 0x5($s1)
    jal rsin
     nop
    lh $a0, 0x7($s1)
    jal rsin
     addu $s0, $v0, $zero
    lh $a0, 0x1($s1)
    nop
    mult $s0, $a0
    mflo $v1
    mult $v0, $a0
    lhu $a0, 0x9($s1)
    sra $v1, $v1, 12
    addu $a0, $a0, $v1
    mflo $v0
    sra $v0, $v0, 12
    addu $a0, $a0, $v0
    sh $a0, 0x0($s3)
    lhu $v0, 0xB($s1)
    nop
    sh $v0, 0x2($s3)
    lh $a0, 0x5($s1)
    jal rcos
     nop
    lh $a0, 0x7($s1)
    jal rcos
     addu $s0, $v0, $zero
    lh $a0, 0x1($s1)
    nop
    mult $s0, $a0
    mflo $v1
    mult $v0, $a0
    lhu $a0, 0xD($s1)
    sra $v1, $v1, 12
    addu $a0, $a0, $v1
    mflo $v0
    sra $v0, $v0, 12
    addu $a0, $a0, $v0
    sh $a0, 0x4($s3)
    lbu $a2, 0x0($s6)
    nop
    beq $a2, $zero, .L801B4178
     sll $a2, $a2, 3
    addu $a2, $s7, $a2
    lhu $v0, 0x3($s1)
    lhu $v1, 0x0($a2)
    lui $a0, %hi(lightning_draw_work)
    lw $a0, %lo(lightning_draw_work)($a0)
    sll $v0, $v0, 16
    sra $a1, $v0, 16
    srl $v0, $v0, 31
    addu $a1, $a1, $v0
    sra $a1, $a1, 1
    subu $v1, $v1, $a1
    sh $v1, 0x0($a0)
    lhu $v0, 0x3($s1)
    nop
    addu $v1, $v1, $v0
    sh $v1, 0x8($a0)
    lhu $v0, 0x2($a2)
    nop
    sh $v0, 0xA($a0)
    sh $v0, 0x2($a0)
    lhu $v0, 0x4($a2)
    nop
    sh $v0, 0xC($a0)
    sh $v0, 0x4($a0)
    lhu $v0, 0x3($s1)
    lhu $a1, 0x0($s3)
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    subu $a1, $a1, $v1
    sh $a1, 0x10($a0)
    lhu $v0, 0x3($s1)
    addiu $a3, $a0, 0x18
    addu $a1, $a1, $v0
    sh $a1, 0x18($a0)
    lhu $v0, 0x2($s3)
    addiu $a2, $a0, 0x10
    sh $v0, 0x1A($a0)
    sh $v0, 0x12($a0)
    lhu $v0, 0x4($s3)
    addiu $a1, $a0, 0x8
    sh $v0, 0x1C($a0)
    sh $v0, 0x14($a0)
    addiu $v0, $s2, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $s2, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s2, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s2, 0x20
    sw $v0, 0x1C($sp)
    addiu $v0, $a0, 0x54
    sw $v0, 0x20($sp)
    addiu $v0, $a0, 0x58
    jal RotAverage4
     sw $v0, 0x24($sp)
    lui $a2, %hi(lightning_draw_work)
    lw $a2, %lo(lightning_draw_work)($a2)
    nop
    sw $v0, 0x50($a2)
    lw $v0, 0x58($a2)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B4178
     lui $v1, 0x2E80
    ori $v1, $v1, 0x8080
    lbu $a0, -0x2($s1)
    lui $v0, 0x900
    sw $v0, 0x0($s2)
    sw $v1, -0x20($s4)
    sll $a0, $a0, 3
    lui $at, %hi(lightning_pictures)
    addiu $at, $at, %lo(lightning_pictures)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    lui $v1, 0x7808
    or $v0, $v0, $v1
    sw $v0, -0x18($s4)
    lui $at, %hi(D_801F00B6)
    addiu $at, $at, %lo(D_801F00B6)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    lui $v1, 0x2C
    or $v0, $v0, $v1
    sw $v0, -0x10($s4)
    lui $at, %hi(D_801F00B8)
    addiu $at, $at, %lo(D_801F00B8)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addu $a1, $s2, $zero
    sh $v0, -0x8($s4)
    lui $at, %hi(D_801F00BA)
    addiu $at, $at, %lo(D_801F00BA)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addiu $s2, $s2, 0x28
    sh $v0, 0x0($s4)
    addiu $s4, $s4, 0x28
    lw $a0, 0x50($a2)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
.L801B4178:
    lbu $v0, 0x0($s1)
    nop
    beq $v0, $zero, .L801B4260
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B4260
     lui $v0, 0xAAAA
    lbu $a0, 0x0($s1)
    ori $v0, $v0, 0xAAAB
    andi $a0, $a0, 0x7F
    multu $a0, $v0
    mfhi $v1
    srl $v1, $v1, 1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    andi $a0, $a0, 0xFF
    bne $a0, $zero, .L801B424C
     nop
    lui $a0, %hi(RunKjataSpark)
    addiu $a0, $a0, %lo(RunKjataSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $a2, %hi(lightning_draw_work)
    lw $a2, %lo(lightning_draw_work)($a2)
    lui $a1, %hi(effect_tasks)
    addiu $a1, $a1, %lo(effect_tasks)
    lh $v1, 0x10($a2)
    lh $a0, 0x18($a2)
    addu $s0, $v0, $a1
    addu $v1, $v1, $a0
    srl $v0, $v1, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    sh $v1, 0x4($s0)
    lhu $v0, 0x12($a2)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x14($a2)
    jal func_80042DA8
     sh $v0, 0x8($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B423C
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B423C:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x6000
    sh $v0, 0x14($s0)
.L801B424C:
    lbu $v0, 0x0($s1)
    nop
    addiu $v0, $v0, 0x1
    ori $v0, $v0, 0x80
    sb $v0, 0x0($s1)
.L801B4260:
    addiu $s1, $s1, 0x14
    addiu $s6, $s6, 0x14
    lui $v0, %hi(lightning_piece_count)
    lw $v0, %lo(lightning_piece_count)($v0)
    addiu $s5, $s5, 0x1
    slt $v0, $s5, $v0
    bne $v0, $zero, .L801B3F1C
     addiu $s3, $s3, 0x8
.L801B4280:
    lui $at, %hi(battle_packet_pointer)
    sw $s2, %lo(battle_packet_pointer)($at)
    lw $ra, 0x500($sp)
    lw $s7, 0x4FC($sp)
    lw $s6, 0x4F8($sp)
    lw $s5, 0x4F4($sp)
    lw $s4, 0x4F0($sp)
    lw $s3, 0x4EC($sp)
    lw $s2, 0x4E8($sp)
    lw $s1, 0x4E4($sp)
    lw $s0, 0x4E0($sp)
    addiu $sp, $sp, 0x508
    jr $ra
     nop

# @routine m_kujata 801B42B8 SwingKjataLightning
# WHAT IT DOES: Lets the lightning swing.
# HOW: Goes backwards through the pieces. The first piece of a bolt gets a new swing by chance, every other one takes that
#      of the piece it hangs on, a little wider.
# Entry: nothing. Exit: nothing.
.section .text.SwingKjataLightning, "ax", @progbits
.globl SwingKjataLightning
SwingKjataLightning:
    addiu $sp, $sp, -0x30
    sw $s3, 0x24($sp)
    addu $s3, $zero, $zero
    lui $v0, %hi(lightning_piece_count)
    lw $v0, %lo(lightning_piece_count)($v0)
    lui $a0, %hi(lightning_pieces)
    addiu $a0, $a0, %lo(lightning_pieces)
    sw $ra, 0x28($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    blez $v0, .L801B4550
     addu $s2, $v1, $a0
    addiu $s1, $s2, 0x1
    addiu $s2, $s2, -0x14
.L801B4300:
    lbu $v0, 0x0($s2)
    nop
    bne $v0, $zero, .L801B44D8
     addiu $s1, $s1, -0x14
    lbu $v1, 0x1($s1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(lightning_trunks)
    addiu $v1, $v1, %lo(lightning_trunks)
    jal func_80042DA8
     addu $s0, $v0, $v1
    addu $v1, $v0, $zero
    lhu $v0, 0x0($s0)
    addu $a0, $v1, $zero
    bgez $v1, .L801B434C
     addiu $a1, $v0, -0x100
    addiu $a0, $v1, 0x1FF
.L801B434C:
    sra $v0, $a0, 9
    sll $v0, $v0, 9
    subu $v0, $v1, $v0
    addu $v0, $a1, $v0
    jal func_80042DA8
     sh $v0, 0x0($s0)
    addu $v1, $v0, $zero
    lhu $v0, 0x2($s0)
    addu $a0, $v1, $zero
    bgez $v1, .L801B437C
     addiu $a1, $v0, -0x100
    addiu $a0, $v1, 0x1FF
.L801B437C:
    sra $v0, $a0, 9
    sll $v0, $v0, 9
    subu $v0, $v1, $v0
    addu $v0, $a1, $v0
    jal func_80042DA8
     sh $v0, 0x2($s0)
    addu $v1, $v0, $zero
    lhu $v0, 0x6($s0)
    addu $a0, $v1, $zero
    bgez $v1, .L801B43AC
     addiu $a1, $v0, -0x100
    addiu $a0, $v1, 0x1FF
.L801B43AC:
    sra $v0, $a0, 9
    sll $v0, $v0, 9
    subu $v0, $v1, $v0
    addu $v0, $a1, $v0
    sll $a0, $v0, 16
    sra $a0, $a0, 16
    jal rsin
     sh $v0, 0x6($s0)
    sll $v0, $v0, 8
    lhu $v1, 0x4($s0)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0x4($s0)
    addu $v1, $v0, $zero
    lhu $v0, 0xA($s0)
    addu $a0, $v1, $zero
    bgez $v1, .L801B43FC
     addiu $a1, $v0, -0x10
    addiu $a0, $v1, 0x1F
.L801B43FC:
    sra $v0, $a0, 5
    sll $v0, $v0, 5
    subu $v0, $v1, $v0
    addu $v0, $a1, $v0
    sll $a0, $v0, 16
    sra $a0, $a0, 16
    jal rsin
     sh $v0, 0xA($s0)
    sll $v0, $v0, 8
    lhu $v1, 0x8($s0)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0x8($s0)
    andi $v0, $v0, 0xF
    sb $v0, 0x0($s1)
    lh $a0, 0x0($s0)
    jal rsin
     nop
    sll $v0, $v0, 8
    lhu $v1, 0x7($s1)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x7($s1)
    lh $a0, 0x2($s0)
    jal rsin
     nop
    sll $v0, $v0, 8
    lhu $v1, 0x9($s1)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x9($s1)
    lh $a0, 0x4($s0)
    jal rsin
     nop
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    sra $v1, $v1, 12
    addiu $v1, $v1, 0xFA
    sh $v1, 0x3($s1)
    lh $a0, 0x8($s0)
    jal rsin
     nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x546
    j .L801B4538
     sh $v0, 0x5($s1)
.L801B44D8:
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(lightning_pieces)
    addiu $v0, $v0, %lo(lightning_pieces)
    addu $a0, $a0, $v0
    lhu $v0, 0x8($a0)
    nop
    sh $v0, 0x7($s1)
    lhu $v0, 0xA($a0)
    nop
    sh $v0, 0x9($s1)
    lhu $v0, 0x4($a0)
    lbu $v1, 0x0($s1)
    addiu $v0, $v0, 0x64
    sh $v0, 0x3($s1)
    lhu $v0, 0x6($a0)
    nop
    sh $v0, 0x5($s1)
    lbu $v0, 0x1($a0)
    andi $v1, $v1, 0x10
    andi $v0, $v0, 0xF
    or $v1, $v1, $v0
    sb $v1, 0x0($s1)
.L801B4538:
    lui $v0, %hi(lightning_piece_count)
    lw $v0, %lo(lightning_piece_count)($v0)
    addiu $s3, $s3, 0x1
    slt $v0, $s3, $v0
    bne $v0, $zero, .L801B4300
     addiu $s2, $s2, -0x14
.L801B4550:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_kujata 801B4570 GrowKjataLightning
# WHAT IT DOES: Lets one bolt grow, two pieces in a frame, until it has fourteen.
# HOW: The task's state is the piece the next one hangs on. After some pieces the bolt forks: the task climbs back by a
#      chance number of pieces and goes on from there in a new direction, so that the old end stays as a twig. The end
#      that is reached with ten pieces strikes and throws sparks.
# Entry: nothing. Exit: the task ends itself.
.section .text.GrowKjataLightning, "ax", @progbits
.globl GrowKjataLightning
GrowKjataLightning:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B4B64
     addu $s0, $v0, $v1
    lui $v1, %hi(lightning_piece_count)
    lw $v1, %lo(lightning_piece_count)($v1)
    lh $a0, 0x2($s0)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(lightning_pieces)
    addiu $v1, $v1, %lo(lightning_pieces)
    bne $a0, $zero, .L801B46FC
     addu $s3, $v0, $v1
    jal func_80042DA8
     sb $zero, 0x0($s3)
    andi $v0, $v0, 0xF
    addiu $v0, $v0, 0x10
    sb $v0, 0x1($s3)
    lui $v0, %hi(lightning_trunk_count)
    lbu $v0, %lo(lightning_trunk_count)($v0)
    nop
    sb $v0, 0x2($s3)
    lhu $v0, 0x4($s0)
    nop
    sh $v0, 0xC($s3)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0xE($s3)
    lhu $v0, 0x8($s0)
    sh $zero, 0xA($s3)
    sh $zero, 0x8($s3)
    jal func_80042DA8
     sh $v0, 0x10($s3)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x4($s3)
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    mult $v0, $v1
    sra $a0, $v0, 31
    sb $zero, 0x3($s3)
    lui $a2, %hi(lightning_piece_count)
    lw $a2, %lo(lightning_piece_count)($a2)
    lui $a1, %hi(lightning_trunk_count)
    lw $a1, %lo(lightning_trunk_count)($a1)
    addiu $v1, $a2, 0x1
    lui $at, %hi(lightning_piece_count)
    sw $v1, %lo(lightning_piece_count)($at)
    addiu $v1, $a1, 0x1
    lui $at, %hi(lightning_trunk_count)
    sw $v1, %lo(lightning_trunk_count)($at)
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x4B0
    sh $v0, 0x6($s3)
    addiu $s3, $s3, 0x14
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $v1, %hi(lightning_trunks)
    addiu $v1, $v1, %lo(lightning_trunks)
    addu $v0, $v0, $v1
    sh $zero, 0x2($v0)
    sh $zero, 0x0($v0)
    sh $zero, 0x6($v0)
    sh $zero, 0xA($v0)
    sh $a2, 0x0($s0)
.L801B46FC:
    addu $s2, $zero, $zero
    addiu $s1, $s3, 0x3
.L801B4704:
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
    lbu $v1, 0x0($s0)
    sra $v0, $v0, 3
    sh $v0, 0x10($s0)
    jal func_80042DA8
     sb $v1, 0x0($s3)
    andi $v0, $v0, 0xF
    ori $v0, $v0, 0x10
    sb $v0, -0x2($s1)
    lhu $v0, 0x4($s0)
    nop
    sh $v0, 0x9($s1)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0xB($s1)
    lhu $v0, 0x8($s0)
    sh $zero, 0x7($s1)
    sh $zero, 0x5($s1)
    jal func_80042DA8
     sh $v0, 0xD($s1)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x1($s1)
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    mult $v0, $v1
    sra $a0, $v0, 31
    sb $zero, 0x0($s1)
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x4B0
    sh $v0, 0x3($s1)
    lh $v0, 0x0($s0)
    nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_801F0511)
    addiu $at, $at, %lo(D_801F0511)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0xF
    lui $at, %hi(D_801F0511)
    addiu $at, $at, %lo(D_801F0511)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $a0, %hi(lightning_piece_count)
    lw $a0, %lo(lightning_piece_count)($a0)
    lhu $v0, 0x2($s0)
    addiu $v1, $a0, 0x1
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xE
    lui $at, %hi(lightning_piece_count)
    sw $v1, %lo(lightning_piece_count)($at)
    bne $v0, $zero, .L801B4898
     sh $a0, 0x0($s0)
    addiu $v0, $zero, -0x1
    j .L801B4B64
     sh $v0, 0x0($s0)
.L801B4898:
    lhu $v0, 0x16($s0)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x16($s0)
    sll $v0, $v0, 16
    bne $v0, $zero, .L801B4B50
     ori $v0, $zero, 0xA
    lh $v1, 0x2($s0)
    nop
    bne $v1, $v0, .L801B48D4
     ori $v0, $zero, 0x80
    lbu $v1, -0x2($s1)
    sb $v0, 0x0($s1)
    andi $v1, $v1, 0xF
    sb $v1, -0x2($s1)
.L801B48D4:
    jal func_80042DA8
     addu $s2, $zero, $zero
    lh $a0, 0x2($s0)
    ori $v1, $zero, 0xE
    subu $v1, $v1, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B48F8
     nop
    break 7
.L801B48F8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B4910
     lui $at, 0x8000
    bne $v0, $at, .L801B4910
     nop
    break 6
.L801B4910:
    mfhi $v1
    nop
    addiu $s4, $v1, 0x1
    addiu $v1, $v1, 0x2
    blez $v1, .L801B4960
     addu $a0, $v1, $zero
.L801B4928:
    lh $v1, 0x0($s0)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(lightning_pieces)
    addiu $at, $at, %lo(lightning_pieces)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    addiu $s2, $s2, 0x1
    sh $v0, 0x0($s0)
    slt $v0, $s2, $a0
    bne $v0, $zero, .L801B4928
     nop
.L801B4960:
    lh $v1, 0x0($s0)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_801F051C)
    addiu $at, $at, %lo(D_801F051C)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    lh $v1, 0x0($s0)
    sh $v0, 0x4($s0)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_801F051E)
    addiu $at, $at, %lo(D_801F051E)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    lh $v1, 0x0($s0)
    sh $v0, 0x6($s0)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_801F0520)
    addiu $at, $at, %lo(D_801F0520)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    lh $v1, 0x0($s0)
    sh $v0, 0x8($s0)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(lightning_pieces)
    addiu $at, $at, %lo(lightning_pieces)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lhu $v1, 0x4($s0)
    lui $at, %hi(D_801F051C)
    addiu $at, $at, %lo(D_801F051C)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    lui $a0, %hi(lightning_grow_work)
    lw $a0, %lo(lightning_grow_work)($a0)
    subu $v1, $v1, $v0
    sh $v1, 0x0($a0)
    lh $v1, 0x0($s0)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(lightning_pieces)
    addiu $at, $at, %lo(lightning_pieces)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lhu $v1, 0x6($s0)
    lui $at, %hi(D_801F051E)
    addiu $at, $at, %lo(D_801F051E)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    subu $v1, $v1, $v0
    sh $v1, 0x2($a0)
    lh $v1, 0x0($s0)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(lightning_pieces)
    addiu $at, $at, %lo(lightning_pieces)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lhu $v1, 0x8($s0)
    lui $at, %hi(D_801F0520)
    addiu $at, $at, %lo(D_801F0520)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    sh $zero, 0x8($a0)
    sh $zero, 0xA($a0)
    subu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0x4($a0)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 7
    lui $a0, %hi(lightning_grow_work)
    lw $a0, %lo(lightning_grow_work)($a0)
    subu $v0, $v0, $v1
    lh $v1, 0x0($a0)
    addiu $v0, $v0, 0x80
    bgez $v1, .L801B4B20
     sh $v0, 0xC($a0)
    subu $v0, $zero, $v0
    sh $v0, 0xC($a0)
.L801B4B20:
    lui $a1, %hi(lightning_grow_work)
    lw $a1, %lo(lightning_grow_work)($a1)
    nop
    addiu $a0, $a1, 0x8
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x10
    lui $a1, %hi(lightning_grow_work)
    lw $a1, %lo(lightning_grow_work)($a1)
    addiu $a2, $s0, 0xC
    jal ApplyMatrixSV
     addiu $a0, $a1, 0x10
    sh $s4, 0x16($s0)
.L801B4B50:
    addiu $s1, $s1, 0x14
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x2
    bne $v0, $zero, .L801B4704
     addiu $s3, $s3, 0x14
.L801B4B64:
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_kujata 801B4B88 StartKjataLightning
# WHAT IT DOES: Starts the bolts, two in a frame.
# HOW: Each one comes from high above the summon and goes out in a direction a good step round from the last one. The
#      task's state is how many are still to come.
# Entry: nothing. Exit: the task ends itself.
.section .text.StartKjataLightning, "ax", @progbits
.globl StartKjataLightning
StartKjataLightning:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B4CF0
     addu $s2, $v0, $v1
    addu $s3, $zero, $zero
.L801B4BC8:
    lui $a0, %hi(GrowKjataLightning)
    addiu $a0, $a0, %lo(GrowKjataLightning)
    jal StartEffectTask
     nop
    sll $s1, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s1, $s1, $v0
    addiu $v0, $zero, -0x2710
    sh $zero, 0x8($s1)
    sh $zero, 0x4($s1)
    jal func_80042DA8
     sh $v0, 0x6($s1)
    lui $v1, %hi(lightning_direction)
    lw $v1, %lo(lightning_direction)($v1)
    andi $v0, $v0, 0x3FF
    addiu $v1, $v1, 0x200
    addu $v1, $v1, $v0
    lui $at, %hi(lightning_direction)
    sw $v1, %lo(lightning_direction)($at)
    jal func_80042DA8
     nop
    lui $v1, 0x5D9F
    ori $v1, $v1, 0x7391
    addu $s0, $v0, $zero
    mult $s0, $v1
    sra $v0, $s0, 31
    lui $a0, %hi(lightning_direction)
    lw $a0, %lo(lightning_direction)($a0)
    mfhi $v1
    sra $v1, $v1, 8
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $s0, $s0, $v0
    jal rsin
     addiu $s0, $s0, 0x64
    mult $s0, $v0
    lui $a0, %hi(lightning_direction)
    lw $a0, %lo(lightning_direction)($a0)
    ori $v0, $zero, 0x3E8
    sh $v0, 0xE($s1)
    mflo $v0
    sra $v0, $v0, 12
    jal rcos
     sh $v0, 0xC($s1)
    mult $s0, $v0
    ori $v0, $zero, 0xA
    sh $v0, 0x16($s1)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x10($s1)
    lhu $v0, 0x0($s2)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x0($s2)
    sll $v0, $v0, 16
    bne $v0, $zero, .L801B4CD4
     addiu $s3, $s3, 0x1
    addiu $v0, $zero, -0x1
    j .L801B4CF0
     sh $v0, 0x0($s2)
.L801B4CD4:
    slti $v0, $s3, 0x2
    bne $v0, $zero, .L801B4BC8
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B4CF0:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_kujata 801B4D10 CutKjataLightning
# WHAT IT DOES: Cuts the lightning into the triangles that will fly to the shell.
# HOW: Every piece gives two triangles. For each one it notes where the piece is, the way out it will have in the shell,
#      which is that of the shell's triangle and a quarter of the piece's place, and its three corners in the texture.
#      The eight numbers at the start are the corners of two flat triangles; nothing known reads them.
# Entry: nothing. Exit: the tables of places, ways and cuts, and the pointers to them.
.section .text.CutKjataLightning, "ax", @progbits
.globl CutKjataLightning
CutKjataLightning:
    addiu $sp, $sp, -0x518
    lui $v0, %hi(shell_ways)
    addiu $v0, $v0, %lo(shell_ways)
    sw $s3, 0x4FC($sp)
    addu $s3, $v0, $zero
    addiu $v0, $s3, 0x8C0
    sw $v0, 0x4C0($sp)
    addiu $v0, $s3, 0x2300
    sw $fp, 0x510($sp)
    addu $fp, $v0, $zero
    lui $a2, %hi(lightning_pieces)
    addiu $a2, $a2, %lo(lightning_pieces)
    sw $a2, 0x4D0($sp)
    lui $a2, %hi(shell_normals)
    lw $a2, %lo(shell_normals)($a2)
    lui $v1, %hi(lightning_piece_count)
    lw $v1, %lo(lightning_piece_count)($v1)
    addiu $v0, $zero, -0x258
    lui $at, %hi(kjata_unused_number_b)
    sh $v0, %lo(kjata_unused_number_b)($at)
    ori $v0, $zero, 0x258
    lui $at, %hi(kjata_unused_number_d)
    sh $v0, %lo(kjata_unused_number_d)($at)
    addiu $v0, $zero, -0x3E8
    lui $at, %hi(kjata_unused_number_e)
    sh $v0, %lo(kjata_unused_number_e)($at)
    sw $a2, 0x4C8($sp)
    lw $a2, 0x4C0($sp)
    addiu $v0, $zero, -0x1F4
    sw $ra, 0x514($sp)
    sw $s7, 0x50C($sp)
    sw $s6, 0x508($sp)
    sw $s5, 0x504($sp)
    sw $s4, 0x500($sp)
    sw $s2, 0x4F8($sp)
    sw $s1, 0x4F4($sp)
    sw $s0, 0x4F0($sp)
    sw $zero, 0x4D8($sp)
    lui $at, %hi(kjata_unused_number_a)
    sh $zero, %lo(kjata_unused_number_a)($at)
    lui $at, %hi(kjata_unused_number_c)
    sh $zero, %lo(kjata_unused_number_c)($at)
    lui $at, %hi(kjata_unused_number_f)
    sh $v0, %lo(kjata_unused_number_f)($at)
    lui $at, %hi(kjata_unused_number_g)
    sh $zero, %lo(kjata_unused_number_g)($at)
    lui $at, %hi(kjata_unused_number_h)
    sh $v0, %lo(kjata_unused_number_h)($at)
    lui $at, %hi(lightning_piece_places)
    sw $s3, %lo(lightning_piece_places)($at)
    lui $at, %hi(lightning_cuts)
    sw $fp, %lo(lightning_cuts)($at)
    lui $at, %hi(shell_piece_ways)
    sw $a2, %lo(shell_piece_ways)($at)
    blez $v1, .L801B4FD8
     nop
    lw $a2, 0x4D0($sp)
    sw $zero, 0x4E8($sp)
    addiu $s1, $a2, 0x10
.L801B4DFC:
    lw $a2, 0x4D0($sp)
    nop
    lbu $v0, 0x0($a2)
    nop
    beq $v0, $zero, .L801B4FA8
     addiu $a2, $a2, 0x14
    addu $s7, $zero, $zero
    lw $a2, 0x4C8($sp)
    lui $s6, %hi(lightning_cut_corners)
    addiu $s6, $s6, %lo(lightning_cut_corners)
    addiu $s5, $a2, 0x4
    lw $a2, 0x4C0($sp)
    addiu $s2, $s3, 0x4
    addiu $s4, $a2, 0x4
.L801B4E34:
    lh $a0, -0x8($s1)
    jal rsin
     nop
    lh $a0, -0x6($s1)
    jal rsin
     addu $s0, $v0, $zero
    lh $v1, -0xC($s1)
    nop
    mult $s0, $v1
    mflo $a0
    mult $v0, $v1
    lhu $v1, -0x4($s1)
    sra $a0, $a0, 12
    addu $v1, $v1, $a0
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x0($s3)
    lhu $v0, -0x2($s1)
    nop
    sh $v0, -0x2($s2)
    lh $a0, -0x8($s1)
    jal rcos
     nop
    lh $a0, -0x6($s1)
    jal rcos
     addu $s0, $v0, $zero
    lh $v1, -0xC($s1)
    nop
    mult $s0, $v1
    mflo $a0
    mult $v0, $v1
    lhu $v1, 0x0($s1)
    sra $a0, $a0, 12
    addu $v1, $v1, $a0
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x0($s2)
    lh $v0, 0x0($s3)
    lw $a2, 0x4C8($sp)
    sra $v0, $v0, 2
    lhu $v1, 0x0($a2)
    lw $a2, 0x4C0($sp)
    addu $v1, $v1, $v0
    sh $v1, 0x0($a2)
    lh $v0, -0x2($s2)
    lhu $v1, -0x2($s5)
    sra $v0, $v0, 2
    addu $v1, $v1, $v0
    sh $v1, -0x2($s4)
    lh $v0, 0x0($s2)
    lhu $v1, 0x0($s5)
    sra $v0, $v0, 2
    addu $v1, $v1, $v0
    sh $v1, 0x0($s4)
    lw $a2, 0x4E8($sp)
    addu $a1, $zero, $zero
    lui $at, %hi(D_801F0511)
    addiu $at, $at, %lo(D_801F0511)
    addu $at, $at, $a2
    lbu $v0, 0x0($at)
    addu $a0, $s6, $zero
    andi $v1, $v0, 0x3
    sll $v1, $v1, 6
    andi $v0, $v0, 0x4
    sll $v0, $v0, 12
    or $v1, $v1, $v0
.L801B4F44:
    lhu $v0, 0x0($a0)
    addiu $a0, $a0, 0x2
    addiu $a1, $a1, 0x1
    addu $v0, $v1, $v0
    sh $v0, 0x0($fp)
    slti $v0, $a1, 0x3
    bne $v0, $zero, .L801B4F44
     addiu $fp, $fp, 0x2
    addiu $s2, $s2, 0x8
    addiu $s3, $s3, 0x8
    addiu $s4, $s4, 0x8
    addiu $s5, $s5, 0x8
    addiu $s6, $s6, 0x6
    lw $a2, 0x4C0($sp)
    addiu $s7, $s7, 0x1
    addiu $a2, $a2, 0x8
    sw $a2, 0x4C0($sp)
    lw $a2, 0x4C8($sp)
    slti $v0, $s7, 0x2
    addiu $a2, $a2, 0x8
    bne $v0, $zero, .L801B4E34
     sw $a2, 0x4C8($sp)
    lw $a2, 0x4D0($sp)
    nop
    addiu $a2, $a2, 0x14
.L801B4FA8:
    sw $a2, 0x4D0($sp)
    lw $a2, 0x4E8($sp)
    addiu $s1, $s1, 0x14
    addiu $a2, $a2, 0x14
    sw $a2, 0x4E8($sp)
    lw $a2, 0x4D8($sp)
    lui $v0, %hi(lightning_piece_count)
    lw $v0, %lo(lightning_piece_count)($v0)
    addiu $a2, $a2, 0x1
    slt $v0, $a2, $v0
    bne $v0, $zero, .L801B4DFC
     sw $a2, 0x4D8($sp)
.L801B4FD8:
    lw $ra, 0x514($sp)
    lw $fp, 0x510($sp)
    lw $s7, 0x50C($sp)
    lw $s6, 0x508($sp)
    lw $s5, 0x504($sp)
    lw $s4, 0x500($sp)
    lw $s3, 0x4FC($sp)
    lw $s2, 0x4F8($sp)
    lw $s1, 0x4F4($sp)
    lw $s0, 0x4F0($sp)
    addiu $sp, $sp, 0x518
    jr $ra
     nop

# @routine m_kujata 801B500C RunKjataLightning
# WHAT IT DOES: Shows the lightning for 45 frames, then for 15 the shell its pieces fly together to.
# HOW: The shell makes half a turn on the way. From the middle on the lightning's texture fades.
# Entry: nothing. Exit: the packet pointer moves on; the task ends itself.
.section .text.RunKjataLightning, "ax", @progbits
.globl RunKjataLightning
RunKjataLightning:
    addiu $sp, $sp, -0x48
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $s0, 0x2($s1)
    nop
    slti $v0, $s0, 0x2D
    beq $v0, $zero, .L801B507C
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B506C
     nop
    jal SwingKjataLightning
     nop
.L801B506C:
    jal DrawKjataLightning
     nop
    j .L801B51D8
     nop
.L801B507C:
    addiu $s0, $s0, -0x2D
    slti $v0, $s0, 0xF
    beq $v0, $zero, .L801B51CC
     nop
    bne $s0, $zero, .L801B509C
     addu $s2, $zero, $zero
    jal CutKjataLightning
     nop
.L801B509C:
    lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $s0, 12
    mult $v1, $v0
    ori $a1, $zero, 0x3C0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $s0, $v0, $v1
    jal EaseKjataValue
     addu $a0, $s0, $zero
    addu $s3, $v0, $zero
    slti $v0, $s0, 0x800
    bne $v0, $zero, .L801B50E0
     nop
    addiu $s2, $s0, -0x800
.L801B50E0:
    lui $a0, %hi(summon_view)
    addiu $a0, $a0, %lo(summon_view)
    lui $a2, %hi(lightning_shell_work)
    lw $a2, %lo(lightning_shell_work)($a2)
    lui $a1, %hi(shell_place)
    addiu $a1, $a1, %lo(shell_place)
    jal CompMatrix
     addiu $a2, $a2, 0x18
    lui $a0, %hi(lightning_shell_work)
    lw $a0, %lo(lightning_shell_work)($a0)
    nop
    addiu $a1, $a0, 0x38
    sh $zero, 0x0($a0)
    sh $s0, 0x2($a0)
    jal RotMatrixYXZ
     sh $zero, 0x4($a0)
    lui $v1, %hi(lightning_shell_work)
    lw $v1, %lo(lightning_shell_work)($v1)
    ori $v0, $zero, 0x1000
    addiu $a0, $v1, 0x38
    addiu $a1, $v1, 0x8
    sw $v0, 0x10($v1)
    sw $v0, 0xC($v1)
    jal ScaleMatrix
     sw $v0, 0x8($v1)
    lui $a0, %hi(shell_request)
    addiu $a0, $a0, %lo(shell_request)
    ori $a2, $zero, 0xC
    sll $v0, $s3, 16
    sra $v0, $v0, 16
    sw $v0, 0x1C($sp)
    sll $v0, $s2, 16
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sra $v0, $v0, 16
    sw $v0, 0x20($sp)
    lui $v0, %hi(lightning_piece_places)
    lw $v0, %lo(lightning_piece_places)($v0)
    lui $a3, %hi(shell_piece_ways)
    lw $a3, %lo(shell_piece_ways)($a3)
    lui $t0, %hi(lightning_cuts)
    lw $t0, %lo(lightning_cuts)($t0)
    lui $v1, %hi(lightning_shell_work)
    lw $v1, %lo(lightning_shell_work)($v1)
    addiu $a1, $a1, 0x70
    sw $v0, 0x10($sp)
    addiu $v0, $v1, 0x18
    sw $a3, 0x14($sp)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $v1, $v1, 0x38
    sw $t0, 0x18($sp)
    sw $v0, 0x24($sp)
    jal DrawKjataLightningShell
     sw $v1, 0x28($sp)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    j .L801B51D8
     nop
.L801B51CC:
    addiu $v0, $zero, -0x1
    j .L801B51FC
     sh $v0, 0x0($s1)
.L801B51D8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B51FC
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B51FC:
    lw $ra, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop
