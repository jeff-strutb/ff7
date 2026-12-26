# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800AFD34 PlaceSlopeDome
# WHAT IT DOES: Puts a dome of snow on a piece of the course. With the clock there is none.
# HOW: The kind goes into the first of the actor's own values, where the dome's routine looks when it breaks.
# Entry: the piece, the place; the kind says what is in the dome. Exit: one more actor.
.section .text.PlaceSlopeDome, "ax", @progbits
.globl PlaceSlopeDome
PlaceSlopeDome:
    lh $v0, 0x8($a1)
    lui $at, %hi(D_800DFCE8)
    sw $v0, %lo(D_800DFCE8)($at)
    lui $v0, %hi(saucer_is_race_against_clock)
    lh $v0, %lo(saucer_is_race_against_clock)($v0)
    nop
    bne $v0, $zero, .L800AFEAC
     addu $t2, $a0, $zero
    ori $t3, $zero, 0x1
    lhu $v0, 0x0($a1)
    ori $a2, $zero, 0x1F
    lui $at, %hi(D_800DFCCC)
    sh $v0, %lo(D_800DFCCC)($at)
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(saucer_piece_places)
    addiu $v0, $v0, %lo(saucer_piece_places)
    addu $v1, $v1, $v0
    lh $v0, 0x2($a1)
    lw $a0, 0x0($v1)
    lui $t0, %hi(saucer_actors)
    addiu $t0, $t0, %lo(saucer_actors)
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFCD4)
    sw $v0, %lo(D_800DFCD4)($at)
    lh $v0, 0x4($a1)
    lw $a0, 0x4($v1)
    addiu $a3, $zero, -0x1
    addu $v0, $v0, $a0
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFCD8)
    sw $v0, %lo(D_800DFCD8)($at)
    lh $v0, 0x6($a1)
    lw $v1, 0x8($v1)
    lui $a0, %hi(saucer_actor_slot)
    lh $a0, %lo(saucer_actor_slot)($a0)
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    lui $at, %hi(D_800DFCDC)
    sw $v0, %lo(D_800DFCDC)($at)
.L800AFDE4:
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800AFE20
     addiu $v0, $a0, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800AFE30
     addu $a2, $v1, $zero
.L800AFE20:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800AFDE4
     andi $a0, $v0, 0x1F
    addu $a2, $zero, $zero
.L800AFE30:
    beq $a2, $zero, .L800AFEAC
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_dome_template)
    addiu $a3, $a3, %lo(saucer_dome_template)
    addiu $t1, $a3, 0x40
    sb $t3, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800AFE50:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800AFE50
     addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $zero, 0x6C($a2)
    sw $zero, 0x70($a2)
    sw $zero, 0x74($a2)
    sw $zero, 0x78($a2)
    sh $zero, 0x84($a2)
    sh $zero, 0x86($a2)
    sh $zero, 0x88($a2)
    sh $zero, 0x8A($a2)
.L800AFEAC:
    jr $ra
     nop

# @routine snobo2 800AFEB4 BreakSlopeDome
# WHAT IT DOES: Waits until the rider hits the dome. A hard hit breaks it into three pieces and lets out what is in it, a
#      soft one lets it go.
# HOW: The pieces fly to three sides. The heights to which the two new ones shall fly are written to the first piece
#      instead. Without a free actor for a piece nothing comes out.
# Entry: the actor. Exit: its next routine, once it was hit, and up to six more actors.
.section .text.BreakSlopeDome, "ax", @progbits
.globl BreakSlopeDome
BreakSlopeDome:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lbu $v0, 0x1($s0)
    nop
    beq $v0, $zero, .L800B0190
     nop
    lbu $v0, 0x1($s0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800B0184
     ori $a0, $zero, 0x3
    ori $a1, $zero, 0xF0
    addu $a2, $zero, $zero
    jal PlaySnowboardSound
     sh $zero, 0x14($s0)
    lui $v1, 0xFFFD
    ori $v1, $v1, 0xC000
    ori $a1, $zero, 0x1F
    lui $a3, %hi(saucer_actors)
    addiu $a3, $a3, %lo(saucer_actors)
    lui $a0, %hi(saucer_actor_slot)
    lh $a0, %lo(saucer_actor_slot)($a0)
    addiu $v0, $zero, -0x1260
    sw $v0, 0x6C($s0)
    addiu $v0, $zero, -0x1A40
    sw $v0, 0x74($s0)
    lhu $v0, 0x4($s0)
    addiu $a2, $zero, -0x1
    sw $v1, 0x70($s0)
    lui $v1, %hi(ThrowDomePiece)
    addiu $v1, $v1, %lo(ThrowDomePiece)
    sh $zero, 0x14($s0)
    sw $v1, 0x38($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x4($s0)
.L800AFF48:
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v1, $v0, $a3
    lbu $v0, 0x0($v1)
    nop
    beq $v0, $zero, .L800B0110
     addiu $v0, $a0, 0x1
    addiu $a1, $a1, -0x1
    bne $a1, $a2, .L800AFF48
     andi $a0, $v0, 0x1F
    addu $t0, $zero, $zero
.L800AFF80:
    beq $t0, $zero, .L800B0190
     addu $a3, $t0, $zero
    addu $a2, $s0, $zero
    addiu $t1, $s0, 0x80
.L800AFF90:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t1, .L800AFF90
     addiu $a3, $a3, 0x10
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    lui $v1, 0xFFFD
    ori $v1, $v1, 0xB800
    ori $a1, $zero, 0x1F
    lw $v0, 0x74($s0)
    lui $a3, %hi(saucer_actors)
    addiu $a3, $a3, %lo(saucer_actors)
    subu $v0, $zero, $v0
    sw $v0, 0x6C($t0)
    lw $v0, 0x6C($s0)
    addiu $a2, $zero, -0x1
    sw $v1, 0x70($s0)
    sw $v0, 0x74($t0)
    lhu $v0, 0x4($s0)
    lui $v1, %hi(saucer_actor_slot)
    lh $v1, %lo(saucer_actor_slot)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x4($t0)
.L800B0018:
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a0, $v0, $a3
    lbu $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L800B00FC
     addiu $v0, $v1, 0x1
    addiu $a1, $a1, -0x1
    bne $a1, $a2, .L800B0018
     andi $v1, $v0, 0x1F
    addu $t0, $zero, $zero
.L800B0050:
    beq $t0, $zero, .L800B0190
     addu $a3, $t0, $zero
    addu $a2, $s0, $zero
    addiu $t1, $s0, 0x80
.L800B0060:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t1, .L800B0060
     addiu $a3, $a3, 0x10
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    lw $v0, 0x74($s0)
    lui $v1, 0xFFFD
    sw $v0, 0x6C($t0)
    lw $v0, 0x6C($s0)
    ori $v1, $v1, 0xC800
    sw $v1, 0x70($s0)
    subu $v0, $zero, $v0
    sw $v0, 0x74($t0)
    lhu $v0, 0x4($s0)
    nop
    addiu $v0, $v0, 0x2
    sh $v0, 0x4($t0)
    lw $v1, 0x3C($s0)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800B0150
     slti $v0, $v1, 0x3
    beq $v0, $zero, .L800B0124
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L800B0140
     nop
    j .L800B0190
     nop
.L800B00FC:
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800B0050
     addu $t0, $a0, $zero
.L800B0110:
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800AFF80
     addu $t0, $v1, $zero
.L800B0124:
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800B0160
     ori $v0, $zero, 0x4
    beq $v1, $v0, .L800B0174
     addu $a0, $s0, $zero
    j .L800B0190
     nop
.L800B0140:
    jal AddTableMoogle
     addu $a0, $s0, $zero
    j .L800B0190
     nop
.L800B0150:
    jal AddThrownDomeMoogle
     addu $a0, $s0, $zero
    j .L800B0190
     nop
.L800B0160:
    addu $a0, $s0, $zero
    jal AddRunningDomeMoogle
     addu $a1, $zero, $zero
    j .L800B0190
     nop
.L800B0174:
    jal AddRunningDomeMoogle
     ori $a1, $zero, 0x1
    j .L800B0190
     nop
.L800B0184:
    lui $v0, %hi(FadeStorySnowman)
    addiu $v0, $v0, %lo(FadeStorySnowman)
    sw $v0, 0x38($s0)
.L800B0190:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B0234 AddTableMoogle
# WHAT IT DOES: Puts a moogle that sits at a table where a dome has broken.
# HOW: Four actors: the moogle, a bubble above it that is not seen yet, the table and the cup. The moogle keeps the
#      other three.
# Entry: the actor of the dome. Exit: four more actors.
.section .text.AddTableMoogle, "ax", @progbits
.globl AddTableMoogle
AddTableMoogle:
    addu $t1, $a0, $zero
    ori $t3, $zero, 0x1
    ori $a2, $zero, 0x1F
    ori $v0, $zero, 0xD8
    lui $at, %hi(saucer_table_moogle_template)
    sh $v0, %lo(saucer_table_moogle_template)($at)
    ori $v0, $zero, 0xD9
    lui $a1, %hi(saucer_actor_slot)
    lh $a1, %lo(saucer_actor_slot)($a1)
    lui $t0, %hi(saucer_actors)
    addiu $t0, $t0, %lo(saucer_actors)
    lui $at, %hi(D_800DFCFA)
    sh $v0, %lo(D_800DFCFA)($at)
    lw $v0, 0x28($t1)
    addiu $a3, $zero, -0x1
    lui $at, %hi(D_800DFD1C)
    sw $v0, %lo(D_800DFD1C)($at)
    lw $v0, 0x2C($t1)
    lui $v1, 0x60
    lui $at, %hi(D_800DFD20)
    sw $v0, %lo(D_800DFD20)($at)
    lw $a0, 0x30($t1)
    addu $v0, $v0, $v1
    lui $at, %hi(D_800DFD28)
    sw $v0, %lo(D_800DFD28)($at)
    lui $v0, %hi(SeatTableMoogle)
    addiu $v0, $v0, %lo(SeatTableMoogle)
    lui $at, %hi(D_800DFD2C)
    sw $v0, %lo(D_800DFD2C)($at)
    lui $at, %hi(D_800DFD24)
    sw $a0, %lo(D_800DFD24)($at)
    lhu $a0, 0x2($t1)
.L800B02B4:
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v1, $v0, $t0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B02F0
     addiu $v0, $a1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800B0300
     addu $a2, $v1, $zero
.L800B02F0:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800B02B4
     andi $a1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B0300:
    beq $a2, $zero, .L800B037C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_table_moogle_template)
    addiu $a3, $a3, %lo(saucer_table_moogle_template)
    addiu $t2, $a3, 0x40
    sb $t3, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $a0, 0x2($a2)
.L800B0320:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t2, .L800B0320
     addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $zero, 0x6C($a2)
    sw $zero, 0x70($a2)
    sw $zero, 0x74($a2)
    sw $zero, 0x78($a2)
    sh $zero, 0x84($a2)
    sh $zero, 0x86($a2)
    sh $zero, 0x88($a2)
    sh $zero, 0x8A($a2)
.L800B037C:
    addu $t4, $a2, $zero
    ori $t5, $zero, 0x1
    ori $a1, $zero, 0x1F
    lui $a3, %hi(saucer_actors)
    addiu $a3, $a3, %lo(saucer_actors)
    addiu $a2, $zero, -0x1
    lui $v0, %hi(BlinkAngerBubble)
    addiu $v0, $v0, %lo(BlinkAngerBubble)
    lui $at, %hi(saucer_table_moogle_template)
    sh $zero, %lo(saucer_table_moogle_template)($at)
    lui $at, %hi(D_800DFCFA)
    sh $zero, %lo(D_800DFCFA)($at)
    lui $at, %hi(D_800DFD2C)
    sw $v0, %lo(D_800DFD2C)($at)
    lhu $t3, 0x2($t1)
    lui $v1, %hi(saucer_actor_slot)
    lh $v1, %lo(saucer_actor_slot)($v1)
.L800B03C0:
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a0, $v0, $a3
    lbu $v0, 0x0($a0)
    nop
    bne $v0, $zero, .L800B0400
     addiu $v0, $v1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800B0410
     addu $a2, $a0, $zero
.L800B0400:
    addiu $a1, $a1, -0x1
    bne $a1, $a2, .L800B03C0
     andi $v1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B0410:
    beq $a2, $zero, .L800B048C
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_table_moogle_template)
    addiu $a3, $a3, %lo(saucer_table_moogle_template)
    addiu $t2, $a3, 0x40
    sb $t5, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B0430:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t2, .L800B0430
     addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $zero, 0x6C($a2)
    sw $zero, 0x70($a2)
    sw $zero, 0x74($a2)
    sw $zero, 0x78($a2)
    sh $zero, 0x84($a2)
    sh $zero, 0x86($a2)
    sh $zero, 0x88($a2)
    sh $zero, 0x8A($a2)
.L800B048C:
    lui $v1, 0xFFFD
    ori $v1, $v1, 0xE000
    ori $t5, $zero, 0x1
    ori $a1, $zero, 0x1F
    ori $v0, $zero, 0xDC
    lui $a3, %hi(saucer_actors)
    addiu $a3, $a3, %lo(saucer_actors)
    sw $a2, 0x3C($t4)
    lui $at, %hi(saucer_table_moogle_template)
    sh $v0, %lo(saucer_table_moogle_template)($at)
    lui $at, %hi(D_800DFCFA)
    sh $zero, %lo(D_800DFCFA)($at)
    lw $v0, 0x28($t1)
    addiu $a2, $zero, -0x1
    lui $at, %hi(D_800DFD1C)
    sw $v0, %lo(D_800DFD1C)($at)
    lw $v0, 0x2C($t1)
    lui $a0, %hi(saucer_actor_slot)
    lh $a0, %lo(saucer_actor_slot)($a0)
    addu $v0, $v0, $v1
    lui $at, %hi(D_800DFD20)
    sw $v0, %lo(D_800DFD20)($at)
    lw $v1, 0x30($t1)
    lui $v0, 0xFFF8
    lui $at, %hi(D_800DFD2C)
    sw $zero, %lo(D_800DFD2C)($at)
    addu $v1, $v1, $v0
    lui $at, %hi(D_800DFD24)
    sw $v1, %lo(D_800DFD24)($at)
    lhu $t3, 0x2($t1)
.L800B0504:
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v1, $v0, $a3
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800B0540
     addiu $v0, $a0, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800B0550
     addu $a2, $v1, $zero
.L800B0540:
    addiu $a1, $a1, -0x1
    bne $a1, $a2, .L800B0504
     andi $a0, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B0550:
    beq $a2, $zero, .L800B05CC
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_table_moogle_template)
    addiu $a3, $a3, %lo(saucer_table_moogle_template)
    addiu $t2, $a3, 0x40
    sb $t5, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t3, 0x2($a2)
.L800B0570:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t2, .L800B0570
     addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $zero, 0x6C($a2)
    sw $zero, 0x70($a2)
    sw $zero, 0x74($a2)
    sw $zero, 0x78($a2)
    sh $zero, 0x84($a2)
    sh $zero, 0x86($a2)
    sh $zero, 0x88($a2)
    sh $zero, 0x8A($a2)
.L800B05CC:
    addu $v1, $a2, $zero
    lui $v0, 0xFFFE
    ori $v0, $v0, 0x8000
    ori $t2, $zero, 0x1
    ori $a2, $zero, 0x1F
    lui $t0, %hi(saucer_actors)
    addiu $t0, $t0, %lo(saucer_actors)
    addiu $a3, $zero, -0x1
    sw $v1, 0x40($t4)
    sw $v0, 0x70($v1)
    ori $v0, $zero, 0xDD
    lui $at, %hi(saucer_table_moogle_template)
    sh $v0, %lo(saucer_table_moogle_template)($at)
    lui $at, %hi(D_800DFCFA)
    sh $zero, %lo(D_800DFCFA)($at)
    lui $at, %hi(D_800DFD2C)
    sw $zero, %lo(D_800DFD2C)($at)
    lhu $a0, 0x2($t1)
    lui $v1, %hi(saucer_actor_slot)
    lh $v1, %lo(saucer_actor_slot)($v1)
.L800B061C:
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a1, $v0, $t0
    lbu $v0, 0x0($a1)
    nop
    bne $v0, $zero, .L800B065C
     addiu $v0, $v1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800B066C
     addu $a2, $a1, $zero
.L800B065C:
    addiu $a2, $a2, -0x1
    bne $a2, $a3, .L800B061C
     andi $v1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B066C:
    beq $a2, $zero, .L800B06E8
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_table_moogle_template)
    addiu $a3, $a3, %lo(saucer_table_moogle_template)
    addiu $t1, $a3, 0x40
    sb $t2, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $a0, 0x2($a2)
.L800B068C:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B068C
     addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $zero, 0x6C($a2)
    sw $zero, 0x70($a2)
    sw $zero, 0x74($a2)
    sw $zero, 0x78($a2)
    sh $zero, 0x84($a2)
    sh $zero, 0x86($a2)
    sh $zero, 0x88($a2)
    sh $zero, 0x8A($a2)
.L800B06E8:
    addu $v1, $a2, $zero
    lui $v0, 0xFFFE
    ori $v0, $v0, 0x2000
    sw $v1, 0x44($t4)
    jr $ra
     sw $v0, 0x70($v1)

# @routine snobo2 800B0700 BlinkAngerBubble
# WHAT IT DOES: Lets the bubble above the angry moogle blink. From frame 61 on it is there for four frames of eight.
# HOW: Counts the frames; from then on bit 2 of the count tells whether the bubble's model is shown or none.
# Entry: the actor. Exit: its model.
.section .text.BlinkAngerBubble, "ax", @progbits
.globl BlinkAngerBubble
BlinkAngerBubble:
    lhu $v0, 0x84($a0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sh $v1, 0x84($a0)
    sra $v1, $v0, 16
    slti $v0, $v1, 0x3D
    bne $v0, $zero, .L800B0738
     andi $v0, $v1, 0x4
    beq $v0, $zero, .L800B0734
     ori $v0, $zero, 0xDE
    j .L800B0738
     sh $v0, 0x4($a0)
.L800B0734:
    sh $zero, 0x4($a0)
.L800B0738:
    jr $ra
     nop

# @routine snobo2 800B0740 SeatTableMoogle
# WHAT IT DOES: Lets the moogle sit at its table for 121 frames. Then it jumps up and throws the table at the rider.
# HOW: The table gets a sixteenth of the way to him as its movement, and he falls when it hits him. The cup flies to a
#      side by chance.
# Entry: the actor. Exit: the next routines of the moogle, the table and the cup.
.section .text.SeatTableMoogle, "ax", @progbits
.globl SeatTableMoogle
SeatTableMoogle:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    lhu $v0, 0x84($a0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x79
    bne $v0, $zero, .L800B082C
     sh $v1, 0x84($a0)
    ori $v0, $zero, 0xDA
    sh $v0, 0x4($a0)
    ori $v0, $zero, 0xDB
    sh $v0, 0x6($a0)
    lui $v0, %hi(AngerTableMoogle)
    addiu $v0, $v0, %lo(AngerTableMoogle)
    lw $s0, 0x40($a0)
    ori $v1, $zero, 0x40
    sw $v0, 0x38($a0)
    ori $v0, $zero, 0x80
    sh $v0, 0x16($a0)
    lui $v0, %hi(ThrowMoogleTable)
    addiu $v0, $v0, %lo(ThrowMoogleTable)
    sh $zero, 0x84($a0)
    sh $v1, 0x14($a0)
    sw $v0, 0x38($s0)
    ori $v0, $zero, 0xC0
    sh $v0, 0x14($s0)
    ori $v0, $zero, 0xC
    sh $v1, 0x16($s0)
    sb $v0, 0x1D($s0)
    sb $v0, 0x1C($s0)
    sb $v0, 0x1B($s0)
    sb $v0, 0x1A($s0)
    lui $v0, %hi(kept_rider_place)
    lw $v0, %lo(kept_rider_place)($v0)
    lw $v1, 0x28($s0)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 4
    sw $v0, 0x6C($s0)
    lui $v0, %hi(D_800DDE50)
    lw $v0, %lo(D_800DDE50)($v0)
    lw $v1, 0x30($s0)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 4
    sw $v0, 0x74($s0)
    lw $s0, 0x44($a0)
    lui $v0, %hi(ThrowMoogleCup)
    addiu $v0, $v0, %lo(ThrowMoogleCup)
    jal func_80042BE0
     sw $v0, 0x38($s0)
    andi $v0, $v0, 0x1F
    ori $v1, $zero, 0x10
    subu $v1, $v1, $v0
    sll $v1, $v1, 11
    sw $v1, 0x6C($s0)
.L800B082C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B0840 AngerTableMoogle
# WHAT IT DOES: Lets the angry moogle stand, and sit down again after 61 frames.
# HOW: A hard hit throws it up and takes the bubble away, a soft one lets both go.
# Entry: the actor. Exit: its models, and its next routine once it was hit.
.section .text.AngerTableMoogle, "ax", @progbits
.globl AngerTableMoogle
AngerTableMoogle:
    addiu $sp, $sp, -0x18
    addu $a2, $a0, $zero
    sw $ra, 0x10($sp)
    lbu $v0, 0x1($a2)
    nop
    beq $v0, $zero, .L800B08DC
     ori $v1, $zero, 0x3D
    lbu $v0, 0x1($a2)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800B08C8
     lui $v0, 0xFFFE
    lw $v1, 0x7C($a2)
    lw $a0, 0x80($a2)
    lw $a1, 0x3C($a2)
    sw $v0, 0x70($a2)
    ori $v0, $zero, 0xCA
    sh $v0, 0x4($a2)
    ori $v0, $zero, 0xD0
    sh $v0, 0x6($a2)
    lui $v0, %hi(ThrowSlopeMoogle)
    addiu $v0, $v0, %lo(ThrowSlopeMoogle)
    sb $zero, 0x1($a2)
    sh $zero, 0x14($a2)
    sw $a0, 0x74($a2)
    ori $a0, $zero, 0x3
    sw $v1, 0x6C($a2)
    sb $zero, 0x0($a1)
    ori $a1, $zero, 0x135
    sw $v0, 0x38($a2)
    jal PlaySnowboardSound
     addu $a2, $zero, $zero
    j .L800B0908
     nop
.L800B08C8:
    lui $v0, %hi(FadeTableMoogle)
    addiu $v0, $v0, %lo(FadeTableMoogle)
    sh $zero, 0x84($a2)
    j .L800B0908
     sw $v0, 0x38($a2)
.L800B08DC:
    lhu $v0, 0x84($a2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x84($a2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L800B0908
     ori $v0, $zero, 0xD8
    sh $v0, 0x4($a2)
    ori $v0, $zero, 0xD9
    sh $v0, 0x6($a2)
.L800B0908:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B0918 FadeTableMoogle
# WHAT IT DOES: Lets the angry moogle and its bubble stand for 61 frames, flicker for 31 and go.
# HOW: The bubble gets the moogle's count of fade frames each time, so both flicker together. The bubble is found in
#      the moogle's own values.
# Entry: the actor. Exit: both actors are free at the end.
.section .text.FadeTableMoogle, "ax", @progbits
.globl FadeTableMoogle
FadeTableMoogle:
    lhu $v0, 0x84($a0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3D
    bne $v0, $zero, .L800B0968
     sh $v1, 0x84($a0)
    lhu $v0, 0x8A($a0)
    lw $v1, 0x3C($a0)
    addiu $a1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L800B0964
     sh $a1, 0x8A($a0)
    sb $zero, 0x0($a0)
    j .L800B0968
     sb $zero, 0x0($v1)
.L800B0964:
    sh $a1, 0x8A($v1)
.L800B0968:
    jr $ra
     nop

# @routine snobo2 800B0970 ThrowMoogleTable
# WHAT IT DOES: Lets the table fly at the rider, turning over for 21 frames, until it is on the ground.
# HOW: Once it has hit him it cannot do so again.
# Entry: the actor. Exit: its place, its next routine on the ground.
.section .text.ThrowMoogleTable, "ax", @progbits
.globl ThrowMoogleTable
ThrowMoogleTable:
    addiu $sp, $sp, -0x18
    addu $t0, $a0, $zero
    lui $a0, 0xFFFF
    ori $a0, $a0, 0x4FBE
    lui $a1, 0x633C
    sw $ra, 0x10($sp)
    lw $v0, 0x30($t0)
    lw $v1, 0x74($t0)
    ori $a1, $a1, 0xB007
    addu $v0, $v0, $v1
    sw $v0, 0x30($t0)
    lw $v1, 0x30($t0)
    lui $a3, 0x1
    sra $v1, $v1, 12
    addu $v1, $v1, $a0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $a2, $v0, 2
    subu $a2, $a2, $v0
    mult $a2, $a1
    ori $a3, $a3, 0xA36
    sra $a2, $a2, 31
    lw $v1, 0x70($t0)
    lw $v0, 0x28($t0)
    lw $a0, 0x2C($t0)
    lw $a1, 0x6C($t0)
    addiu $v1, $v1, 0x1000
    addu $a0, $v1, $a0
    addu $v0, $v0, $a1
    sw $v0, 0x28($t0)
    sw $v1, 0x70($t0)
    mfhi $v0
    sra $v0, $v0, 15
    subu $v0, $v0, $a2
    addu $v0, $v0, $a3
    sll $v1, $v0, 12
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800B0A38
     nop
    addu $a0, $v1, $zero
    lui $v0, %hi(FadeStorySnowman)
    addiu $v0, $v0, %lo(FadeStorySnowman)
    sh $zero, 0x14($t0)
    sw $v0, 0x38($t0)
.L800B0A38:
    lhu $v0, 0x86($t0)
    sw $a0, 0x2C($t0)
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x15
    beq $v0, $zero, .L800B0A68
     sh $v1, 0x86($t0)
    lhu $v0, 0x1E($t0)
    sh $zero, 0x24($t0)
    addiu $v0, $v0, 0x60
    sh $v0, 0x1E($t0)
.L800B0A68:
    lbu $v0, 0x1($t0)
    nop
    beq $v0, $zero, .L800B0A8C
     ori $a0, $zero, 0x3
    ori $a1, $zero, 0xF0
    addu $a2, $zero, $zero
    sh $zero, 0x14($t0)
    jal PlaySnowboardSound
     sb $zero, 0x1($t0)
.L800B0A8C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B0A9C ThrowMoogleCup
# WHAT IT DOES: Lets the cup fly against the way of the ride, 4 pixels a frame, until it is on the ground.
# HOW: Sideways it keeps its speed, and it falls faster by a pixel a frame. When the next step would take it below
#      the ground it is put there, and the routine that lets things stand, flicker and go takes over.
# Entry: the actor. Exit: its place, its next routine on the ground.
.section .text.ThrowMoogleCup, "ax", @progbits
.globl ThrowMoogleCup
ThrowMoogleCup:
    addu $t0, $a0, $zero
    lui $a0, 0xFFFF
    ori $a0, $a0, 0x4FBE
    lui $a1, 0x633C
    lw $v0, 0x30($t0)
    ori $a1, $a1, 0xB007
    addiu $v0, $v0, -0x4000
    sw $v0, 0x30($t0)
    lw $v1, 0x30($t0)
    lui $a3, 0x1
    sra $v1, $v1, 12
    addu $v1, $v1, $a0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $a2, $v0, 2
    subu $a2, $a2, $v0
    mult $a2, $a1
    ori $a3, $a3, 0xA36
    sra $a2, $a2, 31
    lw $v1, 0x70($t0)
    lw $v0, 0x28($t0)
    lw $a0, 0x2C($t0)
    lw $a1, 0x6C($t0)
    addiu $v1, $v1, 0x1000
    addu $a0, $v1, $a0
    addu $v0, $v0, $a1
    sw $v0, 0x28($t0)
    sw $v1, 0x70($t0)
    mfhi $v0
    sra $v0, $v0, 15
    subu $v0, $v0, $a2
    addu $v0, $v0, $a3
    sll $v0, $v0, 12
    addiu $v1, $v0, 0x20
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800B0B58
     nop
    addu $a0, $v1, $zero
    lui $v0, %hi(FadeStorySnowman)
    addiu $v0, $v0, %lo(FadeStorySnowman)
    sw $v0, 0x38($t0)
.L800B0B58:
    jr $ra
     sw $a0, 0x2C($t0)

# @routine snobo2 800B0B60 AddThrownDomeMoogle
# WHAT IT DOES: Lets a moogle fly out of a dome that has broken, with the place and movement of the dome's first piece.
# HOW: The place, with the height of the ground, goes into what such a moogle begins with; the movement is copied
#      into the new actor. It is not looked at whether an actor was free.
# Entry: the actor of the dome. Exit: one more actor.
.section .text.AddThrownDomeMoogle, "ax", @progbits
.globl AddThrownDomeMoogle
AddThrownDomeMoogle:
    addu $t3, $a0, $zero
    lui $a1, %hi(D_800DFD64)
    addiu $a1, $a1, %lo(D_800DFD64)
    lw $v0, 0x28($t3)
    lw $v1, 0x2C($t3)
    lw $a0, 0x30($t3)
    sw $v0, 0x0($a1)
    sw $v1, 0x4($a1)
    sw $a0, 0x8($a1)
    lw $v0, 0x34($t3)
    nop
    sw $v0, 0xC($a1)
    ori $t4, $zero, 0x1
    ori $a1, $zero, 0x1F
    lui $a3, %hi(saucer_actors)
    addiu $a3, $a3, %lo(saucer_actors)
    addiu $a2, $zero, -0x1
    lui $t2, %hi(saucer_piece_in_course)
    lhu $t2, %lo(saucer_piece_in_course)($t2)
    lui $v1, %hi(saucer_actor_slot)
    lh $v1, %lo(saucer_actor_slot)($v1)
.L800B0BB4:
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a0, $v0, $a3
    lbu $v0, 0x0($a0)
    nop
    bne $v0, $zero, .L800B0BF4
     addiu $v0, $v1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800B0C04
     addu $a2, $a0, $zero
.L800B0BF4:
    addiu $a1, $a1, -0x1
    bne $a1, $a2, .L800B0BB4
     andi $v1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B0C04:
    beq $a2, $zero, .L800B0C80
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_thrown_moogle_template)
    addiu $a3, $a3, %lo(saucer_thrown_moogle_template)
    addiu $t1, $a3, 0x40
    sb $t4, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B0C24:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B0C24
     addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $zero, 0x6C($a2)
    sw $zero, 0x70($a2)
    sw $zero, 0x74($a2)
    sw $zero, 0x78($a2)
    sh $zero, 0x84($a2)
    sh $zero, 0x86($a2)
    sh $zero, 0x88($a2)
    sh $zero, 0x8A($a2)
.L800B0C80:
    lw $v0, 0x6C($t3)
    lw $v1, 0x70($t3)
    lw $a0, 0x74($t3)
    lw $a1, 0x78($t3)
    sw $v0, 0x6C($a2)
    sw $v1, 0x70($a2)
    sw $a0, 0x74($a2)
    sw $a1, 0x78($a2)
    jr $ra
     nop

# @routine snobo2 800B0CA8 AddRunningDomeMoogle
# WHAT IT DOES: Lets a moogle fly out of a dome that has broken, which will run away in a curve.
# HOW: As for the moogle that only flies out, but the first of its own values is set to 32 or -32: the turn it makes
#      in each frame once it runs. It is not looked at whether an actor was free.
# Entry: the actor of the dome, the side it will turn to. Exit: one more actor.
.section .text.AddRunningDomeMoogle, "ax", @progbits
.globl AddRunningDomeMoogle
AddRunningDomeMoogle:
    lui $v1, %hi(D_800DFDC0)
    addiu $v1, $v1, %lo(D_800DFDC0)
    beq $a1, $zero, .L800B0CD4
     addu $t3, $a0, $zero
    j .L800B0CD8
     ori $v0, $zero, 0x20
.L800B0CC0:
    andi $v0, $v0, 0x1F
    lui $at, %hi(saucer_actor_slot)
    sh $v0, %lo(saucer_actor_slot)($at)
    j .L800B0D68
     addu $a2, $a0, $zero
.L800B0CD4:
    addiu $v0, $zero, -0x20
.L800B0CD8:
    sw $v0, 0x0($v1)
    lui $a1, %hi(D_800DFDAC)
    addiu $a1, $a1, %lo(D_800DFDAC)
    lw $v0, 0x28($t3)
    lw $v1, 0x2C($t3)
    lw $a0, 0x30($t3)
    sw $v0, 0x0($a1)
    sw $v1, 0x4($a1)
    sw $a0, 0x8($a1)
    lw $v0, 0x34($t3)
    nop
    sw $v0, 0xC($a1)
    ori $t4, $zero, 0x1
    ori $a1, $zero, 0x1F
    lui $a3, %hi(saucer_actors)
    addiu $a3, $a3, %lo(saucer_actors)
    addiu $a2, $zero, -0x1
    lui $t2, %hi(saucer_piece_in_course)
    lhu $t2, %lo(saucer_piece_in_course)($t2)
    lui $v1, %hi(saucer_actor_slot)
    lh $v1, %lo(saucer_actor_slot)($v1)
.L800B0D2C:
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a0, $v0, $a3
    lbu $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L800B0CC0
     addiu $v0, $v1, 0x1
    addiu $a1, $a1, -0x1
    bne $a1, $a2, .L800B0D2C
     andi $v1, $v0, 0x1F
    addu $a2, $zero, $zero
.L800B0D68:
    beq $a2, $zero, .L800B0DE4
     addiu $t0, $a2, 0x4
    lui $a3, %hi(saucer_running_moogle_template)
    addiu $a3, $a3, %lo(saucer_running_moogle_template)
    addiu $t1, $a3, 0x40
    sb $t4, 0x0($a2)
    sb $zero, 0x1($a2)
    sh $t2, 0x2($a2)
.L800B0D88:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800B0D88
     addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $zero, 0x6C($a2)
    sw $zero, 0x70($a2)
    sw $zero, 0x74($a2)
    sw $zero, 0x78($a2)
    sh $zero, 0x84($a2)
    sh $zero, 0x86($a2)
    sh $zero, 0x88($a2)
    sh $zero, 0x8A($a2)
.L800B0DE4:
    lw $v0, 0x6C($t3)
    lw $v1, 0x70($t3)
    lw $a0, 0x74($t3)
    lw $a1, 0x78($t3)
    sw $v0, 0x6C($a2)
    sw $v1, 0x70($a2)
    sw $a0, 0x74($a2)
    sw $a1, 0x78($a2)
    jr $ra
     nop

# @routine snobo2 800B0E0C LandDomeMoogle
# WHAT IT DOES: Lets a moogle from a dome fly, turning over, until it stands on the ground.
# HOW: It falls faster by a pixel a frame and turns over once in 64 frames. When it comes down to 64 pixels above the
#      ground it is put on it, gets the models, size and hits of a standing moogle and a sound, and the routine that
#      lets it run takes over.
# Entry: the actor. Exit: its place, its next routine on the ground. It is free when the rider is more than 512 pixels
#      past it.
.section .text.LandDomeMoogle, "ax", @progbits
.globl LandDomeMoogle
LandDomeMoogle:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(D_800DDE50)
    lw $v0, %lo(D_800DDE50)($v0)
    addu $t0, $a0, $zero
    sw $ra, 0x10($sp)
    lw $v1, 0x30($t0)
    nop
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    slti $v0, $v0, 0x201
    bne $v0, $zero, .L800B0E44
     lui $a0, 0xFFFF
    j .L800B0F8C
     sb $zero, 0x0($t0)
.L800B0E44:
    ori $a0, $a0, 0x4FBE
    lui $a1, 0x633C
    ori $a1, $a1, 0xB007
    lui $a3, 0x1
    lw $a2, 0x30($t0)
    lw $v0, 0x74($t0)
    ori $a3, $a3, 0xA36
    addu $a2, $a2, $v0
    sra $v1, $a2, 12
    addu $v1, $v1, $a0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $a0, $v0, 2
    subu $a0, $a0, $v0
    mult $a0, $a1
    lw $v0, 0x28($t0)
    lw $v1, 0x6C($t0)
    lw $a1, 0x70($t0)
    sra $a0, $a0, 31
    sw $a2, 0x30($t0)
    addu $v0, $v0, $v1
    lw $v1, 0x2C($t0)
    addiu $a1, $a1, 0x1000
    sw $v0, 0x28($t0)
    sw $a1, 0x70($t0)
    addu $v1, $a1, $v1
    mfhi $v0
    sra $v0, $v0, 15
    subu $v0, $v0, $a0
    addu $v0, $v0, $a3
    blez $a1, .L800B0F5C
     sll $a0, $v0, 12
    lui $v0, 0xFFFC
    addu $v0, $a0, $v0
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800B0F5C
     ori $v0, $zero, 0x1
    sb $v0, 0x0($t0)
    ori $v0, $zero, 0xDB
    sh $v0, 0x4($t0)
    ori $v0, $zero, 0xDA
    sh $v0, 0x6($t0)
    ori $v0, $zero, 0x40
    sh $v0, 0x14($t0)
    sh $v0, 0x18($t0)
    sh $v0, 0x16($t0)
    ori $v0, $zero, 0xA
    sb $v0, 0x1D($t0)
    sb $v0, 0x1C($t0)
    lui $v0, %hi(RunSlopeMoogle)
    addiu $v0, $v0, %lo(RunSlopeMoogle)
    sw $a0, 0x2C($t0)
    ori $a0, $zero, 0x3
    ori $a1, $zero, 0x38
    addu $a2, $zero, $zero
    sh $zero, 0x1E($t0)
    sh $zero, 0x20($t0)
    sh $zero, 0x24($t0)
    sh $zero, 0x86($t0)
    sh $zero, 0x84($t0)
    jal PlaySnowboardSound
     sw $v0, 0x38($t0)
    j .L800B0F8C
     nop
.L800B0F5C:
    lhu $v0, 0x86($t0)
    sw $v1, 0x2C($t0)
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x40
    beq $v0, $zero, .L800B0F8C
     sh $v1, 0x86($t0)
    lhu $v0, 0x1E($t0)
    sh $zero, 0x24($t0)
    addiu $v0, $v0, -0x40
    sh $v0, 0x1E($t0)
.L800B0F8C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B0F9C RunSlopeMoogle
# WHAT IT DOES: Lets a moogle run away in a curve, 12 pixels a frame, after it has stood for 15 frames.
# HOW: At the edge of the course it falls over. The models for that are set, but those for running take their place at
#      once. A hard hit throws it up, a soft one lets it go.
# Entry: the actor, the fast RAM. Exit: its place and turn, and its next routine once it was hit.
.section .text.RunSlopeMoogle, "ax", @progbits
.globl RunSlopeMoogle
RunSlopeMoogle:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    lbu $v0, 0x1($s0)
    nop
    beq $v0, $zero, .L800B1038
     addu $s1, $a1, $zero
    lbu $v0, 0x1($s0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800B1024
     ori $a0, $zero, 0x3
    ori $a1, $zero, 0x135
    addu $a2, $zero, $zero
    lw $v1, 0x7C($s0)
    lw $a3, 0x80($s0)
    lui $v0, 0xFFFE
    sw $v0, 0x70($s0)
    ori $v0, $zero, 0xCA
    sh $v0, 0x4($s0)
    ori $v0, $zero, 0xD0
    sh $v0, 0x6($s0)
    lui $v0, %hi(ThrowSlopeMoogle)
    addiu $v0, $v0, %lo(ThrowSlopeMoogle)
    sb $zero, 0x1($s0)
    sh $zero, 0x14($s0)
    sw $v0, 0x38($s0)
    sw $v1, 0x6C($s0)
    jal PlaySnowboardSound
     sw $a3, 0x74($s0)
    j .L800B11E8
     nop
.L800B1024:
    lui $v0, %hi(FadeStorySnowman)
    addiu $v0, $v0, %lo(FadeStorySnowman)
    sh $zero, 0x84($s0)
    j .L800B11E8
     sw $v0, 0x38($s0)
.L800B1038:
    lh $v0, 0x86($s0)
    nop
    beq $v0, $zero, .L800B1068
     ori $v0, $zero, 0x400
    lh $v1, 0x1E($s0)
    nop
    beq $v1, $v0, .L800B11E8
     addu $a0, $v1, $zero
    addiu $v0, $a0, 0x80
    sh $v0, 0x1E($s0)
    j .L800B11E8
     sh $zero, 0x24($s0)
.L800B1068:
    lhu $v0, 0x84($s0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L800B11E8
     sh $v1, 0x84($s0)
    addiu $a0, $s1, 0x44
    addiu $a1, $s1, 0x3A4
    lhu $v0, 0x20($s0)
    lhu $v1, 0x3C($s0)
    addiu $a2, $s1, 0x58
    sh $zero, 0x24($s0)
    addu $v0, $v0, $v1
    sll $v0, $v0, 16
    sra $a3, $v0, 16
    andi $v0, $a3, 0xFFF
    sll $v0, $v0, 2
    lui $v1, %hi(sin_cos_rows)
    addiu $v1, $v1, %lo(sin_cos_rows)
    addu $v0, $v0, $v1
    sh $a3, 0x20($s0)
    lhu $v1, 0x0($v0)
    lhu $a3, 0x2($v0)
    ori $v0, $zero, 0x1000
    sh $v0, 0x4C($s1)
    addiu $v0, $zero, -0xC00
    sh $zero, 0x46($s1)
    sh $zero, 0x4A($s1)
    sh $zero, 0x4E($s1)
    sh $zero, 0x52($s1)
    sh $zero, 0x3A4($s1)
    sh $v0, 0x3A8($s1)
    sh $v1, 0x48($s1)
    subu $v1, $zero, $v1
    sh $a3, 0x44($s1)
    sh $v1, 0x50($s1)
    jal ApplyMatrix
     sh $a3, 0x54($s1)
    lui $a0, 0xFFFF
    ori $a0, $a0, 0x4FBE
    lui $a2, 0x633C
    ori $a2, $a2, 0xB007
    lw $v0, 0x58($s1)
    lw $v1, 0x28($s0)
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    sw $v0, 0x28($s0)
    lw $a1, 0x60($s1)
    lw $v0, 0x30($s0)
    sll $a1, $a1, 4
    addu $a1, $a1, $v0
    sra $v1, $a1, 12
    addu $v1, $v1, $a0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v1, $v0, 2
    subu $v1, $v1, $v0
    mult $v1, $a2
    lw $a3, 0x28($s0)
    lui $a2, 0x1
    ori $a2, $a2, 0xA36
    lui $a0, 0xFFF1
    ori $a0, $a0, 0x260
    srl $a3, $a3, 12
    sra $v1, $v1, 31
    addu $a0, $a3, $a0
    sltiu $a0, $a0, 0xB61
    sw $a1, 0x30($s0)
    mfhi $v0
    sra $v0, $v0, 15
    subu $v0, $v0, $v1
    addu $v0, $v0, $a2
    sll $v0, $v0, 12
    bne $a0, $zero, .L800B11CC
     sw $v0, 0x2C($s0)
    ori $v0, $zero, 0x1
    sh $v0, 0x86($s0)
    ori $v0, $zero, 0xE3
    sh $v0, 0x4($s0)
    ori $v0, $zero, 0xE4
    sh $v0, 0x6($s0)
.L800B11CC:
    lhu $a0, 0x84($s0)
    ori $v0, $zero, 0xC9
    sh $v0, 0x4($s0)
    sll $a0, $a0, 16
    jal GetRunningMoogleModel
     sra $a0, $a0, 17
    sh $v0, 0x6($s0)
.L800B11E8:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
