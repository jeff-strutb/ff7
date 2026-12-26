# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800B0220 InitUnderwaterFog
# WHAT IT DOES: Reads the 256 colours at 0,480 of the video memory, from which the tables are made.
# HOW: Each becomes a vector of red, green and blue, with 0x400 for one step of a colour. Each also gets a random
#      number from 0 to 1020 that is added before the steps are cut off, so that the tables do not band.
# Entry: nothing. Exit: water_fog_colours and water_fog_noise.
.section .text.InitUnderwaterFog, "ax", @progbits
.globl InitUnderwaterFog
InitUnderwaterFog:
    addiu $sp, $sp, -0x28
    addiu $a0, $sp, 0x10
    ori $v0, $zero, 0x1E0
    sh $v0, 0x12($sp)
    ori $v0, $zero, 0x100
    sh $v0, 0x14($sp)
    ori $v0, $zero, 0x1
    sw $s0, 0x18($sp)
    lui $s0, %hi(water_fog_table)
    addiu $s0, $s0, %lo(water_fog_table)
    addu $a1, $s0, $zero
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sh $zero, 0x10($sp)
    jal StoreImage
     sh $v0, 0x16($sp)
    jal DrawSync
     addu $a0, $zero, $zero
    lui $a1, %hi(water_fog_noise)
    addiu $a1, $a1, %lo(water_fog_noise)
    addiu $a0, $a1, -0x800
    sltu $v0, $a0, $a1
    beq $v0, $zero, .L800B02C4
     addiu $v1, $a1, -0x7FC
.L800B0280:
    lhu $v0, 0x0($s0)
    nop
    sll $v0, $v0, 10
    andi $v0, $v0, 0x7C00
    sh $v0, 0x0($a0)
    lhu $v0, 0x0($s0)
    addiu $a0, $a0, 0x8
    sll $v0, $v0, 5
    andi $v0, $v0, 0x7C00
    sh $v0, -0x2($v1)
    lhu $v0, 0x0($s0)
    addiu $s0, $s0, 0x2
    andi $v0, $v0, 0x7C00
    sh $v0, 0x0($v1)
    sltu $v0, $a0, $a1
    bne $v0, $zero, .L800B0280
     addiu $v1, $v1, 0x8
.L800B02C4:
    addu $s1, $zero, $zero
    lui $s0, %hi(water_fog_noise)
    addiu $s0, $s0, %lo(water_fog_noise)
.L800B02D0:
    jal GetWorldRandom
     addiu $s1, $s1, 0x1
    sll $v0, $v0, 2
    sw $v0, 0x0($s0)
    slti $v0, $s1, 0x100
    bne $v0, $zero, .L800B02D0
     addiu $s0, $s0, 0x4
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine world 800B0304 MakeUnderwaterFog
# WHAT IT DOES: Makes the colour table of one step and puts it into the video memory below the first.
# HOW: The geometry processor scales every colour by water_fog_scale / 128 and adds water_fog_added / 128 of four steps to the
#      blue. The random part is added and the three parts are packed again.
# Entry: the step, 0 to 15. Exit: line 480 + step of the video memory.
.section .text.MakeUnderwaterFog, "ax", @progbits
.globl MakeUnderwaterFog
MakeUnderwaterFog:
    addiu $sp, $sp, -0x68
    addu $v1, $a0, $zero
    sw $s0, 0x50($sp)
    addiu $s0, $sp, 0x20
    addu $a0, $s0, $zero
    sw $s3, 0x5C($sp)
    lui $s3, %hi(water_fog_table)
    addiu $s3, $s3, %lo(water_fog_table)
    addiu $v0, $v1, 0x1E0
    sh $v0, 0x42($sp)
    ori $v0, $zero, 0x100
    sh $v0, 0x44($sp)
    ori $v0, $zero, 0x1
    sll $v1, $v1, 2
    sw $s2, 0x58($sp)
    lui $s2, %hi(water_fog_noise)
    addiu $s2, $s2, %lo(water_fog_noise)
    sw $ra, 0x64($sp)
    sw $s4, 0x60($sp)
    sw $s1, 0x54($sp)
    sh $zero, 0x40($sp)
    sh $v0, 0x46($sp)
    lui $at, %hi(water_fog_scale)
    addiu $at, $at, %lo(water_fog_scale)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $s4, %hi(water_fog_noise)
    addiu $s4, $s4, %lo(water_fog_noise)
    sh $zero, 0x2E($sp)
    sh $zero, 0x2C($sp)
    sh $zero, 0x2A($sp)
    sh $zero, 0x26($sp)
    sh $zero, 0x24($sp)
    sh $zero, 0x22($sp)
    sw $zero, 0x34($sp)
    sw $zero, 0x38($sp)
    sll $v0, $v0, 5
    sh $v0, 0x30($sp)
    sh $v0, 0x28($sp)
    sh $v0, 0x20($sp)
    lui $at, %hi(water_fog_added)
    addiu $at, $at, %lo(water_fog_added)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    addiu $s1, $s4, -0x800
    sll $v0, $v0, 5
    jal SetRotMatrix
     sw $v0, 0x3C($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    sltu $v0, $s1, $s4
    beq $v0, $zero, .L800B0448
     nop
.L800B03D8:
    addu $a0, $s1, $zero
    addiu $a1, $sp, 0x10
    jal RotTrans
     addiu $a2, $sp, 0x48
    lw $v0, 0x0($s2)
    addiu $s2, $s2, 0x4
    addiu $s1, $s1, 0x8
    lw $a0, 0x10($sp)
    lw $v1, 0x14($sp)
    lw $a1, 0x18($sp)
    addu $a0, $v0, $a0
    addu $v1, $v0, $v1
    addu $v0, $v0, $a1
    sw $a0, 0x10($sp)
    sra $a0, $a0, 10
    andi $a0, $a0, 0x1F
    sw $v1, 0x14($sp)
    sra $v1, $v1, 5
    andi $v1, $v1, 0x3E0
    sw $v0, 0x18($sp)
    lhu $v0, 0x18($sp)
    or $a0, $a0, $v1
    andi $v0, $v0, 0x7C00
    or $a0, $a0, $v0
    sh $a0, 0x0($s3)
    sltu $v0, $s1, $s4
    bne $v0, $zero, .L800B03D8
     addiu $s3, $s3, 0x2
.L800B0448:
    lui $a1, %hi(water_fog_table)
    addiu $a1, $a1, %lo(water_fog_table)
    jal LoadImage
     addiu $a0, $sp, 0x40
    lw $ra, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop
