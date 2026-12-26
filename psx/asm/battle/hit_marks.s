# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800D4710 DrawHitMarkPart
# WHAT IT DOES: A task that draws one picture of a mark until its last frame.
# HOW: The picture faces the camera at the mark's point, moved beside it on the screen. Number 8 is number 5 turned.
#      A mirrored mark changes the sign of the matrix's first row.
# Entry: nothing. Exit: nothing. The list of draw tasks calls it.
.section .text.DrawHitMarkPart, "ax", @progbits
.globl DrawHitMarkPart
DrawHitMarkPart:
    addiu $sp, $sp, -0x20
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $t0, %hi(hit_mark_matrix)
    addiu $t0, $t0, %lo(hit_mark_matrix)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    nop
    ori $v0, $v0, 0x8000
    lui $at, %hi(D_1F800008)
    sh $v0, %lo(D_1F800008)($at)
    lhu $v0, 0x1A($s1)
    lui $v1, 0x2C80
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    lhu $v0, 0x12($s1)
    ori $v1, $v1, 0x8080
    lui $at, %hi(D_1F800004)
    sw $v1, %lo(D_1F800004)($at)
    lui $at, %hi(D_800F10C8)
    sh $v0, %lo(D_800F10C8)($at)
    lui $at, %hi(D_800F10C0)
    sh $v0, %lo(D_800F10C0)($at)
    sh $v0, 0x0($t0)
    lbu $v1, 0x0($s1)
    ori $v0, $zero, 0x8
    beq $v1, $v0, .L800D47BC
     lui $s2, %hi(D_1F800000)
    sll $v0, $v1, 2
    lui $at, %hi(hit_mark_animations)
    addiu $at, $at, %lo(hit_mark_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addu $s0, $t0, $zero
    j .L800D4820
     sw $v0, %lo(D_1F800000)($s2)
.L800D47BC:
    lui $s0, 0x1F80
    ori $s0, $s0, 0xC
    ori $a0, $zero, 0x200
    lui $a1, 0x1F80
    lui $v0, %hi(D_800F0B28)
    lw $v0, %lo(D_800F0B28)($v0)
    ori $a1, $a1, 0xC
    sw $v0, %lo(D_1F800000)($s2)
    lw $v0, 0x0($t0)
    lw $v1, 0x4($t0)
    lw $a2, 0x8($t0)
    lw $a3, 0xC($t0)
    sw $v0, 0x0($s0)
    sw $v1, 0x4($s0)
    sw $a2, 0x8($s0)
    sw $a3, 0xC($s0)
    lw $v0, 0x10($t0)
    lw $v1, 0x14($t0)
    lw $a2, 0x18($t0)
    lw $a3, 0x1C($t0)
    sw $v0, 0x10($s0)
    sw $v1, 0x14($s0)
    sw $a2, 0x18($s0)
    jal RotMatrixZ
     sw $a3, 0x1C($s0)
.L800D4820:
    lhu $v0, 0x0($s1)
    nop
    andi $v0, $v0, 0x100
    beq $v0, $zero, .L800D4858
     addiu $a0, $s1, 0x4
    lhu $v0, 0x0($s0)
    lhu $v1, 0x4($s0)
    subu $v0, $zero, $v0
    sh $v0, 0x0($s0)
    lhu $v0, 0x2($s0)
    subu $v1, $zero, $v1
    sh $v1, 0x4($s0)
    subu $v0, $zero, $v0
    sh $v0, 0x2($s0)
.L800D4858:
    lh $a1, 0x18($s1)
    jal PlaceBillboard
     addu $a2, $s0, $zero
    lh $v0, 0x14($s1)
    lw $v1, 0x14($s0)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x14($s0)
    lh $v0, 0x16($s1)
    lw $v1, 0x18($s0)
    addu $a0, $s0, $zero
    addu $v0, $v0, $v1
    jal SetRotMatrix
     sw $v0, 0x18($s0)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L800D4900
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    lw $v1, %lo(D_1F800000)($s2)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800D4900
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L800D4900:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800D491C StartHitMarkPart
# WHAT IT DOES: Starts one picture of a mark.
# HOW: The script gives five bytes: the picture's number and 1, its place beside the point in x and y, its size and
#      its palette. Places and size count by the size of the mark; a mirrored mark has x the other way.
# Entry: the five bytes, the point, the mark. Exit: nothing.
.section .text.StartHitMarkPart, "ax", @progbits
.globl StartHitMarkPart
StartHitMarkPart:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    sw $s2, 0x18($sp)
    lui $a0, %hi(DrawHitMarkPart)
    addiu $a0, $a0, %lo(DrawHitMarkPart)
    sw $ra, 0x1C($sp)
    jal StartDrawTask
     addu $s2, $a2, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    addu $a2, $v0, $v1
    lwl $v0, 0x3($s0)
    lwr $v0, 0x0($s0)
    lwl $v1, 0x7($s0)
    lwr $v1, 0x4($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lbu $v0, 0x0($s1)
    lhu $v1, 0x0($s2)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    addiu $v0, $v0, -0x1
    or $v0, $v0, $v1
    sh $v0, 0x0($a2)
    lhu $v0, 0x0($s2)
    nop
    andi $v0, $v0, 0x100
    beq $v0, $zero, .L800D49BC
     addiu $s1, $s1, 0x1
    lb $v0, 0x0($s1)
    lh $v1, 0x12($s2)
    sll $v0, $v0, 3
    j .L800D49C8
     subu $v0, $zero, $v0
.L800D49BC:
    lb $v0, 0x0($s1)
    lh $v1, 0x12($s2)
    sll $v0, $v0, 3
.L800D49C8:
    mult $v0, $v1
    addiu $s1, $s1, 0x1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x14($a2)
    lb $v0, 0x0($s1)
    lh $v1, 0x12($s2)
    sll $v0, $v0, 3
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x16($a2)
    lhu $v0, 0x18($s2)
    addiu $s1, $s1, 0x1
    sh $v0, 0x18($a2)
    lb $v0, 0x0($s1)
    lh $v1, 0x12($s2)
    sll $v0, $v0, 8
    mult $v0, $v1
    mflo $v0
    sra $v1, $v0, 12
    ori $v0, $zero, 0x7FFF
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800D4A30
     addiu $s1, $s1, 0x1
    ori $v1, $zero, 0x7FFF
.L800D4A30:
    sh $v1, 0x12($a2)
    lbu $v0, 0x0($s1)
    nop
    sll $v0, $v0, 24
    sra $v0, $v0, 18
    sh $v0, 0x1A($a2)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800D4A64 RunHitMark
# WHAT IT DOES: A task that runs the script of a mark: starts each picture when its time has come.
# HOW: An entry has its time and the five bytes of StartHitMarkPart. The mark -2 in place of them stands for a list that
#      several scripts share; its times count from the entry's. The task ends when no entry lies ahead.
# Entry: nothing. Exit: nothing. The list of draw tasks calls it.
.section .text.RunHitMark, "ax", @progbits
.globl RunHitMark
RunHitMark:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L800D4BE0
     addu $s2, $v0, $v1
    addu $s4, $zero, $zero
    lw $s1, 0xC($s2)
    addiu $v0, $zero, -0x1
    lbu $a1, 0x0($s1)
    nop
    sll $a0, $a1, 24
    sra $v1, $a0, 24
    beq $v1, $v0, .L800D4BC4
     addiu $s1, $s1, 0x1
    addiu $s5, $zero, -0x1
.L800D4AD0:
    lb $v1, 0x0($s1)
    addiu $v0, $zero, -0x2
    beq $v1, $v0, .L800D4B1C
     sra $v0, $a0, 24
    lh $v1, 0x2($s2)
    nop
    bne $v0, $v1, .L800D4B08
     slt $v0, $v1, $v0
    addu $a0, $s1, $zero
    addiu $a1, $s2, 0x4
    jal StartHitMarkPart
     addu $a2, $s2, $zero
    j .L800D4BAC
     addiu $s1, $s1, 0x5
.L800D4B08:
    beq $v0, $zero, .L800D4B14
     nop
    ori $s4, $zero, 0x1
.L800D4B14:
    j .L800D4BAC
     addiu $s1, $s1, 0x5
.L800D4B1C:
    lb $v0, 0x1($s1)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(hit_mark_shared_scripts)
    addiu $at, $at, %lo(hit_mark_shared_scripts)
    addu $at, $at, $v0
    lw $s0, 0x0($at)
    addiu $s1, $s1, 0x2
    lbu $v0, 0x0($s0)
    nop
    sll $v1, $v0, 24
    sra $v0, $v1, 24
    beq $v0, $s5, .L800D4BAC
     addiu $s0, $s0, 0x1
    sll $v0, $a1, 24
    sra $s3, $v0, 24
    sra $v0, $v1, 24
.L800D4B60:
    lh $v1, 0x2($s2)
    addu $v0, $s3, $v0
    bne $v0, $v1, .L800D4B88
     slt $v0, $v1, $v0
    addu $a0, $s0, $zero
    addiu $a1, $s2, 0x4
    jal StartHitMarkPart
     addu $a2, $s2, $zero
    j .L800D4B94
     addiu $s0, $s0, 0x5
.L800D4B88:
    beq $v0, $zero, .L800D4B94
     addiu $s0, $s0, 0x5
    ori $s4, $zero, 0x1
.L800D4B94:
    lbu $v0, 0x0($s0)
    nop
    sll $v1, $v0, 24
    sra $v0, $v1, 24
    bne $v0, $s5, .L800D4B60
     addiu $s0, $s0, 0x1
.L800D4BAC:
    lbu $a1, 0x0($s1)
    nop
    sll $a0, $a1, 24
    sra $v0, $a0, 24
    bne $v0, $s5, .L800D4AD0
     addiu $s1, $s1, 0x1
.L800D4BC4:
    bne $s4, $zero, .L800D4BD0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L800D4BD0:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L800D4BE0:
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

# @routine battle 800D4C08 StartHitMarkScript
# WHAT IT DOES: Starts the script of a mark at a point.
# HOW: The low byte of the number chooses the script; the bit above it mirrors the mark.
# Entry: the point, the number, the size, how far to move the pictures (less than 0 is nearer). Exit: nothing.
.section .text.StartHitMarkScript, "ax", @progbits
.globl StartHitMarkScript
StartHitMarkScript:
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    addu $s3, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a2, $zero
    sw $s2, 0x18($sp)
    lui $a0, %hi(RunHitMark)
    addiu $a0, $a0, %lo(RunHitMark)
    sw $ra, 0x20($sp)
    jal StartDrawTask
     addu $s2, $a3, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    addu $v0, $v0, $v1
    andi $v1, $s0, 0xFF00
    andi $s0, $s0, 0xFF
    sll $s0, $s0, 2
    sh $v1, 0x0($v0)
    lui $at, %hi(hit_mark_scripts)
    addiu $at, $at, %lo(hit_mark_scripts)
    addu $at, $at, $s0
    lw $v1, 0x0($at)
    nop
    sw $v1, 0xC($v0)
    lwl $v1, 0x3($s3)
    lwr $v1, 0x0($s3)
    lwl $a0, 0x7($s3)
    lwr $a0, 0x4($s3)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    sh $s1, 0x12($v0)
    sh $s2, 0x18($v0)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800D4CBC StartHitMarkScaled
# WHAT IT DOES: Starts a mark of a given size on a unit.
# HOW: It stands at the middle of the unit's body, nearer to the camera by the body's radius.
# Entry: the unit, the number of the mark, the size. Exit: nothing.
.section .text.StartHitMarkScaled, "ax", @progbits
.globl StartHitMarkScaled
StartHitMarkScaled:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x20($sp)
    addu $s2, $a2, $zero
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sw $s0, 0x18($sp)
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $a0
    sll $s0, $s0, 2
    sw $ra, 0x24($sp)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $sp, 0x10
    addiu $a0, $sp, 0x10
    addu $a1, $s1, $zero
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $s0
    lh $a3, 0x0($at)
    addu $a2, $s2, $zero
    jal StartHitMarkScript
     subu $a3, $zero, $a3
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800D4D4C StartHitMark
# WHAT IT DOES: Starts a mark on a unit.
# HOW: In its full size.
# Entry: the unit, the number of the mark. Exit: nothing.
.section .text.StartHitMark, "ax", @progbits
.globl StartHitMark
StartHitMark:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartHitMarkScaled
     ori $a2, $zero, 0x1000
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800D4D6C StartHitMarkAt
# WHAT IT DOES: Starts a mark at a point.
# HOW: In its full size.
# Entry: the point, the number of the mark, how far to move it. Exit: nothing.
.section .text.StartHitMarkAt, "ax", @progbits
.globl StartHitMarkAt
StartHitMarkAt:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addu $a3, $a2, $zero
    jal StartHitMarkScript
     ori $a2, $zero, 0x1000
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
