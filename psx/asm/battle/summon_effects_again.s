# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800D7340 StartShortScreenFade
# WHAT IT DOES: Starts the task that turns the screen white for two pictures. Nothing is known to call it.
# HOW: As an effect task, ShortScreenFadeTask.
# Entry: nothing. Exit: nothing.
.section .text.StartShortScreenFade, "ax", @progbits
.globl StartShortScreenFade
StartShortScreenFade:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a0, %hi(ShortScreenFadeTask)
    addiu $a0, $a0, %lo(ShortScreenFadeTask)
    jal StartEffectTask
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800DBF54 BattleMenuPrepareDraw
# WHAT IT DOES: Calls PacketPlaceSet, which says where the next packets are to be made.
# HOW: The same few steps as StartSummonIntro of battle.
# Entry and exit: those of what it calls.
.section .text.BattleMenuPrepareDraw, "ax", @progbits
.globl BattleMenuPrepareDraw
BattleMenuPrepareDraw:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a0, %hi(window_packet_buffers)
    addiu $a0, $a0, %lo(window_packet_buffers)
    jal PacketPlaceSet
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800E6820 GetWorryAnswerWidthLow
# WHAT IT DOES: Calls GetTextWidthLow, which measures how wide a text is.
# HOW: The same few steps as StartSummonIntro of battle.
# Entry and exit: those of what it calls.
.section .text.GetWorryAnswerWidthLow, "ax", @progbits
.globl GetWorryAnswerWidthLow
GetWorryAnswerWidthLow:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a0, %hi(worry_answer_text)
    addiu $a0, $a0, %lo(worry_answer_text)
    jal GetTextWidthLow
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
