# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine jet 800A7C88 CoasterSetUpDisplays
# WHAT IT DOES: Sets both displays up, and the geometry processor for them.
# HOW: They lie one above the other in the graphics memory, 320 by 240 each. The eye is 256 before the picture and its
#      middle at 160, 160. The colour of the distance is a very dark blue. All packets get their codes and both
#      ordering tables are emptied.
# Entry: nothing. Exit: coaster_display is the first display.
.section .text.CoasterSetUpDisplays, "ax", @progbits
.globl CoasterSetUpDisplays
CoasterSetUpDisplays:
    addiu $sp, $sp, -0x28
    sw $s2, 0x20($sp)
    lui $s2, %hi(coaster_displays)
    addiu $s2, $s2, %lo(coaster_displays)
    addu $a0, $s2, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x140
    sw $s0, 0x18($sp)
    ori $s0, $zero, 0xF0
    sw $ra, 0x24($sp)
    sw $s1, 0x1C($sp)
    jal SetDefDrawEnv
     sw $s0, 0x10($sp)
    addiu $a0, $s2, 0x5C
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xF0
    ori $a3, $zero, 0x140
    jal SetDefDispEnv
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800BDEF4)
    addiu $a0, $a0, %lo(D_800BDEF4)
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xF0
    ori $a3, $zero, 0x140
    jal SetDefDrawEnv
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_800BDF50)
    addiu $a0, $a0, %lo(D_800BDF50)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x140
    jal SetDefDispEnv
     sw $s0, 0x10($sp)
    ori $a0, $zero, 0xA0
    ori $v0, $zero, 0x8
    lui $at, %hi(D_800AB8B0)
    sb $zero, %lo(D_800AB8B0)($at)
    lui $at, 0x1
    addu $at, $s2, $at
    sb $zero, 0x2674($at)
    lui $at, %hi(D_800AB8B1)
    sb $zero, %lo(D_800AB8B1)($at)
    lui $at, %hi(D_800AB8B2)
    sb $zero, %lo(D_800AB8B2)($at)
    lui $at, %hi(D_800AB8B3)
    sb $v0, %lo(D_800AB8B3)($at)
    lui $at, %hi(D_800BDF0D)
    sb $zero, %lo(D_800BDF0D)($at)
    lui $at, %hi(D_800BDF0E)
    sb $zero, %lo(D_800BDF0E)($at)
    lui $at, %hi(D_800BDF0F)
    sb $v0, %lo(D_800BDF0F)($at)
    jal SetGeomOffset
     ori $a1, $zero, 0xA0
    jal SetGeomScreen
     ori $a0, $zero, 0x100
    jal SetDispMask
     ori $a0, $zero, 0x1
    ori $a0, $zero, 0x80
    ori $a1, $zero, 0x80
    jal SetBackColor
     ori $a2, $zero, 0x80
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     ori $a2, $zero, 0x8
    addiu $s1, $s2, 0x4368
    jal CoasterSetUpPackets
     addu $a0, $s1, $zero
    lui $s0, %hi(D_800C225C)
    addiu $s0, $s0, %lo(D_800C225C)
    jal CoasterSetUpPackets
     addu $a0, $s0, $zero
    jal CoasterResetPackets
     addu $a0, $s1, $zero
    jal CoasterResetPackets
     addu $a0, $s0, $zero
    addiu $a0, $s2, 0x70
    jal ClearOTagR
     ori $a1, $zero, 0x1000
    lui $a0, %hi(D_800BDF64)
    addiu $a0, $a0, %lo(D_800BDF64)
    jal ClearOTagR
     ori $a1, $zero, 0x1000
    addiu $a0, $s2, 0x4098
    jal ClearOTagR
     ori $a1, $zero, 0xB4
    lui $a0, %hi(D_800C1F8C)
    addiu $a0, $a0, %lo(D_800C1F8C)
    jal ClearOTagR
     ori $a1, $zero, 0xB4
    lui $at, %hi(coaster_display)
    sw $s2, %lo(coaster_display)($at)
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine jet 800A7E1C CoasterClearDisplay
# WHAT IT DOES: Empties the display that is drawn next. Nothing calls it.
# HOW: Both ordering tables are cleared and the packets start from the beginning.
# Entry: nothing. Exit: nothing.
.section .text.CoasterClearDisplay, "ax", @progbits
.globl CoasterClearDisplay
CoasterClearDisplay:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(coaster_display)
    addiu $s0, $s0, %lo(coaster_display)
    sw $ra, 0x14($sp)
    lw $a0, 0x0($s0)
    ori $a1, $zero, 0x1000
    jal ClearOTagR
     addiu $a0, $a0, 0x70
    lw $a0, 0x0($s0)
    ori $a1, $zero, 0xB4
    jal ClearOTagR
     addiu $a0, $a0, 0x4098
    lw $a0, 0x0($s0)
    jal CoasterResetPackets
     addiu $a0, $a0, 0x4368
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine jet 800A7E70 CoasterSetUpPackets
# WHAT IT DOES: Writes the length and the code into all packets of a display.
# HOW: One loop for each kind of packet, even where there is only one of them.
# Entry: the display's packets. Exit: nothing.
.section .text.CoasterSetUpPackets, "ax", @progbits
.globl CoasterSetUpPackets
CoasterSetUpPackets:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $s1, 0x14($sp)
    ori $s1, $zero, 0x24
    sw $ra, 0x1C($sp)
.L800A7E90:
    jal SetPolyF3
     addu $a0, $s2, $s1
    addiu $s0, $s0, 0x1
    blez $s0, .L800A7E90
     addiu $s1, $s1, 0x14
    addu $s0, $zero, $zero
    ori $s1, $zero, 0x38
.L800A7EAC:
    jal SetPolyF4
     addu $a0, $s2, $s1
    addiu $s0, $s0, 0x1
    blez $s0, .L800A7EAC
     addiu $s1, $s1, 0x18
    addu $s0, $zero, $zero
    ori $s1, $zero, 0x50
.L800A7EC8:
    jal SetPolyG3
     addu $a0, $s2, $s1
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x640
    bne $v0, $zero, .L800A7EC8
     addiu $s1, $s1, 0x1C
    addu $s0, $zero, $zero
    ori $s1, $zero, 0xAF50
.L800A7EE8:
    jal SetPolyG4
     addu $a0, $s2, $s1
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x1E
    bne $v0, $zero, .L800A7EE8
     addiu $s1, $s1, 0x24
    addu $s0, $zero, $zero
    ori $s1, $zero, 0xB388
.L800A7F08:
    jal SetPolyFT3
     addu $a0, $s2, $s1
    addiu $s0, $s0, 0x1
    blez $s0, .L800A7F08
     addiu $s1, $s1, 0x20
    addu $s0, $zero, $zero
    ori $s1, $zero, 0xB3A8
.L800A7F24:
    jal SetPolyFT4
     addu $a0, $s2, $s1
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x12C
    bne $v0, $zero, .L800A7F24
     addiu $s1, $s1, 0x28
    addu $s0, $zero, $zero
    ori $s1, $zero, 0xE288
.L800A7F44:
    jal SetPolyGT3
     addu $a0, $s2, $s1
    addiu $s0, $s0, 0x1
    blez $s0, .L800A7F44
     addiu $s1, $s1, 0x28
    addu $s0, $zero, $zero
    ori $s1, $zero, 0xE2B0
.L800A7F60:
    jal SetPolyGT4
     addu $a0, $s2, $s1
    addiu $s0, $s0, 0x1
    blez $s0, .L800A7F60
     addiu $s1, $s1, 0x34
    addu $s0, $zero, $zero
    ori $s1, $zero, 0xE2E4
.L800A7F7C:
    jal SetLineF2
     addu $a0, $s2, $s1
    addiu $s0, $s0, 0x1
    blez $s0, .L800A7F7C
     addiu $s1, $s1, 0x10
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine jet 800A7FAC CoasterResetPackets
# WHAT IT DOES: Makes all packets of a display free again.
# HOW: The pointer of each kind goes back to its first packet.
# Entry: the display's packets. Exit: nothing.
.section .text.CoasterResetPackets, "ax", @progbits
.globl CoasterResetPackets
CoasterResetPackets:
    addiu $v0, $a0, 0x24
    sw $v0, 0x0($a0)
    addiu $v0, $a0, 0x38
    sw $v0, 0x4($a0)
    addiu $v0, $a0, 0x50
    sw $v0, 0x8($a0)
    ori $v0, $zero, 0xAF50
    addu $v0, $a0, $v0
    sw $v0, 0xC($a0)
    ori $v0, $zero, 0xB388
    addu $v0, $a0, $v0
    sw $v0, 0x10($a0)
    ori $v0, $zero, 0xB3A8
    addu $v0, $a0, $v0
    sw $v0, 0x14($a0)
    ori $v0, $zero, 0xE288
    addu $v0, $a0, $v0
    sw $v0, 0x18($a0)
    ori $v0, $zero, 0xE2B0
    addu $v0, $a0, $v0
    sw $v0, 0x1C($a0)
    ori $v0, $zero, 0xE2E4
    addu $v0, $a0, $v0
    jr $ra
     sw $v0, 0x20($a0)
