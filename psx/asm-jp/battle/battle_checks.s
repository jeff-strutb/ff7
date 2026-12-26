# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800BBB20 SetTestAnimRecord
# WHAT IT DOES: Fills the lists of the show with a fixed test. Nothing is known to call it.
# HOW: The kind of six steps is always set to 1. When unit 1 acts in the first, six attacks with the damages 100 to
#      500 against the units 4, 5 and 6, then 4 and 2, are written over the lists.
# Entry: nothing. Exit: nothing.
.section .text.SetTestAnimRecord, "ax", @progbits
.globl SetTestAnimRecord
SetTestAnimRecord:
    lui $a1, %hi(D_80163B95)
    addiu $a1, $a1, %lo(D_80163B95)
    ori $a2, $zero, 0x1
    sb $a2, 0x0($a1)
    lui $at, %hi(D_80163BA1)
    sb $a2, %lo(D_80163BA1)($at)
    lui $at, %hi(D_80163BAD)
    sb $a2, %lo(D_80163BAD)($at)
    lui $at, %hi(D_80163BB9)
    sb $a2, %lo(D_80163BB9)($at)
    lui $at, %hi(D_80163BC5)
    sb $a2, %lo(D_80163BC5)($at)
    lui $at, %hi(D_80163BD1)
    sb $a2, %lo(D_80163BD1)($at)
    lb $v1, -0x1($a1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800BBDF0
     addiu $a0, $zero, -0x1
    ori $v0, $zero, 0x2
    sh $v0, 0x15($a1)
    ori $v0, $zero, 0x4
    sh $v0, 0x21($a1)
    ori $v0, $zero, 0x6
    sh $v0, 0x2D($a1)
    ori $v0, $zero, 0x8
    sh $v0, 0x39($a1)
    ori $v0, $zero, 0xA
    sh $v0, 0x45($a1)
    ori $v0, $zero, 0x3C
    sb $v0, 0x4($a1)
    ori $v0, $zero, 0x3D
    sb $v0, 0x10($a1)
    ori $v0, $zero, 0x3E
    sb $v0, 0x1C($a1)
    ori $v0, $zero, 0x3F
    sb $v0, 0x28($a1)
    ori $v0, $zero, 0x40
    sb $v0, 0x34($a1)
    ori $v0, $zero, 0x47
    sb $v0, 0x40($a1)
    ori $v0, $zero, 0x14
    sb $v0, 0x2($a1)
    sb $v0, 0xE($a1)
    sb $v0, 0x1A($a1)
    sb $v0, 0x26($a1)
    sb $v0, 0x32($a1)
    sb $v0, 0x3E($a1)
    ori $v0, $zero, 0x1E
    sb $v0, 0x1($a1)
    sb $v0, 0xD($a1)
    sb $v0, 0x19($a1)
    sb $v0, 0x25($a1)
    sb $v0, 0x31($a1)
    sb $v0, 0x3D($a1)
    addiu $v0, $zero, -0x4
    sb $a2, -0x1($a1)
    sb $a2, 0xB($a1)
    sb $a2, 0x17($a1)
    sb $a2, 0x23($a1)
    sb $a2, 0x2F($a1)
    sb $a2, 0x3B($a1)
    sb $a0, 0x47($a1)
    sh $zero, 0x9($a1)
    sh $zero, 0x7($a1)
    sh $v0, 0x13($a1)
    sh $v0, 0x1F($a1)
    sh $v0, 0x2B($a1)
    sh $v0, 0x37($a1)
    sh $v0, 0x43($a1)
    ori $v0, $zero, 0x64
    addiu $v1, $zero, -0x1
    lui $at, %hi(D_800FA33A)
    sh $v0, %lo(D_800FA33A)($at)
    ori $v0, $zero, 0xC8
    lui $at, %hi(D_800FA348)
    sh $v0, %lo(D_800FA348)($at)
    ori $v0, $zero, 0x12C
    lui $at, %hi(D_800FA356)
    sh $v0, %lo(D_800FA356)($at)
    ori $v0, $zero, 0x190
    lui $at, %hi(D_800FA364)
    sh $v0, %lo(D_800FA364)($at)
    ori $v0, $zero, 0x1F4
    lui $at, %hi(D_800FA342)
    sh $v1, %lo(D_800FA342)($at)
    lui $at, %hi(D_800FA344)
    sh $v1, %lo(D_800FA344)($at)
    lui $at, %hi(D_800FA350)
    sh $v1, %lo(D_800FA350)($at)
    lui $at, %hi(D_800FA352)
    sh $v1, %lo(D_800FA352)($at)
    lui $at, %hi(D_800FA35E)
    sh $v1, %lo(D_800FA35E)($at)
    lui $at, %hi(D_800FA360)
    sh $v1, %lo(D_800FA360)($at)
    lui $at, %hi(D_800FA36C)
    sh $v1, %lo(D_800FA36C)($at)
    lui $at, %hi(D_800FA36E)
    sh $v1, %lo(D_800FA36E)($at)
    lui $at, %hi(D_800FA37A)
    sh $v1, %lo(D_800FA37A)($at)
    lui $at, %hi(D_800FA37C)
    sh $v1, %lo(D_800FA37C)($at)
    ori $v1, $zero, 0x4
    lui $at, %hi(D_800FA372)
    sh $v0, %lo(D_800FA372)($at)
    ori $v0, $zero, 0x5
    ori $a1, $zero, 0x2
    lui $at, %hi(third_result_target)
    sb $v0, %lo(third_result_target)($at)
    ori $v0, $zero, 0x6
    lui $at, %hi(D_800FA33C)
    sh $zero, %lo(D_800FA33C)($at)
    lui $at, %hi(D_800FA34A)
    sh $zero, %lo(D_800FA34A)($at)
    lui $at, %hi(D_800FA358)
    sh $zero, %lo(D_800FA358)($at)
    lui $at, %hi(D_800FA366)
    sh $zero, %lo(D_800FA366)($at)
    lui $at, %hi(D_800FA374)
    sh $zero, %lo(D_800FA374)($at)
    lui $at, %hi(targetResults)
    sb $v1, %lo(targetResults)($at)
    lui $at, %hi(D_800FADCE)
    sb $a2, %lo(D_800FADCE)($at)
    lui $at, %hi(D_800FADCF)
    sb $zero, %lo(D_800FADCF)($at)
    lui $at, %hi(D_800FADD0)
    sh $zero, %lo(D_800FADD0)($at)
    lui $at, %hi(D_800FADD8)
    sb $a0, %lo(D_800FADD8)($at)
    lui $at, %hi(D_800FADE6)
    sb $a2, %lo(D_800FADE6)($at)
    lui $at, %hi(D_800FADE7)
    sb $a2, %lo(D_800FADE7)($at)
    lui $at, %hi(D_800FADE8)
    sh $zero, %lo(D_800FADE8)($at)
    lui $at, %hi(D_800FADF0)
    sb $a0, %lo(D_800FADF0)($at)
    lui $at, %hi(D_800FADFC)
    sb $v1, %lo(D_800FADFC)($at)
    lui $at, %hi(D_800FAE14)
    sb $v0, %lo(D_800FAE14)($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(D_800FADFE)
    sb $a2, %lo(D_800FADFE)($at)
    lui $at, %hi(D_800FADFF)
    sb $a1, %lo(D_800FADFF)($at)
    lui $at, %hi(D_800FAE00)
    sh $zero, %lo(D_800FAE00)($at)
    lui $at, %hi(D_800FAE08)
    sb $a0, %lo(D_800FAE08)($at)
    lui $at, %hi(D_800FAE16)
    sb $a2, %lo(D_800FAE16)($at)
    lui $at, %hi(D_800FAE17)
    sb $v0, %lo(D_800FAE17)($at)
    lui $at, %hi(D_800FAE18)
    sh $zero, %lo(D_800FAE18)($at)
    lui $at, %hi(D_800FAE20)
    sb $a0, %lo(D_800FAE20)($at)
    lui $at, %hi(D_800FAE2C)
    sb $v1, %lo(D_800FAE2C)($at)
    lui $at, %hi(D_800FAE2E)
    sb $a2, %lo(D_800FAE2E)($at)
    lui $at, %hi(D_800FAE2F)
    sb $v1, %lo(D_800FAE2F)($at)
    lui $at, %hi(D_800FAE30)
    sh $zero, %lo(D_800FAE30)($at)
    lui $at, %hi(D_800FAE38)
    sb $a0, %lo(D_800FAE38)($at)
    lui $at, %hi(D_800FAE44)
    sb $a1, %lo(D_800FAE44)($at)
    lui $at, %hi(D_800FAE46)
    sb $zero, %lo(D_800FAE46)($at)
    lui $at, %hi(D_800FAE47)
    sb $zero, %lo(D_800FAE47)($at)
    lui $at, %hi(D_800FAE48)
    sh $zero, %lo(D_800FAE48)($at)
    lui $at, %hi(D_800FAE50)
    sb $a0, %lo(D_800FAE50)($at)
.L800BBDF0:
    jr $ra
     nop

# @routine battle 800BBDF8 PacketSpaceCheck
# WHAT IT DOES: Stops the game when the packets of a picture do not fit in their memory. Nothing is known to call it.
# HOW: Each of the two buffers has an end of its own; error b says which one ran over.
# Entry: nothing. Exit: nothing; how far the buffer was used is noted.
.section .text.PacketSpaceCheck, "ax", @progbits
.globl PacketSpaceCheck
PacketSpaceCheck:
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    addiu $sp, $sp, -0x18
    bne $v0, $zero, .L800BBE54
     sw $ra, 0x10($sp)
    lui $v0, 0x8018
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    ori $v0, $v0, 0x4000
    sltu $v0, $v0, $v1
    lui $at, %hi(packet_end_first)
    sw $v1, %lo(packet_end_first)($at)
    beq $v0, $zero, .L800BBE9C
     nop
    jal PadStop
     nop
    jal ResetGraph
     ori $a0, $zero, 0x1
    jal StopCallback
     nop
    ori $a0, $zero, 0x62
    j .L800BBE94
     addu $a1, $zero, $zero
.L800BBE54:
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    lui $v0, 0x801A
    sltu $v0, $v0, $v1
    lui $at, %hi(packet_end_second)
    sw $v1, %lo(packet_end_second)($at)
    beq $v0, $zero, .L800BBE9C
     nop
    jal PadStop
     nop
    jal ResetGraph
     ori $a0, $zero, 0x1
    jal StopCallback
     nop
    ori $a0, $zero, 0x62
    ori $a1, $zero, 0x1
.L800BBE94:
    jal func_80042818
     nop
.L800BBE9C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
