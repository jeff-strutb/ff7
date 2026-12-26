# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800D5AC0 DivideColourChannels
# WHAT IT DOES: Divides a colour.
# HOW: Red, green and blue each by the number, so the result is the step that takes the colour to nothing.
# Entry: the colour, the number. Exit: the divided colour.
.section .text.DivideColourChannels, "ax", @progbits
.globl DivideColourChannels
DivideColourChannels:
    lui $a2, 0xFF
    and $v0, $a0, $a2
    div $zero, $v0, $a1
    bne $a1, $zero, .L800D5AD8
     nop
    break 7
.L800D5AD8:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L800D5AF0
     lui $at, 0x8000
    bne $v0, $at, .L800D5AF0
     nop
    break 6
.L800D5AF0:
    mflo $v0
    andi $v1, $a0, 0xFF00
    div $zero, $v1, $a1
    bne $a1, $zero, .L800D5B08
     nop
    break 7
.L800D5B08:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L800D5B20
     lui $at, 0x8000
    bne $v1, $at, .L800D5B20
     nop
    break 6
.L800D5B20:
    mflo $v1
    andi $a0, $a0, 0xFF
    div $zero, $a0, $a1
    bne $a1, $zero, .L800D5B38
     nop
    break 7
.L800D5B38:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L800D5B50
     lui $at, 0x8000
    bne $a0, $at, .L800D5B50
     nop
    break 6
.L800D5B50:
    mflo $a0
    and $v0, $v0, $a2
    andi $v1, $v1, 0xFF00
    or $v0, $v0, $v1
    andi $a0, $a0, 0xFF
    jr $ra
     or $v0, $v0, $a0

# @routine battle 800D5B6C DrawTrailPieceTask
# WHAT IT DOES: A task that draws a piece of a trail and lets it fade.
# HOW: The piece is a quad between its own edge and the next one, each in its own colour. In every picture the
#      colour loses a step, and the first point moves an eighth of the way to the second, so the trail grows narrow.
#      It ends when the colour is black.
# Entry: nothing. Exit: nothing. The list of draw tasks calls it.
.section .text.DrawTrailPieceTask, "ax", @progbits
.globl DrawTrailPieceTask
DrawTrailPieceTask:
    addiu $sp, $sp, -0x60
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lw $s3, 0x1C($s1)
    nop
    beq $s3, $zero, .L800D5C70
     nop
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    lui $s2, %hi(battle_packet_pointer)
    lw $s2, %lo(battle_packet_pointer)($s2)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    addiu $a1, $s1, 0xC
    addiu $v0, $sp, 0x28
    sw $v0, 0x20($sp)
    addiu $v0, $sp, 0x2C
    addiu $a2, $s3, 0x4
    addiu $a3, $s3, 0xC
    sw $v0, 0x24($sp)
    addiu $v0, $s2, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $s2, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s2, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s2, 0x20
    jal RotAverage4
     sw $v0, 0x1C($sp)
    addu $a0, $v0, $zero
    lw $v0, 0x2C($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L800D5C70
     lui $v0, 0x800
    addu $a1, $s2, $zero
    sw $v0, 0x0($s2)
    lw $v0, 0x14($s1)
    sra $a0, $a0, 2
    sw $v0, 0xC($s2)
    sw $v0, 0x4($s2)
    lw $v0, 0x14($s3)
    sll $a0, $a0, 2
    sw $v0, 0x1C($s2)
    sw $v0, 0x14($s2)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s2, 0x24
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L800D5C70:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L800D5D08
     lui $a0, 0xFF
    lw $v0, 0x14($s1)
    ori $a0, $a0, 0xFFFF
    and $v0, $v0, $a0
    bne $v0, $zero, .L800D5C9C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L800D5C9C:
    lw $v0, 0x14($s1)
    lw $v1, 0x18($s1)
    and $a0, $v0, $a0
    subu $a0, $a0, $v1
    bgez $a0, .L800D5CB8
     lui $v0, 0x3A00
    addu $a0, $zero, $zero
.L800D5CB8:
    or $v0, $a0, $v0
    lh $v1, 0xC($s1)
    lh $a1, 0x4($s1)
    lh $a0, 0xE($s1)
    lh $a2, 0x6($s1)
    sw $v0, 0x14($s1)
    lh $v0, 0x10($s1)
    subu $v1, $v1, $a1
    sra $v1, $v1, 3
    addu $a1, $a1, $v1
    subu $a0, $a0, $a2
    sra $a0, $a0, 3
    lh $v1, 0x8($s1)
    addu $a2, $a2, $a0
    sh $a1, 0x4($s1)
    sh $a2, 0x6($s1)
    subu $v0, $v0, $v1
    sra $v0, $v0, 3
    addu $v1, $v1, $v0
    sh $v1, 0x8($s1)
.L800D5D08:
    lw $ra, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine battle 800D5D28 LeaveWeaponTrailTask
# WHAT IT DOES: A task that lays the trail behind a bone: a new edge in every picture.
# HOW: Takes the bone's place in the battle and a point along the bone. The last two edges are kept in turn; from
#      the third picture on a piece is put between, a quarter of the way from the last edge to the new one, counted
#      from the edge before the last, which rounds the trail. Each piece is told which one follows it.
# Entry: nothing. Exit: nothing. The list of draw tasks calls it.
.section .text.LeaveWeaponTrailTask, "ax", @progbits
.globl LeaveWeaponTrailTask
LeaveWeaponTrailTask:
    addiu $sp, $sp, -0x30
    sw $s2, 0x20($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x20
    sw $s1, 0x1C($sp)
    lui $s1, 0x1F80
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    ori $s1, $s1, 0x30
    sw $s4, 0x28($sp)
    lui $s4, %hi(drawTasks)
    addiu $s4, $s4, %lo(drawTasks)
    sw $ra, 0x2C($sp)
    sw $s3, 0x24($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L800D6188
     addu $s0, $v0, $s4
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a2, 0x1F80
    lw $a1, 0x4($s0)
    jal MakeMatrixRelative
     lui $s3, 0x1F80
    jal SetRotMatrix
     lui $a0, 0x1F80
    jal SetTransMatrix
     lui $a0, 0x1F80
    lui $a0, 0x1F80
    ori $a0, $a0, 0x38
    lui $a1, 0x1F80
    lui $v0, %hi(D_1F800014)
    lhu $v0, %lo(D_1F800014)($v0)
    lui $v1, %hi(D_1F800018)
    lhu $v1, %lo(D_1F800018)($v1)
    lui $a2, %hi(D_1F80001C)
    lhu $a2, %lo(D_1F80001C)($a2)
    ori $a1, $a1, 0x20
    lui $at, %hi(D_1F800038)
    sh $zero, %lo(D_1F800038)($at)
    lui $at, %hi(D_1F80003A)
    sh $zero, %lo(D_1F80003A)($at)
    sh $v0, 0x0($s1)
    lui $at, %hi(D_1F800032)
    sh $v1, %lo(D_1F800032)($at)
    lui $at, %hi(D_1F800034)
    sh $a2, %lo(D_1F800034)($at)
    lhu $v0, 0x14($s0)
    nop
    lui $at, %hi(D_1F80003C)
    sh $v0, %lo(D_1F80003C)($at)
    jal RotTrans
     addiu $a2, $sp, 0x10
    lhu $v0, 0x0($s2)
    lui $v1, %hi(D_1F800024)
    lhu $v1, %lo(D_1F800024)($v1)
    lui $a0, %hi(D_1F800028)
    lhu $a0, %lo(D_1F800028)($a0)
    ori $s3, $s3, 0x38
    sh $v0, 0x0($s3)
    lui $at, %hi(D_1F80003A)
    sh $v1, %lo(D_1F80003A)($at)
    lui $at, %hi(D_1F80003C)
    sh $a0, %lo(D_1F80003C)($at)
    lh $v0, 0x0($s0)
    nop
    bne $v0, $zero, .L800D6054
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L800D6054
     nop
    lui $a0, %hi(DrawTrailPieceTask)
    addiu $a0, $a0, %lo(DrawTrailPieceTask)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $a1, %hi(trail_edge_turn)
    lw $a1, %lo(trail_edge_turn)($a1)
    lh $a0, 0x0($s1)
    sll $a2, $a1, 4
    lui $at, %hi(trail_edges)
    addiu $at, $at, %lo(trail_edges)
    addu $at, $at, $a2
    lh $v1, 0x0($at)
    nop
    subu $a0, $a0, $v1
    bgez $a0, .L800D5E9C
     addu $t0, $v0, $s4
    addiu $a0, $a0, 0x3
.L800D5E9C:
    xori $v0, $a1, 0x1
    sll $a1, $v0, 4
    lui $at, %hi(trail_edges)
    addiu $at, $at, %lo(trail_edges)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    sra $v0, $a0, 2
    addu $v0, $v0, $v1
    sh $v0, 0x4($t0)
    lui $v1, %hi(D_1F800032)
    lh $v1, %lo(D_1F800032)($v1)
    lui $at, %hi(D_800F526A)
    addiu $at, $at, %lo(D_800F526A)
    addu $at, $at, $a2
    lh $v0, 0x0($at)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L800D5EEC
     nop
    addiu $v0, $v0, 0x3
.L800D5EEC:
    lui $at, %hi(D_800F526A)
    addiu $at, $at, %lo(D_800F526A)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    sra $v0, $v0, 2
    addu $v0, $v0, $v1
    sh $v0, 0x6($t0)
    lui $v1, %hi(D_1F800034)
    lh $v1, %lo(D_1F800034)($v1)
    lui $at, %hi(D_800F526C)
    addiu $at, $at, %lo(D_800F526C)
    addu $at, $at, $a2
    lh $v0, 0x0($at)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L800D5F34
     nop
    addiu $v0, $v0, 0x3
.L800D5F34:
    lui $at, %hi(D_800F526C)
    addiu $at, $at, %lo(D_800F526C)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    sra $v0, $v0, 2
    addu $v0, $v0, $v1
    sh $v0, 0x8($t0)
    lh $v1, 0x0($s3)
    lui $at, %hi(D_800F5270)
    addiu $at, $at, %lo(D_800F5270)
    addu $at, $at, $a2
    lh $v0, 0x0($at)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L800D5F78
     nop
    addiu $v0, $v0, 0x3
.L800D5F78:
    lui $at, %hi(D_800F5270)
    addiu $at, $at, %lo(D_800F5270)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    sra $v0, $v0, 2
    addu $v0, $v0, $v1
    sh $v0, 0xC($t0)
    lui $v1, %hi(D_1F80003A)
    lh $v1, %lo(D_1F80003A)($v1)
    lui $at, %hi(D_800F5272)
    addiu $at, $at, %lo(D_800F5272)
    addu $at, $at, $a2
    lh $v0, 0x0($at)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L800D5FC0
     nop
    addiu $v0, $v0, 0x3
.L800D5FC0:
    lui $at, %hi(D_800F5272)
    addiu $at, $at, %lo(D_800F5272)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    sra $v0, $v0, 2
    addu $v0, $v0, $v1
    sh $v0, 0xE($t0)
    lui $v1, %hi(D_1F80003C)
    lh $v1, %lo(D_1F80003C)($v1)
    lui $at, %hi(D_800F5274)
    addiu $at, $at, %lo(D_800F5274)
    addu $at, $at, $a2
    lh $v0, 0x0($at)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L800D6008
     nop
    addiu $v0, $v0, 0x3
.L800D6008:
    lui $at, %hi(D_800F5274)
    addiu $at, $at, %lo(D_800F5274)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    sra $v0, $v0, 2
    addu $v0, $v0, $v1
    sh $v0, 0x10($t0)
    lw $v0, 0xC($s0)
    nop
    sw $v0, 0x14($t0)
    lw $v0, 0x10($s0)
    sw $zero, 0x1C($t0)
    sw $v0, 0x18($t0)
    lw $v0, 0x8($s0)
    nop
    beq $v0, $zero, .L800D6050
     nop
    sw $t0, 0x1C($v0)
.L800D6050:
    sw $t0, 0x8($s0)
.L800D6054:
    lui $a0, %hi(DrawTrailPieceTask)
    addiu $a0, $a0, %lo(DrawTrailPieceTask)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    addu $t0, $v0, $v1
    lwl $v0, 0x3($s1)
    lwr $v0, 0x0($s1)
    lwl $v1, 0x7($s1)
    lwr $v1, 0x4($s1)
    swl $v0, 0x7($t0)
    swr $v0, 0x4($t0)
    swl $v1, 0xB($t0)
    swr $v1, 0x8($t0)
    lwl $v0, 0xB($s1)
    lwr $v0, 0x8($s1)
    lwl $v1, 0xF($s1)
    lwr $v1, 0xC($s1)
    swl $v0, 0xF($t0)
    swr $v0, 0xC($t0)
    swl $v1, 0x13($t0)
    swr $v1, 0x10($t0)
    lui $v0, %hi(trail_edge_turn)
    lw $v0, %lo(trail_edge_turn)($v0)
    lui $v1, %hi(trail_edges)
    addiu $v1, $v1, %lo(trail_edges)
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    lwl $a0, 0x3($s1)
    lwr $a0, 0x0($s1)
    lwl $a1, 0x7($s1)
    lwr $a1, 0x4($s1)
    swl $a0, 0x3($v0)
    swr $a0, 0x0($v0)
    swl $a1, 0x7($v0)
    swr $a1, 0x4($v0)
    lui $v0, %hi(trail_edge_turn)
    lw $v0, %lo(trail_edge_turn)($v0)
    addiu $v1, $v1, 0x8
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    lwl $a0, 0xF($s1)
    lwr $a0, 0xC($s1)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lw $v0, 0xC($s0)
    nop
    sw $v0, 0x14($t0)
    lw $v0, 0x10($s0)
    sw $zero, 0x1C($t0)
    sw $v0, 0x18($t0)
    lui $v0, %hi(trail_edge_turn)
    lw $v0, %lo(trail_edge_turn)($v0)
    lw $v1, 0x8($s0)
    xori $v0, $v0, 0x1
    lui $at, %hi(trail_edge_turn)
    sw $v0, %lo(trail_edge_turn)($at)
    beq $v1, $zero, .L800D615C
     nop
    sw $t0, 0x1C($v1)
.L800D615C:
    lhu $v0, 0x2($s0)
    lh $v1, 0x16($s0)
    sw $t0, 0x8($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800D6188
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L800D6188:
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
