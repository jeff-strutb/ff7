# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 80032614 OrderVibratoOn
# WHAT IT DOES: Order B4: starts vibrato.
# HOW: Three bytes: how long after the start of a note it comes, its speed and its wave. For an effect the
#      first byte is the depth instead, and vibrato comes at once.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderVibratoOn, "ax", @progbits
.globl OrderVibratoOn
OrderVibratoOn:
    addu $a1, $a0, $zero
    lw $v0, 0x38($a1)
    lhu $v1, 0x54($a1)
    ori $v0, $v0, 0x1
    beq $v1, $zero, .L80032654
     sw $v0, 0x38($a1)
    lw $v1, 0x0($a1)
    sh $zero, 0x72($a1)
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a1)
    lbu $v0, 0x0($v1)
    nop
    beq $v0, $zero, .L80032670
     sll $v0, $v0, 8
    j .L80032670
     sh $v0, 0x7E($a1)
.L80032654:
    lw $v0, 0x0($a1)
    nop
    addiu $v1, $v0, 0x1
    sw $v1, 0x0($a1)
    lbu $v0, 0x0($v0)
    nop
    sh $v0, 0x72($a1)
.L80032670:
    lw $v0, 0x0($a1)
    nop
    addiu $v1, $v0, 0x1
    sw $v1, 0x0($a1)
    lbu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L80032698
     sh $v0, 0x76($a1)
    ori $v0, $zero, 0x100
    sh $v0, 0x76($a1)
.L80032698:
    lw $v1, 0x0($a1)
    lhu $a0, 0x30($a1)
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a1)
    lbu $v0, 0x0($v1)
    lhu $v1, 0x7E($a1)
    sh $v0, 0x7A($a1)
    andi $v0, $v1, 0x7F00
    andi $v1, $v1, 0x8000
    beq $v1, $zero, .L800326CC
     srl $a2, $v0, 8
    j .L800326DC
     mult $a2, $a0
.L800326CC:
    sll $v0, $a0, 4
    subu $v0, $v0, $a0
    sra $v0, $v0, 8
    mult $a2, $v0
.L800326DC:
    mflo $v0
    sra $v1, $v0, 7
    lhu $v0, 0x7A($a1)
    sh $v1, 0x7C($a1)
    lhu $v1, 0x72($a1)
    sll $v0, $v0, 2
    lui $at, %hi(swing_waves)
    addiu $at, $at, %lo(swing_waves)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    ori $v0, $zero, 0x1
    sh $v1, 0x74($a1)
    sh $v0, 0x78($a1)
    jr $ra
     sw $a0, 0x18($a1)

# @routine main 80032718 OrderVibratoDepth
# WHAT IT DOES: Order B5: sets the depth of the vibrato.
# HOW: One byte; its highest bit makes the vibrato much wider.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderVibratoDepth, "ax", @progbits
.globl OrderVibratoDepth
OrderVibratoDepth:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $v0, 0x0($v1)
    lw $a1, 0x30($a0)
    sll $v0, $v0, 8
    andi $v1, $v0, 0x7F00
    sh $v0, 0x7E($a0)
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L80032750
     srl $v1, $v1, 8
    j .L80032760
     mult $v1, $a1
.L80032750:
    sll $v0, $a1, 4
    subu $v0, $v0, $a1
    sra $v0, $v0, 8
    mult $v1, $v0
.L80032760:
    mflo $v0
    sra $v0, $v0, 7
    jr $ra
     sh $v0, 0x7C($a0)

# @routine main 80032770 OrderVibratoDepthSlide
# WHAT IT DOES: Order DD: lets the depth of the vibrato slide to a new one.
# HOW: The time, then the depth. A time of 0 means 256 ticks.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderVibratoDepthSlide, "ax", @progbits
.globl OrderVibratoDepthSlide
OrderVibratoDepthSlide:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $a1, 0x0($v1)
    nop
    bne $a1, $zero, .L80032794
     addiu $v0, $v1, 0x2
    ori $a1, $zero, 0x100
.L80032794:
    sw $v0, 0x0($a0)
    lbu $v0, 0x1($v1)
    lhu $v1, 0x7E($a0)
    sll $v0, $v0, 8
    subu $v0, $v0, $v1
    div $zero, $v0, $a1
    bne $a1, $zero, .L800327B8
     nop
    break 7
.L800327B8:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L800327D0
     lui $at, 0x8000
    bne $v0, $at, .L800327D0
     nop
    break 6
.L800327D0:
    mflo $v0
    sh $a1, 0x80($a0)
    jr $ra
     sh $v0, 0x82($a0)

# @routine main 800327E0 OrderVibratoOff
# WHAT IT DOES: Order B6: ends the vibrato.
# HOW: The pitch goes back to the note.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderVibratoOff, "ax", @progbits
.globl OrderVibratoOff
OrderVibratoOff:
    lw $v0, 0x38($a0)
    lw $v1, 0xE0($a0)
    addiu $a1, $zero, -0x2
    sh $zero, 0xD6($a0)
    and $v0, $v0, $a1
    ori $v1, $v1, 0x10
    sw $v0, 0x38($a0)
    jr $ra
     sw $v1, 0xE0($a0)

# @routine main 80032804 OrderTremoloOn
# WHAT IT DOES: Order B8: starts tremolo.
# HOW: Three bytes as in order B4, for the volume.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderTremoloOn, "ax", @progbits
.globl OrderTremoloOn
OrderTremoloOn:
    addu $a1, $a0, $zero
    lw $v0, 0x38($a1)
    lhu $v1, 0x54($a1)
    ori $v0, $v0, 0x2
    beq $v1, $zero, .L80032844
     sw $v0, 0x38($a1)
    lw $v1, 0x0($a1)
    sh $zero, 0x86($a1)
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a1)
    lbu $v0, 0x0($v1)
    nop
    beq $v0, $zero, .L80032860
     sll $v0, $v0, 8
    j .L80032860
     sh $v0, 0x90($a1)
.L80032844:
    lw $v0, 0x0($a1)
    nop
    addiu $v1, $v0, 0x1
    sw $v1, 0x0($a1)
    lbu $v0, 0x0($v0)
    nop
    sh $v0, 0x86($a1)
.L80032860:
    lw $v0, 0x0($a1)
    nop
    addiu $v1, $v0, 0x1
    sw $v1, 0x0($a1)
    lbu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L80032888
     sh $v0, 0x8A($a1)
    ori $v0, $zero, 0x100
    sh $v0, 0x8A($a1)
.L80032888:
    lw $v1, 0x0($a1)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a1)
    lbu $v0, 0x0($v1)
    nop
    sh $v0, 0x8E($a1)
    lhu $v0, 0x8E($a1)
    lhu $v1, 0x86($a1)
    sll $v0, $v0, 2
    lui $at, %hi(swing_waves)
    addiu $at, $at, %lo(swing_waves)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    ori $v0, $zero, 0x1
    sh $v1, 0x88($a1)
    sh $v0, 0x8C($a1)
    jr $ra
     sw $a0, 0x1C($a1)

# @routine main 800328D4 OrderTremoloDepth
# WHAT IT DOES: Order B9: sets the depth of the tremolo.
# HOW: One byte.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderTremoloDepth, "ax", @progbits
.globl OrderTremoloDepth
OrderTremoloDepth:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $v0, 0x0($v1)
    nop
    sll $v0, $v0, 8
    jr $ra
     sh $v0, 0x90($a0)

# @routine main 800328F8 OrderTremoloDepthSlide
# WHAT IT DOES: Order DE: lets the depth of the tremolo slide to a new one.
# HOW: The time, then the depth. A time of 0 means 256 ticks.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderTremoloDepthSlide, "ax", @progbits
.globl OrderTremoloDepthSlide
OrderTremoloDepthSlide:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $a1, 0x0($v1)
    nop
    bne $a1, $zero, .L8003291C
     addiu $v0, $v1, 0x2
    ori $a1, $zero, 0x100
.L8003291C:
    sw $v0, 0x0($a0)
    lbu $v0, 0x1($v1)
    lhu $v1, 0x90($a0)
    sll $v0, $v0, 8
    subu $v0, $v0, $v1
    div $zero, $v0, $a1
    bne $a1, $zero, .L80032940
     nop
    break 7
.L80032940:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L80032958
     lui $at, 0x8000
    bne $v0, $at, .L80032958
     nop
    break 6
.L80032958:
    mflo $v0
    sh $a1, 0x92($a0)
    jr $ra
     sh $v0, 0x94($a0)

# @routine main 80032968 OrderTremoloOff
# WHAT IT DOES: Order BA: ends the tremolo.
# HOW: The volume goes back to the note's.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderTremoloOff, "ax", @progbits
.globl OrderTremoloOff
OrderTremoloOff:
    lw $v0, 0x38($a0)
    lw $v1, 0xE0($a0)
    addiu $a1, $zero, -0x3
    sh $zero, 0xD8($a0)
    and $v0, $v0, $a1
    ori $v1, $v1, 0x3
    sw $v0, 0x38($a0)
    jr $ra
     sw $v1, 0xE0($a0)

# @routine main 8003298C OrderPanSwingOn
# WHAT IT DOES: Order BC: lets the sound swing from side to side.
# HOW: Two bytes, the speed and the wave. A time of 0 means 256 ticks.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderPanSwingOn, "ax", @progbits
.globl OrderPanSwingOn
OrderPanSwingOn:
    lw $v0, 0x38($a0)
    lw $v1, 0x0($a0)
    ori $v0, $v0, 0x4
    sw $v0, 0x38($a0)
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800329BC
     sh $v0, 0x98($a0)
    ori $v0, $zero, 0x100
    sh $v0, 0x98($a0)
.L800329BC:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $v0, 0x0($v1)
    nop
    sh $v0, 0x9C($a0)
    lhu $v0, 0x9C($a0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(swing_waves)
    addiu $at, $at, %lo(swing_waves)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    ori $v0, $zero, 0x1
    sh $v0, 0x9A($a0)
    jr $ra
     sw $v1, 0x20($a0)

# @routine main 80032A04 OrderPanSwingDepth
# WHAT IT DOES: Order BD: sets how far the sound swings from side to side.
# HOW: One byte.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderPanSwingDepth, "ax", @progbits
.globl OrderPanSwingDepth
OrderPanSwingDepth:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $v0, 0x0($v1)
    nop
    sll $v0, $v0, 7
    jr $ra
     sh $v0, 0x9E($a0)

# @routine main 80032A28 OrderPanSwingDepthSlide
# WHAT IT DOES: Order DF: lets the width of the swing slide to a new one.
# HOW: The time, then the width. A time of 0 means 256 ticks.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderPanSwingDepthSlide, "ax", @progbits
.globl OrderPanSwingDepthSlide
OrderPanSwingDepthSlide:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lbu $a1, 0x0($v1)
    nop
    bne $a1, $zero, .L80032A4C
     addiu $v0, $v1, 0x2
    ori $a1, $zero, 0x100
.L80032A4C:
    sw $v0, 0x0($a0)
    lbu $v0, 0x1($v1)
    lhu $v1, 0x9E($a0)
    sll $v0, $v0, 7
    subu $v0, $v0, $v1
    div $zero, $v0, $a1
    bne $a1, $zero, .L80032A70
     nop
    break 7
.L80032A70:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L80032A88
     lui $at, 0x8000
    bne $v0, $at, .L80032A88
     nop
    break 6
.L80032A88:
    mflo $v0
    sh $a1, 0xA0($a0)
    jr $ra
     sh $v0, 0xA2($a0)

# @routine main 80032A98 OrderPanSwingOff
# WHAT IT DOES: Order BE: ends the swing from side to side.
# HOW: The pan goes back to the track's.
# Entry: the track, its player, its voice. Exit: the track.
.section .text.OrderPanSwingOff, "ax", @progbits
.globl OrderPanSwingOff
OrderPanSwingOff:
    lw $v0, 0x38($a0)
    lw $v1, 0xE0($a0)
    addiu $a1, $zero, -0x5
    sh $zero, 0xDA($a0)
    and $v0, $v0, $a1
    ori $v1, $v1, 0x3
    sw $v0, 0x38($a0)
    jr $ra
     sw $v1, 0xE0($a0)
