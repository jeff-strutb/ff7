# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sting 801B0040 StartRubyTentacleRiseEffect
# WHAT IT DOES: Calls StageRubyTentacleRise, which lets the tentacles come out of the ground.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartRubyTentacleRiseEffect, "ax", @progbits
.globl StartRubyTentacleRiseEffect
StartRubyTentacleRiseEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StageRubyTentacleRise
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_sting 801B0060 StartRubyTentacleSinkEffect
# WHAT IT DOES: Calls StageRubyTentacleSink, which lets the tentacles go back into the ground.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartRubyTentacleSinkEffect, "ax", @progbits
.globl StartRubyTentacleSinkEffect
StartRubyTentacleSinkEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StageRubyTentacleSink
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
